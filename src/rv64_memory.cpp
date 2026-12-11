#include <cstddef>
#include <cstdint>
#include <vector>
#include <fstream>
#include "rv64_memory.hpp"

RV64_memory::RV64_memory(std::size_t size) : mem_(size, 0) {}

std::size_t RV64_memory::size(){ return mem_.size(); }

bool RV64_memory::is_valid(std::uint64_t addr, std::size_t size)
{
    return (addr + size - 1 < mem_.size());
}

bool RV64_memory::read(std::uint64_t addr, std::uint64_t& reg, std::size_t size)
{
    if (!is_valid(addr, size) || size > 8){
        return false;
    }

    reg = 0;
    for (std::size_t i = 0; i < size; i++){
        reg |= (static_cast<std::uint64_t>(mem_[addr + i]) << (i * 8));
    }

    return true;
}

bool RV64_memory::write(std::uint64_t addr, std::uint64_t reg, std::size_t size)
{
    if (!is_valid(addr, size) || size > 8){
        return false;
    }

    for (std::size_t i = 0; i < size; i++){
        mem_[addr + i] = static_cast<std::uint8_t>(reg >> (i * 8));
    }

    return true;
}

bool RV64_memory::load_bin(std::ifstream& file, std::size_t size)
{
    if (size > mem_.size()){
        return false;
    }

    if (!file.read(reinterpret_cast<char*>(mem_.data()), size)){
        return false;
    }

    return true;
}
