#include "simulator.hpp"

void Simulator::run(){
    while(!state_.halted){
        step();
    }
}

void Simulator::step(){
    assert(state_.pc < program_.size());

    std::uint32_t next_pc = state_.pc + 1;
    const Instruction& inst = program_[state_.pc];
    execute(inst, next_pc);
    state_.pc = next_pc;
}

void Simulator::execute(const Instruction& inst, std::uint32_t& next_pc){
    if(false){  // if branch instruction
        // check branch condition
        // and modify next_pc
    } else{
        execute(inst);
    }
    if(state_.halted) next_pc = state_.pc;
}

// VLD VST VADD HALT
// VLD  vd, rs, imm  # vd = mem[scalar_reg[rs] + imm ... + 15]
// VST  vs, rs, imm  # mem[...] = vs
void Simulator::execute(const Instruction& inst){

    switch(inst.opcode){
        case Opcode::HALT:
            state_.halted = true;
            break;

        case Opcode::VADD:
        {
            auto va = state_.vector_regs.read(inst.va);
            auto vb = state_.vector_regs.read(inst.vb);
            VectorRegister vd;
            for(std::size_t i=0; i<VLEN; ++i){
                vd[i] = va[i] + vb[i];
            }
            state_.vector_regs.write(inst.vd, vd);
            break;
        }

        case Opcode::VLD:
        {
            std::uint32_t mem_offset = state_.scalar_regs.read(inst.rs) + inst.imm;
            state_.vector_regs.write(inst.vd, state_.memory.vload(mem_offset));
            break;
        }

        case Opcode::VST:
        {
            std::uint32_t mem_offset = state_.scalar_regs.read(inst.rs) + inst.imm;
            state_.memory.vstore(mem_offset, state_.vector_regs.read(inst.vs));
            break;
        }
    }

}

void Simulator::insert_program(const std::vector<Instruction>& program){
    program_ = program;
    state_.halted = false;
    state_.pc = 0;
}
