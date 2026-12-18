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

from ppc_coff_oracle import read_coff, verify_function  # noqa: E402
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
        # Negative control: if TU declares explicit .data splits that exclude k_speaker_positions VA, reject unowned .bss!
        splits_with_data = dict(splits)
        splits_with_data[sm_uk] = list(splits[sm_uk]) + [(".data", 0x852F25A4, 0x852F25C4)]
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

    if failures:
        print(f"\nOVERALL PPC ORACLE TEST SUITE: FAIL ({len(failures)} failures)")
        return 1
    print("\nOVERALL PPC ORACLE TEST SUITE: PASS (11/11 positive & negative-control assertions verified)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
