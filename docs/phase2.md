# SIMD Simulator Design Phase 2
## GOAL
- Support control flow / loop to support ISA

## Supported instruction
```text
# scalar instructions to calculate address/loop counter
ADDI rd, ra, imm  # rd = ra + imm
ADD rd, ra, rb    # rd = ra + rb
# control flow
JMP label
BEQ ra, rb, label
# additional vector operations
VMUL vd, va, vb
VMAC vd, va, vb
```

## Parser modification
- parser collect label, and convert it into target PC

## Statistics
- instruction count
- opcode cound
- simulated cycle 
  - assume no pipeline: sum of instruction latency
