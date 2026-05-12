#include "isa.hpp"
#include "machine.hpp"
#include "simulator.hpp"
#include "parser.hpp"
#include <iostream>
#include <iomanip>

int main(){
    // generate test program
    std::vector<Instruction> program;
    // program.emplace_back(Instruction{.opcode=Opcode::VLD, .vd=0, .rs=0, .imm=0});
    // program.emplace_back(Instruction{.opcode=Opcode::VLD, .vd=1, .rs=0, .imm=16});
    // program.emplace_back(Instruction{.opcode=Opcode::VLD, .vd=2, .rs=0, .imm=32});
    // program.emplace_back(Instruction{.opcode=Opcode::VLD, .vd=3, .rs=0, .imm=48});
    // program.emplace_back(Instruction{.opcode=Opcode::VADD, .vd=4, .va=0, .vb=1});
    // program.emplace_back(Instruction{.opcode=Opcode::VADD, .vd=3, .va=2, .vb=3});
    // program.emplace_back(Instruction{.opcode=Opcode::VST, .vs=3, .rs=0, .imm=64});
    // program.emplace_back(Instruction{.opcode=Opcode::VST, .vs=4, .rs=0, .imm=80});
    // program.emplace_back(Instruction{.opcode=Opcode::HALT});
    program = parse_file("examples/vector_add.s");

    // init simulator
    Simulator sim(128, program);
    for(std::size_t i=0; i<64; ++i){
        float value = static_cast<float>(i) * 0.1;
        sim.state().memory.poke(i, value);
    }

    // run simulation
    sim.run();

    // check internal state
    std::cout << "=== MEMORY ===" << std::endl;
    for(std::size_t i=0; i<128/8; ++i){
        std::cout << "[" << std::setw(3) << i*8 << "] ";
        for(std::size_t j=i*8; j<i*8+8; ++j){
            std::cout << std::fixed << std::setprecision(1) << std::setw(4) << sim.state().memory.peek(j) << " ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;

    std::cout << "=== VREG ===" << std::endl;
    for(std::size_t i=0; i<16; ++i){
        std::cout << "[" << std::setw(2) << i << "] ";
        const VectorRegister vreg = sim.state().vector_regs.read(i);
        for(std::size_t j=0; j<16; ++j){
            std::cout << std::fixed << std::setprecision(1) << std::setw(4) << vreg[j] << " ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;

    return 0;
}
