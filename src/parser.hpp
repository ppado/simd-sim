#pragma once

#include <vector>
#include <istream>
#include <string>
#include "isa.hpp"

std::vector<Instruction> parse_program(std::istream& input);
std::vector<Instruction> parse_file(const std::string& path);
