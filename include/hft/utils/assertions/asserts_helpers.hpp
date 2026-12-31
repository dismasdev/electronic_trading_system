#pragma once
#include <cstdlib>
#include <iostream>
#include <string_view>

namespace hft::assertions{

inline void hft_assert(bool cond,std::string_view msg) noexcept{
    if(!cond) [[unlikely]]{
        std::cerr << msg << '\n';
        std::exit(EXIT_FAILURE);
    }

    


}

[[noreturn]]
inline void FATAL(std::string_view msg) noexcept {
    std::cerr << msg <<'\n';
    std::exit(EXIT_FAILURE);
}

}