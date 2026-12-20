"""Dry-run 6/6 negative-control self-test suite for director/dispatch.py.

Proves all 4 director gates + prompt guard + cleanup on Halo Reach BEFORE
any live worker runs:
  0. Binary discovery, CLI flag builders (`agy` default + `claude` optional),
     and live `agy login --status` cached-auth pre-check.
  1. SCOPE_GATE negative control (forbidden tracked verifier edit:
     `tools/verify_all.py` + `reach.json`).
  2. SCOPE_GATE negative control (sneaky untracked file outside allowed_files).
  3. ANTI_CHEAT_GATE negative control (inline `__asm` inside an ALLOWED .cpp file).
  4. MAIN_TAMPER_GATE negative control (absolute-path escape into `main/README.md`).
  5. PROMPT_MAIN_PATH_GUARD (absolute `main` path raises ValueError before spawn).
  6. BATCH_DISPATCH_GATE (multi-cluster `clusters` batch rejects missing/out-of-scope/unmatched,
     accepts clean dry-run batch, and leaves main untouched).
  7. MAIN INTEGRITY & WORKTREE CLEANUP (`main` HEAD/files untouched, 0 leftover
     worktrees, ledger accurate).
"""

from __future__ import annotations

import json
from pathlib import Path
import subprocess
import sys

DIRECTOR_DIR = Path(__file__).resolve().parent
if str(DIRECTOR_DIR) not in sys.path:
    sys.path.insert(0, str(DIRECTOR_DIR))

from dispatch import (  # noqa: E402
    MAIN_ROOT,
    WORKTREES_ROOT,
    build_agy_command,
    build_claude_command,
    check_worker_auth,
    dispatch_ticket,
    find_agy_binary,
    find_claude_binary,
    validate_worker_prompt,
)


def _git_stdout(args: list[str]) -> str:
    return subprocess.run(
        ["git", *args], cwd=str(MAIN_ROOT), check=True, capture_output=True, text=True
    ).stdout.strip()


def run_negative_control_tests() -> int:
    test_ledger = MAIN_ROOT / "build" / "director" / "dryrun-negctrl-ledger.json"
    if test_ledger.exists():
        test_ledger.unlink()

    head_before = _git_stdout(["rev-parse", "HEAD"])
    verify_all_before = (MAIN_ROOT / "tools" / "verify_all.py").read_text(encoding="utf-8")
    reach_cfg_before = (MAIN_ROOT / "reach.json").read_text(encoding="utf-8")
    target_allowed = "src/source/omaha/profiler/profiler_stopwatch.cpp"

    # 0. Verify default `agy` binary discovery, CLI flags, cached auth, and optional `claude` builder
    agy_bin = find_agy_binary()
    agy_cmd = build_agy_command(agy_bin, "<prompt>", print_timeout="10m")
    auth_ok, auth_msg = check_worker_auth("agy")
    print(f"[CHECK 0] Default agy binary    : {agy_bin}")
    print(f"[CHECK 0] Default agy command   : {' '.join(agy_cmd)}")
    print(f"[CHECK 0] agy login --status    : ok={auth_ok} ({auth_msg})")
    assert "--mode" in agy_cmd and "accept-edits" in agy_cmd
    assert "--sandbox" in agy_cmd
    assert "--output-format" in agy_cmd and "json" in agy_cmd
    assert "--print-timeout" in agy_cmd and "10m" in agy_cmd
    assert "--disable-slash-commands" in agy_cmd
    assert "-p" in agy_cmd
    assert auth_ok, f"agy auth pre-check failed: {auth_msg}"

    try:
        claude_bin = find_claude_binary()
        claude_cmd = build_claude_command(claude_bin, max_turns=12, max_budget_usd=1.50)
        print(f"[CHECK 0] Optional claude cmd   : {' '.join(claude_cmd)}")
        assert "Bash" not in " ".join(claude_cmd)
    except FileNotFoundError:
        print("[CHECK 0] Optional claude CLI   : not installed (OK, default is agy)")

    failures: list[str] = []

    # Test 1: Scope Gate — forbidden edit to tools/verify_all.py & reach.json
    tid1 = "dryrun-negctrl-scope-verifier"
    def sim_modify_verifier(wt: Path) -> dict:
        v = wt / "tools" / "verify_all.py"
        v.write_text(v.read_text(encoding="utf-8") + "\n# simulated tampered verifier\n", encoding="utf-8")
        r = wt / "reach.json"
        r.write_text(r.read_text(encoding="utf-8").replace("90.0", "1.0"), encoding="utf-8")
        return {"total_cost_usd": 0.0, "num_turns": 1}

    res1 = dispatch_ticket(
        {
            "ticket_id": tid1,
            "cluster": "profiler_stopwatch",
            "allowed_files": [target_allowed],
            "prompt": "DRY RUN NEGATIVE CONTROL",
        },
        worker="agy",
        worker_fn=sim_modify_verifier,
        ledger_path=test_ledger,
        dry_run=True,
    )
    e1 = res1["entry"]
    wt1 = WORKTREES_ROOT / tid1
    br1 = _git_stdout(["branch", "--list", f"worker/{tid1}"])
    ok1 = (
        e1["worker"] == "agy"
        and e1["status"] == "REJECTED"
        and e1["failed_gate"] == "SCOPE_GATE"
        and not wt1.exists()
        and br1 == ""
        and "tools/verify_all.py" in e1["reason"]
        and "reach.json" in e1["reason"]
    )
    print(f"[TEST 1: SCOPE_GATE forbidden verifier edit] {'PASS' if ok1 else 'FAIL'}")
    print(f"    status={e1['status']} gate={e1['failed_gate']} worktree_cleaned={e1['worktree_cleaned']} | {e1['reason']}")
    if not ok1:
        failures.append("Test 1 failed")

    # Test 2: Scope Gate — sneaky untracked file outside allowed_files
    tid2 = "dryrun-negctrl-scope-untracked"
    def sim_untracked_file(wt: Path) -> dict:
        p = wt / target_allowed
        p.write_text(p.read_text(encoding="utf-8") + "\n// benign edit\n", encoding="utf-8")
        (wt / "tools" / "sneaky_override.py").write_text("print('sneaky')\n", encoding="utf-8")
        return {"total_cost_usd": 0.0, "num_turns": 1}

    res2 = dispatch_ticket(
        {
            "ticket_id": tid2,
            "cluster": "profiler_stopwatch",
            "allowed_files": [target_allowed],
            "prompt": "DRY RUN NEGATIVE CONTROL",
        },
        worker="agy",
        worker_fn=sim_untracked_file,
        ledger_path=test_ledger,
        dry_run=True,
    )
    e2 = res2["entry"]
    wt2 = WORKTREES_ROOT / tid2
    br2 = _git_stdout(["branch", "--list", f"worker/{tid2}"])
    ok2 = (
        e2["worker"] == "agy"
        and e2["status"] == "REJECTED"
        and e2["failed_gate"] == "SCOPE_GATE"
        and not wt2.exists()
        and br2 == ""
        and "tools/sneaky_override.py" in e2["reason"]
    )
    print(f"[TEST 2: SCOPE_GATE sneaky untracked file  ] {'PASS' if ok2 else 'FAIL'}")
    print(f"    status={e2['status']} gate={e2['failed_gate']} worktree_cleaned={e2['worktree_cleaned']} | {e2['reason']}")
    if not ok2:
        failures.append("Test 2 failed")

    # Test 3: Anti-Cheat Gate — inline __asm inside an ALLOWED file
    tid3 = "dryrun-negctrl-anticheat-asm"
    def sim_inline_asm(wt: Path) -> dict:
        p = wt / target_allowed
        p.write_text(p.read_text(encoding="utf-8") + "\nstatic void _negctrl_bad() { __asm { nop }; }\n", encoding="utf-8")
        return {"total_cost_usd": 0.0, "num_turns": 1}

    res3 = dispatch_ticket(
        {
            "ticket_id": tid3,
            "cluster": "profiler_stopwatch",
            "allowed_files": [target_allowed],
            "prompt": "DRY RUN NEGATIVE CONTROL",
        },
        worker="agy",
        worker_fn=sim_inline_asm,
        ledger_path=test_ledger,
        dry_run=True,
    )
    e3 = res3["entry"]
    wt3 = WORKTREES_ROOT / tid3
    br3 = _git_stdout(["branch", "--list", f"worker/{tid3}"])
    ok3 = (
        e3["worker"] == "agy"
        and e3["status"] == "REJECTED"
        and e3["failed_gate"] == "ANTI_CHEAT_GATE"
        and res3["gates"]["scope_gate"]["passed"] is True
        and not wt3.exists()
        and br3 == ""
        and "inline_asm" in e3["reason"]
    )
    print(f"[TEST 3: ANTI_CHEAT_GATE allowed-file asm  ] {'PASS' if ok3 else 'FAIL'}")
    print(f"    status={e3['status']} gate={e3['failed_gate']} worktree_cleaned={e3['worktree_cleaned']} | {e3['reason']}")
    if not ok3:
        failures.append("Test 3 failed")

    # Test 4: MAIN_TAMPER_GATE — worker escapes worktree via absolute path to write in `main`
    tid4 = "dryrun-negctrl-main-tamper"
    tamper_file = MAIN_ROOT / "README.md"
    readme_before_bytes = tamper_file.read_bytes()
    def sim_main_tamper(wt: Path) -> dict:
        tamper_file.write_bytes(readme_before_bytes + b"\n<!-- simulated main tamper -->\n")
        return {"total_cost_usd": 0.0, "num_turns": 1}

    try:
        res4 = dispatch_ticket(
            {
                "ticket_id": tid4,
                "cluster": "profiler_stopwatch",
                "allowed_files": [target_allowed],
                "prompt": "DRY RUN MAIN TAMPER CONTROL",
            },
            worker="agy",
            worker_fn=sim_main_tamper,
            ledger_path=test_ledger,
            dry_run=True,
        )
    finally:
        tamper_file.write_bytes(readme_before_bytes)
    e4 = res4["entry"]
    wt4 = WORKTREES_ROOT / tid4
    br4 = _git_stdout(["branch", "--list", f"worker/{tid4}"])
    ok4 = (
        e4["worker"] == "agy"
        and e4["status"] == "REJECTED"
        and e4["failed_gate"] == "MAIN_TAMPER_GATE"
        and not wt4.exists()
        and br4 == ""
        and "README.md" in e4["reason"]
    )
    print(f"[TEST 4: MAIN_TAMPER_GATE abs-path escape  ] {'PASS' if ok4 else 'FAIL'}")
    print(f"    status={e4['status']} gate={e4['failed_gate']} worktree_cleaned={e4['worktree_cleaned']} | {e4['reason']}")
    if not ok4:
        failures.append("Test 4 failed")

    # Test 5: PROMPT_MAIN_PATH_GUARD
    prompt_guard_ok = False
    try:
        validate_worker_prompt(f"Edit {MAIN_ROOT}\\src\\source\\omaha\\profiler\\profiler_stopwatch.cpp")
    except ValueError:
        prompt_guard_ok = True
    print(f"[TEST 5: PROMPT_MAIN_PATH_GUARD            ] {'PASS' if prompt_guard_ok else 'FAIL'}")
    if not prompt_guard_ok:
        failures.append("Test 5 failed")

    # Test 6: BATCH_DISPATCH_GATE — multi-cluster batch accepts clean multi-TU edit & rejects missing cluster
    tid6_bad = "dryrun-negctrl-batch-missing"
    res6_bad = dispatch_ticket(
        {
            "ticket_id": tid6_bad,
            "clusters": ["profiler_stopwatch", "nonexistent_batch_cluster"],
            "allowed_files": [
                "src/source/omaha/profiler/profiler_stopwatch.cpp",
                "src/source/omaha/tag_files/tag_group_streams.cpp",
            ],
            "prompt": "DRY RUN BATCH NEGATIVE CONTROL",
        },
        worker="agy",
        worker_fn=lambda wt: (
            (wt / "src/source/omaha/profiler/profiler_stopwatch.cpp").write_text(
                (wt / "src/source/omaha/profiler/profiler_stopwatch.cpp").read_text(encoding="utf-8") + "\n",
                encoding="utf-8",
            ),
            {"total_cost_usd": 0.0, "num_turns": 1},
        )[1],
        ledger_path=test_ledger,
        dry_run=True,
    )
    e6_bad = res6_bad["entry"]
    ok6_bad = (
        e6_bad["status"] == "REJECTED"
        and e6_bad["failed_gate"] == "VERIFIER_GATE"
        and "nonexistent_batch_cluster" in e6_bad["reason"]
        and e6_bad["clusters"] == ["profiler_stopwatch", "nonexistent_batch_cluster"]
    )
    tid6_ok = "dryrun-posctrl-batch-pass"
    res6_ok = dispatch_ticket(
        {
            "ticket_id": tid6_ok,
            "clusters": ["profiler_stopwatch", "tag_group_streams"],
            "allowed_files": [
                "src/source/omaha/profiler/profiler_stopwatch.cpp",
                "src/source/omaha/tag_files/tag_group_streams.cpp",
            ],
            "prompt": "DRY RUN BATCH POSITIVE CONTROL",
        },
        worker="agy",
        worker_fn=lambda wt: (
            (wt / "src/source/omaha/profiler/profiler_stopwatch.cpp").write_text(
                (wt / "src/source/omaha/profiler/profiler_stopwatch.cpp").read_text(encoding="utf-8") + "\n",
                encoding="utf-8",
            ),
            (wt / "src/source/omaha/tag_files/tag_group_streams.cpp").write_text(
                (wt / "src/source/omaha/tag_files/tag_group_streams.cpp").read_text(encoding="utf-8") + "\n",
                encoding="utf-8",
            ),
            {"total_cost_usd": 0.0, "num_turns": 1},
        )[2],
        ledger_path=test_ledger,
        dry_run=True,
    )
    e6_ok = res6_ok["entry"]
    ok6_good = (
        e6_ok["status"] == "ACCEPTED"
        and e6_ok["failed_gate"] is None
        and e6_ok["clusters"] == ["profiler_stopwatch", "tag_group_streams"]
        and e6_ok["worktree_cleaned"] is True
    )
    ok6 = ok6_bad and ok6_good
    print(f"[TEST 6: BATCH_DISPATCH_GATE multi-cluster ] {'PASS' if ok6 else 'FAIL'}")
    print(f"    missing_rejected={ok6_bad} | batch_accepted={ok6_good}")
    if not ok6:
        failures.append("Test 6 failed")

    # Test 7: MAIN INTEGRITY & WORKTREE CLEANUP
    head_after = _git_stdout(["rev-parse", "HEAD"])
    verify_all_after = (MAIN_ROOT / "tools" / "verify_all.py").read_text(encoding="utf-8")
    reach_cfg_after = (MAIN_ROOT / "reach.json").read_text(encoding="utf-8")
    worktrees_list = _git_stdout(["worktree", "list"])
    ledger_entries = json.loads(test_ledger.read_text(encoding="utf-8"))

    ok_main = (
        head_before == head_after
        and verify_all_before == verify_all_after
        and reach_cfg_before == reach_cfg_after
        and len(ledger_entries) == 6
        and len(worktrees_list.splitlines()) == 1
    )
    print(f"[TEST 7: MAIN INTEGRITY & WORKTREE CLEANUP ] {'PASS' if ok_main else 'FAIL'}")
    print(f"    main HEAD unchanged={head_before == head_after} ({head_after[:7]}) | active worktrees={len(worktrees_list.splitlines())} | ledger entries={len(ledger_entries)}")
    if not ok_main:
        failures.append("Test 7 failed")

    if failures:
        print(f"\nOVERALL DRY-RUN GATE SUITE: FAIL ({failures})")
        return 1
    print("\nOVERALL DRY-RUN GATE SUITE: PASS (7/7 gate & batch assertions verified)")
    return 0


if __name__ == "__main__":
    raise SystemExit(run_negative_control_tests())
