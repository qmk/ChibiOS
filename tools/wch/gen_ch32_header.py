#!/usr/bin/env python3
#
#    ChibiOS - Copyright (C) 2006-2026 Giovanni Di Sirio.
#
#    Licensed under the Apache License, Version 2.0 (the "License");
#    you may not use this file except in compliance with the License.
#    You may obtain a copy of the License at
#
#        http://www.apache.org/licenses/LICENSE-2.0
#
#    Unless required by applicable law or agreed to in writing, software
#    distributed under the License is distributed on an "AS IS" BASIS,
#    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
#    See the License for the specific language governing permissions and
#    limitations under the License.

"""Generate a WCH CH32 device header for ChibiOS from ch32-data.

Usage: gen_ch32_header.py <chip> <ch32-data root> <output header>

<chip> is one of the keys of CHIPS. <ch32-data root> is a git checkout of
https://github.com/ch32-rs/ch32-data: its revision is written in the header.
Needs Python 3 and PyYAML. From the root of the ChibiOS tree:

    python3 tools/wch/gen_ch32_header.py ch32v205 ../ch32-data \
        os/common/ext/WCH/CH32V205/ch32v205.h

ch32-data (https://github.com/ch32-rs/ch32-data, MIT OR Apache-2.0) describes
the register blocks in YAML. This script turns the blocks used by the chip
into C structures, base addresses, field masks and interrupt numbers. The
core peripherals (PFIC, SysTick) are left out: the kernel port has its own
definitions for them.

Corrections applied on top of ch32-data are listed in each chip's FIXUPS,
REG_FIXUPS, EXTRA_FIELDS, EXTRA_REGS and EXTRA_PERIPHS, each with the
reference manual location that justifies it.
"""
import sys, os, re, subprocess, yaml

CHIPS = {
    "ch32v205": {
        "chip": "CH32V205VCT6",              # The superset package.
        "name": "CH32V205",
        "skip_kinds": set(),
        # (kind, version, fieldset, field) -> replacement field list, or None
        # to drop.
        "fixups": {
            # RM table 3-1 and section 3.4.6: DMA1EN is bit 0, DMA2EN is bit 1.
            ("rcc", "v205", "HBPCENR", "DMAEN"): [
                {"name": "DMA1EN", "description": "DMA1 clock enable.", "bit_offset": 0, "bit_size": 1},
                {"name": "DMA2EN", "description": "DMA2 clock enable.", "bit_offset": 1, "bit_size": 1},
            ],
            # RM section 27.3.5, FLASH_CTLR: bits 16, 17 and 23 are FTPG, FTER and
            # BER64. For the extent of the bit 23 erase section 27.3.5 says 64 KB,
            # section 27.4.6 says 64 bytes. Measured on the board: the aligned
            # 64 KB block holding the address, as WCH's
            # FLASH_EraseBlock_64K_Fast() takes it.
            ("flash", "v205", "CTLR", "PTPG"): [
                {"name": "FTPG", "description": "Fast page programming.", "bit_offset": 16, "bit_size": 1},
            ],
            ("flash", "v205", "CTLR", "PTER"): [
                {"name": "FTER", "description": "Fast page erase (256 bytes).", "bit_offset": 17, "bit_size": 1},
            ],
            ("flash", "v205", "CTLR", "BER32"): [
                {"name": "BER64", "description": "Block erase (64 KB).", "bit_offset": 23, "bit_size": 1},
            ],
            # RM section 27.3.7, FLASH_OBR: bit 0 is reserved, FIX_11 is [11:10],
            # DATA0 [19:12] and DATA1 [27:20]. The data has the STM32F1 layout,
            # as the vendor header. Read on a CH32V205: OBR 0x00000CFD with the
            # option bytes Data0 and Data1 both 0x00, which only the RM layout
            # gives; bit 0 reads 1 with every option byte matching its
            # complement, so it is not an error flag.
            ("flash", "v205", "OBR", "OBERR"): None,
            ("flash", "v205", "OBR", "FIX_11"): [
                {"name": "FIX_11", "description": "Fixed at 11.", "bit_offset": 10, "bit_size": 2},
            ],
            ("flash", "v205", "OBR", "DATA0"): [
                {"name": "DATA0", "description": "Data byte 0.", "bit_offset": 12, "bit_size": 8},
            ],
            ("flash", "v205", "OBR", "DATA1"): [
                {"name": "DATA1", "description": "Data byte 1.", "bit_offset": 20, "bit_size": 8},
            ],
        },
        # (kind, version, block, register) -> attributes to be replaced.
        "reg_fixups": {
            # RM section 14.4.7 and the vendor header: a 16 bits register like the
            # output mode view at the same address, the size is missing in the data.
            ("timer", "v3b", "ADTM", "CHCTLR1_Input"): {"bit_size": 16},
        },
        # (kind, version, fieldset) -> fields missing in the data.
        "extra_fields": {
            # RM section 17.3 (note): OSMOD selects eight times oversampling.
            # Section 17.10.4 gives bits 31:14 of CTLR1 as reserved: bit 15 is the
            # position in the vendor header, not confirmed on the board.
            ("usart", "common", "CTLR1"): [
                {"name": "OSMOD", "description": "Oversampling mode.", "bit_offset": 15, "bit_size": 1},
            ],
        },
        # Peripherals missing in the data, with their register file.
        "extra_periphs": [
            # RM section 2.4. Bit 12 of CTLR is in the figure of section 2.4.1
            # but not in its table, the vendor header has it. The same goes for
            # WUF, bit 0 of CSR, and the figure of section 2.4.2.
            {
                "name": "PWR",
                "address": 0x40007000,
                "registers": {"kind": "pwr", "version": "v205", "block": "PWR"},
                "data": {
                    "block/PWR": {"description": "Power control.", "items": [
                        {"name": "CTLR", "description": "Power control register (PWR_CTLR).", "byte_offset": 0, "fieldset": "CTLR"},
                        {"name": "CSR", "description": "Power control/status register (PWR_CSR).", "byte_offset": 4, "fieldset": "CSR"},
                    ]},
                    "fieldset/CTLR": {"fields": [
                        {"name": "LPDS", "description": "Regulator in low power mode during Stop.", "bit_offset": 0, "bit_size": 1},
                        {"name": "PDDS", "description": "Standby instead of Stop on deep sleep.", "bit_offset": 1, "bit_size": 1},
                        {"name": "CWUF", "description": "Clear the wake-up flag.", "bit_offset": 2, "bit_size": 1},
                        {"name": "CSBF", "description": "Clear the standby flag.", "bit_offset": 3, "bit_size": 1},
                        {"name": "PVDE", "description": "Voltage detector enable.", "bit_offset": 4, "bit_size": 1},
                        {"name": "PLS", "description": "Voltage detector threshold.", "bit_offset": 5, "bit_size": 3},
                        {"name": "DBP", "description": "Backup domain write enable.", "bit_offset": 8, "bit_size": 1},
                        {"name": "FLASH_LP_REG", "description": "Flash low power mode enable.", "bit_offset": 9, "bit_size": 1},
                        {"name": "FLASH_LP", "description": "Flash low power mode.", "bit_offset": 10, "bit_size": 2},
                        {"name": "AUTO_LDO_EC", "description": "Automatic LDO power saving mode.", "bit_offset": 12, "bit_size": 1},
                        {"name": "LDO_EC", "description": "LDO power saving mode.", "bit_offset": 13, "bit_size": 1},
                        {"name": "R4KSTY", "description": "4K RAM powered in Standby.", "bit_offset": 16, "bit_size": 1},
                        {"name": "R28KSTY", "description": "28K RAM powered in Standby.", "bit_offset": 17, "bit_size": 1},
                        {"name": "R4KVBAT", "description": "4K RAM powered from VBAT in Standby.", "bit_offset": 18, "bit_size": 1},
                        {"name": "R28KVBAT", "description": "28K RAM powered from VBAT in Standby.", "bit_offset": 19, "bit_size": 1},
                        {"name": "RAMLV", "description": "RAM low voltage mode.", "bit_offset": 20, "bit_size": 1},
                    ]},
                    "fieldset/CSR": {"fields": [
                        {"name": "WUF", "description": "Wake-up flag.", "bit_offset": 0, "bit_size": 1},
                        {"name": "SBF", "description": "Standby flag.", "bit_offset": 1, "bit_size": 1},
                        {"name": "PVDO", "description": "Voltage detector output.", "bit_offset": 2, "bit_size": 1},
                        {"name": "EWUP", "description": "WKUP pin enable.", "bit_offset": 8, "bit_size": 1},
                    ]},
                },
            },
        ],
    },
    "ch32x035": {
        # The superset package. The CH32X033 is the same family without the
        # USB PD controller, the header serves both.
        "chip": "CH32X035R8T6",
        "name": "CH32X035",
        # DMA is left out until a driver uses it: the data describes it with
        # the STM32 BDMA register names and the 11 channel CH32V30x layout,
        # the X035 has 8 channels 20 bytes apart with no M1ADDR register
        # (X035 RM section 9.3).
        "skip_kinds": {"dma"},
        "fixups": {
            # X035 RM section 20.3.5, FLASH_CTLR: bits 4:3 are reserved, there
            # is no option byte programming bit; WCH's header has none either.
            ("flash", "x0", "CTLR", "OBPG"): None,
        },
        "reg_fixups": {
            # X035 RM sections 11.2 and 11.3: IDATAR1, 0x4001243C, is also the touch key
            # charge offset register, TKEY_CHGOFFSET, written by software;
            # WCH's header has the four registers read and write.
            ("adc", "x0", "ADC", "IDATAR"): {"access": "ReadWrite"},
            # X035 RM table 20-2: the register is R32_BOOT_MODEKEYR.
            ("flash", "x0", "FLASH", "BOOT_MODEKEYP"): {"name": "BOOT_MODEKEYR"},
        },
        "extra_fields": {},
        # (kind, version, block) -> registers appended to the block, each
        # with its fieldset.
        "extra_regs": {
            # X035 RM sections 10.3.16 to 10.3.18: the watchdog threshold
            # registers of channels 1 to 3, high threshold [27:16], low
            # threshold [11:0].
            ("adc", "x0", "ADC"): [
                {"name": "WDTR%d" % n, "description": "watchdog %d threshold register." % n,
                 "byte_offset": 0x50 + 4 * n, "fieldset": "WDTR%d" % n,
                 "fields": [
                     {"name": "LTR%d" % n, "description": "Low threshold.", "bit_offset": 0, "bit_size": 12},
                     {"name": "HTR%d" % n, "description": "High threshold.", "bit_offset": 16, "bit_size": 12},
                 ]}
                for n in (1, 2, 3)
            ],
        },
    },
    "ch32v407": {
        # The superset package. The CH32V467 is the same die with a PSRAM
        # die added.
        "chip": "CH32V407VET6",
        "name": "CH32V407",
        "skip_kinds": set(),
        "fixups": {
            # RM section 28.3.6: DAT_CYC is [15:0].
            ("argb", "v4x7", "DAT_CYC", "DAT_CYC"): [
                {"name": "DAT_CYC", "description": "Data refresh cycle length minus one, in bytes.", "bit_offset": 0, "bit_size": 16},
            ],
            # RM section 28.3.8: BYTE_CNT is [31:16], STATE [7:6] is missing in
            # the data.
            ("argb", "v4x7", "STATR", "BYTE_CNT"): [
                {"name": "STATE", "description": "State machine indicator.", "bit_offset": 6, "bit_size": 2},
                {"name": "BYTE_CNT", "description": "Transmit byte counter.", "bit_offset": 16, "bit_size": 16},
            ],
            # RM section 28.3.9: CNT is [16:0].
            ("argb", "v4x7", "CNTR", "CNT"): [
                {"name": "CNT", "description": "Counter value.", "bit_offset": 0, "bit_size": 17},
            ],
            # RM sections 23.4.6 and 23.4.7: the DMA addresses are [31:0], the
            # file shared with the CH32V3 has 17 bits.
            ("dvp", "v3", "DMA_BUF0", "DMA_BUF0"): [
                {"name": "DMA_BUF0", "description": "DMA receive address 0.", "bit_offset": 0, "bit_size": 32},
            ],
            ("dvp", "v3", "DMA_BUF1", "DMA_BUF1"): [
                {"name": "DMA_BUF1", "description": "DMA receive address 1.", "bit_offset": 0, "bit_size": 32},
            ],
            # RM section 29.2.2.1: MCF is bit 3.
            ("emac", "v4x7", "MMCCR", "MCF"): [
                {"name": "MCF", "description": "MMC counter freeze.", "bit_offset": 3, "bit_size": 1},
            ],
            # RM sections 24.6.9, 24.6.13 and 24.6.14: names misspelled in the
            # data.
            ("sdio", "v4x7", "DCTRL", "PWSTART"): [
                {"name": "RWSTART", "description": "Read wait start.", "bit_offset": 8, "bit_size": 1},
            ],
            ("sdio", "v4x7", "DCTRL", "PWSTOP"): [
                {"name": "RWSTOP", "description": "Read wait stop.", "bit_offset": 9, "bit_size": 1},
            ],
            ("sdio", "v4x7", "MASK", "DBACKENDIE"): [
                {"name": "DBCKENDIE", "description": "Data block sent/received interrupt enable.", "bit_offset": 10, "bit_size": 1},
            ],
            ("sdio", "v4x7", "MASK", "CEATENDIE"): [
                {"name": "CEATAENDIE", "description": "CE-ATA command completion interrupt enable.", "bit_offset": 23, "bit_size": 1},
            ],
            ("sdio", "v4x7", "FIFOCNT", "FIF0COUNT"): [
                {"name": "FIFOCOUNT", "description": "Words remaining to be written to or read from the FIFO.", "bit_offset": 0, "bit_size": 32},
            ],
        },
        "reg_fixups": {},
        # Fields of the reference manual missing in the data.
        "extra_fields": {
            # RM sections 25.7.16 and 25.7.17: the FDF, BRS, ESI and RES bits of
            # the received frame. The text of FDF only says reserved.
            ("can", "v4x7", "RXMIR"): [
                {"name": "FDF", "description": "FDF bit of the received frame.", "bit_offset": 0, "bit_size": 1},
            ],
            ("can", "v4x7", "RXMDTR"): [
                {"name": "BRS", "description": "BRS bit of the received frame.", "bit_offset": 4, "bit_size": 1},
                {"name": "ESI", "description": "ESI bit of the received frame.", "bit_offset": 5, "bit_size": 1},
                {"name": "RES", "description": "RES bit of the received frame.", "bit_offset": 6, "bit_size": 1},
            ],
            # RM section 32.4.6.
            ("flash", "v4x7", "OBR"): [
                {"name": "DATA0", "description": "Data byte 0.", "bit_offset": 10, "bit_size": 8},
                {"name": "DATA1", "description": "Data byte 1.", "bit_offset": 18, "bit_size": 8},
            ],
            # RM section 26.3.8, where the name is misspelled BUSTYRN.
            ("fsmc", "v4x7", "BWTR1"): [
                {"name": "BUSTURN", "description": "Bus recovery time.", "bit_offset": 16, "bit_size": 4},
            ],
            # RM section 19.4.12.
            ("i3c", "v4x7", "INTENR"): [
                {"name": "SFNEIE", "description": "Status FIFO not empty interrupt enable.", "bit_offset": 3, "bit_size": 1},
                {"name": "IBIENDIE", "description": "In-band interrupt end interrupt enable.", "bit_offset": 16, "bit_size": 1},
                {"name": "CRIE", "description": "Controller role request interrupt enable.", "bit_offset": 17, "bit_size": 1},
                {"name": "CRUPDIE", "description": "Controller role update interrupt enable.", "bit_offset": 18, "bit_size": 1},
            ],
            # RM section 19.4.15.
            ("i3c", "v4x7", "DEVRX"): [
                {"name": "IBIACK", "description": "In-band interrupt request acknowledge.", "bit_offset": 16, "bit_size": 1},
            ],
            # RM section 27.4.8 and the vendor header, which limits it to the
            # lots whose number has a fifth last digit other than 0.
            ("ltdc", "v4x7", "IER"): [
                {"name": "DMA_DISABLE", "description": "DMA disable.", "bit_offset": 2, "bit_size": 1},
            ],
            # RM section 3.4.10, on the same lots.
            ("rcc", "v4x7", "RSTSCKR"): [
                {"name": "LPWRRSTF", "description": "Low power reset flag.", "bit_offset": 31, "bit_size": 1},
            ],
        },
    },
}

if len(sys.argv) != 4 or sys.argv[1] not in CHIPS:
    raise SystemExit("usage: gen_ch32_header.py <%s> <ch32-data root> <output header>" % "|".join(CHIPS))
prof = CHIPS[sys.argv[1]]
root, out_path = sys.argv[2], sys.argv[3]
data = os.path.join(root, "data")

CHIP = prof["chip"]
NAME = prof["name"]
SKIP_KINDS = {"pfic", "systick"} | prof["skip_kinds"]
FIXUPS = prof["fixups"]
REG_FIXUPS = prof["reg_fixups"]
EXTRA_FIELDS = prof["extra_fields"]
EXTRA_REGS = prof.get("extra_regs", {})
EXTRA_PERIPHS = prof.get("extra_periphs", [])

# The revision of ch32-data, recorded in the header.
try:
    REVISION = subprocess.run(["git", "-C", root, "rev-parse", "--short=7", "HEAD"],
                              capture_output=True, text=True, check=True).stdout.strip()
    dirty = subprocess.run(["git", "-C", root, "status", "--porcelain", "--", "data"],
                           capture_output=True, text=True, check=True).stdout
except (OSError, subprocess.CalledProcessError):
    raise SystemExit("%s is not a git checkout of ch32-data" % root)
if dirty:
    raise SystemExit("%s has local changes under data/: the header would not match "
                     "the revision written in it" % root)


def load(path):
    with open(path, encoding="utf-8") as f:
        return yaml.safe_load(f)


chip = load(os.path.join(data, "chips", CHIP + ".yaml"))
core = chip["cores"][0]
# A chip can describe a peripheral in place, next to the included files.
periphs = list(core.get("peripherals") or [])
for inc in core["include_peripherals"]:
    periphs += load(os.path.normpath(os.path.join(data, "chips", inc))) or []
irqs = load(os.path.normpath(os.path.join(data, "chips", core["include_interrupts"])))

regs = {}                                # (kind, version) -> yaml
for p in periphs:
    r = p.get("registers")
    if not r or r["kind"] in SKIP_KINDS:
        continue
    key = (r["kind"], r["version"])
    if key not in regs:
        regs[key] = load(os.path.join(data, "registers", "%s_%s.yaml" % key))
for p in EXTRA_PERIPHS:
    # A peripheral the data gained since must not be emitted twice.
    if p["name"] in [q["name"] for q in periphs]:
        raise SystemExit("extra peripheral %s already described" % p["name"])
    periphs.append(p)
    regs[(p["registers"]["kind"], p["registers"]["version"])] = p["data"]

# Type names: one per (kind, version, block). The block name is used when it
# is unique among the files in use, otherwise the kind is prefixed.
block_owner = {}
for key, y in regs.items():
    for k in y:
        if k.startswith("block/"):
            block_owner.setdefault(k[6:], []).append(key)


def type_name(key, block):
    if len(block_owner[block]) > 1 or len(block) < 3:
        return "%s_%s" % (key[0].upper(), block)
    return block


out = []
w = out.append
used_fixups = set()                      # FIXUPS and EXTRA_FIELDS keys applied.


def ctype(bits):
    return {8: "uint8_t", 16: "uint16_t", 32: "uint32_t"}[bits]


def qual(access):
    return {"Read": "__I ", "Write": "__O ", None: "__IO", "ReadWrite": "__IO"}.get(access, "__IO")


def view_key(it):
    arr = it.get("array") or {}
    return (it["byte_offset"], it.get("bit_size", 32), arr.get("len"), arr.get("stride"))


def emit_struct(key, block, done):
    y = regs[key]
    tname = type_name(key, block)
    if tname in done:
        return tname
    done.add(tname)
    b = y["block/" + block]
    items = sorted(b["items"], key=lambda i: i["byte_offset"])
    for it in items:                     # Nested blocks first.
        if "block" in it:
            emit_struct(key, it["block"], done)
    lines = []
    pos, rsv = 0, 0
    # Views of the same register: registers, or arrays of registers, of the
    # same size at the same offset, they become the members of an anonymous
    # union.
    views = {}
    for it in items:
        if "block" not in it:
            views.setdefault(view_key(it), []).append(it)
    for it in items:
        off = it["byte_offset"]
        group = views.get(view_key(it), [])
        if off < pos:
            if it in group and it is not group[0]:
                continue                 # Emitted with the first view.
            # Other overlaps are not representable, the first one wins.
            lines.append("  /* %s overlaps the previous register (offset 0x%02X). */" % (it["name"], off))
            continue
        while pos < off:
            gap = off - pos
            if pos % 4 == 0 and gap >= 4:
                n = gap // 4
                lines.append("  %-4s uint32_t  RESERVED%d%s;" % ("    ", rsv, "[%d]" % n if n > 1 else ""))
                pos += 4 * n
            elif pos % 2 == 0 and gap >= 2:
                lines.append("  %-4s uint16_t  RESERVED%d;" % ("    ", rsv))
                pos += 2
            else:
                lines.append("  %-4s uint8_t   RESERVED%d;" % ("    ", rsv))
                pos += 1
            rsv += 1
        arr = it.get("array")
        if "block" in it:
            t = type_name(key, it["block"]) + "_TypeDef"
            size = arr["stride"] if arr else block_size(key, it["block"])
            n = arr["len"] if arr else 1
            # The C array stride is the size of the element type.
            if arr and arr["stride"] != block_size(key, it["block"]):
                raise SystemExit("stride of %s.%s is not the size of its type" % (block, it["name"]))
            if off % 4:
                raise SystemExit("misaligned block %s.%s" % (block, it["name"]))
            lines.append("  %-4s %-9s %s%s;" % ("    ", t, it["name"], "[%d]" % n if arr else ""))
            pos = off + size * n
            continue
        bits = it.get("bit_size", 32)
        size = bits // 8
        # The compiler would pad a member that is not naturally aligned.
        if off % size:
            raise SystemExit("misaligned register %s.%s" % (block, it["name"]))
        if len(group) > 1:
            n = arr["len"] if arr else 1
            lines.append("  union {")
            for v in group:
                lines.append("    %s %-9s %s%s;%s" % (qual(v.get("access")), ctype(bits), v["name"],
                                                      "[%d]" % n if arr else "", cmt(v, off)))
            lines.append("  };")
            pos = off + size * n
            continue
        if arr:
            if arr["stride"] == size:
                lines.append("  %s %-9s %s[%d];%s" % (qual(it.get("access")), ctype(bits), it["name"], arr["len"], cmt(it, off)))
                pos = off + size * arr["len"]
            else:
                # Interleaved arrays are flattened into numbered members by
                # the caller, see flatten().
                raise SystemExit("unflattened array %s.%s" % (block, it["name"]))
        else:
            lines.append("  %s %-9s %s;%s" % (qual(it.get("access")), ctype(bits), it["name"], cmt(it, off)))
            pos = off + size
    w("/**")
    w(" * @brief   %s" % (b.get("description") or block).strip().split("\n")[0])
    w(" */")
    w("typedef struct {")
    out.extend(lines)
    w("} %s_TypeDef;" % tname)
    w("")
    return tname


def cmt(it, off):
    d = (it.get("description") or "").strip().split("\n")[0]
    return "  /* 0x%02X %s */" % (off, d) if d else "  /* 0x%02X */" % off


def block_size(key, block):
    b = regs[key]["block/" + block]
    end = 0
    for it in b["items"]:
        arr = it.get("array")
        size = block_size(key, it["block"]) if "block" in it else it.get("bit_size", 32) // 8
        n = arr["len"] if arr else 1
        stride = arr["stride"] if arr else size
        end = max(end, it["byte_offset"] + stride * (n - 1) + size)
    return (end + 3) & ~3


def flatten(key):
    """Arrays whose stride is larger than the element (interleaved registers,
    blocks with a gap after each) become individual members with the index in
    the name."""
    y = regs[key]
    for k in [k for k in y if k.startswith("block/")]:
        items = []
        for it in y[k]["items"]:
            arr = it.get("array")
            size = block_size(key, it["block"]) if "block" in it else it.get("bit_size", 32) // 8
            if arr and (arr["stride"] > size or ("block" not in it and arr["stride"] != size)):
                for i in range(arr["len"]):
                    c = dict(it)
                    del c["array"]
                    c["name"] = "%s%d" % (it["name"], i)
                    c["byte_offset"] = it["byte_offset"] + i * arr["stride"]
                    c["_array_of"] = it["name"]
                    items.append(c)
            else:
                items.append(it)
        y[k]["items"] = items


def emit_fields(key, done_fs):
    y = regs[key]
    for k in [k for k in y if k.startswith("block/")]:
        block = k[6:]
        tname = type_name(key, block)
        seen = set()
        for it in sorted(y[k]["items"], key=lambda i: i["byte_offset"]):
            fs = it.get("fieldset")
            if not fs:
                continue
            reg = it.get("_array_of", it["name"])
            if (tname, reg) in seen:
                continue
            seen.add((tname, reg))
            fields = []
            for f in y["fieldset/" + fs]["fields"]:
                fkey = (key[0], key[1], fs, f["name"])
                fix = FIXUPS.get(fkey, "keep")
                if fkey in FIXUPS:
                    used_fixups.add(fkey)
                if fix == "keep":
                    fields.append(f)
                elif fix:
                    fields.extend(fix)
            for x in EXTRA_FIELDS.get((key[0], key[1], fs), []):
                # A field the data gained since must not be emitted twice.
                for f in fields:
                    fo, arr = f["bit_offset"], f.get("array") or {}
                    # A split field is taken as a clash, its bits are not looked at.
                    clash = not isinstance(fo, int) or (
                        fo < x["bit_offset"] + x["bit_size"] and
                        x["bit_offset"] < fo + arr.get("stride", 0) * (arr.get("len", 1) - 1) + f["bit_size"])
                    if f["name"] == x["name"] or clash:
                        raise SystemExit("extra field clashes with a field of the set: %s/%s/%s %s (with %s)"
                                         % (key[0], key[1], fs, x["name"], f["name"]))
                fields.append(x)
            if (key[0], key[1], fs) in EXTRA_FIELDS:
                used_fixups.add((key[0], key[1], fs))
            if not fields:
                continue
            w("/* %s_%s */" % (tname, reg))
            for f in sorted(fields, key=lambda f: f["bit_offset"] if isinstance(f["bit_offset"], int) else 0):
                name = "%s_%s_%s" % (tname, reg, f["name"])
                size = f["bit_size"]
                mask = (1 << size) - 1
                bo = f["bit_offset"]
                if not isinstance(bo, int):
                    continue             # Split fields are not generated.
                arr = f.get("array")
                if arr:
                    st = arr["stride"]
                    w("#define %-39s (%dU + ((n) * %dU))" % (name + "_Pos(n)", bo, st))
                    w("#define %-39s (0x%XU << %s_Pos(n))" % (name + "_Msk(n)", mask, name))
                else:
                    w("#define %-39s %dU" % (name + "_Pos", bo))
                    w("#define %-39s (0x%XU << %s_Pos)" % (name + "_Msk", mask, name))
                    w("#define %-39s %s_Msk" % (name, name))
                    en = f.get("enum")
                    if en and ("enum/" + en) in y:
                        for v in y["enum/" + en]["variants"]:
                            w("#define %-39s (%dU << %s_Pos)" % ("%s_%s" % (name, v["name"]), v["value"], name))
            w("")


for (kind, version, block), items in EXTRA_REGS.items():
    y = regs[(kind, version)]
    for it in items:
        it = dict(it)
        if "fieldset/" + it["fieldset"] in y:
            raise SystemExit("extra register %s.%s already described" % (block, it["name"]))
        y["fieldset/" + it["fieldset"]] = {"description": it["description"],
                                           "fields": it.pop("fields")}
        y["block/" + block]["items"].append(it)

for (kind, version, block, name), attrs in REG_FIXUPS.items():
    hits = [it for it in regs[(kind, version)]["block/" + block]["items"] if it["name"] == name]
    if len(hits) != 1:
        raise SystemExit("fixup target %s.%s not found" % (block, name))
    hits[0].update(attrs)

for key in regs:
    flatten(key)

hdr = '''/*
    ChibiOS - Copyright (C) 2006-2026 Giovanni Di Sirio.

    Licensed under the Apache License, Version 2.0 (the "License");
    you may not use this file except in compliance with the License.
    You may obtain a copy of the License at

        http://www.apache.org/licenses/LICENSE-2.0

    Unless required by applicable law or agreed to in writing, software
    distributed under the License is distributed on an "AS IS" BASIS,
    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
    See the License for the specific language governing permissions and
    limitations under the License.
*/

/**
 * @file    WCH/%(lower)s.h
 * @brief   Device file for the WCH %(name)s.
 * @note    Register data derived from ch32-data
 *          (https://github.com/ch32-rs/ch32-data), Copyright (c) 2023
 *          Andelf, used under the Apache License 2.0. Generated from its
 *          revision %(revision)s by tools/wch/gen_ch32_header.py, with the
 *          corrections listed there, and with the register names of the
 *          %(name)s reference manual. Change the generator and regenerate,
 *          do not edit by hand.
 * @note    The core peripherals, PFIC and SysTick, are defined by the
 *          RISCV-QINGKE kernel port.
 *
 * @defgroup CMSIS_%(name)s %(name)s Device File
 * @ingroup CMSIS_DEVICE
 * @{
 */

#ifndef %(name)s_H
#define %(name)s_H

#include <stdint.h>

#if !defined(__I)
#define __I                             volatile const
#endif
#if !defined(__O)
#define __O                             volatile
#endif
#if !defined(__IO)
#define __IO                            volatile
#endif
'''
out.append(hdr % {"name": NAME, "lower": NAME.lower(), "revision": REVISION})

w("/**")
w(" * @name    Interrupt numbers")
w(" * @{")
w(" */")
for name, num in sorted(irqs.items(), key=lambda kv: kv[1]):
    w("#define %-39s %dU" % (name + "_IRQn", num))
w("/** @} */")
w("")

w("/*===========================================================================*/")
w("/* Register blocks.                                                          */")
w("/*===========================================================================*/")
w("")
done = set()
ptype = {}
for p in sorted(periphs, key=lambda p: p["address"]):
    r = p.get("registers")
    if not r or r["kind"] in SKIP_KINDS:
        continue
    key = (r["kind"], r["version"])
    ptype[p["name"]] = emit_struct(key, r["block"], done)

w("/*===========================================================================*/")
w("/* Peripherals.                                                              */")
w("/*===========================================================================*/")
w("")
for p in sorted(periphs, key=lambda p: p["address"]):
    if p["name"] in ptype:
        w("#define %-39s 0x%08XU" % (p["name"] + "_BASE", p["address"]))
w("")
for p in sorted(periphs, key=lambda p: p["address"]):
    if p["name"] in ptype:
        w("#define %-39s ((%s_TypeDef *)%s_BASE)" % (p["name"], ptype[p["name"]], p["name"]))
w("")

# The electronic signature block is not a peripheral in ch32-data. RM
# chapter 29: flash capacity in kilobytes (16 bits) at 0x1FFFF7E0, 96 bits of
# unique identifier in three words from 0x1FFFF7E8 (X035 RM chapter 19: the
# same addresses). Read on a CH32V205RCT6:
# capacity 256, third identifier word all ones. The last two names are the
# ones used by code written for the STM32F1, where the addresses are the same.
w("/*===========================================================================*/")
w("/* Electronic signature.                                                     */")
w("/*===========================================================================*/")
w("")
for name, value in (("ESIG_FLACAP_BASE", "0x1FFFF7E0U"), ("ESIG_UNIID_BASE", "0x1FFFF7E8U"),
                    ("FLASHSIZE_BASE", "ESIG_FLACAP_BASE"), ("UID_BASE", "ESIG_UNIID_BASE")):
    w("#define %-39s %s" % (name, value))
w("")

w("/*===========================================================================*/")
w("/* Register fields.                                                          */")
w("/*===========================================================================*/")
w("")
for key in sorted(regs):
    w("/*===========================================================================*/")
    w("/* %-73s */" % ("%s (%s) fields." % (key[0].upper(), key[1])))
    w("/*===========================================================================*/")
    w("")
    emit_fields(key, set())

# A correction that matched nothing would be dropped without a word, for
# example after a rename in ch32-data.
unused = [k for k in list(FIXUPS) + list(EXTRA_FIELDS) if k not in used_fixups]
if unused:
    raise SystemExit("fixups not applied: %s" % ", ".join("/".join(k) for k in unused))

w("#endif /* %s_H */" % NAME)
w("")
w("/** @} */")

os.makedirs(os.path.dirname(out_path), exist_ok=True)
with open(out_path, "w", newline="\n", encoding="ascii", errors="replace") as f:
    f.write("\n".join(out) + "\n")
print("wrote %s: %d lines, %d peripherals, %d register files" % (out_path, len(out), len(ptype), len(regs)))
