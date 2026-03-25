#pragma once
#include "networks.hpp"
#include "rng.hpp"

namespace EDMM {
struct SpringParams {
    double K = 1.0;
    double StepSize = 0.1;
    double Equilibrium = 10.0;
    double Repulsion = 1.0;
    double Friction = 1.0;
};
auto JiggleNodes(SpaceNet& SNet, RNG& RandGen) -> void;
auto SpringUpdate(const SpringParams& Params, SpaceNet& SNet) -> void;
}
