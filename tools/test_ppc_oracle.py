"""Negative-control and positive-control unit tests for tools/ppc_coff_oracle.py.

Proves the PowerPC COFF/PE oracle:
  0. Positive control: exact BYTE_MATCH on a real XDK 9328 compiled function
     (`tag_file_set_backend_by_name`, 384B, REL24 calls + .rdata string literals).
  1. Rejects (a) a 1-instruction word flip in compiled `.text` bytes.
  2. Rejects (b) a swapped `REL24` callee symbol in the COFF symbol/reloc table.
  3. Rejects (c) a mutated `.rdata` string/float constant payload.
  4. Rejects (d) an unowned header COMDAT outside the TU's `splits.txt` `.text` range.
  5. Verifies (e) intra-`.text` switch jump tables (`$LN*`) and rejects a swapped case target.
  6. Verifies (f) local `.data` pointer relocations + payload bytes and rejects mutations to either.
  7. Verifies (g) `__savegprlr_N` / `__restgprlr_N` CRT helpers (`lbl_839B*`) and rejects mismatched `N`.
  8. Verifies (h) TLS `IMAGE_REL_PPC_SECRELLO` (`0x0F`) and rejects wrong TLS symbols / offsets.
  9. Verifies (i) leaf extents containing `twi`/`andc` and TU `.bss` in uninitialized PE `.data` tail,
     while rejecting mismatched `.bss` anchors or out-of-TU `.bss` spans.
 10. Verifies (j) `.rdata` vtable -> local `.text` virtual methods (`??_7...`), rejecting wrong vtable slot symbols.
 11. Verifies (k) `__ImageBase` REFHI/REFLO against `pe.image_base`, rejecting mutated addend.
 12. Verifies (l) 16B `lis/addi/mtctr/bctr` long-branch trampolines (`??_H`), rejecting wrong target helper.
 13. Verifies (m) leaf sync/atomic opcodes (`lwsync` `bounded_leaf_extent`), rejecting 1-word flip.
"""

from __future__ import annotations

from pathlib import Path
import struct
import subprocess
import sys
import tempfile

TOOLS_DIR = Path(__file__).resolve().parent
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))

from ppc_coff_oracle import (  # noqa: E402
    _is_mi_adjustor_thunk,
    _verify_ppc_gpr_save_restore_helper,
    bounded_leaf_extent,
    read_coff,
    read_coff_weak_aliases,
    resolve_reference_extent,
    verify_function,
)
from verify_all import compile_tu, load_verified_context  # noqa: E402


def _compile_snippet(main_root: Path, ctx: dict, tmp_dir: Path, name: str, source: str) -> bytes:
    src = tmp_dir / f"{name}.cpp"
    obj = tmp_dir / f"{name}.obj"
    src.write_text(source, encoding="utf-8")
    cl = main_root / ctx["cfg"]["toolchain"]["cl_exe"]
    xdk_inc = main_root / ctx["cfg"]["toolchain"]["xdk_include_rel"]
    cmd = [str(cl)] + list(ctx["cfg"]["locked_compile_flags"]) + [f"/I{xdk_inc}", f"/Fo{obj}", str(src)]
    proc = subprocess.run(cmd, cwd=str(main_root), capture_output=True, text=True)
    assert proc.returncode == 0, f"Snippet {name} compile failed:\n{proc.stdout}\n{proc.stderr}"
    return obj.read_bytes()


def _iter_sec_relocs(buf: bytearray, sec_index_1based: int):
    sec_hdr_off = 20 + (sec_index_1based - 1) * 40
    rel_ptr = struct.unpack_from("<I", buf, sec_hdr_off + 24)[0]
    nrel = struct.unpack_from("<H", buf, sec_hdr_off + 32)[0]
    flags = struct.unpack_from("<I", buf, sec_hdr_off + 36)[0]
    if nrel == 0xFFFF and (flags & 0x01000000):
        nrel = struct.unpack_from("<I", buf, rel_ptr)[0] - 1
        rel_ptr += 10
    for i in range(nrel):
        off = rel_ptr + i * 10
        roff, rsym, rkind = struct.unpack_from("<IIH", buf, off)
        yield off, roff, rsym, rkind


def _patch_coff_reloc_symbol(
    coff_bytes: bytes,
    sec_index_1based: int,
    rkind_filter: int,
    from_sym: str,
    to_sym: str,
    occurrence: int = 0,
) -> bytes:
    buf = bytearray(coff_bytes)
    _, symbols, _ = read_coff(coff_bytes)
    from_idx = next(idx for idx, (nm, _, _, _) in symbols.items() if nm == from_sym)
    to_idx = next(idx for idx, (nm, _, _, _) in symbols.items() if nm == to_sym)
    seen = 0
    for off, roff, rsym, rkind in _iter_sec_relocs(buf, sec_index_1based):
        if rkind == rkind_filter and rsym == from_idx:
            if seen == occurrence:
                struct.pack_into("<IIH", buf, off, roff, to_idx, rkind)
                return bytes(buf)
            seen += 1
    raise AssertionError(f"Failed to patch reloc {rkind_filter:#x} from {from_sym} to {to_sym}")


def _patch_coff_symtab_name(coff_bytes: bytes, from_sym: str, to_sym: str) -> bytes:
    """Rename an <=8-char short COFF symbol (e.g. long string or __savegprlr_29 -> __savegprlr_28)."""
    buf = bytearray(coff_bytes)
    sym_ptr = struct.unpack_from("<I", buf, 8)[0]
    nsym = struct.unpack_from("<I", buf, 12)[0]
    str_ptr = sym_ptr + nsym * 18
    from_b = from_sym.encode("ascii")
    to_b = to_sym.encode("ascii")
    assert len(from_b) == len(to_b), "Short/long symbol replacement must preserve length"
    if len(from_b) <= 8:
        idx = 0
        while idx < nsym:
            off = sym_ptr + idx * 18
            raw = bytes(buf[off:off + 8])
            if raw.rstrip(b"\x00") == from_b:
                buf[off:off + 8] = to_b.ljust(8, b"\x00")
                return bytes(buf)
            idx += buf[off + 17] + 1
    else:
        pos = buf.find(from_b + b"\x00", str_ptr)
        assert pos >= str_ptr, f"Symbol '{from_sym}' not found in COFF string table"
        buf[pos:pos + len(to_b)] = to_b
        return bytes(buf)
    raise AssertionError(f"Symbol '{from_sym}' not found in COFF symbol table")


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

    with tempfile.TemporaryDirectory() as td:
        tmp_dir = Path(td)

        # Test 5: (e) Intra-.text switch jump tables ($LN*) positive + swapped case target negative
        sw_src = r'''
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_group_series.cpp"
#include "core\corelib\cseries\cseries_asserts.h"
struct s_tag_struct_definition;
struct s_tag_block_definition { unsigned char pad[16]; s_tag_struct_definition *struct_definition; };
struct s_tag_array_definition { unsigned char pad[12]; s_tag_struct_definition *struct_definition; };
struct s_tag_resource_definition { unsigned char pad[8]; s_tag_struct_definition *struct_definition; };
struct s_tag_interop_definition {
    s_tag_struct_definition *get_descriptor_definition(void);
};
enum e_tag_field { _field_block = 40, _field_struct = 57, _field_array = 58, _field_resource = 59, _field_interop = 60 };
struct s_tag_field { e_tag_field type; };
template<int k_type> struct s_tag_field_traits;
template<> struct s_tag_field_traits<40> { typedef s_tag_block_definition t_def; };
template<> struct s_tag_field_traits<57> { typedef s_tag_struct_definition t_def; };
template<> struct s_tag_field_traits<58> { typedef s_tag_array_definition t_def; };
template<> struct s_tag_field_traits<59> { typedef s_tag_resource_definition t_def; };
template<> struct s_tag_field_traits<60> { typedef s_tag_interop_definition t_def; };
template<int k_type>
typename s_tag_field_traits<k_type>::t_def *get_field_definition(s_tag_field const *field);

s_tag_struct_definition const *tag_field_get_aggregate_definition(s_tag_field const *field)
{
    assert_tag_debug_untracked_jul_11_2011(152, field);
    s_tag_struct_definition const *definition = 0;
    switch (field->type)
    {
    case _field_struct:
        definition = get_field_definition<_field_struct>(field);
        break;
    case _field_block:
        definition = get_field_definition<_field_block>(field)->struct_definition;
        break;
    case _field_array:
        definition = get_field_definition<_field_array>(field)->struct_definition;
        break;
    case _field_resource:
        definition = get_field_definition<_field_resource>(field)->struct_definition;
        break;
    case _field_interop:
        definition = get_field_definition<_field_interop>(field)->get_descriptor_definition();
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(180, "attempting to get aggregate definition from a non-aggregate field");
        break;
    }
    return definition;
}
'''
        sw_coff = _compile_snippet(main_root, ctx, tmp_dir, "sw_test", sw_src)
        sw_uk = "source/omaha/tag_files/tag_group_series.cpp"
        sw_sym = "?tag_field_get_aggregate_definition@@YAPBUs_tag_struct_definition@@PBUs_tag_field@@@Z"
        sw_va = next(iter(anchors[sw_sym]))
        r5_pos = verify_function(pe, splits, anchors, sorted_vas, sw_uk, sw_coff, sw_sym, sw_va)
        _, sw_syms, _ = read_coff(sw_coff)
        sw_sec = next(sec for _, (nm, _, sec, k) in sw_syms.items() if nm == sw_sym and sec > 0 and k == 0x20)
        ln_syms = [nm for _, (nm, _, sec, _) in sw_syms.items() if sec == sw_sec and nm.startswith("$LN")]
        sw_coff_neg = _patch_coff_reloc_symbol(sw_coff, sw_sec, 0x02, ln_syms[1], ln_syms[0], occurrence=0)
        r5_neg = verify_function(pe, splits, anchors, sorted_vas, sw_uk, sw_coff_neg, sw_sym, sw_va)
        ok5 = (
            r5_pos["match_status"] == "BYTE_MATCH"
            and r5_pos["size_bytes"] == 428
            and (not r5_neg["byte_match"])
            and r5_neg["match_status"] == "UNMATCHED"
            and bool(r5_neg["relocation_issues"])
        )
        print(f"[TEST 5: (e) Switch jump table ($LN*)  ] {'PASS' if ok5 else 'FAIL'} -> pos={r5_pos['match_status']}, neg={r5_neg['match_status']} ({r5_neg['reason']})")
        if not ok5:
            failures.append(f"Test 5: pos={r5_pos} neg={r5_neg}")

        # Test 6: (f) Local .data pointer relocations & payload bytes positive + 2 negative controls
        dp_src = r'''
typedef long byte_swap_code;
struct byte_swap_definition {
    char const *name;
    long size;
    byte_swap_code const *codes;
    char const *file;
    long line;
    unsigned long signature;
    byte_swap_definition *next;
    long verified;
};
extern byte_swap_definition *byte_swap_definition_verify(byte_swap_definition *definition);
struct s_data_array_persist_header {};
template<typename T> struct c_byte_swap_traits {
    static byte_swap_definition *get_bs_definition(void);
    static byte_swap_definition g_bs_definition_internal;
    static byte_swap_code const g_bs_codes_internal[];
    static byte_swap_definition *g_bs_definition;
};
#define DATA_PERSIST_CPP "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\data_persist.cpp"
template<>
byte_swap_code const c_byte_swap_traits<s_data_array_persist_header>::g_bs_codes_internal[] = {
    -100, 1, 32, -4, -4, -4, -4, -4, -101
};
template<>
byte_swap_definition c_byte_swap_traits<s_data_array_persist_header>::g_bs_definition_internal = {
    "s_data_array_persist_header", 0x34,
    c_byte_swap_traits<s_data_array_persist_header>::g_bs_codes_internal,
    DATA_PERSIST_CPP, 0x25, 0x62797377, 0, -1
};
template<>
byte_swap_definition *c_byte_swap_traits<s_data_array_persist_header>::get_bs_definition(void)
{
    return byte_swap_definition_verify(&g_bs_definition_internal);
}
'''
        dp_coff = _compile_snippet(main_root, ctx, tmp_dir, "dp_test", dp_src)
        dp_uk = "source/omaha/memory/data_persist.cpp"
        dp_sym = "?get_bs_definition@?$c_byte_swap_traits@Us_data_array_persist_header@@@@SAPAUbyte_swap_definition@@XZ"
        dp_va = next(iter(anchors[dp_sym]))
        r6_pos = verify_function(pe, splits, anchors, sorted_vas, dp_uk, dp_coff, dp_sym, dp_va)
        dp_secs, _, _ = read_coff(dp_coff)
        dp_data_sec = next(i + 1 for i, s in enumerate(dp_secs) if s.name == ".data")
        # Mutate .data pointer addend (corrupt relocated .rdata pointer inside byte_swap_definition)
        dp_coff_neg_ptr = _patch_coff_section_word(dp_coff, dp_data_sec, 0x00, 0x00000004)
        r6_neg_ptr = verify_function(pe, splits, anchors, sorted_vas, dp_uk, dp_coff_neg_ptr, dp_sym, dp_va)
        # Mutate non-relocated scalar byte (size 0x34 -> 0x35) inside .data
        dp_coff_neg_pay = _patch_coff_section_word(dp_coff, dp_data_sec, 0x04, 0x00000001)
        r6_neg_pay = verify_function(pe, splits, anchors, sorted_vas, dp_uk, dp_coff_neg_pay, dp_sym, dp_va)
        ok6 = (
            r6_pos["match_status"] == "BYTE_MATCH"
            and r6_pos["size_bytes"] == 40
            and (not r6_neg_ptr["byte_match"])
            and r6_neg_ptr["match_status"] == "UNMATCHED"
            and (not r6_neg_pay["byte_match"])
            and r6_neg_pay["match_status"] == "UNMATCHED"
        )
        print(f"[TEST 6: (f) Local .data reloc & scalar  ] {'PASS' if ok6 else 'FAIL'} -> pos={r6_pos['match_status']}, ptr={r6_neg_ptr['match_status']}, scalar={r6_neg_pay['match_status']}")
        if not ok6:
            failures.append(f"Test 6: pos={r6_pos} neg_ptr={r6_neg_ptr} neg_pay={r6_neg_pay}")

        # Test 7: (g) CRT __savegprlr_N / __restgprlr_N aliasing (lbl_839B*) positive + mismatched N negative
        gpr_src = r'''
struct c_status_line { long x; };
template<typename T, long K> struct s_static_array {
    template<typename t_index> T & operator[](t_index index);
    T m_elements[K];
};
extern char const *status_line_printf(c_status_line *line, char const *fmt, ...);
class c_tag_resource_cache_stoler {
public:
    long get_stolen_block_count(void) const;
    void update_spam(void);
private:
    unsigned long try_to_get_stolen_block_size(long) const;
    char const *get_stolen_block_status(long) const;
    char const *get_stolen_block_name(long) const;
    char pad1[124];
    s_static_array<c_status_line, 6> m_status_lines;
    char pad2[1876 - 124 - 24];
    bool m_spam;
};
void c_tag_resource_cache_stoler::update_spam(void)
{
    if (m_spam)
    {
        for (long index = 0; index < get_stolen_block_count(); ++index)
        {
            status_line_printf(
                &m_status_lines[index],
                "%s %s (%.2f kB)",
                get_stolen_block_name(index),
                get_stolen_block_status(index),
                try_to_get_stolen_block_size(index) / 1024.0f);
        }
    }
}
'''
        gpr_coff = _compile_snippet(main_root, ctx, tmp_dir, "gpr_test", gpr_src)
        gpr_uk = "source/omaha/tag_files/tag_resource_cache_stoler.cpp"
        gpr_sym = "?update_spam@c_tag_resource_cache_stoler@@QAAXXZ"
        gpr_va = next(iter(anchors[gpr_sym]))
        r7_pos = verify_function(pe, splits, anchors, sorted_vas, gpr_uk, gpr_coff, gpr_sym, gpr_va)
        gpr_coff_neg = _patch_coff_symtab_name(gpr_coff, "__savegprlr_29", "__savegprlr_28")
        r7_neg = verify_function(pe, splits, anchors, sorted_vas, gpr_uk, gpr_coff_neg, gpr_sym, gpr_va)
        ok7 = (
            r7_pos["match_status"] == "BYTE_MATCH"
            and r7_pos["size_bytes"] == 224
            and (not r7_neg["byte_match"])
            and r7_neg["match_status"] == "UNMATCHED"
            and any("mismatch" in x for x in r7_neg["relocation_issues"])
        )
        print(f"[TEST 7: (g) CRT save/restgprlr helper   ] {'PASS' if ok7 else 'FAIL'} -> pos={r7_pos['match_status']}, neg={r7_neg['match_status']} ({r7_neg['reason']})")
        if not ok7:
            failures.append(f"Test 7: pos={r7_pos} neg={r7_neg}")

        # Test 8: (h) TLS SECRELLO (0x0F) positive + wrong TLS symbol / mutated offset negative
        tls_src = r'''
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\multithreading\\synchronization\\critical_section_windows.cpp"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
struct s_critical_section { long index; };
enum e_critical_section_recursive { _critical_section_recursive_default = 0, _critical_section_recursive_yes = 1, k_critical_section_recursive_count = 2 };
class c_synchronization_object {
public:
    long get_locking_thread(void) const;
    void acquire_prerequisites(void) const;
    void increment_lock_count(long thread_index);
    char pad[20];
};
class c_critical_section_instance : public c_synchronization_object {
public:
    char cs_storage[28];
};
class c_lock_tracker {
public:
    void verify_push(c_synchronization_object const *obj);
    void push(c_synchronization_object const *obj);
};
class c_synchronization_block_timer {
public:
    c_synchronization_block_timer(unsigned long id, long thread);
    ~c_synchronization_block_timer(void);
    long x[4];
};
extern c_critical_section_instance *synchronization_get_critical_section(unsigned long);
extern long synchronization_get_current_thread_index(void);
extern "C" void __stdcall RtlEnterCriticalSection(void *);

__declspec(thread) c_lock_tracker *g_synchronization_lock_tracker;
void critical_section_enter_internal(s_critical_section critical_section, e_critical_section_recursive recursive)
{
    c_critical_section_instance *cs_instance = synchronization_get_critical_section(critical_section.index);
    assert_tag_debug_untracked_jul_11_2011(71, VALID_INDEX(recursive, k_critical_section_recursive_count));
    if (recursive != _critical_section_recursive_yes)
    {
        cs_instance->acquire_prerequisites();
    }
    c_synchronization_block_timer timer(critical_section.index, cs_instance->get_locking_thread());
    long current_thread = synchronization_get_current_thread_index();
    g_synchronization_lock_tracker->verify_push(cs_instance);
    RtlEnterCriticalSection(&cs_instance->cs_storage);
    cs_instance->increment_lock_count(current_thread);
    g_synchronization_lock_tracker->push(cs_instance);
}
'''
        tls_coff = _compile_snippet(main_root, ctx, tmp_dir, "tls_test", tls_src)
        tls_uk = "source/foundation/baselib/multithreading/synchronization/critical_section_windows.cpp"
        tls_sym = "?critical_section_enter_internal@@YAXUs_critical_section@@W4e_critical_section_recursive@@@Z"
        tls_va = next(iter(anchors[tls_sym]))
        r8_pos = verify_function(pe, splits, anchors, sorted_vas, tls_uk, tls_coff, tls_sym, tls_va)
        _, tls_syms, _ = read_coff(tls_coff)
        tls_off_v, tls_sec = next((val, sec) for _, (nm, val, sec, k) in tls_syms.items() if nm == tls_sym and sec > 0 and k == 0x20)
        # Mutate COFF SECRELLO immediate at +0xb4 (+4 addend -> wrong TLS offset)
        tls_coff_neg = _patch_coff_section_word(tls_coff, tls_sec, tls_off_v + 0xb4, 0x00000004)
        r8_neg = verify_function(pe, splits, anchors, sorted_vas, tls_uk, tls_coff_neg, tls_sym, tls_va)
        ok8 = (
            r8_pos["match_status"] == "BYTE_MATCH"
            and r8_pos["size_bytes"] == 260
            and (not r8_neg["byte_match"])
            and r8_neg["match_status"] == "UNMATCHED"
            and any("SECRELLO" in x for x in r8_neg["relocation_issues"])
        )
        print(f"[TEST 8: (h) TLS SECRELLO relocation   ] {'PASS' if ok8 else 'FAIL'} -> pos={r8_pos['match_status']}, neg={r8_neg['match_status']} ({r8_neg['reason']})")
        if not ok8:
            failures.append(f"Test 8: pos={r8_pos} neg={r8_neg}")

        # Test 9: (i) Bounded leaf twi/andc + omitted TU .bss check
        dac_src = r'''
long dynamic_array_actual_count(long desired_count)
{
    long actual_count = 0;
    if (desired_count > 0x20000)
    {
        long block_size = 0x4000;
        if (desired_count > 0x80000)
        {
            block_size = 0x8000;
        }
        else if (desired_count > 0x100000)
        {
            block_size = 0x10000;
        }
        long aligned_count = desired_count - (desired_count % block_size);
        long padded_count = aligned_count + block_size;
        actual_count = padded_count;
    }
    else
    {
        while (actual_count < desired_count)
        {
            actual_count <<= 1;
            actual_count |= 1;
        }
    }
    return actual_count;
}
'''
        dac_coff = _compile_snippet(main_root, ctx, tmp_dir, "dac_test", dac_src)
        dac_uk = "source/omaha/memory/array.cpp"
        dac_sym = "?dynamic_array_actual_count@@YAJJ@Z"
        dac_va = next(iter(anchors[dac_sym]))
        r9_leaf = verify_function(pe, splits, anchors, sorted_vas, dac_uk, dac_coff, dac_sym, dac_va)

        bss_src = r'''
#include "omaha\cseries\cseries.h"
#include "omaha\math\real_math.h"
static real const k_diagonal_component = 0.70710677f;
static vector3d const k_speaker_positions[5] =
{
    { k_diagonal_component, k_diagonal_component, 0.0f },
    { k_diagonal_component, -k_diagonal_component, 0.0f },
    { -k_diagonal_component, k_diagonal_component, 0.0f },
    { -k_diagonal_component, -k_diagonal_component, 0.0f },
    { k_diagonal_component, 0.0f, 0.0f },
};
vector3d const *get_speaker_pos(long index) { return &k_speaker_positions[index]; }
'''
        bss_coff = _compile_snippet(main_root, ctx, tmp_dir, "bss_test", bss_src)
        sm_uk = "source/omaha/sound/sound_math.cpp"
        bss_sym = "??__Ek_speaker_positions@@YAXXZ"
        bss_va = next(iter(anchors[bss_sym]))
        r9_bss_pos = verify_function(pe, splits, anchors, sorted_vas, sm_uk, bss_coff, bss_sym, bss_va)
        # Negative control: if TU declares explicit uninitialized .data/.bss splits that exclude k_speaker_positions VA, reject unowned .bss!
        splits_with_data = dict(splits)
        splits_with_data[sm_uk] = list(splits[sm_uk]) + [(".data", 0x86000000, 0x86000020)]
        r9_bss_neg = verify_function(pe, splits_with_data, anchors, sorted_vas, sm_uk, bss_coff, bss_sym, bss_va)
        ok9 = (
            r9_leaf["match_status"] == "BYTE_MATCH"
            and r9_leaf["size_bytes"] == 224
            and r9_bss_pos["match_status"] == "BYTE_MATCH"
            and r9_bss_pos["size_bytes"] == 316
            and (not r9_bss_neg["byte_match"])
            and r9_bss_neg["match_status"] == "UNMATCHED"
            and any("outside TU .data spans" in x for x in r9_bss_neg["relocation_issues"])
        )
        print(f"[TEST 9: (i) Leaf twi/andc + TU .bss    ] {'PASS' if ok9 else 'FAIL'} -> leaf={r9_leaf['match_status']}, bss_pos={r9_bss_pos['match_status']}, bss_neg={r9_bss_neg['match_status']}")
        if not ok9:
            failures.append(f"Test 9: leaf={r9_leaf} bss_pos={r9_bss_pos} bss_neg={r9_bss_neg}")

        # Test 10: (j) Local .rdata vtable -> TU-local .text virtual method + negative slot swap
        wda_src = r'''
struct s_wide_data_array;
struct byte_swap_definition;
class c_persist_stream;
template<typename T> class c_basic_buffer;
class c_datum_restorer {
public:
    c_datum_restorer(void);
    virtual bool restore_datum_from_load(c_basic_buffer<void> &data, c_persist_stream *stream);
};
class c_wide_data_partition_recreater : public c_datum_restorer {
public:
    c_wide_data_partition_recreater(s_wide_data_array *wide_data, byte_swap_definition *definition, c_datum_restorer *restorer);
    virtual bool restore_datum_from_load(c_basic_buffer<void> &data, c_persist_stream *stream);
    s_wide_data_array *m_wide_data;
    byte_swap_definition *m_definition;
    c_datum_restorer *m_restorer;
};
c_wide_data_partition_recreater::c_wide_data_partition_recreater(
    s_wide_data_array *wide_data,
    byte_swap_definition *definition,
    c_datum_restorer *restorer) :
    m_wide_data(wide_data),
    m_definition(definition),
    m_restorer(restorer)
{
}
bool c_wide_data_partition_recreater::restore_datum_from_load(c_basic_buffer<void> &data, c_persist_stream *stream)
{
    volatile long keep = (long)&data;
    return keep == (long)stream;
}
'''
        wda_coff = _compile_snippet(main_root, ctx, tmp_dir, "wda_vt_test", wda_src)
        wda_uk = "source/omaha/memory/wide_data_array.cpp"
        wda_sym = "??0c_wide_data_partition_recreater@@QAA@PAUs_wide_data_array@@PAUbyte_swap_definition@@PAVc_datum_restorer@@@Z"
        wda_va = next(iter(anchors[wda_sym]))
        r10_pos = verify_function(pe, splits, anchors, sorted_vas, wda_uk, wda_coff, wda_sym, wda_va)
        vt_sym = "??_7c_wide_data_partition_recreater@@6B@"
        _, wda_syms, _ = read_coff(wda_coff)
        vt_sec = next(sec for _, (nm, _, sec, _) in wda_syms.items() if nm == vt_sym and sec > 0)
        wda_coff_neg = _patch_coff_reloc_symbol(
            wda_coff,
            vt_sec,
            0x02,
            "?restore_datum_from_load@c_wide_data_partition_recreater@@UAA_NAAV?$c_basic_buffer@X@@PAVc_persist_stream@@@Z",
            wda_sym,
            occurrence=0,
        )
        r10_neg = verify_function(pe, splits, anchors, sorted_vas, wda_uk, wda_coff_neg, wda_sym, wda_va)
        ok10 = (
            r10_pos["match_status"] == "BYTE_MATCH"
            and r10_pos["size_bytes"] == 108
            and (not r10_neg["byte_match"])
            and r10_neg["match_status"] == "UNMATCHED"
            and any("MISMATCH" in x for x in r10_neg["relocation_issues"])
        )
        print(f"[TEST 10: (j) .rdata vtable -> .text   ] {'PASS' if ok10 else 'FAIL'} -> pos={r10_pos['match_status']}, neg={r10_neg['match_status']}")
        if not ok10:
            failures.append(f"Test 10: pos={r10_pos} neg={r10_neg}")

        # Test 11: (k) __ImageBase REFHI/REFLO vs pe.image_base + mutated addend negative
        img_src = r'''
#include <xtl.h>
#include <xbdm.h>
extern "C" void * __ImageBase;
enum e_debug_memory_flags { _debug_memory_flag_none = 0 };
extern void * debug_realloc(void *ptr, unsigned int size, e_debug_memory_flags flags, char const *file, long line, long, char const *, char const *, char const *);
extern char * csstrnzcpy(char *dst, char const *src, unsigned int size);
extern void dispose_section_table(void);
struct s_section_entry { char name[16]; void *base_address; };
struct s_section_table { long count; s_section_entry *sections; };
s_section_table g_section_table;

bool initialize_section_table(void)
{
    bool success = false;
    PDM_WALK_MODULES module_walk = 0;
    DMN_MODLOAD module;
    while (DmWalkLoadedModules(&module_walk, &module) != XBDM_ENDOFLIST)
    {
        if (module.BaseAddress == &__ImageBase)
        {
            PDM_WALK_MODSECT section_walk = 0;
            success = true;
            DMN_SECTIONLOAD section;
            while (DmWalkModuleSections(&section_walk, module.Name, &section) != XBDM_ENDOFLIST)
            {
                long index = g_section_table.count++;
                g_section_table.sections = (s_section_entry *)debug_realloc(
                    g_section_table.sections,
                    g_section_table.count * sizeof(s_section_entry),
                    _debug_memory_flag_none,
                    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cseries\\stack_walk_windows.cpp",
                    1314, -1, 0, 0, 0);
                if (g_section_table.sections)
                {
                    s_section_entry *entry = &g_section_table.sections[index];
                    memset(entry->name, 0, sizeof(entry->name));
                    csstrnzcpy(entry->name, section.Name, sizeof(entry->name));
                    entry->base_address = section.BaseAddress;
                }
                else
                {
                    success = false;
                    break;
                }
            }
            DmCloseModuleSections(section_walk);
            break;
        }
    }
    DmCloseLoadedModules(module_walk);
    if (!success)
    {
        dispose_section_table();
    }
    return success;
}
'''
        img_coff = _compile_snippet(main_root, ctx, tmp_dir, "img_test", img_src)
        sw_win_uk = "source/omaha/cseries/stack_walk_windows.cpp"
        img_sym = "?initialize_section_table@@YA_NXZ"
        img_va = next(iter(anchors[img_sym]))
        r11_pos = verify_function(pe, splits, anchors, sorted_vas, sw_win_uk, img_coff, img_sym, img_va)
        _, img_syms, _ = read_coff(img_coff)
        img_off_v, img_sec = next((val, sec) for _, (nm, val, sec, k) in img_syms.items() if nm == img_sym and sec > 0 and k == 0x20)
        # Mutate __ImageBase REFHI high-addend immediate at +0x3c (cand_addend != 0)
        img_coff_neg = _patch_coff_section_word(img_coff, img_sec, img_off_v + 0x3c, 0x00000001)
        r11_neg = verify_function(pe, splits, anchors, sorted_vas, sw_win_uk, img_coff_neg, img_sym, img_va)
        ok11 = (
            r11_pos["match_status"] == "BYTE_MATCH"
            and r11_pos["size_bytes"] == 404
            and (not r11_neg["byte_match"])
            and r11_neg["match_status"] == "UNMATCHED"
            and any("__ImageBase" in x for x in r11_neg["relocation_issues"])
        )
        print(f"[TEST 11: (k) __ImageBase resolution   ] {'PASS' if ok11 else 'FAIL'} -> pos={r11_pos['match_status']} ({r11_pos['reason']}), neg={r11_neg['match_status']}")
        if not ok11:
            failures.append(f"Test 11: pos={r11_pos} neg={r11_neg}")

        # Test 12: (l) 16B long-branch trampolines (??_H at lbl_84CF908C) + wrong helper negative
        rmr_src = r'''
class c_restricted_memory {
public:
    c_restricted_memory(void);
    ~c_restricted_memory(void);
    char storage[3228];
};
c_restricted_memory g_restricted_regions[9];
'''
        rmr_coff = _compile_snippet(main_root, ctx, tmp_dir, "rmr_test", rmr_src)
        rmr_uk = "source/omaha/cache/restricted_memory_regions.cpp"
        rmr_sym = "??__Eg_restricted_regions@@YAXXZ"
        rmr_va = next(iter(anchors[rmr_sym]))
        r12_pos = verify_function(pe, splits, anchors, sorted_vas, rmr_uk, rmr_coff, rmr_sym, rmr_va)
        _, rmr_syms, _ = read_coff(rmr_coff)
        rmr_sec = next(sec for _, (nm, _, sec, k) in rmr_syms.items() if nm == rmr_sym and sec > 0 and k == 0x20)
        rmr_coff_neg = _patch_coff_rel24_symbol(rmr_coff, rmr_sec, "??_H@YAXPAXIHP6APAX0@Z@Z", "atexit")
        r12_neg = verify_function(pe, splits, anchors, sorted_vas, rmr_uk, rmr_coff_neg, rmr_sym, rmr_va)
        ok12 = (
            r12_pos["match_status"] == "BYTE_MATCH"
            and r12_pos["size_bytes"] == 68
            and (not r12_neg["byte_match"])
            and r12_neg["match_status"] == "UNMATCHED"
            and any("mismatch" in x for x in r12_neg["relocation_issues"])
        )
        print(f"[TEST 12: (l) 16B long-branch trampoline ] {'PASS' if ok12 else 'FAIL'} -> pos={r12_pos['match_status']}, neg={r12_neg['match_status']}")
        if not ok12:
            failures.append(f"Test 12: pos={r12_pos} neg={r12_neg}")

        # Test 13: (m) Leaf sync/atomic bounded_leaf_extent (lwsync) + 1-word flip negative
        sync_src = r'''
extern "C" void __lwsync(void);
#pragma intrinsic(__lwsync)
class c_tag_resource_cache_thread_lock_lock_freeish {
public:
    class c_synchronized_access_cache;
};
template<typename T> class c_synchronized_pointer {
public:
    T * peek(void) volatile
    {
        T * result = m_value;
        __lwsync();
        return result;
    }
    T * volatile m_value;
};
template c_tag_resource_cache_thread_lock_lock_freeish::c_synchronized_access_cache * volatile c_synchronized_pointer<c_tag_resource_cache_thread_lock_lock_freeish::c_synchronized_access_cache>::peek(void) volatile;
'''
        # Explicit call forces instantiation of template method
        sync_src2 = r'''
#include <ppcintrinsics.h>
class c_tag_resource_cache_thread_lock_lock_freeish {
public:
    class c_synchronized_access_cache {};
};
template<typename T> class c_synchronized_pointer {
public:
    T * peek(void) const volatile
    {
        T * result = m_value;
        __lwsync();
        return result;
    }
    T * volatile m_value;
};
void *force_sync_inst(c_synchronized_pointer<c_tag_resource_cache_thread_lock_lock_freeish::c_synchronized_access_cache> const volatile *p)
{
    return p->peek();
}
'''
        sync_coff = _compile_snippet(main_root, ctx, tmp_dir, "sync_test", sync_src2)
        sync_uk = "source/omaha/tag_files/tag_resource_cache_thread_lock.cpp"
        sync_sym = "?peek@?$c_synchronized_pointer@Vc_synchronized_access_cache@c_tag_resource_cache_thread_lock_lock_freeish@@@@QDAPAVc_synchronized_access_cache@c_tag_resource_cache_thread_lock_lock_freeish@@XZ"
        sync_va = next(iter(anchors[sync_sym]))
        r13_pos = verify_function(pe, splits, anchors, sorted_vas, sync_uk, sync_coff, sync_sym, sync_va)
        _, sync_syms, _ = read_coff(sync_coff)
        sync_off_v, sync_sec = next((val, sec) for _, (nm, val, sec, k) in sync_syms.items() if nm == sync_sym and sec > 0 and k == 0x20)
        sync_coff_neg = _patch_coff_section_word(sync_coff, sync_sec, sync_off_v + 0x10, 0x00000001)
        r13_neg = verify_function(pe, splits, anchors, sorted_vas, sync_uk, sync_coff_neg, sync_sym, sync_va)
        ok13 = (
            r13_pos["match_status"] == "BYTE_MATCH"
            and r13_pos["size_bytes"] == 28
            and (not r13_neg["byte_match"])
            and r13_neg["match_status"] == "UNMATCHED"
        )
        print(f"[TEST 13: (m) Leaf lwsync bounded extent ] {'PASS' if ok13 else 'FAIL'} -> pos={r13_pos['match_status']}, neg={r13_neg['match_status']}")
        if not ok13:
            failures.append(f"Test 13: pos={r13_pos} neg={r13_neg}")

        # Test 14: (n) Local .bss with explicit initialized .data split (< pe_raw_end) vs uninit split exclusion
        splits_with_init_data = dict(splits)
        splits_with_init_data[sm_uk] = list(splits[sm_uk]) + [(".data", 0x852F25A4, 0x852F25C4)]
        r14_pos = verify_function(pe, splits_with_init_data, anchors, sorted_vas, sm_uk, bss_coff, bss_sym, bss_va)
        ok14 = r14_pos["match_status"] == "BYTE_MATCH" and r14_pos["size_bytes"] == 316
        print(f"[TEST 14: (n) Local .bss w/ init .data   ] {'PASS' if ok14 else 'FAIL'} -> {r14_pos['match_status']}")
        if not ok14:
            failures.append(f"Test 14: {r14_pos}")

        # Test 15: (o) merged_<VA> ICF scalar deleting dtor (??_G) + weak-external (??_E) vtable slot
        # Self-contained compile matching c_buffered_custom_bitmap_widget::~c_buffered_custom_bitmap_widget scalar deleting dtor
        wk_src = r'''
class c_buffered_custom_bitmap_widget {
public:
    virtual ~c_buffered_custom_bitmap_widget(void);
    long m_dummy;
};
c_buffered_custom_bitmap_widget::~c_buffered_custom_bitmap_widget(void) {}
void *force_vtable_emit(void) { return 0; }
'''
        wk_coff = _compile_snippet(main_root, ctx, tmp_dir, "weak_dtor_test", wk_src)
        wk_uk = [k for k in splits if k.endswith("/buffered_custom_bitmap_widget.cpp")][0]
        wk_va = 0x84BCCEB0
        wk_sym = "merged_84BCCEB0"
        wk_aliases = read_coff_weak_aliases(wk_coff)
        r15_pos = verify_function(pe, splits, anchors, sorted_vas, wk_uk, wk_coff, wk_sym, wk_va)
        _, wk_syms, _ = read_coff(wk_coff)
        g_off, g_sec = next((val, sec) for _, (nm, val, sec, k) in wk_syms.items() if nm == "??_Gc_buffered_custom_bitmap_widget@@UAAPAXI@Z" and sec > 0 and k == 0x20)
        wk_coff_flip = _patch_coff_section_word(wk_coff, g_sec, g_off + 0x20, 0x00000001)
        r15_neg_flip = verify_function(pe, splits, anchors, sorted_vas, wk_uk, wk_coff_flip, wk_sym, wk_va)
        wk_coff_swap = _patch_coff_rel24_symbol(wk_coff, g_sec, "??1c_buffered_custom_bitmap_widget@@UAA@XZ", "??3@YAXPAX@Z")
        r15_neg_swap = verify_function(pe, splits, anchors, sorted_vas, wk_uk, wk_coff_swap, wk_sym, wk_va)
        ok15 = (
            bool(wk_aliases)
            and r15_pos["match_status"] == "BYTE_MATCH"
            and r15_pos["size_bytes"] == 72
            and (not r15_neg_flip["byte_match"])
            and (not r15_neg_swap["byte_match"])
        )
        print(f"[TEST 15: (o) merged_??_G + weak ??_E    ] {'PASS' if ok15 else 'FAIL'} -> pos={r15_pos['match_status']}, flip={r15_neg_flip['match_status']}, swap={r15_neg_swap['match_status']}")
        if not ok15:
            failures.append(f"Test 15: aliases={wk_aliases} pos={r15_pos} flip={r15_neg_flip} swap={r15_neg_swap}")

        # Test 16: (p) bounded_leaf_extent srad/srd/sld/sradi/neg/mtmsrd + negative unknown op=31 xop
        leaf_checks = [
            ("D3DTag_SubsetMask_A", 0x826D6AE8, 0x826D6B48, 92),
            ("D3DTag_SubsetMask_B", 0x82FC4940, 0x82FC49A0, 92),
            ("extract_high_long", 0x833E6860, 0x833E6878, 20),
            ("sync_ptr_set", 0x836E4660, 0x836E46A0, 60),
            ("cui_unique_ptr_neg", 0x849CF158, 0x849CF178, 28),
        ]
        leaf_ok = True
        for _, lva, lstop, lexp in leaf_checks:
            lraw, _ = pe.read_span(".text", lva, lstop)
            if bounded_leaf_extent(lraw, 0, len(lraw)) != lexp:
                leaf_ok = False
        # Unknown op=31 xop (e.g. xop=1022) must return None
        bad_xop_raw = struct.pack(">2I", (31 << 26) | (1022 << 1), 0x4E800020)
        leaf_neg_ok = bounded_leaf_extent(bad_xop_raw, 0, len(bad_xop_raw)) is None
        ok16 = leaf_ok and leaf_neg_ok
        print(f"[TEST 16: (p) Leaf srad/srd/sradi/mtmsrd ] {'PASS' if ok16 else 'FAIL'} -> pos={leaf_ok}, neg={leaf_neg_ok}")
        if not ok16:
            failures.append(f"Test 16: pos={leaf_ok} neg={leaf_neg_ok}")

        # Test 17: (q) bctr (0x4E800420) vcall thunk positive + bctrl (0x4E800421) negative
        bctr_raw, _ = pe.read_span(".text", 0x836B4740, 0x836B4750)
        bctrl_raw = struct.pack(">4I", 0x81830000, 0x816C001C, 0x7D6903A6, 0x4E800421)
        ok17 = bounded_leaf_extent(bctr_raw, 0, 16) == 16 and bounded_leaf_extent(bctrl_raw, 0, 16) is None
        print(f"[TEST 17: (q) bctr thunk vs bctrl reject ] {'PASS' if ok17 else 'FAIL'} -> bctr={bounded_leaf_extent(bctr_raw, 0, 16)}, bctrl={bounded_leaf_extent(bctrl_raw, 0, 16)}")
        if not ok17:
            failures.append(f"Test 17: bctr/bctrl check failed")

        # Test 18: (r) Duplicate .rdata __real@ literal (non-anchored identical PE copy) + 1-bit flip reject
        dup_src = r'''
float get_eps(void) { return 0.001f; }
'''
        dup_coff = _compile_snippet(main_root, ctx, tmp_dir, "dup_real_test", dup_src)
        _, dup_syms, _ = read_coff(dup_coff)
        dup_off, dup_sec = next((val, sec) for _, (nm, val, sec, k) in dup_syms.items() if nm == "?get_eps@@YAMXZ" and sec > 0 and k == 0x20)
        # Rebase a synthetic PE copy check by pointing a temp function check at real PE .rdata 0x82002118
        # (non-anchored duplicate of 0.001f, while anchors['__real@3a83126f'] only lists 0x82011bdc)
        from ppc_coff_oracle import _verify_local_coff_payload, extract_coff_function
        dup_fn = extract_coff_function(dup_coff, "?get_eps@@YAMXZ")
        ok18_pos, msg18_pos = _verify_local_coff_payload(pe, dup_fn, anchors, "__real@3a83126f", 0, 0x82002118, [], False)
        dup_coff_bad = _patch_coff_rdata_bytes(dup_coff, struct.pack(">f", 0.001), struct.pack(">I", 0x3A83126E))
        dup_fn_bad = extract_coff_function(dup_coff_bad, "?get_eps@@YAMXZ")
        ok18_neg, msg18_neg = _verify_local_coff_payload(pe, dup_fn_bad, anchors, "__real@3a83126f", 0, 0x82002118, [], False)
        ok18 = ok18_pos and (not ok18_neg) and ("MISMATCH" in msg18_neg)
        print(f"[TEST 18: (r) Dup .rdata __real@ pos/neg ] {'PASS' if ok18 else 'FAIL'} -> pos={ok18_pos}, neg={ok18_neg} ({msg18_neg})")
        if not ok18:
            failures.append(f"Test 18: pos={ok18_pos}:{msg18_pos} neg={ok18_neg}:{msg18_neg}")

        # Test 19: (s) Anchored local .text callback REFHI/REFLO (anchor_ok + .text before has_local_def)
        cb_src = r'''
struct s_crash_text {
    unsigned char pad[0x606];
    bool upload_in_progress;
    bool upload_completed;
};
class c_crash_report_output_path {
public:
    c_crash_report_output_path(void);
    char const *get_path(char const *file_name);
    char m_storage[328];
};
extern char const *k_crash_text_out_file;
extern void netdebug_upload_file(char const *, char const *, void (*)(long, long), void (*)(bool, void *), void *);
s_crash_text g_crash_text;
void crash_text_buffer_upload_callback(bool success, void *discard)
{
    g_crash_text.upload_completed = true;
}
void upload_crash_text_buffer(void)
{
    c_crash_report_output_path crash_output_path;
    g_crash_text.upload_in_progress = true;
    netdebug_upload_file(0, crash_output_path.get_path(k_crash_text_out_file), 0, crash_text_buffer_upload_callback, 0);
}
'''
        cb_coff = _compile_snippet(main_root, ctx, tmp_dir, "cb_anchor_test", cb_src)
        cb_uk = "source/omaha/cseries/upload_debug.cpp"
        ud_sym = "?upload_crash_text_buffer@@YAXXZ"
        cb_target_sym = "?crash_text_buffer_upload_callback@@YAX_NPAX@Z"
        ud_va = next(iter(anchors[ud_sym]))
        r19_pos = verify_function(pe, splits, anchors, sorted_vas, cb_uk, cb_coff, ud_sym, ud_va)
        ud_neg_anchors = dict(anchors)
        ud_neg_anchors[cb_target_sym] = {0x830BCD14: 28}
        r19_neg = verify_function(pe, splits, ud_neg_anchors, sorted_vas, cb_uk, cb_coff, ud_sym, ud_va)
        ok19 = (
            r19_pos["match_status"] == "BYTE_MATCH"
            and r19_pos["size_bytes"] == 108
            and (not r19_neg["byte_match"])
            and r19_neg["match_status"] == "UNMATCHED"
        )
        print(f"[TEST 19: (s) Anchored local .text REFHI ] {'PASS' if ok19 else 'FAIL'} -> pos={r19_pos['match_status']} ({r19_pos['reason']}), neg={r19_neg['match_status']}")
        if not ok19:
            failures.append(f"Test 19: pos={r19_pos} neg={r19_neg}")

        # Test 20: (t) CRT __savefpr/__restfpr and __savevmx/__restvmx (14..31) positive + mismatched N negative
        ok20_sf_pos, _ = _verify_ppc_gpr_save_restore_helper(pe, "__savefpr_27", 0x839BD104)
        ok20_sf_neg, _ = _verify_ppc_gpr_save_restore_helper(pe, "__savefpr_28", 0x839BD104)
        ok20_rf_pos, _ = _verify_ppc_gpr_save_restore_helper(pe, "__restfpr_27", 0x839BD150)
        ok20_rf_neg, _ = _verify_ppc_gpr_save_restore_helper(pe, "__restfpr_26", 0x839BD150)
        ok20_sv_pos, _ = _verify_ppc_gpr_save_restore_helper(pe, "__savevmx_29", 0x84C76678)
        ok20_sv_neg, _ = _verify_ppc_gpr_save_restore_helper(pe, "__savevmx_30", 0x84C76678)
        ok20_rv_pos, _ = _verify_ppc_gpr_save_restore_helper(pe, "__restvmx_29", 0x84C76910)
        ok20_rv_neg, _ = _verify_ppc_gpr_save_restore_helper(pe, "__restvmx_28", 0x84C76910)
        ok20 = (
            ok20_sf_pos and not ok20_sf_neg
            and ok20_rf_pos and not ok20_rf_neg
            and ok20_sv_pos and not ok20_sv_neg
            and ok20_rv_pos and not ok20_rv_neg
        )
        print(f"[TEST 20: (t) CRT fpr/vmx save/rest 14-31] {'PASS' if ok20 else 'FAIL'} -> fpr=({ok20_sf_pos},{ok20_sf_neg},{ok20_rf_pos},{ok20_rf_neg}) vmx=({ok20_sv_pos},{ok20_sv_neg},{ok20_rv_pos},{ok20_rv_neg})")
        if not ok20:
            failures.append(f"Test 20: fpr/vmx save/rest verification failed")

        # Test 21: (u) bounded_leaf_extent interior dead /Od branch (real_to_half 380B) + negative controls
        rth_raw, _ = pe.read_span(".text", 0x8274E708, 0x8274E708 + 380)
        ok21_pos = bounded_leaf_extent(rth_raw, 0, len(rth_raw)) == 380
        # Negative 1: flip dead branch +0x0a8 into a nop (0x60000000) -> MUST reject!
        rth_nop = bytearray(rth_raw)
        struct.pack_into(">I", rth_nop, 0x0A8, 0x60000000)
        ok21_neg_nop = bounded_leaf_extent(bytes(rth_nop), 0, len(rth_nop)) is None
        # Negative 2: flip dead branch +0x0a8 into a bl (link bit set, 0x480000d1) -> MUST reject!
        rth_bl = bytearray(rth_raw)
        struct.pack_into(">I", rth_bl, 0x0A8, 0x480000D1)
        ok21_neg_bl = bounded_leaf_extent(bytes(rth_bl), 0, len(rth_bl)) is None
        # Negative 3: flip dead branch +0x0f8 to jump outside seen (to +0x17c) -> MUST reject!
        rth_oob = bytearray(rth_raw)
        struct.pack_into(">I", rth_oob, 0x0F8, 0x48000084)
        ok21_neg_oob = bounded_leaf_extent(bytes(rth_oob), 0, len(rth_oob)) is None
        ok21 = ok21_pos and ok21_neg_nop and ok21_neg_bl and ok21_neg_oob
        print(f"[TEST 21: (u) Leaf dead-branch pos/neg   ] {'PASS' if ok21 else 'FAIL'} -> pos={ok21_pos}, nop={ok21_neg_nop}, bl={ok21_neg_bl}, oob={ok21_neg_oob}")
        if not ok21:
            failures.append(f"Test 21: pos={ok21_pos} nop={ok21_neg_nop} bl={ok21_neg_bl} oob={ok21_neg_oob}")

        # Test 22: (v) 8-byte MI adjustor tail-branch thunk (@@W3) positive + negative controls
        adj_va = 0x833C7A78
        adj_raw, _ = pe.read_span(".text", adj_va, adj_va + 8)
        ok22_pos = _is_mi_adjustor_thunk(adj_raw, 0, 8, pe=pe, base_va=adj_va)
        # Negative 1: positive delta `addi r3, r3, +4` -> MUST reject!
        adj_pos_delta = struct.pack(">2I", 0x38630004, struct.unpack_from(">I", adj_raw, 4)[0])
        ok22_neg_pos = not _is_mi_adjustor_thunk(adj_pos_delta, 0, 8, pe=pe, base_va=adj_va)
        # Negative 2: `bl` instead of `b` (link bit set) -> MUST reject!
        adj_bl = struct.pack(">2I", struct.unpack_from(">I", adj_raw, 0)[0], struct.unpack_from(">I", adj_raw, 4)[0] | 1)
        ok22_neg_bl = not _is_mi_adjustor_thunk(adj_bl, 0, 8, pe=pe, base_va=adj_va)
        # Negative 3: self-branch inside [0, 8) -> MUST reject!
        adj_self = struct.pack(">2I", 0x3863FFFC, 0x4BFFFFFC)
        ok22_neg_self = not _is_mi_adjustor_thunk(adj_self, 0, 8, pe=pe, base_va=adj_va)
        # Negative 4: wrong adjustor delta against real compiled COFF verify_function
        adj_src = r'''
struct s_tag_resource;
class c_base_a { public: virtual bool resource_available(s_tag_resource const *); };
class c_base_b { public: virtual bool resource_available(s_tag_resource const *); };
class c_tag_resource_persist_manager_simple : public c_base_a, public c_base_b {
public:
    c_tag_resource_persist_manager_simple(void) {}
    virtual void unused_a(void);
    virtual bool resource_available(s_tag_resource const *);
};
bool c_tag_resource_persist_manager_simple::resource_available(s_tag_resource const *) { return true; }
c_tag_resource_persist_manager_simple *make_adj_test(void) { return new c_tag_resource_persist_manager_simple(); }
'''
        adj_coff = _compile_snippet(main_root, ctx, tmp_dir, "adj_test", adj_src)
        adj_uk = "source/omaha/tag_files/tag_copy_paste.cpp"
        adj_sym = "?resource_available@c_tag_resource_persist_manager_simple@@W3AA_NPBUs_tag_resource@@@Z"
        r22_pos = verify_function(pe, splits, anchors, sorted_vas, adj_uk, adj_coff, adj_sym, adj_va)
        # Mutate delta (-4 -> -8) and confirm oracle rejects it
        _, adj_syms, _ = read_coff(adj_coff)
        adj_off, adj_sec = next((v, s) for _, (n, v, s, k) in adj_syms.items() if n == adj_sym and s > 0 and k == 0x20)
        adj_coff_bad = _patch_coff_section_word(adj_coff, adj_sec, adj_off, 0x00000004)  # -4 ^ 4 = -8 (0xFFFC ^ 4 = 0xFFF8)
        r22_neg = verify_function(pe, splits, anchors, sorted_vas, adj_uk, adj_coff_bad, adj_sym, adj_va)
        ok22_neg_delta = (not r22_neg["byte_match"]) and r22_neg["match_status"] != "BYTE_MATCH"
        ok22 = ok22_pos and ok22_neg_pos and ok22_neg_bl and ok22_neg_self and r22_pos["match_status"] == "BYTE_MATCH" and r22_pos["size_bytes"] == 8 and ok22_neg_delta
        print(f"[TEST 22: (v) MI @@W3 adjustor pos/neg   ] {'PASS' if ok22 else 'FAIL'} -> pe_pos={ok22_pos}, coff_pos={r22_pos['match_status']}, +d={ok22_neg_pos}, bl={ok22_neg_bl}, self={ok22_neg_self}, bad_d={ok22_neg_delta}")
        if not ok22:
            failures.append(f"Test 22: pos={ok22_pos} +d={ok22_neg_pos} bl={ok22_neg_bl} self={ok22_neg_self} bad_d={ok22_neg_delta}")

        # Test 23: (w) Leaf lwzx/mtctr/bctr switch jump table pos/neg (get_language_display_name 308B)
        lang_va = 0x83095610
        lang_raw, _ = pe.read_span(".text", lang_va, lang_va + 308)
        ok23_pos = bounded_leaf_extent(lang_raw, 0, len(lang_raw), base_va=lang_va) == 308
        # Negative 1: mutate jump-table entry 0 to point outside function bounds (0x83095610 + 0x200) -> MUST reject!
        lang_oob = bytearray(lang_raw)
        struct.pack_into(">I", lang_oob, 0x40, lang_va + 0x200)
        ok23_neg_oob = bounded_leaf_extent(bytes(lang_oob), 0, len(lang_oob), base_va=lang_va) is None
        # Negative 2: mutate jump-table entry 0 to point back inside table itself (+0x44) -> MUST reject!
        lang_self = bytearray(lang_raw)
        struct.pack_into(">I", lang_self, 0x40, lang_va + 0x44)
        ok23_neg_self = bounded_leaf_extent(bytes(lang_self), 0, len(lang_self), base_va=lang_va) is None
        # Negative 3: mutate jump-table entry 0 to unaligned address (+0x81) -> MUST reject!
        lang_unaln = bytearray(lang_raw)
        struct.pack_into(">I", lang_unaln, 0x40, lang_va + 0x81)
        ok23_neg_unaln = bounded_leaf_extent(bytes(lang_unaln), 0, len(lang_unaln), base_va=lang_va) is None
        # Negative 4: verify real extent on xenon_allocator_type (468B)
        xa_va = 0x83721540
        xa_sz, _ = resolve_reference_extent(pe, splits, anchors, sorted_vas, "source/baselib/platform_tracking_xenon.cpp", "?xenon_allocator_type@@YAPBDKK@Z", xa_va)
        ok23_xa = xa_sz == 468
        ok23 = ok23_pos and ok23_neg_oob and ok23_neg_self and ok23_neg_unaln and ok23_xa
        print(f"[TEST 23: (w) Leaf switch tbl pos/neg    ] {'PASS' if ok23 else 'FAIL'} -> pos={ok23_pos}, oob={ok23_neg_oob}, self={ok23_neg_self}, unaln={ok23_neg_unaln}, xa={ok23_xa}")
        if not ok23:
            failures.append(f"Test 23: pos={ok23_pos} oob={ok23_neg_oob} self={ok23_neg_self} unaln={ok23_neg_unaln} xa={ok23_xa}")

        # Test 24: (x) REL_REL24 weak-alias follow (??_E -> ??_G) in MI adjustor thunk (@@WBA@) pos/neg
        wrel_src = r'''
class hkpShape { public: static void operator delete(void *); virtual ~hkpShape(void) {} long m_pad[3]; };
class c_base_e { public: virtual ~c_base_e(void) {} };
class c_mesh_shape : public hkpShape, public c_base_e {
public:
    virtual ~c_mesh_shape(void);
};
c_mesh_shape::~c_mesh_shape(void) {}
'''
        wrel_coff = _compile_snippet(main_root, ctx, tmp_dir, "wrel_test", wrel_src)
        wrel_uk = [k for k in splits if k.endswith("/mesh_mopp.cpp")][0]
        wrel_sym = "??_Ec_mesh_shape@@WBA@AAPAXI@Z"
        wrel_va = 0x83606778
        wrel_pos = verify_function(pe, splits, anchors, sorted_vas, wrel_uk, wrel_coff, wrel_sym, wrel_va)
        _, wrel_syms, _ = read_coff(wrel_coff)
        g_m_off, g_m_sec = next(
            (val, sec) for _, (nm, val, sec, k) in wrel_syms.items()
            if nm == "??_Gc_mesh_shape@@UAAPAXI@Z" and sec > 0 and k == 0x20
        )
        # Negative 1: 1-word flip inside target ??_Gc_mesh_shape body -> MUST reject!
        wrel_flip = _patch_coff_section_word(wrel_coff, g_m_sec, g_m_off + 0x20, 0x00000001)
        wrel_neg_flip = verify_function(pe, splits, anchors, sorted_vas, wrel_uk, wrel_flip, wrel_sym, wrel_va)
        # Negative 2: swap REL24 callee inside target ??_Gc_mesh_shape (??1 -> ??3) -> MUST reject!
        wrel_swap = _patch_coff_rel24_symbol(wrel_coff, g_m_sec, "??1c_mesh_shape@@UAA@XZ", "??3@YAXPAX@Z")
        wrel_neg_swap = verify_function(pe, splits, anchors, sorted_vas, wrel_uk, wrel_swap, wrel_sym, wrel_va)
        # Negative 3: mutate WBA@ adjustor delta (-16 -> -12) -> MUST reject!
        w_off, w_sec = next(
            (val, sec) for _, (nm, val, sec, k) in wrel_syms.items()
            if nm == wrel_sym and sec > 0 and k == 0x20
        )
        wrel_delta = _patch_coff_section_word(wrel_coff, w_sec, w_off, 0x00000004)
        wrel_neg_delta = verify_function(pe, splits, anchors, sorted_vas, wrel_uk, wrel_delta, wrel_sym, wrel_va)
        ok24 = (
            wrel_pos["match_status"] == "BYTE_MATCH"
            and wrel_pos["size_bytes"] == 8
            and (not wrel_neg_flip["byte_match"])
            and (not wrel_neg_swap["byte_match"])
            and (not wrel_neg_delta["byte_match"])
        )
        print(f"[TEST 24: (x) REL24 weak-alias pos/neg   ] {'PASS' if ok24 else 'FAIL'} -> pos={wrel_pos['match_status']}, flip={wrel_neg_flip['match_status']}, swap={wrel_neg_swap['match_status']}, delta={wrel_neg_delta['match_status']}")
        if not ok24:
            failures.append(f"Test 24: pos={wrel_pos} flip={wrel_neg_flip} swap={wrel_neg_swap} delta={wrel_neg_delta}")

        # Test 25: (y) VMX128 primary opcodes 4, 5, 6 in bounded_leaf_extent pos/neg
        vmx_checks = [
            ("hkVector4_copy", 0x82F7AE18, 0x82F7AE38, 32),   # opcode 4
            ("hkVector4_setAll3", 0x82F7AE38, 0x82F7AE78, 60),  # opcodes 4, 6
            ("hkVector4_add4", 0x82F7AE78, 0x82F7AEB0, 56),   # opcodes 4, 5
        ]
        vmx_pos_ok = True
        for _, vva, vstop, vexp in vmx_checks:
            vraw, _ = pe.read_span(".text", vva, vstop)
            if bounded_leaf_extent(vraw, 0, len(vraw)) != vexp:
                vmx_pos_ok = False
                print(f"    VMX mismatch {vva:#x}: got={bounded_leaf_extent(vraw, 0, len(vraw))} exp={vexp}")
        # Negative 1: patch opcode 4 word into bl (0x48000005) -> MUST reject!
        vraw0, _ = pe.read_span(".text", 0x82F7AE18, 0x82F7AE38)
        vneg_bl = bytearray(vraw0)
        struct.pack_into(">I", vneg_bl, 0x0C, 0x48000005)
        vmx_neg_bl = bounded_leaf_extent(bytes(vneg_bl), 0, len(vneg_bl)) is None
        # Negative 2: patch into invalid primary opcode 1 -> MUST reject!
        vneg_op1 = bytearray(vraw0)
        struct.pack_into(">I", vneg_op1, 0x0C, 0x04000000)
        vmx_neg_op1 = bounded_leaf_extent(bytes(vneg_op1), 0, len(vneg_op1)) is None
        ok25 = vmx_pos_ok and vmx_neg_bl and vmx_neg_op1
        print(f"[TEST 25: (y) VMX128 ops 4/5/6 pos/neg   ] {'PASS' if ok25 else 'FAIL'} -> pos={vmx_pos_ok}, bl={vmx_neg_bl}, op1={vmx_neg_op1}")
        if not ok25:
            failures.append(f"Test 25: pos={vmx_pos_ok} bl={vmx_neg_bl} op1={vmx_neg_op1}")

        # Test 26: (z) anti_cheat dummy_fixture_hook retail allowlist pos/neg
        from anti_cheat import BANNED_PATTERNS
        dpat = BANNED_PATTERNS["dummy_fixture_hook"]
        ok26 = (
            dpat.search("dummy_file_data_component") is None
            and dpat.search("dummy_file_bucket_data_component") is None
            and dpat.search("dummy_function_hs_dummy_function_0_evaluate") is None
            and dpat.search("dummy_hook") is not None
            and dpat.search("dummy_file_data_component_hack") is not None
            and dpat.search("dummy_file_bucket_data_component_extra") is not None
            and dpat.search("fixture_stub") is not None
        )
        print(f"[TEST 26: (z) anti_cheat dummy_ allowlist] {'PASS' if ok26 else 'FAIL'}")
        if not ok26:
            failures.append("Test 26: anti_cheat dummy_fixture_hook allowlist check failed")

        # Test 27: (aa) Strict fail-closed per-TU ?A0x anonymous-namespace 1-to-1 bijection pos/neg
        from ppc_coff_oracle import _build_tu_anon_ns_bijection, _lookup_anchor, _map_anon_symbol
        a0x_spans = [(0x84000000, 0x84001000)]
        a0x_anchors = {
            "?helper@?A0xdeadbeef@@YAXH@Z": {0x84000100: 16},
            "?other@?A0xdeadbeef@@YAXXZ": {0x84000200: 16},
        }
        # Pos: single compiled ?A0x -> single target ?A0x inside TU splits
        c2t_ok, t2c_ok, err_ok = _build_tu_anon_ns_bijection(
            {1: ("?helper@?A0x12345678@@YAXH@Z", 0, 1, 0x20), 2: ("?other@?A0x12345678@@YAXXZ", 16, 1, 0x20)},
            a0x_spans, a0x_anchors,
        )
        ok27_pos = (
            err_ok is None
            and c2t_ok == {"12345678": "deadbeef"}
            and t2c_ok == {"deadbeef": "12345678"}
            and _map_anon_symbol("?helper@?A0x12345678@@YAXH@Z", c2t_ok) == "?helper@?A0xdeadbeef@@YAXH@Z"
            and bool(_lookup_anchor(a0x_anchors, "?helper@?A0x12345678@@YAXH@Z", c2t_ok))
        )
        # Neg 1: mismatched function name -> MUST fail lookup
        ok27_neg_name = not _lookup_anchor(a0x_anchors, "?wrong_name@?A0x12345678@@YAXH@Z", c2t_ok)
        # Neg 2: mismatched signature (H vs M) -> MUST fail lookup
        ok27_neg_sig = not _lookup_anchor(a0x_anchors, "?helper@?A0x12345678@@YAXM@Z", c2t_ok)
        # Neg 3: two compiled ?A0x hashes colliding onto one target hash -> MUST fail closed
        c2t_col, _, err_col = _build_tu_anon_ns_bijection(
            {1: ("?helper@?A0x11111111@@YAXH@Z", 0, 1, 0x20), 2: ("?other@?A0x22222222@@YAXXZ", 16, 1, 0x20)},
            a0x_spans, a0x_anchors,
        )
        ok27_neg_collide = (not c2t_col) and (err_col is not None)
        # Neg 4: one compiled ?A0x hash facing two target hashes -> MUST fail closed
        a0x_amb = dict(a0x_anchors)
        a0x_amb["?extra@?A0xcafebabe@@YAXXZ"] = {0x84000300: 16}
        c2t_amb, _, err_amb = _build_tu_anon_ns_bijection(
            {1: ("?helper@?A0x12345678@@YAXH@Z", 0, 1, 0x20)},
            a0x_spans, a0x_amb,
        )
        ok27_neg_amb = (not c2t_amb) and (err_amb is not None)
        # Neg 5: foreign ?A0x hash outside bijection -> MUST fail lookup
        ok27_neg_foreign = not _lookup_anchor(a0x_anchors, "?helper@?A0x99999999@@YAXH@Z", c2t_ok)
        # Neg 6: real TU smoke test (hkPackfileSectionHeader extractAndAdvance<int> @ 0x8470B560? Use hkClassUpdate or synthetic end-to-end check on ?updatePointerCharToCString@?A0xa3dace2b@@YAXAAVhkClassMember@@@Z)
        a0x_src = r'''
class hkClassMember {};
namespace {
    void local_a0x_sig(hkClassMember & m) { (void)m; }
}
'''
        a0x_coff = _compile_snippet(main_root, ctx, tmp_dir, "a0x_test", a0x_src)
        _, a0x_raw_syms, _ = read_coff(a0x_coff)
        a0x_c_hash = next(iter({m.group(1) for _, (nm, _, _, _) in a0x_raw_syms.items() for m in [__import__("re").search(r"\?A0x([0-9a-fA-F]{8})(?=@)", nm)] if m}))
        # Verify real extract_coff_function maps strictly 1-to-1 and rejects wrong name/signature
        from ppc_coff_oracle import extract_coff_function
        a0x_ok_fn = extract_coff_function(a0x_coff, "?local_a0x_sig@?A0x00000001@@YAXAAVhkClassMember@@@Z", anon_t2c={"00000001": a0x_c_hash})
        try:
            extract_coff_function(a0x_coff, "?local_a0x_wrong@?A0x00000001@@YAXAAVhkClassMember@@@Z", anon_t2c={"00000001": a0x_c_hash})
            ok27_neg_ext = False
        except ValueError:
            ok27_neg_ext = True
        ok27 = ok27_pos and ok27_neg_name and ok27_neg_sig and ok27_neg_collide and ok27_neg_amb and ok27_neg_foreign and (a0x_ok_fn is not None) and ok27_neg_ext
        print(f"[TEST 27: (aa) ?A0x 1:1 bijection pos/neg] {'PASS' if ok27 else 'FAIL'} -> pos={ok27_pos}, name={ok27_neg_name}, sig={ok27_neg_sig}, col={ok27_neg_collide}, amb={ok27_neg_amb}, fgn={ok27_neg_foreign}, ext={ok27_neg_ext}")
        if not ok27:
            failures.append(f"Test 27: pos={ok27_pos} name={ok27_neg_name} sig={ok27_neg_sig} col={ok27_neg_collide} amb={ok27_neg_amb} fgn={ok27_neg_foreign} ext={ok27_neg_ext}")

    # Test 28: (ab) Per-TU /QVMXReserve policy (non-Omaha src/havok/* ONLY, forbidden globally & on source/* / src/havok/omaha/*)
    from verify_all import validate_tu_extra_flags
    def _rejects(tu_p: str, lflags: list[str], eflags: list[str] | None) -> bool:
        try:
            validate_tu_extra_flags(tu_p, lflags, eflags)
            return False
        except ValueError:
            return True
    base_lflags = list(ctx["cfg"]["locked_compile_flags"])
    ok28_pos_hk = "/QVMXReserve" in validate_tu_extra_flags(
        "src/havok/hkpcollide/hkpStorageSampledHeightFieldShape.cpp", base_lflags, ["/QVMXReserve"]
    )
    ok28_pos_eh = "/EHsc" in validate_tu_extra_flags(
        "src/source/omaha/ai/ai_dialogue.cpp", base_lflags, ["/EHsc"]
    )
    ok28_neg_src = _rejects("src/source/omaha/physics/havok_proxies.cpp", base_lflags, ["/QVMXReserve"])
    ok28_neg_src2 = _rejects("source/omaha/physics/havok_proxies.cpp", base_lflags, ["/QVMXReserve"])
    ok28_neg_hkomaha = _rejects("src/havok/omaha/hk_omaha_glue.cpp", base_lflags, ["/QVMXReserve"])
    ok28_neg_global = _rejects("src/havok/hkbase/hkFreeList.cpp", base_lflags + ["/QVMXReserve"], None)
    ok28_neg_lower = _rejects("src/havok/hkbase/hkFreeList.cpp", base_lflags, ["/qvmxreserve"])
    ok28_neg_lower_g = _rejects("src/havok/hkbase/hkFreeList.cpp", base_lflags + ["/qvmxreserve"], None)
    ok28_neg_o2 = _rejects("src/havok/hkbase/hkFreeList.cpp", base_lflags, ["/O2"])
    ok28 = (
        ok28_pos_hk and ok28_pos_eh and ok28_neg_src and ok28_neg_src2
        and ok28_neg_hkomaha and ok28_neg_global and ok28_neg_lower and ok28_neg_lower_g and ok28_neg_o2
    )
    print(f"[TEST 28: (ab) /QVMXReserve policy pos/neg] {'PASS' if ok28 else 'FAIL'} -> hk={ok28_pos_hk}, eh={ok28_pos_eh}, src={ok28_neg_src}, hkom={ok28_neg_hkomaha}, glob={ok28_neg_global}, low={ok28_neg_lower}, o2={ok28_neg_o2}")
    if not ok28:
        failures.append(f"Test 28: hk={ok28_pos_hk} eh={ok28_pos_eh} src={ok28_neg_src} src2={ok28_neg_src2} hkom={ok28_neg_hkomaha} glob={ok28_neg_global} low={ok28_neg_lower} lowg={ok28_neg_lower_g} o2={ok28_neg_o2}")

    # Test 29: (ac) op=31 xop=519 (lvlx) in bounded_leaf_extent pos/neg
    lvlx_raw, _ = pe.read_span(".text", 0x83EC3978, 0x83EC39C8)
    ok29_pos = (
        struct.unpack_from(">I", lvlx_raw, 0x0C)[0] == 0x7C005C0E
        and bounded_leaf_extent(lvlx_raw, 0, len(lvlx_raw)) == 80
    )
    lvlx_neg_bl = bytearray(lvlx_raw)
    struct.pack_into(">I", lvlx_neg_bl, 0x0C, 0x48000005)
    ok29_neg_bl = bounded_leaf_extent(bytes(lvlx_neg_bl), 0, len(lvlx_neg_bl)) is None
    lvlx_neg_xop = bytearray(lvlx_raw)
    struct.pack_into(">I", lvlx_neg_xop, 0x0C, (31 << 26) | (520 << 1))
    ok29_neg_xop = bounded_leaf_extent(bytes(lvlx_neg_xop), 0, len(lvlx_neg_xop)) is None
    ok29 = ok29_pos and ok29_neg_bl and ok29_neg_xop
    print(f"[TEST 29: (ac) lvlx (op31/519) pos/neg   ] {'PASS' if ok29 else 'FAIL'} -> pos={ok29_pos}, bl={ok29_neg_bl}, xop={ok29_neg_xop}")
    if not ok29:
        failures.append(f"Test 29: pos={ok29_pos} bl={ok29_neg_bl} xop={ok29_neg_xop}")

    if failures:
        print(f"\nOVERALL PPC ORACLE TEST SUITE: FAIL ({len(failures)} failures)")
        return 1
    print("\nOVERALL PPC ORACLE TEST SUITE: PASS (31/31 positive & negative-control assertions verified)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
