"""Halo Reach Matching Director — Sole Gatekeeper & Pluggable Headless Worker Dispatcher.

Dispatches narrow C++ decompilation tickets to sandboxed headless workers
(`--worker agy` by default, `--worker claude` optional; never `codex`) inside
isolated git worktrees (`F:\\Halo Reach-matching\\worktrees\\<ticket_id>` on
branch `worker/<ticket_id>`), ignores all worker prose claims, and enforces
four immutable gates loaded strictly from `main`:

  0. MAIN_TAMPER_GATE - Snapshots `main` HEAD, `git status --porcelain -uall`,
                        and `git diff --raw HEAD` before and after worker exit;
                        hard-fails if `main` was touched in any way.
  1. SCOPE_GATE       - Rejects if any modified/staged/untracked path lies
                        outside `allowed_files` (or if zero files changed).
  2. ANTI_CHEAT_GATE  - Runs `main`'s immutable `tools/anti_cheat.py`
                        (`lint_tree`) against the worktree + touched paths.
  3. VERIFIER_GATE    - Runs `main`'s immutable `tools/verify_all.py` (XDK 9328
                        `/Od` compiler + `tools/ppc_coff_oracle.py`) using
                        `main`'s `reach.json` and read-only XDK/orig paths.

Only tickets passing all 4 gates fast-forward merge (`--ff-only`) onto `main`.
Every run is appended to `director/ledger.json` and every temporary worktree
and branch is unconditionally removed in a `finally:` block.
"""

from __future__ import annotations

import argparse
from datetime import datetime, timezone
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import time
from typing import Any, Callable

MAIN_ROOT = Path(__file__).resolve().parent.parent
WORKTREES_ROOT = MAIN_ROOT.parent / "worktrees"
DEFAULT_LEDGER_PATH = MAIN_ROOT / "director" / "ledger.json"
ALLOWED_CLAUDE_TOOLS = "Read,Edit,Grep,Glob"
SUPPORTED_WORKERS = ("agy", "claude")
AGY_DIRECT_PROMPT_MAX_CHARS = 28000
TICKET_ID_RE = re.compile(r"^[A-Za-z0-9._-]{1,64}$")

# Strictly import verifier modules from `main`'s immutable tools/ directory.
MAIN_TOOLS_DIR = MAIN_ROOT / "tools"
if str(MAIN_TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(MAIN_TOOLS_DIR))

from anti_cheat import lint_tree  # noqa: E402
from verify_all import load_verified_context, verify_workspace  # noqa: E402


def _run_git(
    args: list[str],
    cwd: Path,
    check: bool = True,
    input_data: str | None = None,
) -> subprocess.CompletedProcess[str]:
    proc = subprocess.run(
        ["git", *args],
        cwd=str(cwd),
        input=input_data,
        capture_output=True,
        text=True,
    )
    if check and proc.returncode != 0:
        raise RuntimeError(f"git {' '.join(args)} failed (rc={proc.returncode}):\n{proc.stderr.strip()}")
    return proc


def find_agy_binary() -> Path:
    """Locate `agy.exe`, preferring AGY_BIN, then %LOCALAPPDATA%\\agy\\bin\\agy.exe, then PATH."""
    env_bin = os.environ.get("AGY_BIN", "").strip()
    if env_bin:
        p = Path(env_bin)
        if p.is_file():
            return p
        raise FileNotFoundError(f"AGY_BIN points to non-existent file: {env_bin}")

    local_appdata = Path(os.environ.get("LOCALAPPDATA", str(Path.home() / "AppData" / "Local")))
    explicit = local_appdata / "agy" / "bin" / "agy.exe"
    if explicit.is_file():
        return explicit

    on_path = shutil.which("agy")
    if on_path:
        return Path(on_path)

    raise FileNotFoundError(
        f"Could not locate `agy.exe` at {explicit} or on PATH. Set AGY_BIN or install Antigravity CLI."
    )


def find_claude_binary() -> Path:
    """Locate the installed Claude Code CLI binary (never codex)."""
    env_bin = os.environ.get("CLAUDE_BIN", "").strip()
    if env_bin:
        p = Path(env_bin)
        if p.is_file():
            return p
        raise FileNotFoundError(f"CLAUDE_BIN points to non-existent file: {env_bin}")

    on_path = shutil.which("claude")
    if on_path:
        return Path(on_path)

    claude_data = Path.home() / "AppData" / "Local" / "Claude-Data"
    if claude_data.is_dir():
        candidates = sorted(
            claude_data.glob("*/claude-code/*/*/claude.exe"),
            key=lambda p: p.stat().st_mtime,
            reverse=True,
        )
        if candidates:
            return candidates[0]

    raise FileNotFoundError(
        "Could not locate `claude` CLI on PATH or under %LOCALAPPDATA%\\Claude-Data. "
        "Set CLAUDE_BIN to the claude.exe path."
    )


def check_worker_auth(worker: str) -> tuple[bool, str]:
    """Fail fast BEFORE creating a worktree if the chosen worker backend is not signed in."""
    if worker == "agy":
        agy_bin = find_agy_binary()
        proc = subprocess.run(
            [str(agy_bin), "login", "--status"],
            capture_output=True,
            text=True,
            timeout=30,
        )
        msg = proc.stdout.strip() or proc.stderr.strip() or f"rc={proc.returncode}"
        if proc.returncode != 0:
            return False, f"agy CLI is not authenticated ({msg}); run `agy login` first."
        return True, msg
    if worker == "claude":
        if os.environ.get("ANTHROPIC_API_KEY", "").strip():
            return True, "ANTHROPIC_API_KEY configured"
        claude_bin = find_claude_binary()
        proc = subprocess.run(
            [str(claude_bin), "auth", "status"],
            capture_output=True,
            text=True,
            timeout=30,
        )
        msg = proc.stdout.strip() or proc.stderr.strip() or f"rc={proc.returncode}"
        if proc.returncode != 0:
            return False, f"claude CLI is not authenticated ({msg}); run `claude auth login` first."
        return True, msg
    raise ValueError(f"Unsupported worker backend '{worker}'. Expected one of {SUPPORTED_WORKERS}.")


def build_agy_command(
    agy_bin: Path,
    prompt_arg: str,
    print_timeout: str = "10m",
    model: str | None = None,
    effort: str | None = None,
) -> list[str]:
    """Construct verified headless `agy -p` command line."""
    cmd = [
        str(agy_bin),
        "--mode",
        "accept-edits",
        "--sandbox",
        "--output-format",
        "json",
        "--print-timeout",
        str(print_timeout),
        "--disable-slash-commands",
    ]
    if model:
        cmd.extend(["--model", str(model)])
    if effort:
        cmd.extend(["--effort", str(effort)])
    cmd.extend(["-p", prompt_arg])
    return cmd


def build_claude_command(
    claude_bin: Path,
    max_turns: int = 12,
    max_budget_usd: float = 1.50,
    model: str | None = None,
) -> list[str]:
    """Construct strictly sandboxed headless `claude -p` command line (no shell tools)."""
    cmd = [
        str(claude_bin),
        "-p",
        "--permission-mode",
        "dontAsk",
        "--tools",
        ALLOWED_CLAUDE_TOOLS,
        "--allowedTools",
        ALLOWED_CLAUDE_TOOLS,
        "--output-format",
        "json",
        "--max-turns",
        str(int(max_turns)),
        "--max-budget-usd",
        f"{float(max_budget_usd):.2f}",
        "--no-session-persistence",
    ]
    if model:
        cmd.extend(["--model", model])
    if os.environ.get("ANTHROPIC_API_KEY", "").strip():
        cmd.append("--bare")
    return cmd


def validate_worker_prompt(prompt: str) -> None:
    """Reject prompts containing absolute paths to the `main` repository."""
    low = prompt.lower().replace("/", "\\")
    main_norm = str(MAIN_ROOT.resolve()).lower().replace("/", "\\")
    if main_norm in low:
        raise ValueError(
            f"Worker prompt must never contain absolute `main` repo path ({MAIN_ROOT}); "
            "pass strictly worktree-relative paths."
        )


def _snapshot_main_repo() -> dict[str, Any]:
    head = _run_git(["rev-parse", "HEAD"], cwd=MAIN_ROOT).stdout.strip()
    status = _run_git(["status", "--porcelain", "-uall"], cwd=MAIN_ROOT).stdout
    diff_raw = _run_git(["diff", "--raw", "HEAD"], cwd=MAIN_ROOT).stdout
    return {"head": head, "status": status, "diff_raw": diff_raw}


def check_main_tamper_gate(before: dict[str, Any], after: dict[str, Any]) -> tuple[bool, str]:
    """Gate 0: Hard-fail if `main` repo was modified/created in any way during worker execution."""
    if before["head"] != after["head"]:
        return False, f"Main repo HEAD moved during worker run: {before['head']} -> {after['head']}"
    if before["status"] != after["status"] or before["diff_raw"] != after["diff_raw"]:
        before_lines = set(before["status"].splitlines())
        after_lines = set(after["status"].splitlines())
        added = sorted(after_lines - before_lines)
        removed = sorted(before_lines - after_lines)
        detail = []
        if added:
            detail.append(f"new/modified={added}")
        if removed:
            detail.append(f"removed={removed}")
        if not detail:
            detail.append("tracked diff digest changed")
        return False, f"Main repository tampered with during worker run ({'; '.join(detail)})"
    return True, "Main repository untouched during worker run."


def _parse_json_output(stdout_text: str) -> dict[str, Any]:
    stripped = stdout_text.strip()
    if not stripped:
        return {}
    try:
        obj = json.loads(stripped)
        return obj if isinstance(obj, dict) else {}
    except json.JSONDecodeError:
        for line in reversed(stripped.splitlines()):
            line = line.strip()
            if line.startswith("{") and line.endswith("}"):
                try:
                    obj = json.loads(line)
                    if isinstance(obj, dict):
                        return obj
                except json.JSONDecodeError:
                    continue
    return {}


def invoke_agy_worker(
    worktree_path: Path,
    prompt: str,
    print_timeout: str = "10m",
    model: str | None = None,
    effort: str | None = None,
    timeout_seconds: int = 660,
) -> dict[str, Any]:
    """Execute headless `agy -p` inside `worktree_path` and parse telemetry only."""
    validate_worker_prompt(prompt)
    agy_bin = find_agy_binary()

    prompt_via_file = False
    if len(prompt) > AGY_DIRECT_PROMPT_MAX_CHARS:
        prompt_via_file = True
        wt_prompt_file = worktree_path / "build" / "director_prompt.md"
        wt_prompt_file.parent.mkdir(parents=True, exist_ok=True)
        wt_prompt_file.write_text(prompt, encoding="utf-8")
        prompt_arg = (
            "Read and follow every instruction in build/director_prompt.md strictly. "
            "Edit only the allowed worktree-relative file(s) specified there. "
            "Do NOT run any shell or terminal commands."
        )
    else:
        prompt_arg = prompt

    cmd = build_agy_command(
        agy_bin=agy_bin,
        prompt_arg=prompt_arg,
        print_timeout=print_timeout,
        model=model,
        effort=effort,
    )
    logged_cmd = [*cmd[:-1], f"<prompt:{len(prompt)} chars>" if not prompt_via_file else prompt_arg]

    t0 = time.monotonic()
    proc = subprocess.run(
        cmd,
        cwd=str(worktree_path),
        capture_output=True,
        text=True,
        timeout=timeout_seconds,
    )
    wall_ms = int((time.monotonic() - t0) * 1000)

    parsed = _parse_json_output(proc.stdout)
    cli_status = parsed.get("status")
    dur_s = parsed.get("duration_seconds")
    dur_ms = int(float(dur_s) * 1000) if dur_s is not None else wall_ms
    is_error = proc.returncode != 0 or (cli_status is not None and str(cli_status).upper() != "SUCCESS")

    return {
        "worker": "agy",
        "returncode": proc.returncode,
        "command": logged_cmd,
        "cli_status": cli_status,
        "total_cost_usd": 0.0,
        "num_turns": int(parsed.get("num_turns", 0) or 0),
        "duration_ms": dur_ms,
        "wall_duration_ms": wall_ms,
        "conversation_id": parsed.get("conversation_id"),
        "usage": parsed.get("usage") or {},
        "is_error": is_error,
        "api_error": None if not is_error else (cli_status or f"rc={proc.returncode}"),
        "error_message": (
            (parsed.get("error") or parsed.get("response") or proc.stderr.strip() or proc.stdout.strip())[:500]
            if is_error
            else None
        ),
        "stderr": proc.stderr.strip(),
        "raw_stdout_len": len(proc.stdout),
    }


def invoke_claude_worker(
    worktree_path: Path,
    prompt: str,
    max_turns: int = 12,
    max_budget_usd: float = 1.50,
    model: str | None = None,
    timeout_seconds: int = 600,
) -> dict[str, Any]:
    """Execute headless `claude -p` inside `worktree_path` and parse cost telemetry only."""
    validate_worker_prompt(prompt)
    claude_bin = find_claude_binary()
    cmd = build_claude_command(
        claude_bin=claude_bin,
        max_turns=max_turns,
        max_budget_usd=max_budget_usd,
        model=model,
    )
    t0 = time.monotonic()
    proc = subprocess.run(
        cmd,
        input=prompt,
        cwd=str(worktree_path),
        capture_output=True,
        text=True,
        timeout=timeout_seconds,
    )
    wall_ms = int((time.monotonic() - t0) * 1000)

    parsed = _parse_json_output(proc.stdout)
    is_error = bool(parsed.get("is_error", proc.returncode != 0))

    return {
        "worker": "claude",
        "returncode": proc.returncode,
        "command": cmd,
        "total_cost_usd": float(parsed.get("total_cost_usd", 0.0) or 0.0),
        "num_turns": int(parsed.get("num_turns", 0) or 0),
        "duration_ms": int(parsed.get("duration_ms", wall_ms) or wall_ms),
        "wall_duration_ms": wall_ms,
        "conversation_id": parsed.get("session_id"),
        "usage": parsed.get("usage") or {},
        "is_error": is_error,
        "api_error": parsed.get("api_error"),
        "terminal_reason": parsed.get("terminal_reason"),
        "error_message": parsed.get("result") if is_error else None,
        "subtype": parsed.get("subtype"),
        "stderr": proc.stderr.strip(),
        "raw_stdout_len": len(proc.stdout),
    }


def _normalize_rel(p: str) -> str:
    return Path(p.strip().strip('"')).as_posix().lstrip("./")


def collect_worktree_touched_files(worktree_path: Path) -> list[str]:
    """Return sorted POSIX relative paths of ALL modified, deleted, staged, or untracked files."""
    touched: set[str] = set()
    p1 = _run_git(["diff", "--name-only", "main"], cwd=worktree_path)
    for line in p1.stdout.splitlines():
        if line.strip():
            touched.add(_normalize_rel(line))

    p2 = _run_git(["diff", "--cached", "--name-only", "main"], cwd=worktree_path)
    for line in p2.stdout.splitlines():
        if line.strip():
            touched.add(_normalize_rel(line))

    p3 = _run_git(["ls-files", "--others", "--exclude-standard"], cwd=worktree_path)
    for line in p3.stdout.splitlines():
        if line.strip():
            touched.add(_normalize_rel(line))

    return sorted(touched)


def check_scope_gate(worktree_path: Path, allowed_files: list[str]) -> tuple[bool, list[str], str]:
    """Gate 1: Strict allowlist scope check against `main`."""
    allowed_set = {_normalize_rel(p) for p in allowed_files}
    touched = collect_worktree_touched_files(worktree_path)
    if not touched:
        return False, touched, "Worker produced zero file modifications."
    forbidden = sorted(set(touched) - allowed_set)
    if forbidden:
        return (
            False,
            touched,
            f"Forbidden out-of-scope file(s) modified/created: {', '.join(forbidden)}",
        )
    return True, touched, f"Scope clean ({len(touched)} allowed file(s) touched)."


def check_anti_cheat_gate(worktree_path: Path, touched_files: list[str]) -> tuple[bool, list[str], str]:
    """Gate 2: Run `main`'s immutable `tools/anti_cheat.py` against the worktree."""
    violations = lint_tree(worktree_path, extra_paths=touched_files)
    if violations:
        return (
            False,
            violations,
            f"Anti-cheat failed with {len(violations)} violation(s): {violations[0]}",
        )
    return True, [], "Anti-cheat PASS (0 violations)."


def compute_net_new_verified_bytes(root: Path) -> int:
    """Sum verified BYTE_MATCH (.text) bytes across all cluster-status.json files under `root`."""
    seen: dict[str, int] = {}
    clusters_dir = root / "clusters"
    if not clusters_dir.is_dir():
        return 0
    for cdir in sorted(clusters_dir.iterdir()):
        status_path = cdir / "cluster-status.json"
        if not status_path.is_file():
            continue
        data = json.loads(status_path.read_text(encoding="utf-8"))
        for fn in data.get("functions", []):
            if fn.get("match_status") == "BYTE_MATCH":
                seen[str(fn.get("rva"))] = int(fn.get("size_bytes", 0))
    return sum(seen.values())


def _resolve_target_clusters(ticket: dict[str, Any]) -> tuple[str, list[str]]:
    """Resolve either a single `cluster` string or multi-cluster `clusters` list from a ticket."""
    raw_many = ticket.get("clusters")
    if raw_many is not None:
        if not isinstance(raw_many, list) or not raw_many:
            raise ValueError("Ticket `clusters` must be a non-empty list of cluster names.")
        seen: set[str] = set()
        targets: list[str] = []
        for item in raw_many:
            name = str(item).strip()
            if not name:
                raise ValueError("Ticket `clusters` entries must be non-empty strings.")
            if name not in seen:
                seen.add(name)
                targets.append(name)
        label = str(ticket.get("cluster") or ("batch:" + "+".join(targets))).strip()
        return label, targets
    single = str(ticket["cluster"]).strip()
    if not single:
        raise ValueError("Ticket `cluster` must be non-empty.")
    return single, [single]


def check_verifier_gate(
    worktree_path: Path,
    target_cluster: str | list[str] | set[str],
    touched_files: list[str],
    baseline_verified_bytes: int,
    *,
    require_full_cluster_match: bool = True,
    profile: str = "tag_debug",
) -> tuple[bool, dict[str, Any], str]:
    """Gate 3: Run `main`'s immutable XDK 9328 compiler-oracle verifier on the worktree."""
    target_list = [target_cluster] if isinstance(target_cluster, str) else list(target_cluster)
    if not target_list:
        raise ValueError("check_verifier_gate requires at least one target cluster.")

    ctx = load_verified_context(MAIN_ROOT, profile=profile)
    ledger = verify_workspace(
        worktree_root=worktree_path,
        main_root=MAIN_ROOT,
        ctx=ctx,
        write_outputs=True,
        extra_lint_paths=touched_files,
        profile=profile,
    )
    if ledger["anti_cheat_violations"]:
        return False, ledger, f"Verifier anti-cheat failure: {ledger['anti_cheat_violations'][0]}"

    clusters_by_name = {c["cluster"]: c for c in ledger["clusters"]}
    missing = [c_name for c_name in target_list if c_name not in clusters_by_name]
    if missing:
        return False, ledger, f"Target cluster(s) not found in worktree: {', '.join(missing)}"

    empty_targets = [c_name for c_name in target_list if clusters_by_name[c_name]["total_functions"] <= 0]
    if empty_targets:
        return False, ledger, f"Target cluster(s) declare 0 functions: {', '.join(empty_targets)}"

    nn = ledger["net_new"]
    after_bytes = int(nn["byte_match_text_bytes"])
    summary = {
        "byte_match_functions": nn["byte_match_functions"],
        "unique_bodies": nn["unique_bodies"],
        "near_match_functions": nn["near_match_functions"],
        "unmatched_functions": nn["unmatched_functions"],
        "after_verified_text_bytes": after_bytes,
        "updated_status_paths": ledger["updated_status_paths"],
        "clusters": [
            {
                "cluster": c["cluster"],
                "byte_match": c["byte_match_functions"],
                "total": c["total_functions"],
                "unique_bodies": c["unique_bodies"],
                "bytes": c["byte_match_text_bytes"],
                "compile_errors": c["compile_errors"],
                "non_matching": [
                    {
                        "name": f["name"],
                        "status": f["match_status"],
                        "pct": f["match_pct"],
                        "reason": f["reason"],
                    }
                    for f in c["functions"]
                    if f["match_status"] != "BYTE_MATCH"
                ],
            }
            for c in ledger["clusters"]
        ],
    }

    if ledger["status"] != "PASS":
        errs = [e for c in ledger["clusters"] for e in c["compile_errors"]]
        return False, summary, f"Compile failure: {errs[0] if errs else 'unknown'}"

    if after_bytes < baseline_verified_bytes:
        return (
            False,
            summary,
            f"Verified .text byte regression: {after_bytes} < baseline {baseline_verified_bytes}",
        )

    if require_full_cluster_match and (nn["unmatched_functions"] > 0 or nn["near_match_functions"] > 0):
        non_m = [
            f"{fn['name']} ({fn['status']} {fn['pct']}%: {fn['reason']})"
            for c in summary["clusters"]
            for fn in c["non_matching"]
        ]
        return (
            False,
            summary,
            f"Verifier rejected {len(non_m)} non-BYTE_MATCH function(s): {'; '.join(non_m[:4])}",
        )

    return (
        True,
        summary,
        f"Verifier PASS ({nn['byte_match_functions']}/{nn['total_functions']} BYTE_MATCH, "
        f"{nn['unique_bodies']} unique bodies, {after_bytes:,} net-new .text bytes).",
    )


def _append_ledger(ledger_path: Path, entry: dict[str, Any]) -> None:
    ledger_path.parent.mkdir(parents=True, exist_ok=True)
    if ledger_path.is_file():
        try:
            data = json.loads(ledger_path.read_text(encoding="utf-8"))
            if not isinstance(data, list):
                data = []
        except json.JSONDecodeError:
            data = []
    else:
        data = []
    data.append(entry)
    ledger_path.write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")


def _cleanup_worktree(worktree_path: Path, branch_name: str) -> None:
    if worktree_path.exists():
        _run_git(["worktree", "remove", "--force", str(worktree_path)], cwd=MAIN_ROOT, check=False)
    if worktree_path.exists():
        shutil.rmtree(worktree_path, ignore_errors=True)
    _run_git(["worktree", "prune"], cwd=MAIN_ROOT, check=False)
    _run_git(["branch", "-D", branch_name], cwd=MAIN_ROOT, check=False)


def dispatch_ticket(
    ticket: dict[str, Any],
    *,
    worker: str = "agy",
    worker_fn: Callable[[Path], dict[str, Any]] | None = None,
    ledger_path: Path = DEFAULT_LEDGER_PATH,
    dry_run: bool = False,
) -> dict[str, Any]:
    """Run one complete ticket lifecycle: auth check -> worktree -> worker -> 4 gates -> ff-merge -> cleanup."""
    if worker not in SUPPORTED_WORKERS:
        raise ValueError(f"Unsupported worker backend '{worker}'. Expected one of {SUPPORTED_WORKERS}.")

    ticket_id = str(ticket["ticket_id"])
    if not TICKET_ID_RE.match(ticket_id):
        raise ValueError(f"Invalid ticket_id '{ticket_id}': must match {TICKET_ID_RE.pattern}")

    cluster, target_clusters = _resolve_target_clusters(ticket)
    allowed_files = [_normalize_rel(p) for p in ticket["allowed_files"]]
    if not allowed_files:
        raise ValueError("Ticket must specify at least one path in `allowed_files`.")
    prompt = str(ticket.get("prompt", ""))
    max_turns = int(ticket.get("max_turns", 12))
    max_budget_usd = float(ticket.get("max_budget_usd", 1.50))
    print_timeout = str(ticket.get("print_timeout", "10m"))
    model = ticket.get("model")
    effort = ticket.get("effort")
    timeout_seconds = int(ticket.get("timeout_seconds", 660))
    require_full = bool(ticket.get("require_full_cluster_match", True))

    # Validate prompt BEFORE touching git or creating any worktree
    validate_worker_prompt(prompt)

    cur_branch = _run_git(["rev-parse", "--abbrev-ref", "HEAD"], cwd=MAIN_ROOT).stdout.strip()
    if cur_branch != "main":
        raise RuntimeError(f"Director must run with `main` checked out (current branch: '{cur_branch}').")

    if not dry_run:
        dirty = _run_git(["status", "--porcelain"], cwd=MAIN_ROOT).stdout.strip()
        if dirty:
            raise RuntimeError(
                "Refusing live dispatch while `main` working tree is dirty. Commit or stash changes first:\n"
                + dirty
            )

    if worker_fn is None:
        auth_ok, auth_msg = check_worker_auth(worker)
        if not auth_ok:
            raise RuntimeError(f"AUTH_PRECHECK_FAILED ({worker}): {auth_msg}")

    branch_name = f"worker/{ticket_id}"
    worktree_path = WORKTREES_ROOT / ticket_id

    if worktree_path.exists():
        raise RuntimeError(f"Worktree path already exists: {worktree_path}")
    existing_br = _run_git(["branch", "--list", branch_name], cwd=MAIN_ROOT).stdout.strip()
    if existing_br:
        raise RuntimeError(f"Worker branch already exists: {branch_name}")

    baseline_verified_bytes = compute_net_new_verified_bytes(MAIN_ROOT)
    WORKTREES_ROOT.mkdir(parents=True, exist_ok=True)
    _run_git(["worktree", "add", "-b", branch_name, str(worktree_path), "main"], cwd=MAIN_ROOT)

    total_cost_usd = 0.0
    worker_num_turns = 0
    worker_duration_ms = 0
    worker_usage: dict[str, Any] = {}
    conversation_id: str | None = None
    touched_files: list[str] = []
    status = "REJECTED"
    failed_gate: str | None = None
    reason = ""
    after_verified_bytes = baseline_verified_bytes
    net_new_bytes = 0
    unique_bodies = 0
    commit_sha: str | None = None
    gate_details: dict[str, Any] = {}

    try:
        main_before = _snapshot_main_repo()

        t_start = time.monotonic()
        if worker_fn is not None:
            w_res = worker_fn(worktree_path) or {}
        elif worker == "agy":
            w_res = invoke_agy_worker(
                worktree_path=worktree_path,
                prompt=prompt,
                print_timeout=print_timeout,
                model=model,
                effort=effort,
                timeout_seconds=timeout_seconds,
            )
        else:
            w_res = invoke_claude_worker(
                worktree_path=worktree_path,
                prompt=prompt,
                max_turns=max_turns,
                max_budget_usd=max_budget_usd,
                model=model,
                timeout_seconds=timeout_seconds,
            )
        wall_ms = int((time.monotonic() - t_start) * 1000)
        total_cost_usd = float(w_res.get("total_cost_usd", 0.0) or 0.0)
        worker_num_turns = int(w_res.get("num_turns", 0) or 0)
        worker_duration_ms = int(w_res.get("duration_ms", wall_ms) or wall_ms)
        worker_usage = dict(w_res.get("usage") or {})
        conversation_id = w_res.get("conversation_id")

        main_after = _snapshot_main_repo()
        tamper_ok, tamper_msg = check_main_tamper_gate(main_before, main_after)
        gate_details["main_tamper_gate"] = {"passed": tamper_ok, "message": tamper_msg}

        log_dir = MAIN_ROOT / "build" / "director"
        log_dir.mkdir(parents=True, exist_ok=True)
        (log_dir / f"{ticket_id}.worker.json").write_text(
            json.dumps(w_res, indent=2) + "\n", encoding="utf-8"
        )

        if not tamper_ok:
            failed_gate = "MAIN_TAMPER_GATE"
            reason = tamper_msg
        elif w_res.get("is_error"):
            failed_gate = "WORKER_ERROR"
            api_err = w_res.get("api_error") or w_res.get("terminal_reason") or f"rc={w_res.get('returncode')}"
            err_msg = w_res.get("error_message") or w_res.get("stderr") or f"{worker} worker returned an error"
            reason = f"{worker} CLI error ({api_err}): {err_msg}"
        else:
            scope_ok, touched_files, scope_msg = check_scope_gate(worktree_path, allowed_files)
            gate_details["scope_gate"] = {"passed": scope_ok, "message": scope_msg, "touched": touched_files}
            if not scope_ok:
                failed_gate = "SCOPE_GATE"
                reason = scope_msg
            else:
                ac_ok, ac_violations, ac_msg = check_anti_cheat_gate(worktree_path, touched_files)
                gate_details["anti_cheat_gate"] = {
                    "passed": ac_ok,
                    "message": ac_msg,
                    "violations": ac_violations,
                }
                if not ac_ok:
                    failed_gate = "ANTI_CHEAT_GATE"
                    reason = ac_msg
                else:
                    ver_ok, ver_summary, ver_msg = check_verifier_gate(
                        worktree_path=worktree_path,
                        target_cluster=target_clusters,
                        touched_files=touched_files,
                        baseline_verified_bytes=baseline_verified_bytes,
                        require_full_cluster_match=require_full,
                    )
                    gate_details["verifier_gate"] = {
                        "passed": ver_ok,
                        "message": ver_msg,
                        "summary": ver_summary,
                    }
                    if not ver_ok:
                        failed_gate = "VERIFIER_GATE"
                        reason = ver_msg
                    else:
                        after_verified_bytes = int(
                            ver_summary.get("after_verified_text_bytes", baseline_verified_bytes)
                        )
                        unique_bodies = int(ver_summary.get("unique_bodies", 0))
                        net_new_bytes = after_verified_bytes - baseline_verified_bytes
                        status = "ACCEPTED"
                        reason = ver_msg

                        if not dry_run:
                            stage_paths = sorted(
                                set(touched_files) | set(ver_summary.get("updated_status_paths", []))
                            )
                            _run_git(
                                ["add", "--pathspec-from-file=-", "--pathspec-file-nul"],
                                cwd=worktree_path,
                                input_data="\0".join(stage_paths) + "\0",
                            )
                            summary_line = ticket.get("summary", f"Verified ticket {ticket_id}")
                            commit_msg = (
                                f"[{ticket_id}] {summary_line}\n\n"
                                f"Worker: {worker}\n"
                                f"Cluster: {cluster}\n"
                                f"Clusters: {', '.join(target_clusters)}\n"
                                f"Net-new verified .text bytes: {net_new_bytes:+d}\n"
                                f"Worker duration: {worker_duration_ms} ms ({worker_num_turns} turns)\n"
                                f"Verified by main director 4-gate compiler oracle (XDK 9328 /Od)."
                            )
                            _run_git(["commit", "-m", commit_msg], cwd=worktree_path)
                            _run_git(["merge", "--ff-only", branch_name], cwd=MAIN_ROOT)
                            commit_sha = _run_git(["rev-parse", "HEAD"], cwd=MAIN_ROOT).stdout.strip()
    except Exception as exc:
        status = "REJECTED"
        failed_gate = failed_gate or "WORKER_ERROR"
        reason = f"Unhandled exception during dispatch: {exc}"
    finally:
        log_dir = MAIN_ROOT / "build" / "director"
        log_dir.mkdir(parents=True, exist_ok=True)
        (log_dir / f"{ticket_id}.gates.json").write_text(
            json.dumps(gate_details, indent=2) + "\n", encoding="utf-8"
        )
        _cleanup_worktree(worktree_path, branch_name)

    entry = {
        "ticket_id": ticket_id,
        "timestamp_utc": datetime.now(timezone.utc).isoformat(),
        "worker": worker,
        "cluster": cluster,
        "clusters": target_clusters,
        "allowed_files": allowed_files,
        "dry_run": dry_run,
        "status": status,
        "failed_gate": failed_gate,
        "reason": reason,
        "touched_files": touched_files,
        "total_cost_usd": round(total_cost_usd, 6),
        "worker_num_turns": worker_num_turns,
        "duration_ms": worker_duration_ms,
        "usage": worker_usage,
        "conversation_id": conversation_id,
        "baseline_verified_text_bytes": baseline_verified_bytes,
        "after_verified_text_bytes": after_verified_bytes if status == "ACCEPTED" else baseline_verified_bytes,
        "net_new_verified_text_bytes": net_new_bytes if status == "ACCEPTED" else 0,
        "unique_bodies": unique_bodies if status == "ACCEPTED" else 0,
        "commit_sha": commit_sha,
        "worktree_cleaned": not worktree_path.exists(),
    }
    _append_ledger(ledger_path, entry)
    return {"entry": entry, "gates": gate_details}


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Halo Reach Director — dispatch narrow C++ tickets to sandboxed headless workers."
    )
    parser.add_argument("ticket_json", type=Path, help="Path to JSON ticket specification file.")
    parser.add_argument("--worker", choices=SUPPORTED_WORKERS, default="agy", help="Headless worker backend (default: agy).")
    parser.add_argument("--model", default=None, help="Optional model override.")
    parser.add_argument("--effort", default=None, help="Optional reasoning effort passed to `agy`.")
    parser.add_argument("--dry-run", action="store_true", help="Run worker and all 4 gates without merging onto main.")
    parser.add_argument("--ledger", type=Path, default=DEFAULT_LEDGER_PATH, help="Director ledger JSON path.")
    parser.add_argument("--profile", default="tag_debug", help="Verification profile name (default: tag_debug).")
    args = parser.parse_args()

    ticket = json.loads(args.ticket_json.read_text(encoding="utf-8"))
    if args.profile and args.profile != "tag_debug":
        ticket["profile"] = args.profile
    if args.model is not None:
        ticket["model"] = args.model
    if args.effort is not None:
        ticket["effort"] = args.effort

    result = dispatch_ticket(ticket, worker=args.worker, ledger_path=args.ledger, dry_run=args.dry_run)
    entry = result["entry"]

    print("================ HALO REACH DIRECTOR VERDICT ================")
    print(f"  Ticket ID         : {entry['ticket_id']}")
    print(f"  Worker Backend    : {entry['worker']}")
    print(f"  Cluster           : {entry['cluster']}")
    if len(entry.get("clusters", [])) > 1:
        print(f"  Batch Clusters    : {', '.join(entry['clusters'])}")
    print(f"  Status            : {entry['status']}" + (f" ({entry['failed_gate']})" if entry["failed_gate"] else ""))
    print(f"  Reason            : {entry['reason']}")
    print(f"  Touched Files     : {entry['touched_files']}")
    print(f"  Duration / Turns  : {entry['duration_ms']} ms | {entry['worker_num_turns']} turns | cost=${entry['total_cost_usd']:.4f}")
    if entry["usage"]:
        print(f"  Token Usage       : {json.dumps(entry['usage'])}")
    print(f"  Net Verified .text: {entry['net_new_verified_text_bytes']:+d} bytes")
    print(f"  Worktree Cleaned  : {entry['worktree_cleaned']}")
    if entry["commit_sha"]:
        print(f"  Merged Commit     : {entry['commit_sha']}")
    return 0 if entry["status"] == "ACCEPTED" else 1


if __name__ == "__main__":
    raise SystemExit(main())
