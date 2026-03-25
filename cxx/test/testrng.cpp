#include "rng.hpp"
#include <print>

constexpr auto GREEN = "\033[32m";
constexpr auto RED   = "\033[31m";
constexpr auto RESET = "\033[0m";

auto TestRandIntInRange() -> bool {
    auto Gen = EDMM::RNG{42};
    for(int I = 0; I < 1000; I++){
        auto Val = Gen.RandInt(-10, 10);
        if(Val < -10 || Val > 10) return false;
    }
    return true;
}

auto TestRandIntSeeded() -> bool {
    auto GenA = EDMM::RNG{42};
    auto GenB = EDMM::RNG{42};
    for(int I = 0; I < 100; I++){
        if(GenA.RandInt(0, 1000) != GenB.RandInt(0, 1000)) return false;
    }
    return true;
}

auto TestRandIntDifferentSeeds() -> bool {
    auto GenA = EDMM::RNG{1};
    auto GenB = EDMM::RNG{2};
    // Extremely unlikely all 100 values match with different seeds
    auto AllMatch = true;
    for(int I = 0; I < 100; I++){
        if(GenA.RandInt(0, 1000000) != GenB.RandInt(0, 1000000)){
            AllMatch = false;
            break;
        }
    }
    return !AllMatch;
}

auto TestRandDoubleInRange() -> bool {
    auto Gen = EDMM::RNG{42};
    for(int I = 0; I < 1000; I++){
        auto Val = Gen.RandDouble(-1.0, 1.0);
        if(Val < -1.0 || Val > 1.0) return false;
    }
    return true;
}

auto TestRandDoubleSeeded() -> bool {
    auto GenA = EDMM::RNG{42};
    auto GenB = EDMM::RNG{42};
    for(int I = 0; I < 100; I++){
        if(GenA.RandDouble(0.0, 1.0) != GenB.RandDouble(0.0, 1.0)) return false;
    }
    return true;
}

auto TestZeroSeedNoCrash() -> bool {
    try {
        auto Gen = EDMM::RNG{0};
        Gen.RandInt(0, 100);
        Gen.RandDouble(0.0, 1.0);
    } catch(...) {
        return false;
    }
    return true;
}

int main(){
    auto NumTests  = 0;
    auto NumPassed = 0;

    auto RunTest = [&](bool Result, const char* Name) {
        NumTests++;
        if(!Result){
            std::println("{}[FAILED]{} {}", RED, RESET, Name);
        } else {
            std::println("{}[PASSED]{} {}", GREEN, RESET, Name);
            NumPassed++;
        }
    };

    RunTest(TestRandIntInRange(),       "TestRandIntInRange()");
    RunTest(TestRandIntSeeded(),        "TestRandIntSeeded()");
    RunTest(TestRandIntDifferentSeeds(),"TestRandIntDifferentSeeds()");
    RunTest(TestRandDoubleInRange(),    "TestRandDoubleInRange()");
    RunTest(TestRandDoubleSeeded(),     "TestRandDoubleSeeded()");
    RunTest(TestZeroSeedNoCrash(),      "TestZeroSeedNoCrash()");

    std::println("{}Passed {} of {} tests!{}", RESET, NumPassed, NumTests, RESET);
}
