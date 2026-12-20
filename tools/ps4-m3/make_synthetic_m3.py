#!/usr/bin/env python3
"""SYNTHETIC PowerPC program for M3: guest code that calls Xbox kernel imports through thunk addresses.
No game code. Writes synthetic.elf, synthetic.toml, expected.json, thunks.json.
Usage: python3 make_synthetic_m3.py <out_dir>
"""
import struct, sys, os, json
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "ps4-m2"))
from make_synthetic_ppc import *   # instruction encoders (m2 module only runs main under __main__)

BASE, TEXT = 0x82000000, 0x82010000
THUNK_BASE = TEXT + 0x400          # one 4-byte blr word per import thunk
S = 0x82100000                     # scratch (r31 in guest code)

THUNKS = [  # (ordinal, name)
    (0x83, "KeQueryPerformanceFrequency"),
    (0xCC, "NtAllocateVirtualMemory"),
    (0x12E, "RtlInitializeCriticalSection"),
    (0x125, "RtlEnterCriticalSection"),
    (0x130, "RtlLeaveCriticalSection"),
    (0xD1, "NtCreateEvent"),
    (0xF6, "NtSetEvent"),
    (0xFD, "NtWaitForSingleObjectEx"),
    (0x01, "DbgBreakPoint"),
]
taddr = {n: THUNK_BASE + 4 * i for i, (o, n) in enumerate(THUNKS)}

def call(name):
    a = taddr[name]
    return [lis(12, a >> 16), ori(12, 12, a & 0xFFFF), mtspr(CTR, 12), BCTRL]

def mr(rd, rs): return orr(rd, rs, rs)

# ---- m3main(r3 = scratch) -------------------------------------------------------------------
m = [mfspr(30, LR), mr(31, 3)]
m += call("KeQueryPerformanceFrequency") + [stw(3, 0x00, 31)]
m += [li(10, 0), stw(10, 0x10, 31), li(10, 0x2000), stw(10, 0x14, 31),
      addi(3, 31, 0x10), addi(4, 31, 0x14), li(5, 0x3000), li(6, 4)]
m += call("NtAllocateVirtualMemory") + [stw(3, 0x08, 31),
      lwz(9, 0x10, 31), li(10, 0x1234), stw(10, 0x100, 9), lwz(11, 0x100, 9), stw(11, 0x0C, 31)]
m += [addi(3, 31, 0x40)] + call("RtlInitializeCriticalSection")
for _ in range(2): m += [addi(3, 31, 0x40)] + call("RtlEnterCriticalSection")
m += [lwz(11, 0x48, 31), stw(11, 0x24, 31)]                 # recursion count while held twice -> 2
for _ in range(2): m += [addi(3, 31, 0x40)] + call("RtlLeaveCriticalSection")
m += [lwz(11, 0x48, 31), stw(11, 0x18, 31)]                 # recursion count after release -> 0
m += [addi(3, 31, 0x50), li(4, 0), li(5, 1), li(6, 0)] + call("NtCreateEvent") + [stw(3, 0x28, 31)]
m += [lwz(3, 0x50, 31), li(4, 0)] + call("NtSetEvent")
m += [lwz(3, 0x50, 31), li(4, 1), li(5, 0), li(6, 0)] + call("NtWaitForSingleObjectEx") + [stw(3, 0x1C, 31)]
m += call("DbgBreakPoint") + [stw(3, 0x20, 31)]              # unimplemented import -> 0xC0000002
m += [li(3, 0x600D), mtspr(LR, 30), BLR]
main_words = m

# ---- m3bench(r3 = N): N calls of KeQueryPerformanceFrequency -----------------------------------
b = [mfspr(30, LR), mr(29, 3)]
loop = call("KeQueryPerformanceFrequency") + [addi(29, 29, -1), cmpwi(0, 29, 0)]
b += loop
b += [bc(4, 2, -(len(loop) * 4)), mtspr(LR, 30), BLR]       # bne loop
bench_words = b

MAIN_SIZE, BENCH = len(main_words) * 4, TEXT + len(main_words) * 4
BENCH_SIZE = len(bench_words) * 4
assert MAIN_SIZE + BENCH_SIZE <= 0x400

def build(out):
    code = bytearray(0x400 + 4 * len(THUNKS))
    for i, w in enumerate(main_words + bench_words): struct.pack_into(">I", code, 4 * i, w)
    for i in range(len(THUNKS)): struct.pack_into(">I", code, 0x400 + 4 * i, BLR)
    code = bytes(code)
    shstr = b"\0.text\0.shstrtab\0"
    text_off, str_off = 0x100, 0x100 + len(code)
    sh_off = (str_off + len(shstr) + 3) & ~3
    total = sh_off + 3 * 40
    eh = bytearray(52)
    eh[0:16] = b"\x7fELF\x01\x02\x01" + b"\0" * 9
    struct.pack_into(">HHIIIIIHHHHHH", eh, 16, 2, 20, 1, TEXT, 52, sh_off, 0, 52, 32, 1, 40, 3, 2)
    ph = struct.pack(">IIIIIIII", 1, 0, BASE, BASE, total, total, 5, 0x1000)
    def sh(name, typ, flags, addr, off, size, align):
        return struct.pack(">IIIIIIIIII", name, typ, flags, addr, off, size, 0, 0, align, 0)
    shs = sh(0,0,0,0,0,0,0) + sh(1,1,6,TEXT,text_off,len(code),4) + sh(7,3,0,0,str_off,len(shstr),1)
    img = bytearray(total)
    img[0:52] = eh; img[52:84] = ph
    img[text_off:text_off+len(code)] = code
    img[str_off:str_off+len(shstr)] = shstr
    img[sh_off:sh_off+len(shs)] = shs
    os.makedirs(out, exist_ok=True)
    open(os.path.join(out, "synthetic.elf"), "wb").write(img)
    open(os.path.join(out, "synthetic.toml"), "w").write(f'''[main]
file_path = "synthetic.elf"
out_directory_path = "generated"

[[main.functions]]
address = 0x{TEXT:X}
size = 0x{MAIN_SIZE:X}

[[main.functions]]
address = 0x{BENCH:X}
size = 0x{BENCH_SIZE:X}
''')
    exp = {"entry": TEXT, "bench": BENCH, "scratch": S, "thunks": [{"ordinal": o, "name": n, "address": taddr[n]} for o, n in THUNKS],
           "expect": {"r3": 0x600D, "mem": {"0x00": 50000000, "0x08": 0, "0x0C": 0x1234, "0x18": 0, "0x1C": 0, "0x20": 0xC0000002, "0x24": 2, "0x28": 0}}}
    json.dump(exp, open(os.path.join(out, "expected.json"), "w"), indent=2)
    with open(os.path.join(out, "thunks.inc"), "w") as f:
        for o, n in THUNKS: f.write(f"THUNK(0x{o:X}, 0x{taddr[n]:X}, {n})\n")
    return exp

if __name__ == "__main__":
    e = build(sys.argv[1] if len(sys.argv) > 1 else "synthetic_out")
    print(json.dumps(e["expect"]))
