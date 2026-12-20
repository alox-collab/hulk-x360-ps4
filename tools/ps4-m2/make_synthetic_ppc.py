#!/usr/bin/env python3
"""Builds a tiny SYNTHETIC PowerPC (32-bit big-endian) ELF for the M2 pipeline test.
Hand-assembled, no game code. Also writes the recompiler config and the expected results.
Usage: python3 make_synthetic_ppc.py <out_dir>
"""
import struct, sys, os, json

def addi(rd, ra, imm):  return (14 << 26) | (rd << 21) | (ra << 16) | (imm & 0xFFFF)
def addis(rd, ra, imm): return (15 << 26) | (rd << 21) | (ra << 16) | (imm & 0xFFFF)
def li(rd, imm):        return addi(rd, 0, imm)
def lis(rd, imm):       return addis(rd, 0, imm)
def ori(ra, rs, imm):   return (24 << 26) | (rs << 21) | (ra << 16) | (imm & 0xFFFF)
def xori(ra, rs, imm):  return (26 << 26) | (rs << 21) | (ra << 16) | (imm & 0xFFFF)
def mulli(rd, ra, imm): return (7 << 26) | (rd << 21) | (ra << 16) | (imm & 0xFFFF)
def cmpwi(crf, ra, imm):return (11 << 26) | (crf << 23) | (ra << 16) | (imm & 0xFFFF)
def add(rd, ra, rb):    return (31 << 26) | (rd << 21) | (ra << 16) | (rb << 11) | (266 << 1)
def orr(ra, rs, rb):    return (31 << 26) | (rs << 21) | (ra << 16) | (rb << 11) | (444 << 1)
def mtspr(spr, rs):     return (31 << 26) | (rs << 21) | ((((spr & 31) << 5) | (spr >> 5)) << 11) | (467 << 1)
def mfspr(rd, spr):     return (31 << 26) | (rd << 21) | ((((spr & 31) << 5) | (spr >> 5)) << 11) | (339 << 1)
def stw(rs, d, ra):     return (36 << 26) | (rs << 21) | (ra << 16) | (d & 0xFFFF)
def lwz(rd, d, ra):     return (32 << 26) | (rd << 21) | (ra << 16) | (d & 0xFFFF)
def bc(bo, bi, off):    return (16 << 26) | (bo << 21) | (bi << 16) | (off & 0xFFFC)
def bl(off):            return (18 << 26) | (off & 0x03FFFFFC) | 1
BLR, BCTRL = 0x4E800020, 0x4E800421
LR, CTR = 8, 9

BASE, TEXT = 0x82000000, 0x82010000
MIX = TEXT + 0x60

main = [
    mfspr(30, LR),            # 00 save LR in r30
    li(5, 0),                 # 04 sum = 0
    mtspr(CTR, 3),            # 08 ctr = r3 (N)
    li(6, 0),                 # 0C i = 0
    addi(6, 6, 1),            # 10 loop: i++
    add(5, 5, 6),             # 14 sum += i
    bc(16, 0, -8),            # 18 bdnz loop
    stw(5, 0, 4),             # 1C mem[r4+0] = sum
    orr(3, 5, 5),             # 20 r3 = sum
    lis(12, MIX >> 16),       # 24 r12 = address of mix (indirect call)
    ori(12, 12, MIX & 0xFFFF),# 28
    mtspr(CTR, 12),           # 2C
    BCTRL,                    # 30 call mix(sum) through the function table
    stw(3, 4, 4),             # 34 mem[r4+4] = mix(sum)
    li(3, 0),                 # 38
    bl(MIX - (TEXT + 0x3C)),  # 3C direct call mix(0)
    stw(3, 8, 4),             # 40 mem[r4+8] = mix(0)
    lwz(7, 0, 4),             # 44
    lwz(8, 4, 4),             # 48
    lwz(9, 8, 4),             # 4C
    add(3, 7, 8),             # 50
    add(3, 3, 9),             # 54 r3 = sum + mix(sum) + mix(0)
    mtspr(LR, 30),            # 58 restore LR
    BLR,                      # 5C
]
mix = [
    cmpwi(0, 3, 0),           # 00
    bc(4, 2, 12),             # 04 bne -> 0x10
    li(3, 0x1234),            # 08 input was 0
    BLR,                      # 0C
    mulli(3, 3, 3),           # 10 r3 = r3 * 3
    xori(3, 3, 0x55),         # 14 r3 ^= 0x55
    addi(3, 3, 1),            # 18 r3 += 1
    BLR,                      # 1C
]
assert len(main) * 4 == 0x60

def expected(n):
    s = n * (n + 1) // 2
    m = ((s * 3) ^ 0x55) + 1
    z = 0x1234
    return {"n": n, "mem0": s, "mem4": m, "mem8": z, "r3": (s + m + z) & 0xFFFFFFFF}

def build(out):
    code = b"".join(struct.pack(">I", w) for w in main + mix)
    shstr = b"\0.text\0.shstrtab\0"
    text_off = 0x100
    str_off = text_off + len(code)
    sh_off = (str_off + len(shstr) + 3) & ~3
    total = sh_off + 3 * 40
    eh = bytearray(52)
    eh[0:16] = b"\x7fELF\x01\x02\x01" + b"\0" * 9
    struct.pack_into(">HHIIIIIHHHHHH", eh, 16, 2, 20, 1, TEXT, 52, sh_off, 0, 52, 32, 1, 40, 3, 2)
    ph = struct.pack(">IIIIIIII", 1, 0, BASE, BASE, total, total, 5, 0x1000)
    def sh(name, typ, flags, addr, off, size, align):
        return struct.pack(">IIIIIIIIII", name, typ, flags, addr, off, size, 0, 0, align, 0)
    shs = sh(0, 0, 0, 0, 0, 0, 0) + sh(1, 1, 6, TEXT, text_off, len(code), 4) + sh(7, 3, 0, 0, str_off, len(shstr), 1)
    img = bytearray(total)
    img[0:52] = eh; img[52:84] = ph
    img[text_off:text_off + len(code)] = code
    img[str_off:str_off + len(shstr)] = shstr
    img[sh_off:sh_off + len(shs)] = shs
    os.makedirs(out, exist_ok=True)
    open(os.path.join(out, "synthetic.elf"), "wb").write(img)
    toml = f'''[main]
file_path = "synthetic.elf"
out_directory_path = "generated"

[[main.functions]]
address = 0x{TEXT:X}
size = 0x60

[[main.functions]]
address = 0x{MIX:X}
size = 0x20
'''
    open(os.path.join(out, "synthetic.toml"), "w").write(toml)
    exp = {"entry": TEXT, "mix": MIX, "scratch": 0x82100000, "runs": [expected(100), expected(10)]}
    json.dump(exp, open(os.path.join(out, "expected.json"), "w"), indent=2)
    return exp

if __name__ == "__main__":
    e = build(sys.argv[1] if len(sys.argv) > 1 else "synthetic_out")
    print(json.dumps(e))
