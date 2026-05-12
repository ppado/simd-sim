#pragma once

#include <array>
#include <vector>
#include <cstddef>
#include <cstdint>
#include <cassert>

constexpr std::size_t VLEN = 16;
constexpr std::size_t NUM_SCALAR_REGS = 16;
constexpr std::size_t NUM_VECTOR_REGS = 16;

class ScalarRegisterFile{
    private:
    std::array<std::uint32_t, NUM_SCALAR_REGS> regs_{};

    public:
    std::uint32_t read(std::size_t idx) const {
        assert(idx < regs_.size());
        return (idx == 0) ? 0 : regs_[idx];
    }

    void write(std::size_t idx, std::uint32_t value){
        assert(idx < regs_.size());
        if(idx != 0) {
            regs_[idx] = value;
        }
    }
};

using VectorRegister = std::array<float, VLEN>;
class VectorRegisterFile{
    private:
    std::array<VectorRegister, NUM_VECTOR_REGS> regs_{};
    public:
    const VectorRegister& read(std::size_t idx) const{
        assert(idx < regs_.size());
        return regs_[idx];
    }

    void write(std::size_t idx, const VectorRegister& value){
        assert(idx < regs_.size());
        regs_[idx] = value;
    }
};

class Memory {
    private:
    std::vector<float> data_;

    public:
    explicit Memory(std::size_t size) : data_(size, 0.0f) {}

    VectorRegister vload(std::size_t idx) const{
        assert(idx % VLEN == 0);
        assert(idx + VLEN <= data_.size());

        VectorRegister temp{};
        for(std::size_t i=0; i<VLEN; ++i){
            temp[i] = data_[idx + i];
        }

        return temp;
    }

    void vstore(std::size_t idx, const VectorRegister& value){
        assert(idx % VLEN == 0);
        assert(idx + VLEN <= data_.size());

        for(auto val : value){
            data_[idx++] = val;
        }
    }

    // for debug
    float peek(std::size_t idx) const {
        assert(idx < data_.size());
        return data_[idx];
    }
    void poke(std::size_t idx, float value){
        assert(idx < data_.size());
        data_[idx] = value;
    }
};

struct MachineState{
    uint32_t pc = 0;
    bool halted = false;
    ScalarRegisterFile scalar_regs;
    VectorRegisterFile vector_regs;
    Memory memory;

    explicit MachineState(std::size_t memory_size)
        : memory(memory_size) {}
};
