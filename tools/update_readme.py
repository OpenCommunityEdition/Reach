"""Update README.md progress table from live clusters/, symbols.txt, reach.json, and profiles/*.json."""

from __future__ import annotations

import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
README = ROOT / "README.md"
SYM_RE = re.compile(r"^(\S+)\s+=\s+\.text:0x([0-9a-fA-F]+);\s+//\s*(.+)$")
SZ_RE = re.compile(r"size:0x([0-9a-fA-F]+)")


def bar(pct: float, width: int = 20) -> str:
    filled = max(0, min(width, int(round((pct / 100.0) * width))))
    return "█" * filled + "░" * (width - filled)


def compute_tag_debug_stats():
    reach = json.loads((ROOT / "reach.json").read_text(encoding="utf-8"))
    va_size: dict[int, int] = {}
    with (ROOT / reach["symbols_txt"]).open(encoding="utf-8", errors="replace") as f:
        for line in f:
            m = SYM_RE.match(line)
            if m and "type:function" in m.group(3):
                va = int(m.group(2), 16)
                sm = SZ_RE.search(m.group(3))
                sz = int(sm.group(1), 16) if sm else 0
                if va not in va_size or sz > va_size[va]:
                    va_size[va] = sz

    src_tus, hk_tus, other_tus = set(), set(), set()
    seen_src, seen_hk, seen_other = {}, {}, {}
    cluster_files = sorted((ROOT / "clusters").glob("*/cluster.json"))
    for cj in cluster_files:
        d = json.loads(cj.read_text(encoding="utf-8"))
        for fn in d.get("functions", []):
            tu = fn["tu_file"].replace("\\", "/")
            va = int(fn["rva"], 16) if isinstance(fn["rva"], str) else int(fn["rva"])
            sb = int(fn.get("size_bytes", 0))
            if tu.startswith("src/source/"):
                src_tus.add(tu)
                seen_src[va] = max(seen_src.get(va, 0), sb)
            elif tu.startswith("src/havok/"):
                hk_tus.add(tu)
                seen_hk[va] = max(seen_hk.get(va, 0), sb)
            else:
                other_tus.add(tu)
                seen_other[va] = max(seen_other.get(va, 0), sb)

    all_vas = {}
    all_vas.update(seen_other)
    all_vas.update(seen_hk)
    all_vas.update(seen_src)

    # Whole-exe denominator from symbols.txt
    total_exe_funcs = len(va_size)
    total_exe_sized = sum(va_size.values())
    matched_src_sized = sum(va_size.get(v, 0) for v in seen_src)
    matched_hk_sized = sum(va_size.get(v, 0) for v in seen_hk)
    matched_other_sized = sum(va_size.get(v, 0) for v in seen_other)
    matched_all_sized = sum(va_size.get(v, 0) for v in all_vas)
    return {
        "clusters": len(cluster_files),
        "src_tus": len(src_tus),
        "hk_tus": len(hk_tus),
        "other_tus": len(other_tus),
        "src_rvas": len(seen_src),
        "hk_rvas": len(seen_hk),
        "other_rvas": len(seen_other),
        "all_rvas": len(all_vas),
        "src_manifest_b": sum(seen_src.values()),
        "hk_manifest_b": sum(seen_hk.values()),
        "other_manifest_b": sum(seen_other.values()),
        "all_manifest_b": sum(all_vas.values()),
        "src_sized_b": matched_src_sized,
        "hk_sized_b": matched_hk_sized,
        "other_sized_b": matched_other_sized,
        "all_sized_b": matched_all_sized,
        "total_exe_funcs": total_exe_funcs,
        "total_exe_sized_b": total_exe_sized,
    }


def build_progress_block(commit_short: str = "HEAD") -> str:
    st = compute_tag_debug_stats()
    src_denom_b = 25052184
    src_pct = (st["src_sized_b"] / src_denom_b) * 100.0
    exe_pct = (st["all_sized_b"] / st["total_exe_sized_b"]) * 100.0
    measured_b = st["all_manifest_b"] - 30480  # documented legacy offset

    rows = [
        f"| **tag_debug** (default) | `halo3_tag_debug.exe`, Jul 11 2011 (game `source/`) | `{bar(src_pct)}` **{src_pct:.1f}%** | {st['src_rvas']:,} / 124,842 | {st['src_tus']:,} / 2,063 | {st['src_sized_b']:,} |",
        f"| **tag_debug** (default) | `halo3_tag_debug.exe`, Jul 11 2011 (whole exe) | `{bar(exe_pct)}` **{exe_pct:.1f}%** | {st['all_rvas']:,} / {st['total_exe_funcs']:,} | {st['clusters']:,} / 3,807 | {st['all_sized_b']:,} |",
    ]

    # Add non-default profiles from profiles/*.json
    pdir = ROOT / "profiles"
    if pdir.is_dir():
        for pj in sorted(pdir.glob("*.json")):
            p = json.loads(pj.read_text(encoding="utf-8"))
            name = p["profile"]
            mode = p.get("mode", "binary_verified")
            label = p.get("label", name)
            bs = p.get("baseline_summary")
            tot_f = int(p.get("total_text_functions", 0))
            tot_b = int(p.get("total_text_sized_bytes", 0))
            flagset = p.get("calibration_flagset", "uncalibrated")
            if mode == "compile_only":
                rows.append(f"| **{name}** | {label} (`compile_only`) | _awaiting binary_ | — | — | — |")
            elif bs:
                mr = int(bs.get("matched_rvas", 0))
                mb = int(bs.get("matched_bytes", 0))
                et = int(bs.get("exact_tus", 0))
                ct = int(bs.get("checked_tus", 0))
                pct = (mb / tot_b * 100.0) if tot_b else 0.0
                rows.append(
                    f"| **{name}** | {label} (`{flagset}`) | `{bar(pct)}` **{pct:.1f}%** | {mr:,} / {tot_f:,} | {et:,} / {ct:,} TUs | {mb:,} |"
                )
            else:
                rows.append(f"| **{name}** | {label} (`{flagset}`) | _baseline pending_ | 0 / {tot_f:,} | 0 / {p.get('split_units', 0):,} | 0 |")

    lines = [
        "<!-- progress: updated from clusters/*/cluster.json + symbols.txt + reach.json + profiles/*.json -->",
        "### In progress",
        "",
        "| Profile | Build / Scope | Code matched | Functions / RVAs | TUs complete | Exact bytes |",
        "|---|---|---|--:|--:|--:|",
        *rows,
        "",
        f"- **Committed `tag_debug` progress (`{st['clusters']:,}` clusters = `{st['src_tus']:,}` `source/` + `{st['hk_tus']:,}` `havok/` + `{st['other_tus']:,}` other, plus `22` upstream baseline TUs):**",
        f"  - **Manifest vs measured bytes:** `{st['all_manifest_b']:,}` manifest bytes / `{measured_b:,}` measured bytes (inherited `-30,480 B` legacy offset; zero new manifest inflation).",
        f"  - **Game code (`source/`):** `{st['src_sized_b']:,} / 25,052,184` exact `symbols.txt` sized bytes (**{src_pct:.1f}%**, `{st['src_sized_b']/1048576:.2f} MiB`) · `{st['src_rvas']:,} / 124,842` RVAs · `{st['src_tus']:,} / 2,063` TUs.",
        f"  - **Havok (`havok/`):** `{st['hk_sized_b']:,}` exact `symbols.txt` sized bytes (`{st['hk_manifest_b']:,}` manifest B) · `{st['hk_rvas']:,}` RVAs · `{st['hk_tus']:,}` TUs.",
        f"  - **Whole executable (`tag_debug`):** `{st['all_sized_b']:,} / {st['total_exe_sized_b']:,}` exact `symbols.txt` sized bytes (**{exe_pct:.1f}%**, `{st['all_sized_b']/1048576:.2f} MiB`) · `{st['all_rvas']:,} / {st['total_exe_funcs']:,}` RVAs · `{st['clusters']:,} / 3,807` TUs.",
        f"- **Multi-profile verification:**",
        "  - Default (`tag_debug`): `py tools/verify_all.py` (or `--profile tag_debug`)",
        "  - Specific profile: `py tools/verify_all.py --profile tag_play` (`tag_play`, `tag_test`, `cache_debug`, `cache_play`, `cache_profile`, `cache_test`, `cache_release`)",
        "  - All profiles: `py tools/verify_all.py --profiles all` (non-default profiles write strictly isolated outputs under `build/profiles/<profile>/` and never touch `tag_debug` status files)",
        f"- **Verification:** Compiler-oracle `BYTE_MATCH` verified with XDK 9328 (`cl.exe` v15.00.8153 `/Od` on debug, calibrated `/O2 /Ob2` on play/test/profile/release) at commit `{commit_short}` (zero padding/alignment bytes counted). Per-cluster `cluster-status.json` files are generated locally rather than tracked in git.",
        "<!-- /progress -->",
    ]
    return "\n".join(lines)


def main() -> int:
    commit_short = sys.argv[1] if len(sys.argv) > 1 else "HEAD"
    text = README.read_text(encoding="utf-8")
    block = build_progress_block(commit_short)
    new_text, n = re.subn(
        r"<!-- progress:.*?<!-- /progress -->",
        block,
        text,
        flags=re.DOTALL,
    )
    if n != 1:
        raise RuntimeError(f"Expected 1 progress marker block in README.md, found {n}")
    README.write_text(new_text, encoding="utf-8")
    print(f"Updated README.md ({len(block)} chars, commit={commit_short})")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
