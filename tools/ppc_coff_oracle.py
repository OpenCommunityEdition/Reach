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
    7, 8, 10, 11, 12, 13, 14, 15,  # mulli, subfic, cmpli, cmpi, addic, addic., addi, addis
    20, 21, 23, 24, 25, 26, 27, 28, 29,  # rlwimi, rlwinm, rlwnm, ori, oris, xori, xoris, andi., andis.
    30,  # rld* (64-bit rotate)
    32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45,  # integer loads/stores
    48, 49, 50, 51, 52, 53, 54, 55,  # FP loads/stores
    58, 59, 62, 63,  # ld/lwa, single FP, std, double FP
}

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


def bounded_leaf_extent(
    buf: bytes,
    start: int,
    stop: int,
    reloc_kinds_by_off: dict[int, set[int]] | None = None,
) -> int | None:
    """Compute exact byte extent of a PPC leaf function (up to blr, excluding padding)."""
    if start % 4 != 0 or stop <= start:
        return None
    stop = min(stop, len(buf))
    reloc_kinds_by_off = reloc_kinds_by_off or {}
    pending = [start]
    seen: set[int] = set()
    returned = False

    while pending:
        off = pending.pop()
        if off in seen:
            continue
        if not (start <= off <= stop - 4):
            return None
        word = struct.unpack_from(">I", buf, off)[0]
        if word == 0:  # padding word reached via fallthrough -> invalid
            return None
        seen.add(off)
        kinds = reloc_kinds_by_off.get(off, set())
        if word == 0x4E800020:  # blr
            if kinds:
                return None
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
            # Extended ALU / shifts / mftb (371) / mfspr (339) / mtspr (467) / mfcr (19) / mtcrf / cmp / loads/stores
            xop = (word >> 1) & 0x3FF
            if xop in (444, 28, 316, 26, 24, 536, 792, 824, 922, 954, 986, 266, 40, 10, 8, 136, 138, 200, 202, 235, 75, 491, 459, 0, 32, 371, 339, 467, 19, 144, 23, 87, 151, 215, 279, 343, 407, 535, 599, 663, 727, 21, 149):
                pass
            else:
                return None
        elif op == 19:
            # cr* ops (not blr/bctr)
            xop = (word >> 1) & 0x3FF
            if xop in (33, 129, 193, 225, 257, 289, 417, 449):
                pass
            else:
                return None
        elif op not in LEAF_SAFE_PRIMARY:
            return None

        if kinds and (op not in SIGNED_D_FORM and op != 15 or bool(kinds - {REL_REFHI, REL_REFLO, REL_PAIR})):
            return None
        pending.append(off + 4)

    if not seen or not returned:
        return None
    extent = max(seen) + 4 - start
    return extent if len(seen) * 4 == extent else None


def extract_coff_function(coff_bytes: bytes, symbol: str) -> COFFFunction:
    sections, symbols, aux_sizes = read_coff(coff_bytes)
    cands = [
        (idx, val, sec)
        for idx, (nm, val, sec, kind) in symbols.items()
        if nm == symbol and sec > 0 and kind == 0x20
    ]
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
            if rsym == sym_idx and rkind == REL_ADDR32 and roff % 8 == 0 and roff + 8 <= len(psec.data):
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
            (val for _, (_, val, s, _) in symbols.items() if s == sec_idx and val > start),
            default=len(sec.data),
        )
        rel_kinds: dict[int, set[int]] = defaultdict(set)
        for roff, _, rkind in sec.relocations:
            if start <= roff < stop:
                rel_kinds[roff].add(rkind)
        extent = bounded_leaf_extent(sec.data, start, stop, rel_kinds)
        evidence = "COFF bounded leaf CFG"

    if not extent or extent % 4 != 0:
        raise ValueError(f"Could not determine aligned byte extent for '{symbol}'")
    end = start + extent
    if end > len(sec.data):
        raise ValueError(f"Function '{symbol}' extent {start:#x}..{end:#x} exceeds section {sec.name}")

    relocs: dict[int, tuple[int, str, int | None]] = {}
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
        relocs[rel_off] = (rkind, symbols[rsym][0], pair_disp)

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
    leaf_sz = bounded_leaf_extent(span_bytes, 0, len(span_bytes))
    if not leaf_sz:
        raise ValueError(f"Cannot establish exact leaf extent for '{symbol}' @ {va:#x}")
    return leaf_sz, "PE bounded leaf CFG"


def _verify_local_coff_payload(
    pe: PPCPEImage,
    cand: COFFFunction,
    target_name: str,
    cand_addend: int,
    pe_eff: int,
    unit_data_spans: list[tuple[int, int]],
) -> tuple[bool, str]:
    """Verify a local COFF data/string/float symbol against PE section bytes."""
    local_defs = [(v, s) for (v, s, _) in cand.sym_by_name.get(target_name, []) if s > 0]
    if not local_defs:
        return False, f"no local COFF definition for '{target_name}'"
    lv, ls = local_defs[0]
    lsec = cand.sections[ls - 1]
    pe_sec = pe.find_section_for_va(pe_eff)
    if pe_sec is None:
        return False, f"pe_eff={pe_eff:#x} outside all PE sections"

    # Uninitialized BSS / zero-data local static: check owning TU's .data range
    if not lsec.data:
        if any(lo <= pe_eff < hi for lo, hi in unit_data_spans):
            return True, f"local bss in TU .data ({pe_eff:#x})"
        return False, f"local bss '{target_name}' pe_eff={pe_eff:#x} outside TU .data spans"

    src_off = lv + signed(cand_addend, 32)
    if not (0 <= src_off < len(lsec.data)):
        return False, f"local offset {src_off} out of bounds for '{target_name}'"

    # Determine exact payload slice to verify:
    # - String literal (??_C@ or .rdata ASCII/UTF-16): up to NUL terminator
    # - Float/double constant (__real@): 4 or 8 bytes
    # - Otherwise: up to next local symbol in same section (capped at 64B)
    rem = lsec.data[src_off:]
    if target_name.startswith("__real@"):
        check_len = 8 if len(target_name) > len("__real@") + 8 else 4
        check_len = min(check_len, len(rem))
    elif target_name.startswith("??_C@"):
        nul = rem.find(b"\0")
        check_len = (nul + 1) if nul >= 0 else min(len(rem), 64)
    else:
        check_len = min(len(rem), 64)

    if check_len <= 0:
        return False, f"empty local payload for '{target_name}'"
    pe_base, pe_vsize, _, _ = pe.sections[pe_sec]
    if pe_eff + check_len > pe_base + pe_vsize:
        return False, f"pe payload overrun at {pe_eff:#x}"
    pe_payload, _ = pe.read_span(pe_sec, pe_eff, pe_eff + check_len)
    if pe_payload == rem[:check_len]:
        return True, f"local {lsec.name} payload verified ({check_len}B @ {pe_eff:#x})"
    return False, f"local {lsec.name} payload MISMATCH @ {pe_eff:#x} (cand={rem[:min(check_len,16)].hex()} pe={pe_payload[:min(check_len,16)].hex()})"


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
) -> dict[str, Any]:
    """Strict relocation-aware verification of one compiled COFF function vs. PE."""
    unit_spans = splits.get(unit_key, [])
    text_spans = [(lo, hi) for sec, lo, hi in unit_spans if sec == ".text"]
    data_spans = [(lo, hi) for sec, lo, hi in unit_spans if sec in (".data", ".rdata")]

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

    try:
        cand = extract_coff_function(coff_bytes, symbol)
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
        cw = cand_words[wi]
        pw = pe_words[wi]
        tmap = anchors.get(target_name, {})

        if kind == REL_REL24:
            if (cw >> 26) != 18 or (cw & ~MASK_DISPLACEMENT) != (pw & ~MASK_DISPLACEMENT):
                reloc_issues.append(f"+{off:#x}: REL24 opcode mismatch {cw:#010x} vs {pw:#010x}")
                handled.add(off)
                continue
            cand_disp = signed(cw & MASK_DISPLACEMENT, 26)
            addend = (cand_disp + cand.section_offset + off) & MASK_ADDRESS
            pe_disp = signed(pw & MASK_DISPLACEMENT, 26)
            pe_target = (target_va + off + pe_disp) & MASK_ADDRESS
            if any(((tv + addend) & MASK_ADDRESS) == pe_target for tv in tmap):
                resolved_cand[wi] = pw
                masks[wi] = MASK_DISPLACEMENT
                reloc_verified += 1
            else:
                reloc_issues.append(
                    f"+{off:#x}: REL24 target '{target_name}' mismatch (PE target={pe_target:#x})"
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

            has_local_def = any(s > 0 for (_, s, _) in cand.sym_by_name.get(target_name, []))
            anchor_ok = any(((tv + cand_addend) & MASK_ADDRESS) == pe_eff for tv in tmap)
            if has_local_def:
                ok_loc, loc_msg = _verify_local_coff_payload(
                    pe, cand, target_name, cand_addend, pe_eff, data_spans
                )
                if ok_loc and (not tmap or anchor_ok):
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
            if any(((tv + cw) & MASK_ADDRESS) == pw for tv in tmap):
                resolved_cand[wi] = pw
                masks[wi] = MASK_ADDRESS
                reloc_verified += 1
            else:
                reloc_issues.append(f"+{off:#x}: ADDR32 '{target_name}' mismatch (PE={pw:#x})")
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
