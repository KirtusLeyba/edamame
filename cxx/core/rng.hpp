#pragma once
#include <random>

namespace EDMM {
class RNG {
    public:
        RNG(uint32_t Seed);
        auto RandInt(int Start, int End) -> int;
        auto RandDouble(double Start, double End) -> double;
    private:
        std::mt19937 m_PRNG;
};
}
