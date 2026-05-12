# SIMD Simulator Design Phase 1
## Supported instruction
```text
VLD  vd, rs, imm  # vd = mem[scalar_reg[rs] + imm ... + 15]
VST  vs, rs, imm  # mem[...] = vs
VADD vd, va, vb   # vd[i] = va[i] + vb[i]
HALT
```

- scalar register
  - r0~r15
  - uint32 address/index
- vector register
  - v0~v15
  - each register has 16 fp32 elements
- memory
  - float array
- PC
  - instruction index
- halted
  - bool

## Address indexing
- float array as memory
- address = float array index

## Implementation Details
- set `VLEN` as constexpr parameter
- memory address as float element index
- `imm` is element offset
- set vector register width to match with `VLEN`

## File structure
```text
simd-sim/
  src/
    isa.hpp         # isa definision
    machine.cpp     # PC, regs, memory, halted
    simulator.cpp   # fetch/decode/execute loop
    parser.cpp      # assembly parser
    main.cpp        # initialize simulator and run
  examples/
    vector_add.s
```

## Example vector add program
```text
# r0 is zero register
VLD  v0 r0 0
VLD  v1 r0 16
VLD  v2 r0 32
VLD  v3 r0 48
VADD v4 v0 v1   # v4[i] = v0[i] + v1[i]
VADD v3 v2 v3   # v3[i] = v2[i] + v3[i], in-place add
VST  v3 r0 64
VST  v4 r0 80
HALT
```

## Expected final memory state
```text
mem[ 0:63] : test data
mem[64:79] : mem[32:47] + mem[48:63]
mem[80:95] : mem[ 0:15] + mem[16:31]
```
