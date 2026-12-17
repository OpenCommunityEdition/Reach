"""Negative-control and positive-control unit tests for tools/ppc_coff_oracle.py.

Proves the PowerPC COFF/PE oracle:
  0. Positive control: exact BYTE_MATCH on a real XDK 9328 compiled function
     (`tag_file_set_backend_by_name`, 384B, REL24 calls + .rdata string literals).
  1. Rejects (a) a 1-instruction word flip in compiled `.text` bytes.
  2. Rejects (b) a swapped `REL24` callee symbol in the COFF symbol/reloc table.
  3. Rejects (c) a mutated `.rdata` string/float constant payload.
  4. Rejects (d) an unowned header COMDAT outside the TU's `splits.txt` `.text` range.
"""

from __future__ import annotations

from pathlib import Path
import struct
import sys

TOOLS_DIR = Path(__file__).resolve().parent
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))

from ppc_coff_oracle import read_coff, verify_function  # noqa: E402
from verify_all import compile_tu, load_verified_context  # noqa: E402


def _patch_coff_section_word(coff_bytes: bytes, sec_index_1based: int, offset: int, xor_mask: int) -> bytes:
    buf = bytearray(coff_bytes)
    sec_hdr_off = 20 + (sec_index_1based - 1) * 40
    raw_ptr = struct.unpack_from("<I", buf, sec_hdr_off + 20)[0]
    pos = raw_ptr + offset
    w = struct.unpack_from(">I", buf, pos)[0]
    struct.pack_into(">I", buf, pos, w ^ xor_mask)
    return bytes(buf)


def _patch_coff_rel24_symbol(coff_bytes: bytes, sec_index_1based: int, from_sym: str, to_sym: str) -> bytes:
    buf = bytearray(coff_bytes)
    sections, symbols, _ = read_coff(coff_bytes)
    from_idx = next(idx for idx, (nm, _, _, _) in symbols.items() if nm == from_sym)
    to_idx = next(idx for idx, (nm, _, _, _) in symbols.items() if nm == to_sym)

    sec_hdr_off = 20 + (sec_index_1based - 1) * 40
    rel_ptr = struct.unpack_from("<I", buf, sec_hdr_off + 24)[0]
    nrel = struct.unpack_from("<H", buf, sec_hdr_off + 32)[0]
    flags = struct.unpack_from("<I", buf, sec_hdr_off + 36)[0]
    if nrel == 0xFFFF and (flags & 0x01000000):
        nrel = struct.unpack_from("<I", buf, rel_ptr)[0] - 1
        rel_ptr += 10

    patched = 0
    for i in range(nrel):
        off = rel_ptr + i * 10
        roff, rsym, rkind = struct.unpack_from("<IIH", buf, off)
        if rkind == 0x06 and rsym == from_idx:
            struct.pack_into("<IIH", buf, off, roff, to_idx, rkind)
            patched += 1
            break
    assert patched == 1, f"Failed to patch REL24 from {from_sym} to {to_sym}"
    return bytes(buf)


def _patch_coff_rdata_bytes(coff_bytes: bytes, needle: bytes, replacement: bytes) -> bytes:
    assert len(needle) == len(replacement)
    idx = coff_bytes.find(needle)
    assert idx >= 0, f"Could not find {needle!r} in COFF bytes"
    return coff_bytes[:idx] + replacement + coff_bytes[idx + len(needle):]


def main() -> int:
    main_root = TOOLS_DIR.parent
    ctx = load_verified_context(main_root)
    pe = ctx["pe"]
    splits = ctx["splits"]
    anchors = ctx["anchors"]
    sorted_vas = ctx["sorted_func_vas"]

    # Compile real TU containing REL24 calls, .rdata string literals, and header COMDATs
    tu_rel = "src/source/omaha/tag_files/tag_files.cpp"
    unit_key = "source/omaha/tag_files/tag_files.cpp"
    sym = "?tag_file_set_backend_by_name@@YAXPBD@Z"
    va = next(iter(anchors[sym]))

    out_obj = main_root / "build" / "test_oracle" / "tag_files.obj"
    ok, _, diag = compile_tu(main_root, ctx, tu_rel, out_obj)
    assert ok, f"Failed to compile test control TU: {diag}"
    base_coff = out_obj.read_bytes()

    sections, symbols, _ = read_coff(base_coff)
    fn_entry = next((val, sec) for _, (nm, val, sec, kind) in symbols.items() if nm == sym and sec > 0 and kind == 0x20)
    fn_off, fn_sec = fn_entry

    failures: list[str] = []

    # Test 0: Positive control
    r0 = verify_function(pe, splits, anchors, sorted_vas, unit_key, base_coff, sym, va)
    ok0 = r0["match_status"] == "BYTE_MATCH" and r0["size_bytes"] == 384 and r0["relocations_verified"] >= 40
    print(f"[TEST 0: Positive control BYTE_MATCH     ] {'PASS' if ok0 else 'FAIL'} -> {r0['match_status']} ({r0['size_bytes']}B, relocs={r0['relocations_verified']})")
    if not ok0:
        failures.append(f"Test 0: {r0}")

    # Test 1: (a) 1-instruction word flip
    coff_flip = _patch_coff_section_word(base_coff, fn_sec, fn_off + 0x08, 0x00000001)
    r1 = verify_function(pe, splits, anchors, sorted_vas, unit_key, coff_flip, sym, va)
    ok1 = (not r1["byte_match"]) and r1["match_status"] != "BYTE_MATCH" and r1["first_diff"] is not None
    print(f"[TEST 1: (a) 1-instruction word flip     ] {'PASS' if ok1 else 'FAIL'} -> {r1['match_status']} ({r1['reason']})")
    if not ok1:
        failures.append(f"Test 1: {r1}")

    # Test 2: (b) Swapped REL24 callee symbol
    coff_swap = _patch_coff_rel24_symbol(
        base_coff,
        fn_sec,
        "?tag_files_set_backend@@YAXPBUs_tag_file_shim_backend@@@Z",
        "?assert_halt@@YAXXZ",
    )
    r2 = verify_function(pe, splits, anchors, sorted_vas, unit_key, coff_swap, sym, va)
    ok2 = (not r2["byte_match"]) and r2["match_status"] == "UNMATCHED" and bool(r2["relocation_issues"])
    print(f"[TEST 2: (b) Swapped REL24 callee symbol ] {'PASS' if ok2 else 'FAIL'} -> {r2['match_status']} ({r2['reason']})")
    if not ok2:
        failures.append(f"Test 2: {r2}")

    # Test 3: (c) Mutated .rdata string literal payload ("default\0" -> "Xefault\0")
    coff_rdata = _patch_coff_rdata_bytes(base_coff, b"default\x00", b"Xefault\x00")
    r3 = verify_function(pe, splits, anchors, sorted_vas, unit_key, coff_rdata, sym, va)
    ok3 = (not r3["byte_match"]) and r3["match_status"] == "UNMATCHED" and any("MISMATCH" in x for x in r3["relocation_issues"])
    print(f"[TEST 3: (c) Mutated .rdata string       ] {'PASS' if ok3 else 'FAIL'} -> {r3['match_status']} ({r3['reason']})")
    if not ok3:
        failures.append(f"Test 3: {r3}")

    # Test 3b: (c2) Mutated .rdata float constant (__real@ in real_math.cpp)
    math_obj = main_root / "build" / "test_oracle" / "real_math.obj"
    ok_m, _, diag_m = compile_tu(main_root, ctx, "src/source/omaha/math/real_math.cpp", math_obj)
    assert ok_m, f"Failed to compile real_math.cpp: {diag_m}"
    math_coff = math_obj.read_bytes()
    math_sym = "?scalars_interpolate@@YAXMMMPAM@Z"
    math_va = next(iter(anchors[math_sym]))
    r3b_pos = verify_function(pe, splits, anchors, sorted_vas, "source/omaha/math/real_math.cpp", math_coff, math_sym, math_va)
    # Flip IEEE-754 float 1.0f (0x3f800000 big-endian) in .rdata -> 0x3f800001
    math_coff_mut = _patch_coff_rdata_bytes(math_coff, b"\x3f\x80\x00\x00", b"\x3f\x80\x00\x01")
    r3b_neg = verify_function(pe, splits, anchors, sorted_vas, "source/omaha/math/real_math.cpp", math_coff_mut, math_sym, math_va)
    ok3b = (
        r3b_pos["match_status"] == "BYTE_MATCH"
        and (not r3b_neg["byte_match"])
        and r3b_neg["match_status"] == "UNMATCHED"
        and any("MISMATCH" in x for x in r3b_neg["relocation_issues"])
    )
    print(f"[TEST 3b: (c) Mutated .rdata float const ] {'PASS' if ok3b else 'FAIL'} -> pos={r3b_pos['match_status']}, neg={r3b_neg['match_status']} ({r3b_neg['reason']})")
    if not ok3b:
        failures.append(f"Test 3b: pos={r3b_pos} neg={r3b_neg}")

    # Test 4: (d) Unowned header COMDAT (defined in tag_files.obj via included header, but VA belongs to another TU!)
    comdat_sym = None
    comdat_va = None
    tag_text_spans = [(lo, hi) for s, lo, hi in splits[unit_key] if s == ".text"]
    for _, (nm, _, sec, kind) in symbols.items():
        if sec > 0 and kind == 0x20 and nm != sym and nm in anchors:
            cand_va = next(iter(anchors[nm]))
            if not any(lo <= cand_va < hi for lo, hi in tag_text_spans):
                comdat_sym = nm
                comdat_va = cand_va
                break
    assert comdat_sym is not None and comdat_va is not None, "Expected an unowned header COMDAT in tag_files.obj"
    r4 = verify_function(pe, splits, anchors, sorted_vas, unit_key, base_coff, comdat_sym, comdat_va)
    ok4 = (not r4["byte_match"]) and r4["match_status"] == "UNOWNED_COMDAT" and r4["size_bytes"] == 0
    print(f"[TEST 4: (d) Unowned header COMDAT       ] {'PASS' if ok4 else 'FAIL'} -> {r4['match_status']} ({comdat_sym} @ {r4['rva']})")
    if not ok4:
        failures.append(f"Test 4: {r4}")

    if failures:
        print(f"\nOVERALL PPC ORACLE TEST SUITE: FAIL ({len(failures)} failures)")
        return 1
    print("\nOVERALL PPC ORACLE TEST SUITE: PASS (6/6 positive & negative-control assertions verified)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
