#include "rng.hpp"
#include <chrono>

namespace EDMM {
RNG::RNG(uint32_t Seed){
    if(Seed == 0){
        auto Dev = std::random_device{};
        if(Dev.entropy() == 0){
            auto Duration = std::chrono::high_resolution_clock::now()
                - std::chrono::high_resolution_clock::time_point::min();
            Seed = Duration.count();
        } else {
        auto Dist = std::uniform_int_distribution{
                std::numeric_limits<uint32_t>::min(),
                std::numeric_limits<uint32_t>::max()};
        Seed = Dist(Dev);
        }
    }
    m_PRNG.seed(Seed);
}

auto RNG::RandInt(int Start, int End) -> int {
    auto Dist = std::uniform_int_distribution<int>{Start, End};
    return Dist(m_PRNG);
}

auto RNG::RandDouble(double Start, double End) -> double {
    auto Dist = std::uniform_real_distribution<double>{Start, End};
    return Dist(m_PRNG);
}
}
