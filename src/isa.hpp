#pragma once
#include <cstdint>

enum class Opcode{
    VLD,
    VST,
    VADD,
    ADDI,
    ADD,
    JMP,
    BEQ,
    VMUL,
    VMAC,
    HALT,
};

struct Instruction{
    Opcode opcode;
    bool valid = true;

    int vd = -1;
    int vs = -1;
    int va = -1;
    int vb = -1;
    int rd = -1;
    int rs = -1;
    int ra = -1;
    int rb = -1;
    int imm = 0;
    std::uint32_t label = 0;

    static Instruction invalid(){
        Instruction inst;
        inst.valid = false;
        return inst;
    }
};
