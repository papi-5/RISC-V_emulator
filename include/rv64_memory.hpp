#pragma once

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <vector>

class RV64_memory{
    private:
        std::vector<std::uint8_t> mem_;

    public:
        RV64_memory() = default;
        RV64_memory(std::size_t size);

        std::size_t size();
        bool is_valid(std::uint64_t addr, std::size_t size);
        bool read(std::uint64_t addr, std::uint64_t& reg, std::size_t size);
        bool write(std::uint64_t addr, std::uint64_t reg, std::size_t size);
        bool load_bin(std::ifstream& file, std::size_t size);
};
