#pragma once

#include <limits>

#include "isa.hpp"
#include "machine.hpp"

class Simulator{
    private:
    MachineState state_;
    std::vector<Instruction> program_;

    bool is_branch(const Instruction& inst);
    void execute_branch(const Instruction& inst, std::uint32_t& next_pc);
    void execute(const Instruction& inst);
    void execute(const Instruction& inst, std::uint32_t& next_pc);

    public:
    explicit Simulator(std::size_t memory_size): state_(memory_size) {}
    Simulator(std::size_t memory_size, std::vector<Instruction> program)
        : state_(memory_size), program_(program) {}

    void run();
    void step();
    MachineState& state() { return state_; }
    void insert_program(const std::vector<Instruction>& program);
};
