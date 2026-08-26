#!/usr/bin/env python3
"""
Deliverable A, part 2: host-side memory formatter.
Reads a Yosys JSON netlist, extracts DSP48E2/CARRY4/SRLC32E instances,
and packs their pin-to-net connectivity into 64-bit-aligned binary
buffers -- the layout GEM's CUDA kernel would consume to know which
global net feeds each pin of each preserved macro.
"""
import json
import struct
import sys

PRIMITIVE_TYPES = {"CARRY4", "SRLC32E", "DSP48E2"}

CONST_0 = 0xFFFFFFFE
CONST_1 = 0xFFFFFFFD
CONST_X = 0xFFFFFFFC

def resolve_bit(b):
    if isinstance(b, int):
        return b
    if b == "0":
        return CONST_0
    if b == "1":
        return CONST_1
    return CONST_X

def extract_instances(json_path, top_module):
    with open(json_path) as f:
        design = json.load(f)
    cells = design["modules"][top_module]["cells"]

    found = {t: [] for t in PRIMITIVE_TYPES}
    for inst_name, cell in cells.items():
        if cell["type"] in PRIMITIVE_TYPES:
            conns = {port: [resolve_bit(b) for b in bits]
                     for port, bits in cell["connections"].items()}
            found[cell["type"]].append((inst_name, conns))
    return found

def pack_carry4(instances):
    buf = bytearray()
    for name, c in instances:
        fields = c["S"] + c["DI"] + [c["CI"][0], c["CI_TOP"][0]] + c["O"] + c["CO"]
        buf += struct.pack(f"<{len(fields)}I", *fields)
    return buf

def pack_srlc32e(instances):
    buf = bytearray()
    for name, c in instances:
        fields = [c["D"][0], c["CE"][0], c["CLK"][0]] + c["A"] + [c["Q"][0], c["Q31"][0]]
        buf += struct.pack(f"<{len(fields)}I", *fields)
    return buf

def pack_dsp48e2(instances):
    buf = bytearray()
    for name, c in instances:
        fields = (c["A"] + c["D"] + c["B"] + c["C"] +
                  c["OPSTATE"] + [c["USE_PREADDER"][0]] + c["P"])
        buf += struct.pack(f"<{len(fields)}I", *fields)
    return buf

def main():
    if len(sys.argv) != 3:
        print("usage: extract_primitives.py <netlist.json> <top_module>")
        sys.exit(1)

    found = extract_instances(sys.argv[1], sys.argv[2])

    print(f"{'Type':10} {'Count':6} {'Instance names'}")
    for t, insts in found.items():
        names = ", ".join(n for n, _ in insts) if insts else "(none)"
        print(f"{t:10} {len(insts):<6} {names}")

    packers = {"CARRY4": pack_carry4, "SRLC32E": pack_srlc32e, "DSP48E2": pack_dsp48e2}
    for t, insts in found.items():
        if not insts:
            continue
        buf = packers[t](insts)
        out_path = f"{t.lower()}_nodes.bin"
        with open(out_path, "wb") as f:
            f.write(buf)
        print(f"\n{t}: wrote {len(buf)} bytes ({len(buf)//len(insts)} bytes/instance) -> {out_path}")

if __name__ == "__main__":
    main()
