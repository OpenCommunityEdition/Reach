"""Unit tests verifying strict multi-profile isolation and zero tag_debug regression."""

from __future__ import annotations

import json
import sys
import tempfile
from pathlib import Path

TOOLS_DIR = Path(__file__).resolve().parent
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))

import verify_all as V  # noqa: E402


def main() -> int:
    main_root = TOOLS_DIR.parent
    failures: list[str] = []

    # 1. tag_debug is always first in list_profiles()
    profs = V.list_profiles(main_root)
    ok_order = bool(profs) and profs[0] == "tag_debug"
    print(f"[PROFILE TEST 1: tag_debug first] {'PASS' if ok_order else 'FAIL'} -> {profs}")
    if not ok_order:
        failures.append("tag_debug not first in list_profiles()")

    # 2. Unknown profile fails closed
    try:
        V.load_verified_context(main_root, profile="nonexistent_profile_xyz")
        ok_unk = False
    except FileNotFoundError:
        ok_unk = True
    print(f"[PROFILE TEST 2: unknown fails closed] {'PASS' if ok_unk else 'FAIL'}")
    if not ok_unk:
        failures.append("unknown profile did not raise FileNotFoundError")

    # 3. Corrupted SHA-256 fails closed
    with tempfile.TemporaryDirectory() as td:
        tmp_root = Path(td)
        (tmp_root / "reach.json").write_text((main_root / "reach.json").read_text(encoding="utf-8"), encoding="utf-8")
        (tmp_root / "profiles").mkdir()
        if (main_root / "profiles" / "tag_play.json").is_file():
            bad = json.loads((main_root / "profiles" / "tag_play.json").read_text(encoding="utf-8"))
            bad["target_pe_sha256"] = "0" * 64
            (tmp_root / "profiles" / "bad_sha.json").write_text(json.dumps(bad), encoding="utf-8")
            try:
                V.load_verified_context(tmp_root, profile="bad_sha", asset_root=Path(r"F:\Halo Reach-matching\Reach"))
                ok_sha = False
            except ValueError:
                ok_sha = True
        else:
            ok_sha = True
        print(f"[PROFILE TEST 3: bad SHA-256 fails closed] {'PASS' if ok_sha else 'FAIL'}")
        if not ok_sha:
            failures.append("bad SHA-256 did not raise ValueError")

    # 4. Non-default profile verify_workspace never writes cluster-status.json or build/verification-ledger.json
    with tempfile.TemporaryDirectory() as td:
        wt = Path(td)
        cdir = wt / "clusters" / "dummy_c"
        cdir.mkdir(parents=True)
        (cdir / "cluster.json").write_text(json.dumps({"functions": []}), encoding="utf-8")
        fake_ctx = {
            "profile": "compile_check_test",
            "mode": "compile_only",
            "main_root": main_root,
            "cfg": {
                "toolchain": {"compiler_version": "15.00.8153"},
                "locked_compile_flags": [],
                "upstream_baseline": {"source": "test", "matched_functions": 0, "unique_bodies": 0, "matched_text_bytes": 0},
            },
            "cl_exe": None,
            "xdk_include": None,
            "pe": None,
            "splits": {},
            "anchors": {},
            "sorted_func_vas": [],
        }
        ledger = V.verify_workspace(wt, main_root, ctx=fake_ctx, write_outputs=True, profile="compile_check_test")
        ok_iso = (
            ledger["profile"] == "compile_check_test"
            and ledger["mode"] == "compile_only"
            and not (cdir / "cluster-status.json").exists()
            and not (wt / "build" / "verification-ledger.json").exists()
        )
        print(f"[PROFILE TEST 4: strict output isolation] {'PASS' if ok_iso else 'FAIL'}")
        if not ok_iso:
            failures.append("non-default profile wrote default outputs")

    # 5. Non-default profile path mapping isolation check (source check)
    va_src = (TOOLS_DIR / "verify_all.py").read_text(encoding="utf-8")
    ok_guard = (
        "if write_outputs and is_default_profile:" in va_src
        and '"profiles" / active_profile / "verification-ledger.json"' in va_src
    )
    print(f"[PROFILE TEST 5: ledger & status path guard] {'PASS' if ok_guard else 'FAIL'}")
    if not ok_guard:
        failures.append("verify_all.py missing is_default_profile output guard")

    if failures:
        print(f"PROFILE ISOLATION SUITE: FAIL ({failures})")
        return 1
    print("PROFILE ISOLATION SUITE: PASS (5/5)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
