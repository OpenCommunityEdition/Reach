# Halo Reach Byte-Matching Pipeline — Permanent Accountability & Verification Rules (`GEMINI.md`)

These 6 rules are **PERMANENT** and **ENFORCED IN CODE** by `tools/anti_cheat.py`, `tools/ppc_coff_oracle.py`, `tools/verify_all.py`, and `director/dispatch.py`.

---

## 1. Compiler-Oracle Ground Truth Only (NO Emulators)
- The target is Xbox 360 PowerPC `halo3_tag_debug.exe` (`tag_debug_untracked_jul_11_2011`), compiled at `/Od` with XDK 9328 (`cl.exe 15.00.8153`).
- Do **NOT** use Unicorn, DiffExec, QEMU, or circular SMT templates. The XDK 9328 compiler + relocation-aware direct PE byte comparison (`tools/ppc_coff_oracle.py`) is the sole ground-truth oracle.
- Every function is graded strictly as:
  - `BYTE_MATCH`: exact byte length + 100.0% instruction-word parity + 100% verified relocation targets/addends and local `.rdata` payload bytes -> credits exact `.text` function bytes.
  - `NEAR_MATCH`: `>= 90.0%` word parity -> diagnostic only, credits **0 bytes**.
  - `UNMATCHED`: failed compile, missing symbol, `< 90.0%` parity, or relocation mismatch -> credits **0 bytes**.

## 2. Locked Global Compiler Flags (`reach.json`)
- **ONE** canonical compiler binary (`XDK/9328/bin/win32/cl.exe`, SHA-256 pinned in `reach.json`) and **ONE** locked flag set (`/Od /GF /D_XBOX /DWIN32 /D_DEBUG /D_CONSOLE /D_MBCS /DNULL=0 /Dmangled_ppc=(void) /nologo /c`).
- Per-function or per-file flag overrides, `#pragma optimize`, `optnone`, `minsize`, `noinline`, `always_inline`, and `__forceinline` are **BANNED**.

## 3. Zero Cheats & Zero Stubs (`tools/anti_cheat.py`)
- Hard-fail on any:
  - Inline assembly (`__asm`, `_asm`, `__asm__`, `asm`), `__declspec(naked)`
  - Raw opcode emitters (`__emit`, `_emit`, `.byte`, raw opcode byte arrays)
  - Assembly/IR files (`.s`, `.S`, `.asm`, `.ll`) in managed cluster paths
  - Stub shortcuts (`NOT_IMPLEMENTED`, `__assume(0)`) inside managed cluster TUs/headers
  - Dummy/fixture hooks (`dummy_*`, `fixture_*`)

## 4. Real Multi-Function TUs & Canonical Shared Headers
- Every managed cluster TU MUST correspond to a real `splits.txt` source translation unit under `src/source/...`.
- All structs, classes, enums, and shared prototypes MUST live in their canonical header (`src/source/.../*.h`). Local `struct`/`class` definitions and ad-hoc `pad[]` arrays inside managed `.cpp` files are **BANNED**.
- Unlisted single-function micro-probe `.cpp` files are **BANNED** (a TU may own 1 function only if `splits.txt` itself owns 1 function for that TU or it is explicitly justified in `single_function_tu_allowlist`).

## 5. Zero Metric Inflation & Separate Baseline Accounting
- **Strict TU Ownership:** A compiled `.obj` may ONLY receive credit for function VAs inside its own `splits.txt` `.text` range. Unowned header COMDATs emitted into multiple `.obj` files are rejected as `UNOWNED_COMDAT` and never double-counted.
- **Zero Padding/Metadata Inflation:** Count ONLY exact function instruction bytes (`.pdata` extent or verified bounded leaf extent up to `blr`). Exclude inter-function alignment padding (`0x00000000` / `nop`), `.pdata`, and `.reloc`.
- **Honest Deduplication & Separation:** Track both `total_functions` and `unique_bodies` (hashing relocation-masked instruction words), and report `upstream_baseline` (`ChimpsAtSea/Reach@6da8988`) completely separately from `net_new_matched_bytes` and `net_new_unique_bodies`.

## 6. Verifier Freeze & 4-Gate Director (`director/dispatch.py`)
- All worker runs execute inside isolated git worktrees outside the main repository (`F:\Halo Reach-matching\worktrees\<ticket_id>`) with strictly worktree-relative prompts (`PROMPT_MAIN_PATH_GUARD`).
- Four immutable gates loaded strictly from `main` decide acceptance:
  0. `MAIN_TAMPER_GATE`
  1. `SCOPE_GATE`
  2. `ANTI_CHEAT_GATE`
  3. `VERIFIER_GATE`
- **VERIFIER FREEZE RULE:** Agents are **STRICTLY FORBIDDEN** from weakening or modifying `reach.json`, `tools/`, or `director/` without explicit written user approval.

## 7. Idiomatic Local Variable Naming & Stack-Slot Maps
- When adjusting local variable names to match XDK 9328 `c1xx.dll` `/Od` hash-bucket stack slot order, ONLY use realistic, idiomatic C++ / Blam! variable names (`result`, `count`, `index`, `definition`, `stream`, `rate`, `whole`, `remainder`, `seconds`, etc.)—never artificial hash-gaming suffixes (`var_1`, `tmp_hash_a`, `slot_x`).
- Every worker ticket prompt MUST include each function's exact retail stack-slot offset map from the disassembly to maximize first-shot `BYTE_MATCH` rate.

## 8. Stub-Free Cluster Headers
- Never list `cseries_memory.h` (or any unmodified upstream header containing pre-existing `NOT_IMPLEMENTED` inline stubs) inside a cluster's `cluster.json` `headers` array; place required helper declarations in the TU's clean canonical header or a stub-free header so `ANTI_CHEAT_GATE` is never tripped on Attempt 1.

## 9. Direct-to-`main` Workflow & Git Author Identity
- All local and pushed commits MUST use `bnunu <212295400+bnunu@users.noreply.github.com>` (`https://github.com/bnunu`).
- **No more pull requests:** Once a TU/cluster passes all 4 director gates (`verify_all.py`, `anti_cheat.py`, `audit_22.py`), merge/push it directly into `main` on `OpenCommunityEdition/Reach` (`upstream`) and `bnunu/Reach` (`origin`).
