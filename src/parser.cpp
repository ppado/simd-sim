#include "parser.hpp"
#include "isa.hpp"
#include "machine.hpp"
#include <string>
#include <cctype>
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <cassert>

std::string normalize_line(const std::string &line){
    std::size_t start = 0;
    std::size_t end = line.size();

    // eliminate head space
    while(start < end && std::isspace(static_cast<unsigned char>(line[start]))){
        ++start;
    }

    // eliminate tail space
    while(end > start && std::isspace(static_cast<unsigned char>(line[end-1]))){
        --end;
    }

    std::string result;
    result.reserve(end-start);

    // eliminate comma
    for(std::size_t i=start; i<end; ++i){
        if(line[i] != ','){
            result.push_back(line[i]);
        } else {
            result.push_back(' ');
        }
    }

    return result;
}

std::vector<std::string> tokenize(const std::string& line){
    std::istringstream iss(line);
    std::vector<std::string> tokens;
    std::string token;

    while(iss >> token){
        if(token.rfind("//", 0) == 0) break;
        tokens.push_back(token);
    }

    return tokens;
}

int parse_vreg(const std::string& token){
    if(token.empty() || (token[0] != 'v' && token[0] != 'V')){
        throw std::runtime_error("[Parser] Expected vector register, but "
                                + token + " entered.");
    }

    size_t pos;
    int idx = std::stoi(token.substr(1), &pos);
    if(pos != token.size()-1){
        throw std::runtime_error("[Parser] Operand has trailing character: " + token);
    } else if(idx >= 0 && idx < static_cast<int>(NUM_VECTOR_REGS)){
        return idx;
    } else{
        throw std::runtime_error("[Parser] Vector register index out of bound: " + token);
    }
}

int parse_sreg(const std::string& token){
    if(token.empty() || (token[0] != 'r' && token[0] != 'R')){
        throw std::runtime_error("[Parser] Expected scalar register, but "
                                + token + " entered.");
    }

    size_t pos;
    int idx = std::stoi(token.substr(1), &pos);
    if(pos != token.size()-1){
        throw std::runtime_error("[Parser] Operand has trailing character: " + token);
    } else if(idx >= 0 && idx < static_cast<int>(NUM_SCALAR_REGS)){
        return idx;
    } else{
        throw std::runtime_error("[Parser] Scalar register index out of bound: " + token);
    }
}

int parse_imm(const std::string& token){
    if(token.empty()){
        throw std::runtime_error("[Parser] Expected immediate value, but nothing entered");
    }

    int imm;
    size_t pos;
    try{
        imm = std::stoi(token, &pos);
        if(pos != token.size()){
            throw std::runtime_error("[Parser] Operand has trailing character: " + token);
        }
        return imm;
    }
    catch(std::invalid_argument& e){
        throw std::runtime_error("[Parser] Expected immediate value, but "
                                + token + " entered.");
    }
    catch(std::out_of_range& e){
        throw std::runtime_error("[Parser] Entered immediate value out of range: " + token);
    }
}

Opcode parse_op(const std::string& token){
    if(token == "HALT") return Opcode::HALT;
    if(token == "VLD") return Opcode::VLD;
    if(token == "VST") return Opcode::VST;
    if(token == "VADD") return Opcode::VADD;
    throw std::runtime_error("[Parser] UNKNOWN OPCODE: " + token);
}

Instruction parse_line(const std::string& line){
    std::vector<std::string> tokens = tokenize(normalize_line(line));
    if(tokens.empty()){
        return Instruction::invalid();
    }

    switch(parse_op(tokens[0])){
        case Opcode::HALT:
        {
            if(tokens.size() != 1){
                throw std::runtime_error("[Parser] HALT didn't expect any operands");
            }
            return Instruction{.opcode=Opcode::HALT};
        }
        case Opcode::VLD:
        {
            if(tokens.size() != 4){
                throw std::runtime_error("[Parser] VLD expects 3 operands");
            }
            int vd = parse_vreg(tokens[1]);
            int rs = parse_sreg(tokens[2]);
            int imm = parse_imm(tokens[3]);
            return Instruction{.opcode=Opcode::VLD, .vd=vd, .rs=rs, .imm=imm};
        }
        case Opcode::VST:
        {
            if(tokens.size() != 4){
                throw std::runtime_error("[Parser] VST expects 3 operands");
            }
            int vs = parse_vreg(tokens[1]);
            int rs = parse_sreg(tokens[2]);
            int imm = parse_imm(tokens[3]);
            return Instruction{.opcode=Opcode::VST, .vs=vs, .rs=rs, .imm=imm};
        }
        case Opcode::VADD:
        {
            if(tokens.size() != 4){
                throw std::runtime_error("[Parser] VADD expects 3 operands");
            }
            int vd = parse_vreg(tokens[1]);
            int va = parse_vreg(tokens[2]);
            int vb = parse_vreg(tokens[3]);
            return Instruction{.opcode=Opcode::VADD, .vd=vd, .va=va, .vb=vb};
        }
    }
}

std::vector<Instruction> parse_program(std::istream& input){
    std::vector<Instruction> program;
    std::string line;
    while(std::getline(input, line)){
        Instruction inst = parse_line(line);
        if(inst.valid){
            program.push_back(inst);
        }
    }
    return program;
}

std::vector<Instruction> parse_file(const std::string& path){
    std::ifstream file(path);

    if(!file.is_open()){
        throw std::runtime_error("[Parser] Failed to open program file: " + path);
    }

    return parse_program(file);
}
