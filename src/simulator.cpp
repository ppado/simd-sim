#include "simulator.hpp"

// helper functions
uint32_t imm_addr_calc(std::uint32_t base, int imm, std::string opcode){
    std::uint32_t mem_addr = base;
    if(imm >= 0){
        uint32_t delta = static_cast<uint32_t>(imm);
        if(mem_addr > std::numeric_limits<uint32_t>::max() - delta){
            throw std::runtime_error("[Simulator] Memory address overflow: " + opcode);
        }
        mem_addr += delta;
    } else{
        uint32_t delta = static_cast<uint32_t>(-(int64_t)imm);
        if(mem_addr < delta){
            throw std::runtime_error("[Simulator] Memory address underflow: " + opcode);
        }
        mem_addr -= delta;
    }

    return mem_addr;
}

void Simulator::run(){
    while(!state_.halted){
        step();
    }
}

void Simulator::step(){
    assert(state_.pc < program_.size());

    std::uint32_t next_pc = state_.pc + 1;  // next_pc is already set to the next instruction
    const Instruction& inst = program_[state_.pc];
    execute(inst, next_pc);
    state_.pc = next_pc;
}

bool Simulator::is_branch(const Instruction& inst){
    return (inst.opcode == Opcode::JMP) || (inst.opcode == Opcode::BEQ);
}

void Simulator::execute(const Instruction& inst, std::uint32_t& next_pc){
    if(is_branch(inst)){  // if branch instruction
        // check branch condition
        // and modify next_pc
        execute_branch(inst, next_pc);
    } else{
        execute(inst);
    }
    if(state_.halted) next_pc = state_.pc;
}

void Simulator::execute_branch(const Instruction& inst, std::uint32_t& next_pc){
    
    switch(inst.opcode){
        case Opcode::JMP:
            next_pc = inst.label;
            break;

        case Opcode::BEQ:
            {
                auto ra = state_.scalar_regs.read(inst.ra);
                auto rb = state_.scalar_regs.read(inst.rb);
                if(ra == rb){
                    next_pc = inst.label;
                }
                break;
            }
        default:
            assert(false);
    }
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

        case Opcode::VMUL:
        {
            auto va = state_.vector_regs.read(inst.va);
            auto vb = state_.vector_regs.read(inst.vb);
            VectorRegister vd;
            for(std::size_t i=0; i<VLEN; ++i){
                vd[i] = va[i] * vb[i];
            }
            state_.vector_regs.write(inst.vd, vd);
            break;
        }

        case Opcode::VMAC:
        {
            auto va = state_.vector_regs.read(inst.va);
            auto vb = state_.vector_regs.read(inst.vb);
            auto vd = state_.vector_regs.read(inst.vd);
            for(std::size_t i=0; i<VLEN; ++i){
                vd[i] += va[i] * vb[i];
            }
            state_.vector_regs.write(inst.vd, vd);
            break;
        }

        case Opcode::VLD:
        {
            std::uint32_t mem_addr = state_.scalar_regs.read(inst.rs);
            mem_addr = imm_addr_calc(mem_addr, inst.imm, "VLD");

            state_.vector_regs.write(inst.vd, state_.memory.vload(mem_addr));
            break;
        }

        case Opcode::VST:
        {
            std::uint32_t mem_addr = state_.scalar_regs.read(inst.rs);
            mem_addr = imm_addr_calc(mem_addr, inst.imm, "VST");

            state_.memory.vstore(mem_addr, state_.vector_regs.read(inst.vs));
            break;
        }

        case Opcode::ADDI:
        {
            auto ra = state_.scalar_regs.read(inst.ra);
            auto imm = inst.imm;
            uint32_t result = imm_addr_calc(ra, imm, "ADDI");
            state_.scalar_regs.write(inst.rd, result);
            break;
        }

        case Opcode::ADD:
        {
            auto ra = state_.scalar_regs.read(inst.ra);
            auto rb = state_.scalar_regs.read(inst.rb);
            state_.scalar_regs.write(inst.rd, ra + rb);
            break;
        }

        default:
            assert(false);
    }

}

void Simulator::insert_program(const std::vector<Instruction>& program){
    program_ = program;
    state_.halted = false;
    state_.pc = 0;
}
