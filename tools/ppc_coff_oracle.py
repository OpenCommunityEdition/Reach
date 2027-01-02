"""Relocation-aware PowerPC XDK 9328 PE/COFF compiler-oracle matcher.

Ground truth is the pinned retail/debug PE (`halo3_tag_debug.exe`) plus
`symbols.txt` and `splits.txt`. No emulators, no Jeff-split relocation guessing,
zero alignment/padding inflation, strict TU ownership via `splits.txt`.
"""

from __future__ import annotations

from bisect import bisect_right
from collections import defaultdict
from dataclasses import dataclass
import hashlib
from pathlib import Path
import re
import struct
from typing import Any

# PowerPC COFF relocation types
REL_ADDR32 = 0x02
REL_REL24 = 0x06
REL_SECRELLO = 0x0F
REL_REFHI = 0x10
REL_REFLO = 0x11
REL_PAIR = 0x12

MASK_ADDRESS = 0xFFFFFFFF
MASK_DISPLACEMENT = 0x03FFFFFC
MASK_IMMEDIATE = 0x0000FFFF

# Signed 16-bit D-form primary opcodes (addi, loads, stores, FP loads/stores, 64-bit ld/std)
SIGNED_D_FORM = {14, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 48, 49, 50, 51, 52, 53, 54, 55, 58, 62}
# Standard non-call PowerPC leaf primary opcodes
LEAF_SAFE_PRIMARY = {
    3,  # twi (compiler division-by-zero checks)
    4, 5, 6,  # AltiVec / Xbox 360 VMX128 vector ops (non-branching, verified byte-exact)
    7, 8, 10, 11, 12, 13, 14, 15,  # mulli, subfic, cmpli, cmpi, addic, addic., addi, addis
    20, 21, 23, 24, 25, 26, 27, 28, 29,  # rlwimi, rlwinm, rlwnm, ori, oris, xori, xoris, andi., andis.
    30,  # rld* (64-bit rotate)
    32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45,  # integer loads/stores
    48, 49, 50, 51, 52, 53, 54, 55,  # FP loads/stores
    58, 59, 62, 63,  # ld/lwa, single FP, std, double FP
}

SAVE_REST_HELPER_RE = re.compile(r"^__(save|rest)(gprlr|fpr|vmx)_(1[4-9]|2[0-9]|3[01])$")
ANON_NS_RE = re.compile(r"\?A0x([0-9a-fA-F]{8})(?=@)")


def _map_anon_symbol(symbol: str, anon_map: dict[str, str] | None) -> str:
    """Replace ?A0x<8hex>@ tokens strictly according to a verified 1-to-1 bijection."""
    if not anon_map or "?A0x" not in symbol:
        return symbol

    def _sub(m: re.Match[str]) -> str:
        key = m.group(1).lower()
        return f"?A0x{anon_map[key]}" if key in anon_map else m.group(0)

    return ANON_NS_RE.sub(_sub, symbol)


def _lookup_anchor(anchors: dict[str, dict[int, int]], name: str, anon_c2t: dict[str, str] | None) -> dict[int, int]:
    """Look up exact symbol anchor, or mapped ?A0x target anchor when strictly bijective."""
    tmap = anchors.get(name)
    if tmap:
        return tmap
    if anon_c2t and "?A0x" in name:
        hs = [h.lower() for h in ANON_NS_RE.findall(name)]
        if hs and all(h in anon_c2t for h in hs):
            mapped = _map_anon_symbol(name, anon_c2t)
            return anchors.get(mapped, {})
    return {}


def _build_tu_anon_ns_bijection(
    raw_syms: dict[int, tuple[str, int, int, int]],
    unit_spans: list[tuple[int, int]],
    anchors: dict[str, dict[int, int]],
) -> tuple[dict[str, str], dict[str, str], str | None]:
    """Build a strict, fail-closed 1-to-1 ?A0x hash bijection scoped to one TU."""
    coff_hashes_orig: dict[str, str] = {}
    for _, (nm, _, _, _) in raw_syms.items():
        if "?A0x" not in nm:
            continue
        for h in ANON_NS_RE.findall(nm):
            coff_hashes_orig.setdefault(h.lower(), h)
    if not coff_hashes_orig:
        return {}, {}, None

    target_hashes_orig: dict[str, str] = {}
    for sym, tmap in anchors.items():
        if "?A0x" not in sym:
            continue
        if any(lo <= va < hi for va in tmap for lo, hi in unit_spans):
            for h in ANON_NS_RE.findall(sym):
                target_hashes_orig.setdefault(h.lower(), h)

    if not target_hashes_orig:
        return {}, {}, "no ?A0x target anchors inside TU split spans"
    if len(coff_hashes_orig) != 1:
        return {}, {}, f"colliding/multiple compiled ?A0x hashes in TU: {sorted(coff_hashes_orig.values())}"
    if len(target_hashes_orig) != 1:
        return {}, {}, f"ambiguous/multiple target ?A0x hashes in TU: {sorted(target_hashes_orig.values())}"

    c_low, c_orig = next(iter(coff_hashes_orig.items()))
    t_low, t_orig = next(iter(target_hashes_orig.items()))
    return {c_low: t_orig}, {t_low: c_orig}, None

SYMBOL_LINE_RE = re.compile(r"^(.+?) = (?:[^:;\s]+:)?0x([0-9a-fA-F]+);(.*)$")
SYMBOL_SIZE_RE = re.compile(r"\bsize:0x([0-9a-fA-F]+)")


def sha256_bytes(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def sha256_file(path: Path) -> str:
    return sha256_bytes(path.read_bytes())


def signed(value: int, width: int) -> int:
    sign_bit = 1 << (width - 1)
    return (value ^ sign_bit) - sign_bit


def _fixed_name(raw: bytes) -> str:
    return raw.rstrip(b"\0").decode("latin1")


class PPCPEImage:
    """Verified Xbox 360 PowerPC PE32 image (`machine == 0x1F2`)."""

    def __init__(self, path: Path, expected_sha256: str | None = None):
        self.path = path.resolve()
        self.data = self.path.read_bytes()
        self.sha256 = sha256_bytes(self.data)
        if expected_sha256 and self.sha256.lower() != expected_sha256.lower():
            raise ValueError(
                f"PE SHA-256 mismatch for {self.path}: got {self.sha256}, expected {expected_sha256}"
            )
        pe_off = struct.unpack_from("<I", self.data, 0x3C)[0]
        if self.data[:2] != b"MZ" or self.data[pe_off:pe_off + 4] != b"PE\0\0":
            raise ValueError(f"Invalid PE header in {self.path}")
        machine, sec_count, timestamp, _, _, opt_size, _ = struct.unpack_from("<HHIIIHH", self.data, pe_off + 4)
        opt_off = pe_off + 24
        magic = struct.unpack_from("<H", self.data, opt_off)[0]
        if machine != 0x1F2 or magic != 0x10B:
            raise ValueError(f"Expected PPC32 PE image (0x1F2/0x10B), got {machine:#x}/{magic:#x}")
        self.timestamp = timestamp
        self.image_base = struct.unpack_from("<I", self.data, opt_off + 28)[0]
        self.entry_point = self.image_base + struct.unpack_from("<I", self.data, opt_off + 16)[0]
        self.sections: dict[str, tuple[int, int, int, int]] = {}
        for i in range(sec_count):
            off = opt_off + opt_size + 40 * i
            name = _fixed_name(self.data[off:off + 8])
            vsize, rva, raw_size, raw_ptr = struct.unpack_from("<IIII", self.data, off + 8)
            self.sections[name] = (self.image_base + rva, vsize, raw_size, raw_ptr)

        # Parse PE .pdata (8-byte Xbox 360 PPC runtime function records)
        self.pdata_sizes: dict[int, int] = {}
        if ".pdata" in self.sections:
            pbase, pext, _, _ = self.sections[".pdata"]
            pdata_raw, _ = self.read_span(".pdata", pbase, pbase + pext)
            for off in range(0, len(pdata_raw) - 7, 8):
                begin_va, packed = struct.unpack_from(">II", pdata_raw, off)
                if begin_va == 0:
                    continue
                if packed & 0x40000000:
                    flen = ((packed >> 8) & 0x3FFFFF) * 4
                    if flen:
                        self.pdata_sizes[begin_va] = flen

    def read_span(self, section_name: str, va: int, end_va: int) -> tuple[bytes, int]:
        base, vsize, raw_size, raw_ptr = self.sections[section_name]
        if not (base <= va < end_va <= base + vsize):
            raise ValueError(f"Span {section_name} {va:#x}..{end_va:#x} outside section {base:#x}..{base + vsize:#x}")
        length = end_va - va
        offset = va - base
        phys_len = max(0, min(length, raw_size - offset))
        chunk = self.data[raw_ptr + offset:raw_ptr + offset + phys_len]
        if len(chunk) != phys_len:
            raise ValueError(f"PE truncated inside {section_name} @ {va:#x}")
        return chunk + bytes(length - phys_len), length - phys_len

    def find_section_for_va(self, va: int) -> str | None:
        for sname, (base, vsize, _, _) in self.sections.items():
            if base <= va < base + vsize:
                return sname
        return None


@dataclass
class COFFSection:
    name: str
    data: bytes
    alignment: int
    size: int
    relocations: list[tuple[int, int, int]]  # (offset, sym_index, reloc_type)
    characteristics: int


@dataclass
class COFFFunction:
    name: str
    section: str
    section_index: int
    section_offset: int
    extent_evidence: str
    data: bytes
    relocations: dict[int, tuple[int, str, int | None]]  # rel_offset -> (type, sym_name, pair_disp)
    sections: list[COFFSection]
    sym_by_name: dict[str, list[tuple[int, int, int]]]
    reloc_sym_defs: dict[int, tuple[int, int, int]] | None = None
    symbols: dict[int, tuple[str, int, int, int]] | None = None
    weak_aliases: dict[int, int] | None = None


def read_coff(data: bytes) -> tuple[list[COFFSection], dict[int, tuple[str, int, int, int]], dict[int, int]]:
    machine, sec_count, _, sym_off, sym_count, opt_size, _ = struct.unpack_from("<HHIIIHH", data)
    if machine != 0x1F2 or opt_size != 0:
        raise ValueError(f"Expected PPC COFF object (0x1F2, opt=0), got {machine:#x}, opt={opt_size}")
    str_base = sym_off + sym_count * 18

    def _get_str(offset: int) -> str:
        end = data.index(b"\0", str_base + offset)
        return data[str_base + offset:end].decode("latin1")

    sections: list[COFFSection] = []
    for i in range(sec_count):
        off = 20 + i * 40
        name = _fixed_name(data[off:off + 8])
        if name.startswith("/"):
            name = _get_str(int(name[1:]))
        _, _, raw_len, raw_ptr, rel_ptr, _, nrel, _, flags = struct.unpack_from("<IIIIIIHHI", data, off + 8)
        if nrel == 0xFFFF and (flags & 0x01000000):
            nrel = struct.unpack_from("<I", data, rel_ptr)[0] - 1
            rel_ptr += 10
        relocs = [struct.unpack_from("<IIH", data, rel_ptr + 10 * r) for r in range(nrel)]
        align_code = (flags >> 20) & 0xF
        contents = data[raw_ptr:raw_ptr + raw_len] if raw_ptr else b""
        sections.append(COFFSection(name, contents, 1 << max(0, align_code - 1), raw_len, relocs, flags))

    symbols: dict[int, tuple[str, int, int, int]] = {}
    func_aux_sizes: dict[int, int] = {}
    idx = 0
    while idx < sym_count:
        off = sym_off + idx * 18
        raw_name = data[off:off + 8]
        if raw_name[:4] == b"\0\0\0\0":
            name = _get_str(struct.unpack_from("<I", raw_name, 4)[0])
        else:
            name = _fixed_name(raw_name)
        val, sec, kind, storage, aux = struct.unpack_from("<IhHBB", data, off + 8)
        symbols[idx] = (name, val, sec, kind)
        if sec > 0 and kind == 0x20 and storage == 2 and aux:
            sz = struct.unpack_from("<I", data, off + 22)[0]
            if sz:
                func_aux_sizes[idx] = sz
        idx += aux + 1
    return sections, symbols, func_aux_sizes


def read_coff_weak_aliases(data: bytes) -> dict[int, int]:
    """Return COFF weak-external (storage_class=105) symbol index -> alias tag_index map."""
    machine, _, _, sym_off, sym_count, opt_size, _ = struct.unpack_from("<HHIIIHH", data)
    if machine != 0x1F2 or opt_size != 0:
        return {}
    weak_aliases: dict[int, int] = {}
    idx = 0
    while idx < sym_count:
        off = sym_off + idx * 18
        _, sec, _, storage, aux = struct.unpack_from("<IhHBB", data, off + 8)
        if sec == 0 and storage == 105 and aux >= 1:
            tag_index, _ = struct.unpack_from("<II", data, off + 18)
            if tag_index < sym_count:
                weak_aliases[idx] = tag_index
        idx += aux + 1
    return weak_aliases


_XDK_SYS_INCLUDE_RE = re.compile(
    r"^[a-z]:\\(?:[^\\]+\\)*?(?:xdk\\(?:\d+\\)?|vc\\)include\\([a-z0-9_.\-\\]+)$",
    re.IGNORECASE,
)


def _xdk_system_include_rel(raw: bytes) -> str | None:
    """Return canonical lowercase relative path iff raw is a NUL-terminated XDK/VC system header path."""
    nul = raw.find(b"\x00")
    if nul <= 0:
        return None
    try:
        text = raw[:nul].decode("ascii")
    except UnicodeDecodeError:
        return None
    if not text.endswith((".h", ".hpp", ".inl", ".inc")):
        return None
    m = _XDK_SYS_INCLUDE_RE.match(text)
    if not m:
        return None
    rel = m.group(1).lower()
    if ".." in rel.split("\\"):
        return None
    return rel


def _validate_dead_interior_branches(
    buf: bytes,
    start: int,
    seen: set[int],
    reloc_kinds_by_off: dict[int, set[int]],
) -> bool:
    """Allow strictly interior unreachable unrelocated /Od dead blocks right after an unconditional `b`."""
    max_seen = max(seen)
    missing = {off for off in range(start, max_seen + 4, 4) if off not in seen}
    if not missing:
        return True

    def _is_unreloc_rel_b(off: int) -> tuple[bool, int]:
        if reloc_kinds_by_off.get(off):
            return False, 0
        w = struct.unpack_from(">I", buf, off)[0]
        if (w >> 26) != 18 or (w & 3) != 0:
            return False, 0
        return True, off + signed(w & 0x03FFFFFC, 26)

    def _is_dead_leaf_safe_word(off: int) -> bool:
        if reloc_kinds_by_off.get(off):
            return False
        w = struct.unpack_from(">I", buf, off)[0]
        if w == 0 or w == 0x60000000 or w == 0x4E800020 or w == 0x4E800420 or w == 0x4E800421:
            return False
        op = w >> 26
        if op in (16, 18):
            return False
        if op == 31:
            xop = (w >> 1) & 0x3FF
            return xop in (
                444, 28, 60, 124, 316, 412, 476,
                26, 24, 27, 536, 539, 792, 794, 824, 826, 827, 922, 954, 986,
                266, 40, 104, 10, 8, 136, 138, 200, 202, 235, 75, 491, 459, 457,
                0, 32, 371, 339, 467, 19, 144,
                23, 87, 151, 215, 279, 343, 407, 534, 535, 599, 662, 663, 727, 790, 918,
                21, 149,
            )
        if op == 19:
            xop = (w >> 1) & 0x3FF
            return xop in (33, 129, 150, 193, 225, 257, 289, 417, 449)
        return op in LEAF_SAFE_PRIMARY

    # Group contiguous missing runs and verify each run starts right after an unconditional `b`
    # and contains either (a) pure unrelocated `b` chain back into `seen`, or
    # (b) constant-folded /Od dead ALU/load/store words falling directly into `seen` (max 16 words).
    sorted_missing = sorted(missing)
    i = 0
    while i < len(sorted_missing):
        run_start = sorted_missing[i]
        run_end = run_start
        while i + 1 < len(sorted_missing) and sorted_missing[i + 1] == run_end + 4:
            i += 1
            run_end = sorted_missing[i]
        i += 1

        if not (start < run_start and run_end < max_seen):
            return False
        prev_off = run_start - 4
        if prev_off not in seen:
            return False
        prev_is_b, _ = _is_unreloc_rel_b(prev_off)
        if not prev_is_b:
            return False

        run_offs = list(range(run_start, run_end + 4, 4))
        all_valid_b = True
        for off in run_offs:
            is_b, target = _is_unreloc_rel_b(off)
            if not is_b:
                all_valid_b = False
                break
            cur = target
            visited_dead: set[int] = {off}
            while cur not in seen:
                if cur not in missing or cur in visited_dead:
                    all_valid_b = False
                    break
                visited_dead.add(cur)
                cur_is_b, cur_target = _is_unreloc_rel_b(cur)
                if not cur_is_b:
                    all_valid_b = False
                    break
                cur = cur_target
            if not all_valid_b:
                break
        if all_valid_b:
            continue

        # Fallback: constant-folded /Od dead interior straight-line block (2..16 pure leaf-safe words, >=1 store).
        if not (2 <= len(run_offs) <= 16) or (run_end + 4) not in seen:
            return False
        if not all(_is_dead_leaf_safe_word(off) for off in run_offs):
            return False
        ops_in_run = {(struct.unpack_from(">I", buf, off)[0] >> 26) for off in run_offs}
        if not (ops_in_run & {36, 38, 44}):  # stw / stb / sth
            return False
    return True


def _is_mi_adjustor_thunk(
    buf: bytes,
    start: int,
    stop: int,
    reloc_kinds_by_off: dict[int, set[int]] | None = None,
    *,
    pe: PPCPEImage | None = None,
    base_va: int | None = None,
) -> bool:
    """Strictly match an 8-byte Xbox 360 MI adjustor tail-branch thunk (`addi r3, r3, -delta; b target`)."""
    if start % 4 != 0 or start + 8 > min(stop, len(buf)):
        return False
    reloc_kinds_by_off = reloc_kinds_by_off or {}
    if reloc_kinds_by_off.get(start):
        return False
    w0, w1 = struct.unpack_from(">2I", buf, start)
    # w0 must be `addi r3, r3, -delta` (negative signed 16-bit displacement)
    if (w0 & 0xFFFF0000) != 0x38630000 or signed(w0 & 0xFFFF, 16) >= 0:
        return False
    # w1 must be unrelocated-in-PE / REL24-in-COFF unconditional relative `b` (not bl, ba, bla)
    if (w1 >> 26) != 18 or (w1 & 3) != 0:
        return False
    kinds1 = reloc_kinds_by_off.get(start + 4, set())
    if kinds1:
        return kinds1 == {REL_REL24}
    disp = signed(w1 & 0x03FFFFFC, 26)
    target_off = start + 4 + disp
    if start <= target_off < start + 8:
        return False
    if pe is not None and base_va is not None:
        return pe.find_section_for_va((base_va + target_off) & MASK_ADDRESS) == ".text"
    return True


def _try_extract_inline_switch_table(
    buf: bytes,
    start: int,
    stop: int,
    bctr_off: int,
    base_va: int,
) -> tuple[int, int, list[int]] | None:
    """Match an inline /Od leaf `cmplwi; bgt; lis; slwi; addi; lwzx; mtctr; bctr` jump table.

    Returns (tbl_off, entry_count, case_target_offs) when strictly validated inside [start, stop).
    """
    if bctr_off - start < 24:
        return None
    mtctr_w = struct.unpack_from(">I", buf, bctr_off - 4)[0]
    if (mtctr_w & 0xFC1FFFFF) != 0x7C0903A6:  # mtctr rX
        return None
    r_ctr = (mtctr_w >> 21) & 0x1F
    lwzx_w = struct.unpack_from(">I", buf, bctr_off - 8)[0]
    if (lwzx_w >> 26) != 31 or ((lwzx_w >> 1) & 0x3FF) != 23:  # lwzx rX, rT, rIdx
        return None
    if ((lwzx_w >> 21) & 0x1F) != r_ctr:
        return None
    r_tbl = (lwzx_w >> 16) & 0x1F

    # Find matching `addi rT, rT, lo` and `lis rT, hi` within the preceding 6 instructions
    win_lo = max(start, bctr_off - 32)
    hi_imm = None
    lo_imm = None
    for probe in range(bctr_off - 12, win_lo - 4, -4):
        w = struct.unpack_from(">I", buf, probe)[0]
        op = w >> 26
        rd = (w >> 21) & 0x1F
        ra = (w >> 16) & 0x1F
        if lo_imm is None and op == 14 and rd == r_tbl and ra == r_tbl:
            lo_imm = signed(w & 0xFFFF, 16)
        elif hi_imm is None and op == 15 and rd == r_tbl and ra == 0:
            hi_imm = w & 0xFFFF
    if hi_imm is None or lo_imm is None:
        return None

    # Find preceding `cmplwi rC, max_case` (op == 10, immediate = entry_count - 1) followed by `bgt`
    entry_count = None
    for probe in range(bctr_off - 16, max(start, bctr_off - 40) - 4, -4):
        w = struct.unpack_from(">I", buf, probe)[0]
        if (w >> 26) == 10 and probe + 4 < bctr_off:
            w_br = struct.unpack_from(">I", buf, probe + 4)[0]
            if (w_br >> 26) == 16 and (w_br & 3) == 0:
                entry_count = (w & 0xFFFF) + 1
                break
    if entry_count is None or entry_count <= 0 or entry_count > 512:
        return None

    tbl_va = (((hi_imm << 16) + lo_imm) & MASK_ADDRESS)
    tbl_off = tbl_va - base_va + start
    tbl_end = tbl_off + entry_count * 4
    if not (bctr_off + 4 <= tbl_off and tbl_end <= stop and tbl_off % 4 == 0):
        return None

    case_offs: list[int] = []
    for i in range(entry_count):
        target_va = struct.unpack_from(">I", buf, tbl_off + i * 4)[0]
        target_off = target_va - base_va + start
        if not (tbl_end <= target_off <= stop - 4 and target_off % 4 == 0):
            return None
        case_offs.append(target_off)
    return tbl_off, entry_count, case_offs


def _try_extract_coff_inline_switch_table(
    buf: bytes,
    start: int,
    stop: int,
    bctr_off: int,
    sec_idx: int,
    reloc_refs_by_off: dict[int, list[tuple[int, str, int, int]]],
) -> tuple[int, int, list[int]] | None:
    """Match an inline COFF /Od leaf `cmplwi; bgt; lis(REFHI $LN*); addi(REFLO $LN*); lwzx; mtctr; bctr` table."""
    if bctr_off - start < 24:
        return None
    mtctr_w = struct.unpack_from(">I", buf, bctr_off - 4)[0]
    if (mtctr_w & 0xFC1FFFFF) != 0x7C0903A6:
        return None
    r_ctr = (mtctr_w >> 21) & 0x1F
    lwzx_w = struct.unpack_from(">I", buf, bctr_off - 8)[0]
    if (lwzx_w >> 26) != 31 or ((lwzx_w >> 1) & 0x3FF) != 23:
        return None
    if ((lwzx_w >> 21) & 0x1F) != r_ctr:
        return None
    r_tbl = (lwzx_w >> 16) & 0x1F

    win_lo = max(start, bctr_off - 32)
    hi_sym: tuple[str, int] | None = None
    lo_sym: tuple[str, int] | None = None
    for probe in range(bctr_off - 12, win_lo - 4, -4):
        w = struct.unpack_from(">I", buf, probe)[0]
        op = w >> 26
        rd = (w >> 21) & 0x1F
        ra = (w >> 16) & 0x1F
        refs = reloc_refs_by_off.get(probe, [])
        if lo_sym is None and op == 14 and rd == r_tbl and ra == r_tbl:
            for rk, rnm, rval, rsec in refs:
                if rk == REL_REFLO and rsec == sec_idx and rnm.startswith("$LN"):
                    lo_sym = (rnm, rval)
                    break
        elif hi_sym is None and op == 15 and rd == r_tbl and ra == 0:
            for rk, rnm, rval, rsec in refs:
                if rk == REL_REFHI and rsec == sec_idx and rnm.startswith("$LN"):
                    hi_sym = (rnm, rval)
                    break
    if hi_sym is None or lo_sym is None or hi_sym != lo_sym:
        return None

    entry_count = None
    for probe in range(bctr_off - 16, max(start, bctr_off - 40) - 4, -4):
        w = struct.unpack_from(">I", buf, probe)[0]
        if (w >> 26) == 10 and probe + 4 < bctr_off:
            w_br = struct.unpack_from(">I", buf, probe + 4)[0]
            if (w_br >> 26) == 16 and (w_br & 3) == 0:
                entry_count = (w & 0xFFFF) + 1
                break
    if entry_count is None or entry_count <= 0 or entry_count > 512:
        return None

    tbl_off = hi_sym[1]
    tbl_end = tbl_off + entry_count * 4
    if not (bctr_off + 4 <= tbl_off and tbl_end <= stop and tbl_off % 4 == 0):
        return None

    case_offs: list[int] = []
    for i in range(entry_count):
        eoff = tbl_off + i * 4
        addend = struct.unpack_from(">I", buf, eoff)[0]
        a32 = [x for x in reloc_refs_by_off.get(eoff, []) if x[0] == REL_ADDR32]
        if len(a32) != 1:
            return None
        _, rnm, rval, rsec = a32[0]
        if rsec != sec_idx or not rnm.startswith("$LN"):
            return None
        target_off = (rval + signed(addend, 32)) & MASK_ADDRESS
        if not (tbl_end <= target_off <= stop - 4 and target_off % 4 == 0):
            return None
        case_offs.append(target_off)
    return tbl_off, entry_count, case_offs


def _large_switch_targets(
    buf: bytes, start: int, stop: int, off: int, base_va: int | None,
    sec_idx: int | None, refs: dict[int, list[tuple[int, str, int, int]]],
    relocations: list[tuple[int, int, int]] | None,
) -> list[int] | None:
    """Prove the contiguous /Od spill/reload dispatch for a large inline table."""
    if off - start < 36:
        return None
    load, cmpw, branch, reload, hi, shift, lo, fetch, ctr = struct.unpack_from(">9I", buf, off - 36)
    count = (cmpw & 0xFFFF) + 1
    table = off + 4
    end = table + count * 4
    if not 513 <= count <= 2048 or end > stop - 4:
        return None

    # cmplwi crN,rA,max; bgt crN,default. Both lwz instructions read the
    # same stack slot. Neither load may change the stack base.
    cr = (cmpw >> 23) & 7
    checked = (cmpw >> 16) & 31
    source = (reload >> 21) & 31
    if (cmpw & 0xFC600000) != 0x28000000 or checked == 1 or source == 1:
        return None
    if load >> 16 != (0x8001 | checked << 5) or (load ^ reload) & 0xFC1FFFFF:
        return None
    if (branch & 0xFFFF0003) != (0x41810000 | cr << 18):
        return None
    default = off - 28 + signed(branch & 0xFFFC, 16)
    if not end <= default <= stop - 4:
        return None

    # lis; slwi ...,2; addi; lwzx; mtctr; bctr. Check all intervening writes.
    reg = (hi >> 21) & 31
    index = (shift >> 16) & 31
    dest = (fetch >> 21) & 31
    if reg in (0, 1, source, index) or index == 1 or dest == 1 or hi >> 16 != (0x3C00 | reg << 5):
        return None
    if shift != (0x5400103A | source << 21 | index << 16):
        return None
    if lo >> 16 != (0x3800 | reg << 5 | reg):
        return None
    if fetch != (0x7C00002E | dest << 21 | reg << 16 | index << 11):
        return None
    if ctr != (0x7C0903A6 | dest << 21):
        return None

    targets = []
    if base_va is not None:
        address = ((hi & 0xFFFF) << 16) + signed(lo & 0xFFFF, 16)
        if base_va % 4 or address != base_va + table - start:
            return None
        targets = [word - base_va + start for (word,) in struct.iter_unpack(">I", buf[table:end])]
    else:
        if sec_idx is None or sec_idx <= 0 or not relocations or (hi | lo) & 0xFFFF:
            return None
        # Preserve multiplicity, order, raw symbol indices and PAIR addends.
        rel = [r for r in relocations if start <= r[0] < stop]
        if len(rel) != count + 4:
            return None
        label = rel[0][1]
        for i, pos, kind in ((0, off - 20, REL_REFHI), (2, off - 12, REL_REFLO)):
            if rel[i:i+2] != [(pos, label, kind), (pos, 0, REL_PAIR)]:
                return None
            entries = refs.get(pos, [])
            if len(entries) != 1 or not entries[0][1].startswith("$LN") or entries[0][2:] != (table, sec_idx):
                return None
        for slot, (pos, _, kind) in enumerate(rel[4:]):
            entries = refs.get(pos, [])
            if pos != table + slot * 4 or kind != REL_ADDR32 or len(entries) != 1:
                return None
            _, name, target, section = entries[0]
            if section != sec_idx or not name.startswith("$LN") or struct.unpack_from(">I", buf, pos)[0]:
                return None
            targets.append(target)
    if any(t % 4 or not end <= t <= stop - 4 for t in targets):
        return None
    return targets


def bounded_leaf_extent(
    buf: bytes,
    start: int,
    stop: int,
    reloc_kinds_by_off: dict[int, set[int]] | None = None,
    *,
    base_va: int | None = None,
    sec_idx: int | None = None,
    reloc_refs_by_off: dict[int, list[tuple[int, str, int, int]]] | None = None,
    relocations: list[tuple[int, int, int]] | None = None,
) -> int | None:
    """Compute exact byte extent of a PPC leaf function (up to blr, excluding padding)."""
    if start % 4 != 0 or stop <= start:
        return None
    stop = min(stop, len(buf))
    reloc_kinds_by_off = reloc_kinds_by_off or {}
    pending = [start]
    seen: set[int] = set()
    table_words: set[int] = set()
    returned = False
    large_table = False

    while pending:
        off = pending.pop()
        if large_table and off in table_words:
            return None
        if off in seen or off in table_words:
            continue
        if not (start <= off <= stop - 4):
            return None
        word = struct.unpack_from(">I", buf, off)[0]
        if word == 0:  # padding word reached via fallthrough -> invalid
            return None
        seen.add(off)
        kinds = reloc_kinds_by_off.get(off, set())
        if word == 0x4E800020 or word == 0x4E800420:  # blr or bctr (vcall tail thunk / validated switch; rejects bctrl=0x4E800421)
            if kinds:
                return None
            if word == 0x4E800420:
                sw = None
                if base_va is not None and not reloc_kinds_by_off:
                    sw = _try_extract_inline_switch_table(buf, start, stop, off, base_va)
                elif base_va is None and sec_idx is not None and reloc_refs_by_off:
                    sw = _try_extract_coff_inline_switch_table(
                        buf, start, stop, off, sec_idx, reloc_refs_by_off
                    )
                if sw is not None:
                    tbl_off, entry_count, case_offs = sw
                    for i in range(entry_count):
                        table_words.add(tbl_off + i * 4)
                    pending.extend(case_offs)
                    continue
                # A malformed large dispatch must never become a short tail thunk.
                if off - start >= 32:
                    compare = struct.unpack_from(">I", buf, off - 32)[0]
                    fetch = struct.unpack_from(">I", buf, off - 8)[0]
                    indexed = (fetch & 0xFC0007FF) == 0x7C00002E
                    if (compare & 0xFFFF) >= 512 and (compare >> 26 == 10 or indexed):
                        targets = _large_switch_targets(
                            buf, start, stop, off, base_va, sec_idx, reloc_refs_by_off or {}, relocations
                        )
                        if not targets or table_words or any(p not in seen for p in range(off - 36, off, 4)):
                            return None
                        large_table = True
                        table_words.update(range(off + 4, off + 4 + 4 * len(targets), 4))
                        if table_words & seen:
                            return None
                        pending.extend(targets)
                        continue
            returned = True
            continue
        op = word >> 26
        if op in (16, 18):  # bc or b
            if (word & 3) or kinds:  # reject bl, ba, bla, or relocated branch targets
                return None
            width = 16 if op == 16 else 26
            disp = signed(word & (((1 << width) - 1) & ~3), width)
            pending.append(off + disp)
            if op == 18:
                continue
        elif op == 31:
            # Extended ALU / shifts / sync / atomics / cache / SPR / cmp / loads/stores
            xop = (word >> 1) & 0x3FF
            if xop in (
                444, 28, 60, 124, 316, 412, 476,
                26, 24, 27, 536, 539, 792, 794, 824, 826, 827, 922, 954, 986,
                266, 40, 104, 10, 8, 136, 138, 200, 202, 235, 75, 491, 459, 457,
                0, 32, 371, 339, 467, 19, 144,
                23, 87, 151, 215, 279, 343, 407, 519, 534, 535, 599, 662, 663, 727, 790, 918,
                21, 149, 20, 52, 83, 84, 86, 116, 131, 150, 163, 178, 214, 246, 278, 598, 694, 726, 854, 1014,
            ):
                pass
            else:
                return None
        elif op == 19:
            # cr* / isync ops (not blr/bctr)
            xop = (word >> 1) & 0x3FF
            if xop in (33, 129, 150, 193, 225, 257, 289, 417, 449):
                pass
            else:
                return None
        elif op not in LEAF_SAFE_PRIMARY:
            return None

        if kinds and (op not in SIGNED_D_FORM and op != 15 or bool(kinds - {REL_REFHI, REL_REFLO, REL_PAIR, REL_SECRELLO})):
            return None
        pending.append(off + 4)

    if not seen or not returned:
        return None
    all_seen = seen | table_words
    extent = max(all_seen) + 4 - start
    if large_table:
        if len(all_seen) * 4 != extent or any(buf[start + extent:stop]):
            return None
        return extent
    if len(all_seen) * 4 == extent:
        return extent
    if _validate_dead_interior_branches(buf, start, all_seen, reloc_kinds_by_off):
        return extent
    return None


def extract_coff_function(coff_bytes: bytes, symbol: str, anon_t2c: dict[str, str] | None = None) -> COFFFunction:
    sections, symbols, aux_sizes = read_coff(coff_bytes)
    cands = [
        (idx, val, sec)
        for idx, (nm, val, sec, kind) in symbols.items()
        if nm == symbol and sec > 0 and kind == 0x20
    ]
    extracted_sym = symbol
    if len(cands) == 0 and anon_t2c and "?A0x" in symbol:
        hs = [h.lower() for h in ANON_NS_RE.findall(symbol)]
        if hs and all(h in anon_t2c for h in hs):
            mapped_sym = _map_anon_symbol(symbol, anon_t2c)
            if mapped_sym != symbol:
                cands = [
                    (idx, val, sec)
                    for idx, (nm, val, sec, kind) in symbols.items()
                    if nm == mapped_sym and sec > 0 and kind == 0x20
                ]
                if len(cands) == 1:
                    extracted_sym = mapped_sym
    if len(cands) != 1:
        raise ValueError(f"Expected 1 COFF definition for '{symbol}', found {len(cands)}")
    sym_idx, start, sec_idx = cands[0]
    sec = sections[sec_idx - 1]
    if start % 4 != 0:
        raise ValueError(f"Unaligned COFF function start {start:#x} for '{symbol}'")

    extent = aux_sizes.get(sym_idx)
    evidence = "COFF auxiliary size"

    # Prefer COFF .pdata unwind extent when present
    unwind_lens = []
    for psec in sections:
        if psec.name != ".pdata":
            continue
        for roff, rsym, rkind in psec.relocations:
            if (rsym == sym_idx or (symbols[rsym][2] == 0 and symbols[rsym][0] in (symbol, extracted_sym))) and rkind == REL_ADDR32 and roff % 8 == 0 and roff + 8 <= len(psec.data):
                addend, packed = struct.unpack_from(">II", psec.data, roff)
                if addend == 0 and (packed & 0x40000000):
                    ulen = ((packed >> 8) & 0x3FFFFF) * 4
                    if ulen:
                        unwind_lens.append((ulen, roff))
    if len(unwind_lens) == 1:
        ulen, roff = unwind_lens[0]
        if extent is not None and extent != ulen:
            raise ValueError(f"COFF aux size ({extent}) != .pdata size ({ulen}) for '{symbol}'")
        extent = ulen
        evidence = f"COFF .pdata+{roff:#x}"

    if not extent:
        stop = min(
            (
                val
                for _, (nm, val, s, k) in symbols.items()
                if s == sec_idx and val > start and (k == 0x20 or not nm.startswith("$"))
            ),
            default=len(sec.data),
        )
        rel_kinds: dict[int, set[int]] = defaultdict(set)
        rel_refs: dict[int, list[tuple[int, str, int, int]]] = defaultdict(list)
        for roff, rsym, rkind in sec.relocations:
            if start <= roff < stop:
                rel_kinds[roff].add(rkind)
                if rkind in (REL_REFHI, REL_REFLO, REL_ADDR32) and rsym in symbols:
                    rnm, rval, rsec, _ = symbols[rsym]
                    rel_refs[roff].append((rkind, rnm, rval, rsec))
        extent = bounded_leaf_extent(
            sec.data, start, stop, rel_kinds, sec_idx=sec_idx, reloc_refs_by_off=rel_refs,
            relocations=sec.relocations,
        )
        evidence = "COFF bounded leaf CFG"
        if not extent and _is_mi_adjustor_thunk(sec.data, start, stop, rel_kinds):
            extent = 8
            evidence = "COFF MI adjustor thunk"

    if not extent or extent % 4 != 0:
        raise ValueError(f"Could not determine aligned byte extent for '{symbol}'")
    end = start + extent
    if end > len(sec.data):
        raise ValueError(f"Function '{symbol}' extent {start:#x}..{end:#x} exceeds section {sec.name}")

    relocs: dict[int, tuple[int, str, int | None]] = {}
    reloc_sym_defs: dict[int, tuple[int, int, int]] = {}
    for i, (roff, rsym, rkind) in enumerate(sec.relocations):
        if rkind == REL_PAIR or not (start <= roff < end):
            continue
        rel_off = roff - start
        if rel_off % 4 != 0 or rel_off in relocs:
            raise ValueError(f"Invalid/duplicate relocation at +{rel_off:#x} in '{symbol}'")
        nxt = sec.relocations[i + 1] if i + 1 < len(sec.relocations) else None
        pair_disp = (
            signed(nxt[1] & MASK_IMMEDIATE, 16)
            if rkind in (REL_REFHI, REL_REFLO) and nxt and nxt[2] == REL_PAIR
            else None
        )
        snm, sval, ssec, skind = symbols[rsym]
        relocs[rel_off] = (rkind, snm, pair_disp)
        reloc_sym_defs[rel_off] = (sval, ssec, skind)

    sym_by_name: dict[str, list[tuple[int, int, int]]] = defaultdict(list)
    for _, (nm, val, s, k) in symbols.items():
        sym_by_name[nm].append((val, s, k))

    return COFFFunction(
        name=symbol,
        section=sec.name,
        section_index=sec_idx,
        section_offset=start,
        extent_evidence=evidence,
        data=sec.data[start:end],
        relocations=relocs,
        sections=sections,
        sym_by_name=sym_by_name,
        reloc_sym_defs=reloc_sym_defs,
        symbols=symbols,
        weak_aliases=read_coff_weak_aliases(coff_bytes),
    )


def parse_splits(path: Path, expected_sha256: str | None = None) -> dict[str, list[tuple[str, int, int]]]:
    raw = path.read_bytes()
    if expected_sha256 and sha256_bytes(raw).lower() != expected_sha256.lower():
        raise ValueError(f"splits.txt SHA-256 mismatch for {path}")
    units: dict[str, list[tuple[str, int, int]]] = {}
    cur: str | None = None
    for line in raw.decode("utf-8", errors="replace").splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        if not line[0].isspace() and line.endswith(":"):
            cur = line[:-1].strip().replace("\\", "/")
            units[cur] = []
        elif cur is not None:
            m = re.match(r"^\s+(\S+)\s+start:0x([0-9a-fA-F]+)\s+end:0x([0-9a-fA-F]+)", line)
            if m:
                units[cur].append((m.group(1), int(m.group(2), 16), int(m.group(3), 16)))
    return units


def parse_symbols(path: Path, expected_sha256: str | None = None) -> tuple[dict[str, dict[int, int]], list[int]]:
    raw = path.read_bytes()
    if expected_sha256 and sha256_bytes(raw).lower() != expected_sha256.lower():
        raise ValueError(f"symbols.txt SHA-256 mismatch for {path}")
    anchors: dict[str, dict[int, int]] = defaultdict(dict)
    func_vas: set[int] = set()
    for line in raw.decode("utf-8", errors="replace").splitlines():
        m = SYMBOL_LINE_RE.match(line)
        if not m:
            continue
        name, addr_hex, ann = m.groups()
        va = int(addr_hex, 16)
        sm = SYMBOL_SIZE_RE.search(ann)
        sz = int(sm.group(1), 16) if sm else 0
        anchors[name][va] = sz
        if "type:function" in ann:
            func_vas.add(va)
    return dict(anchors), sorted(func_vas)


def resolve_reference_extent(
    pe: PPCPEImage,
    splits: dict[str, list[tuple[str, int, int]]],
    anchors: dict[str, dict[int, int]],
    sorted_func_vas: list[int],
    unit_key: str,
    symbol: str,
    va: int,
) -> tuple[int, str]:
    """Return exact padding-free reference byte length of a function in the PE."""
    sym_sz = anchors.get(symbol, {}).get(va, 0)
    if sym_sz > 0:
        return sym_sz, "symbols.txt size"
    pdata_sz = pe.pdata_sizes.get(va, 0)
    if pdata_sz > 0:
        return pdata_sz, "PE .pdata"

    # Leaf function: bound by next symbol VA or end of owning .text split range
    text_spans = [(lo, hi) for sec, lo, hi in splits.get(unit_key, []) if sec == ".text"]
    owning = [hi for lo, hi in text_spans if lo <= va < hi]
    if not owning:
        raise ValueError(f"VA {va:#x} not inside .text split of '{unit_key}'")
    split_end = owning[0]
    idx = bisect_right(sorted_func_vas, va)
    next_va = sorted_func_vas[idx] if idx < len(sorted_func_vas) else split_end
    stop_va = min(split_end, next_va)
    span_bytes, _ = pe.read_span(".text", va, stop_va)
    leaf_sz = bounded_leaf_extent(span_bytes, 0, len(span_bytes), base_va=va)
    if leaf_sz:
        return leaf_sz, "PE bounded leaf CFG"
    if _is_mi_adjustor_thunk(span_bytes, 0, len(span_bytes), pe=pe, base_va=va):
        return 8, "PE MI adjustor thunk"
    raise ValueError(f"Cannot establish exact leaf extent for '{symbol}' @ {va:#x}")


def _resolve_intra_function_va(
    cand: COFFFunction,
    target_va: int,
    sym_def: tuple[int, int, int] | None,
    target_name: str,
) -> int | None:
    """Resolve an intra-function code label ($LN*) to its PE VA using target_va."""
    if sym_def is not None:
        lv, ls, _ = sym_def
        if ls == cand.section_index and cand.section_offset <= lv < cand.section_offset + len(cand.data):
            return (target_va + (lv - cand.section_offset)) & MASK_ADDRESS
    for lv, ls, _ in cand.sym_by_name.get(target_name, []):
        if ls == cand.section_index and cand.section_offset <= lv < cand.section_offset + len(cand.data):
            return (target_va + (lv - cand.section_offset)) & MASK_ADDRESS
    return None


def _resolve_ppc_long_branch_trampoline(pe: PPCPEImage, pe_target: int) -> int | None:
    """Resolve an Xbox 360 linker 16-byte long-branch island (lis rN; addi rN; mtctr rN; bctr)."""
    if pe.find_section_for_va(pe_target) != ".text":
        return None
    try:
        raw, zfill = pe.read_span(".text", pe_target, pe_target + 16)
    except ValueError:
        return None
    if zfill or len(raw) != 16:
        return None
    w0, w1, w2, w3 = struct.unpack(">4I", raw)
    is_r11 = (
        (w0 & 0xFFFF0000) == 0x3D600000
        and (w1 & 0xFFFF0000) == 0x396B0000
        and w2 == 0x7D6903A6
        and w3 == 0x4E800420
    )
    is_r12 = (
        (w0 & 0xFFFF0000) == 0x3D800000
        and (w1 & 0xFFFF0000) == 0x398C0000
        and w2 == 0x7D8903A6
        and w3 == 0x4E800420
    )
    if not (is_r11 or is_r12):
        return None
    return (((w0 & 0xFFFF) << 16) + signed(w1 & 0xFFFF, 16)) & MASK_ADDRESS


def _verify_unanchored_local_text_ref(
    pe: PPCPEImage,
    cand: COFFFunction,
    r_val: int,
    r_sec: int,
    cand_ptr_addend: int,
    pe_ptr_val: int,
    max_probe_len: int = 16,
) -> tuple[bool, str]:
    """Verify an unanchored local .text pointer target (e.g. static/unnamed thunk or merged ??_G dtor)."""
    if cand_ptr_addend != 0 or pe_ptr_val % 4 != 0 or r_val % 4 != 0:
        return False, f"unaligned/nonzero addend unanchored .text target ({pe_ptr_val:#x})"
    r_lsec = cand.sections[r_sec - 1]
    if r_val + 4 > len(r_lsec.data):
        return False, f"COFF .text offset {r_val:#x} out of bounds"
    # Verify non-relocated instruction words up to next symbol or max_probe_len bytes
    next_off = min(
        (v for v_list in cand.sym_by_name.values() for v, s, _ in v_list if s == r_sec and v > r_val),
        default=len(r_lsec.data),
    )
    probe_len = min(next_off - r_val, max_probe_len)
    probe_len -= probe_len % 4
    if probe_len < 4:
        return False, f"unanchored .text span too small ({probe_len}B)"
    try:
        pe_bytes, zfill = pe.read_span(".text", pe_ptr_val, pe_ptr_val + probe_len)
    except ValueError as exc:
        return False, str(exc)
    if zfill:
        return False, f"PE .text span zero-fill @ {pe_ptr_val:#x}"
    rel_offs = {roff - r_val for roff, _, _ in r_lsec.relocations if r_val <= roff < r_val + probe_len}
    compared = 0
    for off in range(0, probe_len, 4):
        if off in rel_offs:
            continue
        cw = struct.unpack_from(">I", r_lsec.data, r_val + off)[0]
        pw = struct.unpack_from(">I", pe_bytes, off)[0]
        if cw != pw:
            return False, f"unanchored .text word mismatch +{off:#x}: cand={cw:#010x} pe={pw:#010x}"
        compared += 1
    if compared == 0:
        return False, f"unanchored .text target has 0 unrelocated check words @ {pe_ptr_val:#x}"
    return True, f"unanchored .text target verified ({compared} words @ {pe_ptr_val:#x})"


def _verify_ppc_gpr_save_restore_helper(pe: PPCPEImage, target_name: str, pe_target: int) -> tuple[bool, str]:
    """Strictly verify __save/__rest (gprlr|fpr|vmx)_N (N=14..31) machine code at pe_target."""
    m = SAVE_REST_HELPER_RE.match(target_name)
    if not m:
        return False, "not a save/rest helper"
    mode, kind, reg_s = m.group(1), m.group(2), int(m.group(3))
    expected: list[int] = []
    if kind == "gprlr":
        if mode == "save":
            for r in range(reg_s, 32):
                disp = (-8 * (33 - r)) & 0xFFFF
                expected.append((62 << 26) | (r << 21) | (1 << 16) | disp)
            expected.extend([0x9181FFF8, 0x4E800020])
        else:
            for r in range(reg_s, 32):
                disp = (-8 * (33 - r)) & 0xFFFF
                expected.append((58 << 26) | (r << 21) | (1 << 16) | disp)
            expected.extend([0x8181FFF8, 0x7D8803A6, 0x4E800020])
    elif kind == "fpr":
        op = 54 if mode == "save" else 50  # stfd / lfd
        for r in range(reg_s, 32):
            disp = (-8 * (32 - r)) & 0xFFFF
            expected.append((op << 26) | (r << 21) | (12 << 16) | disp)
        expected.append(0x4E800020)
    elif kind == "vmx":
        xop = 231 if mode == "save" else 103  # stvx / lvx
        for v in range(reg_s, 32):
            disp = (-16 * (32 - v)) & 0xFFFF
            expected.append(0x39600000 | disp)  # li r11, -16*(32-v)
            expected.append((31 << 26) | (v << 21) | (11 << 16) | (12 << 11) | (xop << 1))
        expected.append(0x4E800020)
    else:
        return False, f"unsupported save/rest helper kind '{kind}'"
    try:
        pe_bytes, zfill = pe.read_span(".text", pe_target, pe_target + len(expected) * 4)
    except ValueError as exc:
        return False, str(exc)
    if zfill:
        return False, "CRT helper span contains zero-fill"
    actual = list(struct.unpack(f">{len(expected)}I", pe_bytes))
    if actual == expected:
        return True, f"CRT {target_name} exact {len(expected)}-word match @ {pe_target:#x}"
    return False, f"CRT {target_name} codegen mismatch @ {pe_target:#x}"


def _verify_intra_text_table_payload(
    pe: PPCPEImage,
    cand: COFFFunction,
    target_name: str,
    cand_addend: int,
    pe_eff: int,
    target_va: int,
    sym_def: tuple[int, int, int] | None,
) -> tuple[bool, str]:
    """Verify an intra-function .text switch jump table referenced by REFHI/REFLO."""
    intra_va = _resolve_intra_function_va(cand, target_va, sym_def, target_name)
    if intra_va is None:
        return False, f"no intra-function .text definition for '{target_name}'"
    expected_pe_va = (intra_va + signed(cand_addend, 32)) & MASK_ADDRESS
    if pe_eff != expected_pe_va:
        return False, f"intra-text base mismatch cand={expected_pe_va:#x} vs pe={pe_eff:#x}"

    tbl_rel_off = (intra_va - target_va) + signed(cand_addend, 32)
    if tbl_rel_off < 0 or tbl_rel_off >= len(cand.data) or tbl_rel_off % 4 != 0:
        return False, f"intra-text table offset {tbl_rel_off:#x} out of bounds"

    # Collect contiguous ADDR32 entries belonging to this switch jump table
    entry_offs: list[int] = []
    probe = tbl_rel_off
    while probe + 4 <= len(cand.data):
        rel = cand.relocations.get(probe)
        if not rel or rel[0] != REL_ADDR32:
            break
        entry_offs.append(probe)
        probe += 4

    if not entry_offs:
        return False, f"no ADDR32 jump-table entries at +{tbl_rel_off:#x} for '{target_name}'"

    tbl_len = len(entry_offs) * 4
    pe_sec = pe.find_section_for_va(pe_eff)
    if pe_sec != ".text":
        return False, f"intra-text jump table pe_eff={pe_eff:#x} outside .text"
    pe_tbl_bytes, zfill = pe.read_span(".text", pe_eff, pe_eff + tbl_len)
    if zfill:
        return False, f"PE jump table contains zero-fill @ {pe_eff:#x}"

    for idx, e_off in enumerate(entry_offs):
        _, case_name, _ = cand.relocations[e_off]
        case_def = cand.reloc_sym_defs.get(e_off) if cand.reloc_sym_defs else None
        case_va = _resolve_intra_function_va(cand, target_va, case_def, case_name)
        if case_va is None:
            return False, f"jump-table entry +{e_off:#x} '{case_name}' not intra-function"
        cand_word = struct.unpack_from(">I", cand.data, e_off)[0]
        pe_word = struct.unpack_from(">I", pe_tbl_bytes, idx * 4)[0]
        if ((case_va + signed(cand_word, 32)) & MASK_ADDRESS) != pe_word:
            return False, (
                f"jump-table entry +{e_off:#x} '{case_name}' mismatch "
                f"(cand_va={case_va:#x} != pe={pe_word:#x})"
            )
    return True, f"intra-.text jump table verified ({len(entry_offs)} entries @ {pe_eff:#x})"


def _verify_local_coff_payload(
    pe: PPCPEImage,
    cand: COFFFunction,
    anchors: dict[str, dict[int, int]],
    target_name: str,
    cand_addend: int,
    pe_eff: int,
    unit_data_spans: list[tuple[int, int]],
    has_unit_data_split: bool,
    cand_sym_def: tuple[int, int, int] | None = None,
    seen: frozenset[tuple[str, int, int]] = frozenset(),
    anon_c2t: dict[str, str] | None = None,
) -> tuple[bool, str]:
    """Verify a local COFF data/string/float/bss symbol (with nested relocs) against PE bytes."""
    state_key = (target_name, cand_addend, pe_eff)
    if state_key in seen:
        return True, f"recursive local ref {target_name} ({pe_eff:#x})"

    if cand_sym_def is not None and cand_sym_def[1] > 0:
        lv, ls = cand_sym_def[0], cand_sym_def[1]
    else:
        local_defs = [(v, s) for (v, s, _) in cand.sym_by_name.get(target_name, []) if s > 0]
        if not local_defs:
            return False, f"no local COFF definition for '{target_name}'"
        lv, ls = local_defs[0]

    lsec = cand.sections[ls - 1]
    pe_sec = pe.find_section_for_va(pe_eff)
    if pe_sec is None:
        return False, f"pe_eff={pe_eff:#x} outside all PE sections"

    # Uninitialized BSS / zero-data local static
    if not lsec.data:
        tmap = _lookup_anchor(anchors, target_name, anon_c2t)
        if tmap:
            if any(((tv + signed(cand_addend, 32)) & MASK_ADDRESS) == pe_eff for tv in tmap):
                return True, f"local bss anchor verified ({pe_eff:#x})"
            return False, f"local bss '{target_name}' pe_eff={pe_eff:#x} outside anchor"
        if any(lo <= pe_eff < hi for lo, hi in unit_data_spans):
            return True, f"local bss in TU .data ({pe_eff:#x})"
        pe_base, _, pe_raw_size, _ = pe.sections[pe_sec]
        if not has_unit_data_split and pe_sec in (".data", ".bss") and pe_eff >= pe_base + pe_raw_size:
            return True, f"local bss in PE uninitialized {pe_sec} ({pe_eff:#x})"
        return False, f"local bss '{target_name}' pe_eff={pe_eff:#x} outside TU .data spans"

    src_off = lv + signed(cand_addend, 32)
    if not (0 <= src_off < len(lsec.data)):
        return False, f"local offset {src_off} out of bounds for '{target_name}'"

    # Determine exact payload slice to verify:
    # - Float/double constant (__real@): 4 or 8 bytes
    # - String literal (??_C@): up to NUL terminator
    # - Otherwise: up to next COFF symbol in same section (capped at 64B)
    rem = lsec.data[src_off:]
    if target_name.startswith("__real@"):
        check_len = 8 if len(target_name) > len("__real@") + 8 else 4
        check_len = min(check_len, len(rem))
    elif target_name.startswith("??_C@"):
        nul = rem.find(b"\0")
        check_len = (nul + 1) if nul >= 0 else min(len(rem), 64)
    else:
        next_sym_off = min(
            (v for v_list in cand.sym_by_name.values() for v, s, _ in v_list if s == ls and v > src_off),
            default=len(lsec.data),
        )
        check_len = min(next_sym_off - src_off, len(rem), 64)

    if check_len <= 0:
        return False, f"empty local payload for '{target_name}'"
    pe_base, pe_vsize, _, _ = pe.sections[pe_sec]
    if pe_eff + check_len > pe_base + pe_vsize:
        return False, f"pe payload overrun at {pe_eff:#x}"
    pe_payload, _ = pe.read_span(pe_sec, pe_eff, pe_eff + check_len)

    # Collect relocations inside this COFF slice
    slice_relocs = [
        (roff, rsym_idx, rkind)
        for roff, rsym_idx, rkind in lsec.relocations
        if src_off <= roff < src_off + check_len
    ]
    if not slice_relocs:
        if pe_payload == rem[:check_len]:
            return True, f"local {lsec.name} payload verified ({check_len}B @ {pe_eff:#x})"
        # Narrow XDK/VC system-header __FILE__ path normalization (never loosens game .cpp/.h paths).
        if lsec.name == ".rdata" or lsec.name.startswith(".rdata$"):
            cand_rel = _xdk_system_include_rel(rem)
            if cand_rel is not None and pe.find_section_for_va(pe_eff) == ".rdata":
                rd_base, rd_vsize, _, _ = pe.sections[".rdata"]
                rd_end = min(rd_base + rd_vsize, pe_eff + 512)
                pe_tail, pe_zf = pe.read_span(".rdata", pe_eff, rd_end)
                if not pe_zf and _xdk_system_include_rel(pe_tail) == cand_rel:
                    return True, f"local XDK system header __FILE__ verified ({cand_rel} @ {pe_eff:#x})"
        return False, f"local {lsec.name} payload MISMATCH @ {pe_eff:#x} (cand={rem[:min(check_len,16)].hex()} pe={pe_payload[:min(check_len,16)].hex()})"

    # Verify relocated words and byte-exact non-relocated bytes inside .data/.rdata object
    next_seen = seen | {state_key}
    rel_covered = [False] * check_len
    rel_verified_cnt = 0
    for roff, rsym_idx, rkind in slice_relocs:
        rel_local_off = roff - src_off
        if rkind != REL_ADDR32 or rel_local_off % 4 != 0 or rel_local_off + 4 > check_len:
            return False, (
                f"unsupported/misaligned reloc type {rkind:#x} at +{rel_local_off:#x} "
                f"in local {lsec.name} '{target_name}'"
            )
        if not cand.symbols or rsym_idx not in cand.symbols:
            return False, f"missing symbol index {rsym_idx} for local {lsec.name} reloc"
        r_name, r_val, r_sec, _ = cand.symbols[rsym_idx]
        cand_ptr_addend = struct.unpack_from(">I", lsec.data, roff)[0]
        pe_ptr_val = struct.unpack_from(">I", pe_payload, rel_local_off)[0]
        rtmap = _lookup_anchor(anchors, r_name, anon_c2t)
        anchor_ok = any(((tv + signed(cand_ptr_addend, 32)) & MASK_ADDRESS) == pe_ptr_val for tv in rtmap)

        if r_sec > 0:
            if rtmap and not anchor_ok:
                return False, (
                    f"local {lsec.name} reloc +{rel_local_off:#x} '{r_name}' "
                    f"MISMATCH (pe={pe_ptr_val:#x})"
                )
            r_lsec = cand.sections[r_sec - 1]
            if (r_lsec.characteristics & 0x00000020) or r_lsec.name == ".text" or r_lsec.name.startswith(".text$"):
                if pe.find_section_for_va(pe_ptr_val) != ".text":
                    return False, (
                        f"local {lsec.name} reloc +{rel_local_off:#x} '{r_name}' "
                        f"MISMATCH (pe={pe_ptr_val:#x} not in .text)"
                    )
                if not rtmap:
                    ok_txt, msg_txt = _verify_unanchored_local_text_ref(
                        pe, cand, r_val, r_sec, cand_ptr_addend, pe_ptr_val
                    )
                    if not ok_txt:
                        return False, (
                            f"local {lsec.name} nested reloc +{rel_local_off:#x} '{r_name}' "
                            f"MISMATCH ({msg_txt})"
                        )
            else:
                ok_nested, msg_nested = _verify_local_coff_payload(
                    pe,
                    cand,
                    anchors,
                    r_name,
                    cand_ptr_addend,
                    pe_ptr_val,
                    unit_data_spans,
                    has_unit_data_split,
                    cand_sym_def=(r_val, r_sec, 0),
                    seen=next_seen,
                    anon_c2t=anon_c2t,
                )
                if not ok_nested:
                    return False, (
                        f"local {lsec.name} nested reloc +{rel_local_off:#x} '{r_name}' "
                        f"MISMATCH ({msg_nested})"
                    )
        elif not anchor_ok:
            # Resolve COFF weak-external alias (scl=105, e.g. ??_E -> ??_G scalar deleting destructor)
            weak_ok = False
            weak_detail = ""
            if cand.weak_aliases and rsym_idx in cand.weak_aliases:
                cur_idx = rsym_idx
                seen_weak: set[int] = set()
                while cur_idx in cand.weak_aliases and cur_idx not in seen_weak:
                    seen_weak.add(cur_idx)
                    cur_idx = cand.weak_aliases[cur_idx]
                if cand.symbols and cur_idx in cand.symbols:
                    a_name, a_val, a_sec, _ = cand.symbols[cur_idx]
                    atmap = _lookup_anchor(anchors, a_name, anon_c2t)
                    if any(((tv + signed(cand_ptr_addend, 32)) & MASK_ADDRESS) == pe_ptr_val for tv in atmap):
                        weak_ok = True
                    else:
                        # Follow duplicate defined symbol sharing exact alias name (e.g. COMDAT ??_G in sec>0)
                        local_txt_defs = [
                            (dv, ds)
                            for dv, ds, dk in cand.sym_by_name.get(a_name, [])
                            if ds > 0
                            and (
                                (cand.sections[ds - 1].characteristics & 0x00000020)
                                or cand.sections[ds - 1].name == ".text"
                                or cand.sections[ds - 1].name.startswith(".text$")
                            )
                        ]
                        if a_sec > 0 and (a_val, a_sec) not in local_txt_defs:
                            al_sec = cand.sections[a_sec - 1]
                            if (al_sec.characteristics & 0x00000020) or al_sec.name == ".text" or al_sec.name.startswith(".text$"):
                                local_txt_defs.insert(0, (a_val, a_sec))
                        if local_txt_defs and pe.find_section_for_va(pe_ptr_val) == ".text" and not atmap:
                            dv, ds = local_txt_defs[0]
                            ok_wk, msg_wk = _verify_unanchored_local_text_ref(
                                pe, cand, dv, ds, cand_ptr_addend, pe_ptr_val, max_probe_len=256
                            )
                            if ok_wk:
                                weak_ok = True
                            else:
                                weak_detail = f" (weak alias '{a_name}': {msg_wk})"
                        elif atmap:
                            weak_detail = f" (weak alias '{a_name}' anchor mismatch)"
                        else:
                            weak_detail = f" (weak alias '{a_name}' unanchored with no local .text def)"
            if not weak_ok:
                return False, (
                    f"local {lsec.name} reloc +{rel_local_off:#x} '{r_name}' "
                    f"MISMATCH (pe={pe_ptr_val:#x}){weak_detail}"
                )

        for k in range(4):
            rel_covered[rel_local_off + k] = True
        rel_verified_cnt += 1

    for i in range(check_len):
        if not rel_covered[i] and rem[i] != pe_payload[i]:
            return False, (
                f"local {lsec.name} byte MISMATCH at +{i:#x} @ {pe_eff:#x} "
                f"(cand={rem[:min(check_len,16)].hex()} pe={pe_payload[:min(check_len,16)].hex()})"
            )
    return True, f"local {lsec.name} payload+relocs verified ({check_len}B, {rel_verified_cnt} ptrs @ {pe_eff:#x})"


def _verify_rel24_weak_alias(
    pe: PPCPEImage,
    splits: dict[str, list[tuple[str, int, int]]],
    anchors: dict[str, dict[int, int]],
    sorted_func_vas: list[int],
    unit_key: str,
    coff_bytes: bytes,
    cand: COFFFunction,
    target_name: str,
    addend: int,
    pe_target: int,
    seen_weak: frozenset[tuple[str, int]],
    anon_c2t: dict[str, str] | None = None,
    anon_t2c: dict[str, str] | None = None,
) -> tuple[bool, str]:
    """Strictly follow COFF weak-external REL24 alias (e.g. ??_E -> ??_G) and verify target byte-exact."""
    if not cand.weak_aliases or not cand.symbols:
        return False, ""
    weak_idxs = [
        idx
        for idx in cand.weak_aliases
        if idx in cand.symbols and cand.symbols[idx][0] == target_name
    ]
    if not weak_idxs:
        return False, ""
    # Resolve unique alias target symbol name across weak chain(s)
    alias_names: set[str] = set()
    for start_idx in weak_idxs:
        cur_idx = start_idx
        visited: set[int] = set()
        while cur_idx in cand.weak_aliases and cur_idx not in visited:
            visited.add(cur_idx)
            cur_idx = cand.weak_aliases[cur_idx]
        if cur_idx in cand.symbols:
            alias_names.add(cand.symbols[cur_idx][0])
    if len(alias_names) != 1:
        return False, f"ambiguous weak alias for '{target_name}': {sorted(alias_names)}"
    a_name = next(iter(alias_names))
    atmap = _lookup_anchor(anchors, a_name, anon_c2t)
    if atmap:
        if any(((tv + addend) & MASK_ADDRESS) == pe_target for tv in atmap):
            return True, f"weak alias '{a_name}' anchor verified"
        return False, f"weak alias '{a_name}' anchor mismatch"
    if addend != 0 or pe.find_section_for_va(pe_target) != ".text":
        return False, f"weak alias '{a_name}' unanchored with invalid target/addend ({pe_target:#x}, +{addend:#x})"
    state_key = (a_name, pe_target)
    if state_key in seen_weak:
        return False, f"cyclic weak alias '{a_name}' @ {pe_target:#x}"
    local_defs = [
        (dv, ds)
        for dv, ds, dk in cand.sym_by_name.get(a_name, [])
        if ds > 0 and dk == 0x20
    ]
    if not local_defs:
        return False, f"weak alias '{a_name}' unanchored with no local .text def"
    temp_anchors = dict(anchors)
    temp_anchors[a_name] = {pe_target: 0}
    res = verify_function(
        pe, splits, temp_anchors, sorted_func_vas,
        unit_key, coff_bytes, a_name, pe_target,
        _seen_weak=seen_weak | {state_key},
        _anon_c2t=anon_c2t,
        _anon_t2c=anon_t2c,
    )
    if res["match_status"] == "BYTE_MATCH":
        return True, f"weak alias '{a_name}' verified byte-exact @ {pe_target:#x}"
    return False, f"weak alias '{a_name}' failed {res['match_status']}: {res['reason']}"


def verify_function(
    pe: PPCPEImage,
    splits: dict[str, list[tuple[str, int, int]]],
    anchors: dict[str, dict[int, int]],
    sorted_func_vas: list[int],
    unit_key: str,
    coff_bytes: bytes,
    symbol: str,
    target_va: int,
    near_match_threshold_pct: float = 90.0,
    _seen_weak: frozenset[tuple[str, int]] = frozenset(),
    _anon_c2t: dict[str, str] | None = None,
    _anon_t2c: dict[str, str] | None = None,
) -> dict[str, Any]:
    """Strict relocation-aware verification of one compiled COFF function vs. PE."""
    unit_spans = splits.get(unit_key, [])
    text_spans = [(lo, hi) for sec, lo, hi in unit_spans if sec == ".text"]
    data_spans = [(lo, hi) for sec, lo, hi in unit_spans if sec in (".data", ".rdata", ".bss")]
    pe_data_sec = pe.sections.get(".data")
    pe_data_raw_end = (pe_data_sec[0] + pe_data_sec[2]) if pe_data_sec else 0
    has_unit_data_split = any(
        sec == ".bss" or (sec == ".data" and (pe_data_raw_end == 0 or hi > pe_data_raw_end))
        for sec, _, hi in unit_spans
    )

    # Gate 1: Strict TU ownership (reject unowned header COMDATs!)
    if not any(lo <= target_va < hi for lo, hi in text_spans):
        return {
            "symbol": symbol,
            "rva": f"0x{target_va:08X}",
            "match_status": "UNOWNED_COMDAT",
            "byte_match": False,
            "size_bytes": 0,
            "compiled_bytes": 0,
            "match_pct": 0.0,
            "relocations_verified": 0,
            "body_hash": None,
            "reason": f"Target VA 0x{target_va:08X} is outside '{unit_key}' .text split ranges",
        }

    ref_size, ref_extent_src = resolve_reference_extent(
        pe, splits, anchors, sorted_func_vas, unit_key, symbol, target_va
    )
    pe_bytes, zfill = pe.read_span(".text", target_va, target_va + ref_size)
    if zfill:
        return {
            "symbol": symbol,
            "rva": f"0x{target_va:08X}",
            "match_status": "UNMATCHED",
            "byte_match": False,
            "size_bytes": ref_size,
            "compiled_bytes": 0,
            "match_pct": 0.0,
            "relocations_verified": 0,
            "body_hash": None,
            "reason": "PE span contains zero-fill",
        }

    # Build strict fail-closed per-TU ?A0x anonymous-namespace 1-to-1 bijection
    _, raw_syms_all, _ = read_coff(coff_bytes)
    all_tu_spans = [(lo, hi) for sec, lo, hi in unit_spans if sec in (".text", ".rdata", ".data", ".bss", ".tls")]
    if _anon_c2t is None or _anon_t2c is None:
        anon_c2t, anon_t2c, anon_err = _build_tu_anon_ns_bijection(raw_syms_all, all_tu_spans, anchors)
    else:
        anon_c2t, anon_t2c, anon_err = _anon_c2t, _anon_t2c, None
    if anon_err and "?A0x" in symbol:
        return {
            "symbol": symbol,
            "rva": f"0x{target_va:08X}",
            "match_status": "UNMATCHED",
            "byte_match": False,
            "size_bytes": ref_size,
            "compiled_bytes": 0,
            "match_pct": 0.0,
            "relocations_verified": 0,
            "body_hash": None,
            "reason": f"Anonymous-namespace bijection failed: {anon_err}",
        }

    # Resolve linker-renamed ICF scalar deleting destructor symbols (`merged_<VA>`)
    # strictly against an unanchored local `??_G` COFF definition whose bytes & relocs
    # match the PE target at `target_va` 100.0% exactly.
    if re.fullmatch(r"merged_[0-9A-Fa-f]{8}", symbol) and int(symbol[7:], 16) == target_va:
        raw_syms = raw_syms_all
        if not any(nm == symbol and s > 0 and k == 0x20 for _, (nm, _, s, k) in raw_syms.items()):
            g_cands = sorted(set(
                nm for _, (nm, _, s, k) in raw_syms.items()
                if s > 0 and k == 0x20 and nm.startswith("??_G") and not _lookup_anchor(anchors, nm, anon_c2t)
            ))
            exact_hits = []
            for g_sym in g_cands:
                # Re-run strict verification with temporary anchor bound solely to target_va
                temp_anchors = dict(anchors)
                temp_anchors[g_sym] = {target_va: 0}
                g_res = verify_function(
                    pe, splits, temp_anchors, sorted_func_vas,
                    unit_key, coff_bytes, g_sym, target_va,
                    near_match_threshold_pct=near_match_threshold_pct,
                    _anon_c2t=anon_c2t,
                    _anon_t2c=anon_t2c,
                )
                if g_res["match_status"] == "BYTE_MATCH":
                    exact_hits.append(g_res)
            if exact_hits and len({h["body_hash"] for h in exact_hits}) == 1:
                best = dict(exact_hits[0])
                best["symbol"] = symbol
                best["reason"] = f"{best['reason']} [via {exact_hits[0]['symbol']}]"
                return best

    try:
        cand = extract_coff_function(coff_bytes, symbol, anon_t2c=anon_t2c)
    except Exception as exc:
        return {
            "symbol": symbol,
            "rva": f"0x{target_va:08X}",
            "match_status": "UNMATCHED",
            "byte_match": False,
            "size_bytes": ref_size,
            "compiled_bytes": 0,
            "match_pct": 0.0,
            "relocations_verified": 0,
            "body_hash": None,
            "reason": f"COFF extract failed: {exc}",
        }

    pe_words = list(struct.unpack(f">{ref_size // 4}I", pe_bytes))
    cand_words = list(struct.unpack(f">{len(cand.data) // 4}I", cand.data))
    shared_words = min(len(pe_words), len(cand_words))
    max_words = max(len(pe_words), len(cand_words))

    resolved_cand = list(cand_words)
    masks: dict[int, int] = {}
    handled: set[int] = set()
    reloc_verified = 0
    reloc_issues: list[str] = []

    for off in sorted(cand.relocations.keys()):
        if off in handled:
            continue
        wi = off // 4
        if wi >= shared_words:
            reloc_issues.append(f"+{off:#x}: relocation beyond shared extent")
            handled.add(off)
            continue
        kind, target_name, pair = cand.relocations[off]
        sym_def = cand.reloc_sym_defs.get(off) if cand.reloc_sym_defs else None
        cw = cand_words[wi]
        pw = pe_words[wi]
        tmap = _lookup_anchor(anchors, target_name, anon_c2t)

        if kind == REL_REL24:
            if (cw >> 26) != 18 or (cw & ~MASK_DISPLACEMENT) != (pw & ~MASK_DISPLACEMENT):
                reloc_issues.append(f"+{off:#x}: REL24 opcode mismatch {cw:#010x} vs {pw:#010x}")
                handled.add(off)
                continue
            cand_disp = signed(cw & MASK_DISPLACEMENT, 26)
            addend = (cand_disp + cand.section_offset + off) & MASK_ADDRESS
            pe_disp = signed(pw & MASK_DISPLACEMENT, 26)
            pe_target = (target_va + off + pe_disp) & MASK_ADDRESS
            anchor_ok = any(((tv + addend) & MASK_ADDRESS) == pe_target for tv in tmap)
            helper_ok = False
            helper_msg = ""
            if not anchor_ok and addend == 0 and SAVE_REST_HELPER_RE.match(target_name):
                helper_ok, helper_msg = _verify_ppc_gpr_save_restore_helper(pe, target_name, pe_target)
            if not (anchor_ok or helper_ok):
                tramp_target = _resolve_ppc_long_branch_trampoline(pe, pe_target)
                if tramp_target is not None:
                    anchor_ok = any(((tv + addend) & MASK_ADDRESS) == tramp_target for tv in tmap)
                    if not anchor_ok and addend == 0 and SAVE_REST_HELPER_RE.match(target_name):
                        helper_ok, helper_msg = _verify_ppc_gpr_save_restore_helper(pe, target_name, tramp_target)
                if not (anchor_ok or helper_ok):
                    weak_ok, weak_msg = _verify_rel24_weak_alias(
                        pe, splits, anchors, sorted_func_vas, unit_key, coff_bytes,
                        cand, target_name, addend, pe_target, _seen_weak,
                        anon_c2t=anon_c2t, anon_t2c=anon_t2c,
                    )
                    if not weak_ok and tramp_target is not None:
                        weak_ok, weak_msg = _verify_rel24_weak_alias(
                            pe, splits, anchors, sorted_func_vas, unit_key, coff_bytes,
                            cand, target_name, addend, tramp_target, _seen_weak,
                            anon_c2t=anon_c2t, anon_t2c=anon_t2c,
                        )
                    if weak_ok:
                        helper_ok = True
                        helper_msg = weak_msg
                    elif weak_msg:
                        helper_msg = weak_msg
            if anchor_ok or helper_ok:
                resolved_cand[wi] = pw
                masks[wi] = MASK_DISPLACEMENT
                reloc_verified += 1
            else:
                detail = f" ({helper_msg})" if helper_msg else ""
                reloc_issues.append(
                    f"+{off:#x}: REL24 target '{target_name}' mismatch (PE target={pe_target:#x}){detail}"
                )
            handled.add(off)

        elif kind == REL_REFHI:
            low_off = None
            for probe in range(off + 4, min(len(cand.data), off + 36), 4):
                r2 = cand.relocations.get(probe)
                if r2 and r2[0] == REL_REFLO and r2[1] == target_name:
                    low_off = probe
                    break
            if low_off is None or (low_off // 4) >= shared_words:
                reloc_issues.append(f"+{off:#x}: REFHI '{target_name}' missing matching REFLO")
                handled.add(off)
                continue
            lwi = low_off // 4
            lcw = cand_words[lwi]
            lpw = pe_words[lwi]
            if (cw & ~MASK_IMMEDIATE) != (pw & ~MASK_IMMEDIATE) or (lcw & ~MASK_IMMEDIATE) != (lpw & ~MASK_IMMEDIATE):
                reloc_issues.append(f"+{off:#x}/+{low_off:#x}: REFHI/REFLO opcode or register mismatch")
                handled.add(off)
                handled.add(low_off)
                continue
            hi_imm = cw & MASK_IMMEDIATE
            lo_imm = lcw & MASK_IMMEDIATE
            cand_addend = (
                (((hi_imm << 16) + signed(lo_imm, 16)) & MASK_ADDRESS)
                if pair is None
                else (((hi_imm << 16) + pair) & MASK_ADDRESS)
            )
            pe_eff = (((pw & MASK_IMMEDIATE) << 16) + signed(lpw & MASK_IMMEDIATE, 16)) & MASK_ADDRESS

            has_local_def = (
                (sym_def is not None and sym_def[1] > 0)
                or any(s > 0 for (_, s, _) in cand.sym_by_name.get(target_name, []))
            )
            anchor_ok = any(((tv + cand_addend) & MASK_ADDRESS) == pe_eff for tv in tmap)
            if not anchor_ok and not tmap and target_name == "__ImageBase":
                anchor_ok = ((pe.image_base + cand_addend) & MASK_ADDRESS) == pe_eff
            intra_va = _resolve_intra_function_va(cand, target_va, sym_def, target_name)

            if intra_va is not None:
                ok_tbl, tbl_msg = _verify_intra_text_table_payload(
                    pe, cand, target_name, cand_addend, pe_eff, target_va, sym_def
                )
                if ok_tbl:
                    resolved_cand[wi] = pw
                    resolved_cand[lwi] = lpw
                    masks[wi] = MASK_IMMEDIATE
                    masks[lwi] = MASK_IMMEDIATE
                    reloc_verified += 2
                else:
                    reloc_issues.append(f"+{off:#x}: REFHI/REFLO '{target_name}' failed ({tbl_msg})")
            elif anchor_ok and pe.find_section_for_va(pe_eff) == ".text":
                resolved_cand[wi] = pw
                resolved_cand[lwi] = lpw
                masks[wi] = MASK_IMMEDIATE
                masks[lwi] = MASK_IMMEDIATE
                reloc_verified += 2
            elif has_local_def:
                ok_loc, loc_msg = _verify_local_coff_payload(
                    pe, cand, anchors, target_name, cand_addend, pe_eff,
                    data_spans, has_unit_data_split, cand_sym_def=sym_def,
                    anon_c2t=anon_c2t,
                )
                is_dup_real = target_name.startswith("__real@") and pe.find_section_for_va(pe_eff) == ".rdata"
                if ok_loc and (not tmap or anchor_ok or is_dup_real):
                    resolved_cand[wi] = pw
                    resolved_cand[lwi] = lpw
                    masks[wi] = MASK_IMMEDIATE
                    masks[lwi] = MASK_IMMEDIATE
                    reloc_verified += 2
                else:
                    reloc_issues.append(f"+{off:#x}: REFHI/REFLO '{target_name}' failed ({loc_msg})")
            elif anchor_ok:
                resolved_cand[wi] = pw
                resolved_cand[lwi] = lpw
                masks[wi] = MASK_IMMEDIATE
                masks[lwi] = MASK_IMMEDIATE
                reloc_verified += 2
            else:
                reloc_issues.append(
                    f"+{off:#x}: REFHI/REFLO '{target_name}' target mismatch (pe_eff={pe_eff:#x})"
                )
            handled.add(off)
            handled.add(low_off)

        elif kind == REL_ADDR32:
            intra_va = _resolve_intra_function_va(cand, target_va, sym_def, target_name)
            if intra_va is not None:
                if ((intra_va + signed(cw, 32)) & MASK_ADDRESS) == pw:
                    resolved_cand[wi] = pw
                    masks[wi] = MASK_ADDRESS
                    reloc_verified += 1
                else:
                    reloc_issues.append(
                        f"+{off:#x}: ADDR32 intra-func '{target_name}' mismatch (cand_va={intra_va:#x} != PE={pw:#x})"
                    )
            elif any(((tv + signed(cw, 32)) & MASK_ADDRESS) == pw for tv in tmap):
                resolved_cand[wi] = pw
                masks[wi] = MASK_ADDRESS
                reloc_verified += 1
            elif not tmap and target_name == "__ImageBase" and ((pe.image_base + signed(cw, 32)) & MASK_ADDRESS) == pw:
                resolved_cand[wi] = pw
                masks[wi] = MASK_ADDRESS
                reloc_verified += 1
            else:
                reloc_issues.append(f"+{off:#x}: ADDR32 '{target_name}' mismatch (PE={pw:#x})")
            handled.add(off)

        elif kind == REL_SECRELLO:
            if ".tls" not in pe.sections:
                reloc_issues.append(f"+{off:#x}: SECRELLO '{target_name}' failed (PE has no .tls section)")
                handled.add(off)
                continue
            if (cw & ~MASK_IMMEDIATE) != (pw & ~MASK_IMMEDIATE):
                reloc_issues.append(f"+{off:#x}: SECRELLO '{target_name}' opcode/register mismatch {cw:#010x} vs {pw:#010x}")
                handled.add(off)
                continue
            tls_base, tls_vsize, tls_raw_size, _ = pe.sections[".tls"]
            cand_tls_addend = signed(cw & MASK_IMMEDIATE, 16)
            pe_tls_off = signed(pw & MASK_IMMEDIATE, 16)
            tls_ok = any(
                tls_base <= (tv + cand_tls_addend) < tls_base + tls_vsize
                and ((tv - tls_base + cand_tls_addend) & MASK_ADDRESS) == pe_tls_off
                for tv in tmap
            )
            if not tls_ok and not tmap and sym_def is not None and sym_def[1] > 0:
                sval, ssec, _ = sym_def
                tsec = cand.sections[ssec - 1]
                if (tsec.name == ".tls" or tsec.name.startswith(".tls$")) and 0 <= pe_tls_off < tls_vsize:
                    toff = sval + cand_tls_addend
                    if 0 <= toff <= len(tsec.data):
                        t_bytes = tsec.data[toff : toff + 4]
                        if pe_tls_off + len(t_bytes) <= tls_raw_size:
                            pe_tbytes, pe_tzf = pe.read_span(".tls", tls_base + pe_tls_off, tls_base + pe_tls_off + len(t_bytes))
                            tls_ok = (not pe_tzf) and (pe_tbytes == t_bytes)
                        else:
                            tls_ok = all(b == 0 for b in t_bytes)
            if tls_ok:
                resolved_cand[wi] = pw
                masks[wi] = MASK_IMMEDIATE
                reloc_verified += 1
            else:
                reloc_issues.append(
                    f"+{off:#x}: SECRELLO '{target_name}' mismatch (pe_tls_off={pe_tls_off:#x})"
                )
            handled.add(off)

        else:
            reloc_issues.append(f"+{off:#x}: unsupported/unpaired relocation type {kind:#x} for '{target_name}'")
            handled.add(off)

    matched_words = sum(1 for i in range(shared_words) if resolved_cand[i] == pe_words[i])
    match_pct = round(100.0 * matched_words / max_words, 2) if max_words else 0.0

    # Hash relocation-masked reference instruction words for truthful unique_bodies dedup
    masked_bytes = b"".join(
        struct.pack(">I", pe_words[i] & ~masks.get(i, 0)) for i in range(len(pe_words))
    )
    body_hash = sha256_bytes(masked_bytes)[:16]

    first_diff = None
    for i in range(shared_words):
        if resolved_cand[i] != pe_words[i]:
            first_diff = {
                "offset": f"0x{i * 4:x}",
                "pe_word": f"0x{pe_words[i]:08X}",
                "cand_word": f"0x{resolved_cand[i]:08X}",
            }
            break

    is_exact = (
        len(cand.data) == ref_size
        and matched_words == max_words
        and not reloc_issues
    )
    if is_exact:
        status = "BYTE_MATCH"
        reason = f"Exact {ref_size}B match ({reloc_verified} reloc sites verified)"
        if anon_c2t and "?A0x" in symbol:
            c_h, t_h = next(iter(anon_c2t.items()))
            if c_h.lower() != t_h.lower():
                reason += f" [?A0x {c_h}->{t_h}]"
    elif match_pct >= near_match_threshold_pct and not reloc_issues:
        status = "NEAR_MATCH"
        reason = f"{matched_words}/{max_words} words ({match_pct:.1f}%), cand={len(cand.data)}B vs ref={ref_size}B"
    else:
        status = "UNMATCHED"
        parts = []
        if len(cand.data) != ref_size:
            parts.append(f"size {len(cand.data)}B != {ref_size}B")
        if reloc_issues:
            parts.append("; ".join(reloc_issues[:2]))
        if first_diff:
            parts.append(
                f"first diff @{first_diff['offset']}: cand={first_diff['cand_word']} vs pe={first_diff['pe_word']}"
            )
        reason = " | ".join(parts) or f"{matched_words}/{max_words} words ({match_pct:.1f}%)"

    return {
        "symbol": symbol,
        "rva": f"0x{target_va:08X}",
        "match_status": status,
        "byte_match": is_exact,
        "size_bytes": ref_size,
        "compiled_bytes": len(cand.data),
        "match_pct": match_pct,
        "relocations_verified": reloc_verified,
        "relocation_issues": reloc_issues,
        "ref_extent_evidence": ref_extent_src,
        "cand_extent_evidence": cand.extent_evidence,
        "first_diff": first_diff,
        "body_hash": body_hash if is_exact else None,
        "reason": reason,
    }
