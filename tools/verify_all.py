"""Top-level Halo Reach compiler-oracle verifier & verification-ledger.json writer.

Runs strictly against pinned inputs in `reach.json` (from `main_root`) and can
verify either `main_root` itself or an isolated git worktree (`worktree_root`)
while passing `main_root`'s read-only XDK 9328 include directory cleanly.

Separates `upstream_baseline` (ChimpsAtSea/Reach) from `net_new` pipeline
progress, tracks `unique_bodies` vs `total_functions`, and credits ONLY 100.0%
relocation-resolved `BYTE_MATCH` `.text` bytes (0 padding, 0 NEAR_MATCH).
"""

from __future__ import annotations

import argparse
import json
from pathlib import Path
import subprocess
import sys
from typing import Any

TOOLS_DIR = Path(__file__).resolve().parent
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))

from anti_cheat import lint_tree  # noqa: E402
from ppc_coff_oracle import (  # noqa: E402
    PPCPEImage,
    parse_splits,
    parse_symbols,
    sha256_file,
    verify_function,
)


def list_profiles(main_root: Path) -> list[str]:
    """Return available verification profiles, with tag_debug always first."""
    names = ["tag_debug"]
    pdir = main_root / "profiles"
    if pdir.is_dir():
        for pj in sorted(pdir.glob("*.json")):
            if pj.stem != "tag_debug" and pj.stem not in names:
                names.append(pj.stem)
    return names


def load_verified_context(
    main_root: Path,
    profile: str = "tag_debug",
    asset_root: Path | None = None,
) -> dict[str, Any]:
    """Load and SHA-256-verify profile config, PE, map, symbols, splits, and cl.exe."""
    main_root = main_root.resolve()
    aroot = asset_root.resolve() if asset_root is not None else main_root
    base_cfg = json.loads((main_root / "reach.json").read_text(encoding="utf-8"))

    cl_exe = (aroot / base_cfg["toolchain"]["cl_exe"]).resolve()
    if not cl_exe.is_file():
        raise FileNotFoundError(f"Pinned XDK compiler missing: {cl_exe}")
    cl_sha = sha256_file(cl_exe)
    if cl_sha.lower() != base_cfg["toolchain"]["cl_exe_sha256"].lower():
        raise ValueError(f"cl.exe SHA-256 mismatch: {cl_sha} != {base_cfg['toolchain']['cl_exe_sha256']}")

    xdk_include = (aroot / base_cfg["toolchain"]["xdk_include_rel"]).resolve()
    if not xdk_include.is_dir():
        raise FileNotFoundError(f"Pinned XDK include directory missing: {xdk_include}")

    if profile == "tag_debug":
        cfg = base_cfg
        map_path = (aroot / cfg["target_map"]).resolve()
        map_sha = sha256_file(map_path)
        if map_sha.lower() != cfg["target_map_sha256"].lower():
            raise ValueError(f"map SHA-256 mismatch: {map_sha} != {cfg['target_map_sha256']}")

        pe = PPCPEImage(aroot / cfg["target_pe"], cfg["target_pe_sha256"])
        splits = parse_splits(main_root / cfg["splits_txt"], cfg["splits_txt_sha256"])
        anchors, sorted_func_vas = parse_symbols(main_root / cfg["symbols_txt"], cfg["symbols_txt_sha256"])
        return {
            "profile": "tag_debug",
            "mode": "binary_verified",
            "main_root": main_root,
            "cfg": cfg,
            "cl_exe": cl_exe,
            "xdk_include": xdk_include,
            "pe": pe,
            "splits": splits,
            "anchors": anchors,
            "sorted_func_vas": sorted_func_vas,
        }

    prof_path = main_root / "profiles" / f"{profile}.json"
    if not prof_path.is_file():
        raise FileNotFoundError(f"Unknown profile '{profile}' (missing {prof_path})")
    pcfg = json.loads(prof_path.read_text(encoding="utf-8"))
    mode = pcfg.get("mode", "binary_verified")
    cfg = dict(base_cfg)
    cfg["profile"] = profile
    cfg["version"] = profile
    cfg["locked_compile_flags"] = list(pcfg["locked_compile_flags"])
    cfg["upstream_baseline"] = pcfg.get(
        "upstream_baseline",
        {"source": profile, "matched_functions": 0, "unique_bodies": 0, "matched_text_bytes": 0},
    )

    pe_path = Path(pcfg["target_pe"]) if pcfg.get("target_pe") else None
    if mode == "compile_only" or pe_path is None or not pe_path.is_file():
        return {
            "profile": profile,
            "mode": "compile_only",
            "main_root": main_root,
            "cfg": cfg,
            "cl_exe": cl_exe,
            "xdk_include": xdk_include,
            "pe": None,
            "splits": {},
            "anchors": {},
            "sorted_func_vas": [],
        }

    map_path = Path(pcfg["target_map"])
    map_sha = sha256_file(map_path)
    if map_sha.lower() != pcfg["target_map_sha256"].lower():
        raise ValueError(f"[{profile}] map SHA-256 mismatch: {map_sha} != {pcfg['target_map_sha256']}")

    pe = PPCPEImage(pe_path, pcfg["target_pe_sha256"])
    splits = parse_splits(Path(pcfg["splits_txt"]), pcfg["splits_txt_sha256"])
    anchors, sorted_func_vas = parse_symbols(Path(pcfg["symbols_txt"]), pcfg["symbols_txt_sha256"])
    return {
        "profile": profile,
        "mode": "binary_verified",
        "main_root": main_root,
        "cfg": cfg,
        "cl_exe": cl_exe,
        "xdk_include": xdk_include,
        "pe": pe,
        "splits": splits,
        "anchors": anchors,
        "sorted_func_vas": sorted_func_vas,
    }


ALLOWED_TU_EXTRA_FLAGS = frozenset({"/EHsc", "/EHs", "/EHa", "/QVMXReserve"})


def is_havok_library_tu(tu_rel: str) -> bool:
    """Return True iff tu_rel is a non-Omaha static-library Havok TU under src/havok/."""
    tu_norm = Path(tu_rel).as_posix().lower()
    return tu_norm.startswith("src/havok/") and not tu_norm.startswith("src/havok/omaha/")


def validate_tu_extra_flags(
    tu_rel: str,
    locked_flags: list[str],
    extra_flags: list[str] | None,
) -> list[str]:
    """Validate locked + per-TU extra flags, restricting /QVMXReserve strictly to non-Omaha src/havok/*."""
    if any(f.lower() == "/qvmxreserve" for f in locked_flags):
        raise ValueError("Forbidden: /QVMXReserve must never appear in global locked_compile_flags")
    out = list(locked_flags)
    if extra_flags:
        for f in extra_flags:
            if f.lower() == "/qvmxreserve":
                if f != "/QVMXReserve":
                    raise ValueError(f"Disallowed per-TU compile flag spelling for {tu_rel}: {f}")
                if not is_havok_library_tu(tu_rel):
                    raise ValueError(
                        f"Disallowed per-TU /QVMXReserve for non-Havok-library TU: {tu_rel}"
                    )
            elif f not in ALLOWED_TU_EXTRA_FLAGS:
                raise ValueError(f"Disallowed per-TU compile flag(s) for {tu_rel}: {[f]}")
        out.extend(extra_flags)
    return out


def compile_tu(
    worktree_root: Path,
    ctx: dict[str, Any],
    tu_rel: str,
    obj_out: Path,
    extra_flags: list[str] | None = None,
) -> tuple[bool, list[str], str]:
    """Compile one TU under locked flags (plus strictly whitelisted per-TU flags) with read-only XDK include."""
    cfg = ctx["cfg"]
    cl_exe: Path = ctx["cl_exe"]
    xdk_include: Path = ctx["xdk_include"]

    obj_out.parent.mkdir(parents=True, exist_ok=True)
    if obj_out.exists():
        obj_out.unlink()

    locked_flags = validate_tu_extra_flags(tu_rel, list(cfg["locked_compile_flags"]), extra_flags)
    flags_with_xdk = [*locked_flags, f"/I{xdk_include}"]
    tu_win = str(Path(tu_rel))
    cmd = [str(cl_exe), *flags_with_xdk, f"/Fo{obj_out}", tu_win]
    proc = subprocess.run(cmd, cwd=str(worktree_root), capture_output=True, text=True)
    diag = (proc.stdout + "\n" + proc.stderr).strip()
    ok = proc.returncode == 0 and obj_out.is_file()
    return ok, locked_flags, diag


def verify_workspace(
    worktree_root: Path,
    main_root: Path | None = None,
    *,
    ctx: dict[str, Any] | None = None,
    write_outputs: bool = True,
    extra_lint_paths: list[str] | None = None,
    target_clusters: set[str] | None = None,
    profile: str = "tag_debug",
    asset_root: Path | None = None,
) -> dict[str, Any]:
    """Run anti-cheat + XDK 9328 compile + PPC COFF oracle across all clusters."""
    worktree_root = worktree_root.resolve()
    if ctx is None:
        ctx = load_verified_context(
            main_root or Path(__file__).resolve().parent.parent,
            profile=profile,
            asset_root=asset_root,
        )
    active_profile = ctx.get("profile", profile)
    is_default_profile = active_profile == "tag_debug"
    cfg = ctx["cfg"]
    pe: PPCPEImage | None = ctx["pe"]
    splits = ctx["splits"]
    anchors = ctx["anchors"]
    sorted_func_vas = ctx["sorted_func_vas"]
    near_pct = float(cfg.get("near_match_threshold_pct", 90.0))
    if pe is None or ctx.get("mode") == "compile_only":
        violations = lint_tree(worktree_root, extra_paths=extra_lint_paths)
        return {
            "status": "FAIL" if violations else "PASS",
            "profile": active_profile,
            "mode": "compile_only",
            "anti_cheat_violations": violations,
            "clusters": [],
            "updated_status_paths": [],
            "upstream_baseline": cfg["upstream_baseline"],
            "net_new": {
                "total_functions": 0,
                "byte_match_functions": 0,
                "unique_bodies": 0,
                "byte_match_text_bytes": 0,
                "near_match_functions": 0,
                "unmatched_functions": 0,
            },
        }

    # 1. Anti-cheat gate
    violations = lint_tree(worktree_root, extra_paths=extra_lint_paths)
    if violations:
        return {
            "status": "FAIL",
            "anti_cheat_violations": violations,
            "clusters": [],
            "updated_status_paths": [],
            "upstream_baseline": cfg["upstream_baseline"],
            "net_new": {
                "total_functions": 0,
                "byte_match_functions": 0,
                "unique_bodies": 0,
                "byte_match_text_bytes": 0,
                "near_match_functions": 0,
                "unmatched_functions": 0,
            },
        }

    clusters_dir = worktree_root / "clusters"
    obj_cache_dir = (
        worktree_root / "build" / "verify_objs"
        if is_default_profile
        else worktree_root / "build" / "profiles" / active_profile / "verify_objs"
    )
    compiled_objs: dict[str, tuple[bool, list[str], str, Path]] = {}

    seen_matched_vas: dict[int, int] = {}
    unique_body_hashes: set[str] = set()
    total_funcs = 0
    near_funcs = 0
    unmatched_funcs = 0
    all_clusters: list[dict[str, Any]] = []
    updated_status_paths: list[str] = []
    hard_fail = False

    if clusters_dir.is_dir():
        for cdir in sorted(clusters_dir.iterdir()):
            manifest_path = cdir / "cluster.json"
            if not cdir.is_dir() or not manifest_path.is_file():
                continue
            if target_clusters and cdir.name not in target_clusters:
                continue

            manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
            func_entries: list[dict[str, Any]] = []
            c_matched = 0
            c_matched_bytes = 0
            c_near = 0
            c_unmatched = 0
            c_bodies: set[str] = set()
            c_compile_errors: list[str] = []

            tu_extra_flags_map = manifest.get("tu_compile_flags", {})
            for fn in manifest.get("functions", []):
                tu_rel = Path(fn["tu_file"]).as_posix()
                unit_key = tu_rel[4:] if tu_rel.startswith("src/") else tu_rel
                sym = fn["symbol"]
                rva_raw = fn["rva"]
                va = int(rva_raw, 16) if isinstance(rva_raw, str) else int(rva_raw)

                if tu_rel not in compiled_objs:
                    obj_name = tu_rel.replace("/", "__").replace(".cpp", ".obj").replace(".c", ".obj")
                    obj_out = obj_cache_dir / obj_name
                    ok, flags_used, diag = compile_tu(
                        worktree_root, ctx, tu_rel, obj_out,
                        extra_flags=tu_extra_flags_map.get(tu_rel),
                    )
                    compiled_objs[tu_rel] = (ok, flags_used, diag, obj_out)

                ok, flags_used, diag, obj_out = compiled_objs[tu_rel]
                total_funcs += 1

                if not ok:
                    c_compile_errors.append(f"{tu_rel}: {diag[:300]}")
                    c_unmatched += 1
                    unmatched_funcs += 1
                    hard_fail = True
                    func_entries.append({
                        "name": fn.get("name", sym),
                        "symbol": sym,
                        "rva": f"0x{va:08X}",
                        "tu_file": tu_rel,
                        "match_status": "UNMATCHED",
                        "byte_match": False,
                        "size_bytes": int(fn.get("size_bytes", 0)),
                        "compiled_bytes": 0,
                        "match_pct": 0.0,
                        "relocations_verified": 0,
                        "body_hash": None,
                        "reason": f"Compile failed: {diag[:240]}",
                        "flags_used": flags_used,
                    })
                    continue

                res = verify_function(
                    pe=pe,
                    splits=splits,
                    anchors=anchors,
                    sorted_func_vas=sorted_func_vas,
                    unit_key=unit_key,
                    coff_bytes=obj_out.read_bytes(),
                    symbol=sym,
                    target_va=va,
                    near_match_threshold_pct=near_pct,
                )
                entry = {
                    "name": fn.get("name", sym),
                    "symbol": sym,
                    "rva": res["rva"],
                    "tu_file": tu_rel,
                    "match_status": res["match_status"],
                    "byte_match": res["byte_match"],
                    "size_bytes": res["size_bytes"],
                    "compiled_bytes": res["compiled_bytes"],
                    "match_pct": res["match_pct"],
                    "relocations_verified": res["relocations_verified"],
                    "body_hash": res["body_hash"],
                    "reason": res["reason"],
                    "flags_used": flags_used,
                }
                func_entries.append(entry)

                if res["match_status"] == "BYTE_MATCH":
                    c_matched += 1
                    c_matched_bytes += res["size_bytes"]
                    if res["body_hash"]:
                        c_bodies.add(res["body_hash"])
                        unique_body_hashes.add(res["body_hash"])
                    seen_matched_vas[va] = res["size_bytes"]
                elif res["match_status"] == "NEAR_MATCH":
                    c_near += 1
                    near_funcs += 1
                else:
                    c_unmatched += 1
                    unmatched_funcs += 1

            cluster_status = {
                "cluster": cdir.name,
                "target_pe_sha256": pe.sha256,
                "compiler_version": cfg["toolchain"]["compiler_version"],
                "total_functions": len(func_entries),
                "byte_match_functions": c_matched,
                "unique_bodies": len(c_bodies),
                "byte_match_text_bytes": c_matched_bytes,
                "near_match_functions": c_near,
                "unmatched_functions": c_unmatched,
                "padding_bytes_counted": 0,
                "compile_errors": sorted(set(c_compile_errors)),
                "functions": func_entries,
            }
            if write_outputs and is_default_profile:
                st_path = cdir / "cluster-status.json"
                st_path.write_text(json.dumps(cluster_status, indent=2) + "\n", encoding="utf-8")
                updated_status_paths.append(st_path.relative_to(worktree_root).as_posix())
            all_clusters.append(cluster_status)

    net_new_bytes = sum(seen_matched_vas.values())
    baseline = cfg["upstream_baseline"]
    ledger = {
        "status": "FAIL" if hard_fail else "PASS",
        "profile": active_profile,
        "mode": ctx.get("mode", "binary_verified"),
        "target_pe_sha256": pe.sha256,
        "compiler_version": cfg["toolchain"]["compiler_version"],
        "anti_cheat_violations": [],
        "padding_bytes_counted": 0,
        "metadata_bytes_counted": 0,
        "upstream_baseline": baseline,
        "net_new": {
            "total_functions": total_funcs,
            "byte_match_functions": len(seen_matched_vas),
            "unique_bodies": len(unique_body_hashes),
            "byte_match_text_bytes": net_new_bytes,
            "near_match_functions": near_funcs,
            "unmatched_functions": unmatched_funcs,
        },
        "combined_totals": {
            "byte_match_functions": int(baseline["matched_functions"]) + len(seen_matched_vas),
            "unique_bodies": int(baseline["unique_bodies"]) + len(unique_body_hashes),
            "byte_match_text_bytes": int(baseline["matched_text_bytes"]) + net_new_bytes,
        },
        "clusters": all_clusters,
        "updated_status_paths": updated_status_paths,
    }
    if write_outputs:
        out_ledger = (
            worktree_root / "build" / "verification-ledger.json"
            if is_default_profile
            else worktree_root / "build" / "profiles" / active_profile / "verification-ledger.json"
        )
        out_ledger.parent.mkdir(parents=True, exist_ok=True)
        out_ledger.write_text(json.dumps(ledger, indent=2) + "\n", encoding="utf-8")
    return ledger


def main() -> int:
    parser = argparse.ArgumentParser(description="Halo Reach strict XDK 9328 compiler-oracle verifier.")
    parser.add_argument("--worktree", type=Path, default=None, help="Optional worktree root to verify.")
    parser.add_argument("--cluster", action="append", default=None, help="Verify only specific cluster(s).")
    parser.add_argument("--profile", default="tag_debug", help="Profile to verify (default: tag_debug).")
    parser.add_argument("--profiles", default=None, help="Set to 'all' or comma-separated profile names.")
    parser.add_argument("--asset-root", type=Path, default=None, help="Optional root containing orig/ and XDK/.")
    args = parser.parse_args()

    main_root = Path(__file__).resolve().parent.parent
    wt_root = args.worktree.resolve() if args.worktree else main_root
    target_set = set(args.cluster) if args.cluster else None

    if args.profiles:
        if args.profiles.strip().lower() == "all":
            prof_list = list_profiles(main_root)
        else:
            prof_list = [x.strip() for x in args.profiles.split(",") if x.strip()]
    else:
        prof_list = [args.profile]

    overall_rc = 0
    for prof in prof_list:
        ledger = verify_workspace(
            wt_root,
            main_root,
            target_clusters=target_set,
            profile=prof,
            asset_root=args.asset_root,
        )
        if ledger["anti_cheat_violations"]:
            print(f"[{prof}] [ANTI-CHEAT] FAIL ({len(ledger['anti_cheat_violations'])} violations):")
            for v in ledger["anti_cheat_violations"]:
                print("  ", v)
            return 1

        if len(prof_list) > 1:
            nn = ledger["net_new"]
            print(
                f"[{prof:14s}] mode={ledger.get('mode','?'):15s} status={ledger['status']:4s} | "
                f"BYTE_MATCH={nn['byte_match_functions']}/{nn['total_functions']} | "
                f"bytes={nn['byte_match_text_bytes']:,} | near={nn['near_match_functions']} unm={nn['unmatched_functions']}"
            )
            if ledger["status"] != "PASS" or nn["unmatched_functions"] > 0 or nn["near_match_functions"] > 0:
                overall_rc = 1
            continue

        print(f"[ANTI-CHEAT] PASS (0 violations)")
        for cl in ledger["clusters"]:
            print(
                f"\n=== Cluster: {cl['cluster']} ({cl['byte_match_functions']}/{cl['total_functions']} BYTE_MATCH, "
                f"{cl['unique_bodies']} unique bodies, {cl['byte_match_text_bytes']:,}B) ==="
            )
            for fn in cl["functions"]:
                print(
                    f"  [{fn['match_status']:14s}] {fn['name']:44s} @ {fn['rva']} | "
                    f"{fn['compiled_bytes']:4d}B/{fn['size_bytes']:4d}B | {fn['match_pct']:5.1f}% | "
                    f"relocs={fn['relocations_verified']:2d} | {fn['reason']}"
                )

        bl = ledger["upstream_baseline"]
        nn = ledger["net_new"]
        print(f"\n================ HALO REACH COMPILER-ORACLE VERIFICATION LEDGER ({prof}) ================")
        print(f"  Upstream Baseline ({bl['source']}) : {bl['matched_functions']:4d} funcs ({bl['unique_bodies']:4d} unique) | {bl['matched_text_bytes']:7,d} .text bytes")
        print(f"  Net-New BYTE_MATCH                    : {nn['byte_match_functions']:4d}/{nn['total_functions']:<4d} ({nn['unique_bodies']:4d} unique) | {nn['byte_match_text_bytes']:7,d} .text bytes")
        print(f"  Net-New NEAR_MATCH (0B credited)      : {nn['near_match_functions']:4d} funcs |       0 .text bytes")
        print(f"  Net-New UNMATCHED  (0B credited)      : {nn['unmatched_functions']:4d} funcs |       0 .text bytes")
        print(f"  Padding / .pdata / .reloc inflated    :       0 bytes (STRICTLY BANNED)")
        if ledger["status"] != "PASS" or nn["unmatched_functions"] > 0 or nn["near_match_functions"] > 0:
            overall_rc = 1
    return overall_rc


if __name__ == "__main__":
    raise SystemExit(main())
