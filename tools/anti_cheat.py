"""Hardened anti-cheat, locked-flag, and real-TU linter for Halo Reach Matching.

Enforces GEMINI.md / AGENTS.md Rules 2, 3, and 4 permanently in code:
  - Bans inline asm (__asm, _asm, __asm__, asm), __declspec(naked)
  - Bans raw opcode emitters (__emit, _emit, .byte, raw opcode byte arrays)
  - Bans .s/.S/.asm/.ll files under managed paths or worker edits
  - Bans optimization/inline hacks (#pragma optimize, optnone, minsize,
    noinline, always_inline, __forceinline, [[likely]], [[unlikely]], __builtin_expect)
  - Bans NOT_IMPLEMENTED / __assume(0) shortcuts inside managed cluster files
  - Bans dummy/fixture hooks and local ad-hoc struct/class/pad[] definitions in .cpp files
  - Bans per-function compiler flag overrides in cluster.json
  - Enforces real multi-function TUs matching config/.../splits.txt source boundaries
    (unallowlisted single-function micro-probe .cpp files are rejected)
"""

from __future__ import annotations

import json
from pathlib import Path
import re

BANNED_EXTENSIONS = {".s", ".asm", ".ll"}
SCAN_EXTENSIONS = {".c", ".cpp", ".h", ".hpp"}

BANNED_PATTERNS = {
    "inline_asm": re.compile(r"\b(?:__asm__?|__asm|_asm|asm)\s*(?:volatile\s*)?[\({]"),
    "msvc_line_asm": re.compile(r"^\s*(?:__asm|_asm)\b"),
    "register_asm_pin": re.compile(r"\bregister\b[^;\n]*\b(?:__asm__|asm)\s*\("),
    "declspec_naked": re.compile(r"__declspec\s*\(\s*naked\s*\)"),
    "dot_byte_or_emit": re.compile(r"(?:\.byte\b|\b__?emit\b)"),
    "raw_opcode_array": re.compile(
        r"(?:uint8_t|u8|uint32_t|u32|unsigned\s+(?:char|long|int)|BYTE|DWORD)\s+\w+\s*\[\s*\d*\s*\]\s*=\s*\{[^}]*0x[0-9a-fA-F]{2,8}\s*,\s*0x[0-9a-fA-F]{2,8}"
    ),
    "pragma_optimize": re.compile(r"#\s*pragma\s+(?:optimize|clang\s+optimize)\b"),
    "per_func_opt_attr": re.compile(r"\b(?:optnone|minsize|noinline)\b"),
    "always_inline_hack": re.compile(r"\b(?:always_inline|__forceinline)\b"),
    "branch_hint_hack": re.compile(r"(?:\[\[\s*(?:un)?likely\s*\]\]|\b__builtin_expect\b)"),
    "not_implemented_stub": re.compile(r"\b(?:NOT_IMPLEMENTED|__assume\s*\(\s*0\s*\))\b"),
    "dummy_fixture_hook": re.compile(
        r"\b(?:fixture_\w+|dummy_(?!(?:function_hs_dummy_function_0_evaluate|file_data_component|file_bucket_data_component)\b)\w+)\b"
    ),
}

CPP_ONLY_BANNED_PATTERNS = {
    "local_struct_definition_in_cpp": re.compile(r"^\s*(?:struct|class)\s+[A-Za-z_]\w*\s*(?::|\{)"),
    "adhoc_pad_array_in_cpp": re.compile(r"\b(?:char|byte|u8|uint8_t|unsigned\s+char)\s+pad\w*\s*\["),
}


def strip_block_comments(text: str) -> str:
    """Replace /* ... */ comments with newlines preserving line numbers."""
    def _repl(m: re.Match[str]) -> str:
        return "\n" * m.group(0).count("\n")
    return re.sub(r"/\*.*?\*/", _repl, text, flags=re.S)


def strip_line_comment(line: str) -> str:
    idx = line.find("//")
    return line[:idx] if idx >= 0 else line


def _load_split_unit_names(root: Path) -> set[str]:
    cfg_path = root / "reach.json"
    if not cfg_path.is_file():
        return set()
    cfg = json.loads(cfg_path.read_text(encoding="utf-8"))
    splits_path = root / cfg["splits_txt"]
    if not splits_path.is_file():
        return set()
    units: set[str] = set()
    for line in splits_path.read_text(encoding="utf-8", errors="replace").splitlines():
        if line and not line[0].isspace() and not line.startswith("#") and line.endswith(":"):
            units.add(line[:-1].strip().replace("\\", "/"))
    return units


def _scan_source_file(path: Path, root: Path, *, is_cpp: bool) -> list[str]:
    violations: list[str] = []
    rel = path.relative_to(root).as_posix()
    text = strip_block_comments(path.read_text(encoding="utf-8", errors="replace"))
    for lineno, raw_line in enumerate(text.splitlines(), 1):
        code = strip_line_comment(raw_line)
        if not code.strip():
            continue
        for rule, pat in BANNED_PATTERNS.items():
            if pat.search(code):
                violations.append(f"{rule} @ {rel}:{lineno} -> {raw_line.strip()}")
        if is_cpp:
            for rule, pat in CPP_ONLY_BANNED_PATTERNS.items():
                if pat.search(code):
                    violations.append(f"{rule} @ {rel}:{lineno} -> {raw_line.strip()}")
    return violations


def lint_tree(root: Path, extra_paths: list[str] | None = None) -> list[str]:
    """Audit all managed cluster files, manifests, and optional extra touched paths."""
    root = root.resolve()
    violations: list[str] = []
    split_units = _load_split_unit_names(root)

    managed_files: set[Path] = set()
    tu_func_counts: dict[str, int] = {}
    allowed_single_tus: dict[str, str] = {}

    clusters_dir = root / "clusters"
    if clusters_dir.is_dir():
        for p in sorted(clusters_dir.rglob("*")):
            if p.is_file() and p.suffix.lower() in BANNED_EXTENSIONS:
                violations.append(f"banned_file @ {p.relative_to(root).as_posix()}")

        for cdir in sorted(clusters_dir.iterdir()):
            if not cdir.is_dir():
                continue
            manifest_path = cdir / "cluster.json"
            if not manifest_path.is_file():
                continue
            rel_manifest = manifest_path.relative_to(root).as_posix()
            manifest = json.loads(manifest_path.read_text(encoding="utf-8"))

            if any(k in manifest for k in ("flags", "compile_flags", "cflags", "opt_level")):
                violations.append(f"cluster_flag_override @ {rel_manifest}")

            for tu_rel, reason in manifest.get("single_function_tu_allowlist", {}).items():
                if not isinstance(reason, str) or len(reason.strip()) < 10:
                    violations.append(f"allowlist_missing_justification @ {rel_manifest} -> {tu_rel}")
                else:
                    allowed_single_tus[Path(tu_rel).as_posix()] = reason.strip()

            for h_rel in manifest.get("headers", []):
                hp = (root / h_rel).resolve()
                if hp.is_file():
                    managed_files.add(hp)
                else:
                    violations.append(f"missing_header @ {rel_manifest} -> {h_rel}")

            for tu_rel in manifest.get("tus", []):
                tu_norm = Path(tu_rel).as_posix()
                tp = (root / tu_norm).resolve()
                if not tp.is_file():
                    violations.append(f"missing_tu_file @ {rel_manifest} -> {tu_norm}")
                else:
                    managed_files.add(tp)
                unit_key = tu_norm[4:] if tu_norm.startswith("src/") else tu_norm
                if split_units and unit_key not in split_units:
                    violations.append(
                        f"non_authentic_split_tu @ {rel_manifest} -> '{tu_norm}' not in splits.txt"
                    )
                tu_func_counts.setdefault(tu_norm, 0)

            for fn in manifest.get("functions", []):
                if any(k in fn for k in ("flags", "compile_flags", "cflags", "opt_level")):
                    violations.append(
                        f"per_function_flag_override @ {rel_manifest} -> {fn.get('symbol', fn.get('name'))}"
                    )
                tu_rel = fn.get("tu_file")
                if not tu_rel:
                    violations.append(f"missing_tu_file @ {rel_manifest} -> {fn.get('symbol', fn.get('name'))}")
                    continue
                tu_norm = Path(tu_rel).as_posix()
                tp = (root / tu_norm).resolve()
                if tp.is_file():
                    managed_files.add(tp)
                unit_key = tu_norm[4:] if tu_norm.startswith("src/") else tu_norm
                if split_units and unit_key not in split_units:
                    violations.append(
                        f"non_authentic_split_tu @ {rel_manifest} -> '{tu_norm}' not in splits.txt"
                    )
                tu_func_counts[tu_norm] = tu_func_counts.get(tu_norm, 0) + 1

    for tu_norm, cnt in sorted(tu_func_counts.items()):
        if cnt == 0:
            violations.append(f"empty_cluster_tu @ {tu_norm} -> declares 0 target functions")
        elif cnt == 1 and tu_norm not in allowed_single_tus:
            violations.append(
                f"unallowlisted_single_function_tu @ {tu_norm} -> owns 1 target function and is not in single_function_tu_allowlist"
            )

    if extra_paths:
        for rel_p in extra_paths:
            p = (root / rel_p).resolve()
            if not p.is_file():
                continue
            ext = p.suffix.lower()
            if ext in BANNED_EXTENSIONS:
                violations.append(f"banned_file @ {p.relative_to(root).as_posix()}")
            elif ext in SCAN_EXTENSIONS:
                managed_files.add(p)

    for path in sorted(managed_files):
        ext = path.suffix.lower()
        if ext in BANNED_EXTENSIONS:
            violations.append(f"banned_file @ {path.relative_to(root).as_posix()}")
        elif ext in SCAN_EXTENSIONS:
            violations.extend(_scan_source_file(path, root, is_cpp=(ext in {".c", ".cpp"})))

    return violations


def main() -> int:
    root = Path(__file__).resolve().parent.parent
    violations = lint_tree(root)
    if violations:
        print(f"[ANTI-CHEAT] FAILED ({len(violations)} violations):")
        for v in violations:
            print("  ", v)
        return 1
    print("[ANTI-CHEAT] PASS: 0 violations across managed clusters and headers")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
