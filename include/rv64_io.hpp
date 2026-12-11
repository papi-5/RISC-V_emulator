#pragma once

#include <cstddef>
#include <fstream>
#include <string>
#include <vector>

struct Conf{
    std::string file_name;
    std::size_t size = 0;
};

bool parse_args(std::vector<std::string>& args, Conf& conf);

bool open_file(std::ifstream& file, std::size_t& size, const std::string& file_name);
