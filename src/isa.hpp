#pragma once

enum class Opcode{
    VLD,
    VST,
    VADD,
    HALT,
};

struct Instruction{
    Opcode opcode;
    bool valid = true;

    int vd = -1;
    int vs = -1;
    int va = -1;
    int vb = -1;
    int rs = -1;
    int imm = 0;

    static Instruction invalid(){
        Instruction inst;
        inst.valid = false;
        return inst;
    }
};
