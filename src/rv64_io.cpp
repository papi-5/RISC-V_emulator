#include <iostream>
#include <algorithm>
#include <fstream>
#include <cstddef>
#include <string>
#include <string_view>
#include <charconv>
#include <vector>
#include "rv64_io.hpp"

#define MIN_MEMORY static_cast<size_t>(64 * 1024)
#define MAX_MEMORY static_cast<size_t>(16 * 1024 * 1024)

void clip_size(std::size_t& size)
{
    size = std::min(MAX_MEMORY, std::max(MIN_MEMORY, size));
}

bool parse_size(std::string memory_s, std::size_t& size)
{
    if (memory_s.empty()){
        return false;
    }

    int pow;
    if (memory_s.back() == 'K'){
        pow = 10;
    } else if (memory_s.back() == 'M'){
        pow = 20;
    } else {
        return false;
    }

    std::string_view sub_view(memory_s.data(), memory_s.size() - 1);
    int res = 0;
    auto [ptr, ec] = std::from_chars(sub_view.data(), sub_view.data() + sub_view.size(), res);
    if (ec == std::errc{} && ptr == sub_view.data() + sub_view.size()){
        size = static_cast<std::size_t>(res * (1 << pow));
        return true;
    }

    return false;
}

bool parse_args(std::vector<std::string>& args, Conf& conf)
{
    for (long unsigned int i = 0; i < args.size(); i++){
        if (args[i] == "-h" || args[i] == "--help"){
            std::cout << "Usage" << std::endl;
        } else if (args[i] == "-f" || args[i] == "--file"){
            conf.file_name = args[++i];
        } else if (args[i] == "-m" || args[i] == "--memory"){
            if (!parse_size(args[++i], conf.size)){
                return false;
            }
        } else {
            return false;
        }
    }
    clip_size(conf.size);

    return true;
}

bool open_file(std::ifstream& file, std::size_t& size, const std::string& file_name)
{
    file.open(file_name, std::ios::binary | std::ios::ate);
    if (!file.is_open()){
        return false;
    }

    std::streamsize ssize = file.tellg();
    if (ssize <= 0){
        return false;
    }

    size = static_cast<size_t>(ssize);
    file.seekg(0, std::ios::beg);

    return true;
}
