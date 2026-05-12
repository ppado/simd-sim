# Simple SIMD Simulator Architecture
## Basic Architecture
- scalar PC
- vector register file
- flat memory
- assembly-like parser
- function simulator only
- C++ core simulator
- Python automation/configuration

## ISA
```text
VADD vd, va, vb     # vd = va + vb
VMUL vd, va, vb     # vd = va * vb
VMAC vd, va, vb     # vd += va * vb
VLD  vd, [rs + imm] # memory -> vector register
VST  vs, [rs + imm] # vector register -> memory
ADD  rd, ra, rb     # scalar add
ADDI rd, ra, imm
JMP  label
BEQ  ra, rb, label
HALT
```
- Both SIMD data instruction and scalar control instructions exist.

## Architectural state definition
1. VLEN = 16
  - `VLEN` means the number of architectural SIMD lanes, not bytes
  - Vector register width depends on element type
2. Element type = float32
3. number of vector register = 16
  - v0 ~ v15
4. number of scalar register = 16
  - r0 ~ r15
  - r0 always reads as 0.
5. Memory: word-addressable
6. VLD/ST: contiguous vector load/store
