#include "alg.hpp"
#include <algorithm>
#include <cmath>
#include <thread>

namespace EDMM {
auto JiggleNodes(SpaceNet& SNet, RNG& RandGen) -> void {
    auto& Transforms = SNet.GetNodeTransforms();
    for(auto& T : Transforms){
        T.X = RandGen.RandDouble(-1.0, 1.0);
        T.Y = RandGen.RandDouble(-1.0, 1.0);
    }
}

auto PartialUpdateVelocity(size_t Start,
                           size_t End,
                           const SpringParams& Params,
                           std::vector<NodeTransform>& Transforms,
                           const SpaceNet& SNet) -> void {
    auto N = Transforms.size();
    // compute forces and update velocities
    for(size_t I = Start; I < End; I++){
        auto FX = 0.0;
        auto FY = 0.0;
        for(size_t J = 0; J < N; J++){
            if(I == J) continue;
            auto& NodeA = Transforms[I];
            auto& NodeB = Transforms[J];
            auto Dist = std::hypot(NodeB.X - NodeA.X, NodeB.Y - NodeA.Y);
            auto X = Dist - Params.Equilibrium;
            auto F = 0.0;
            if(SNet.HasEdge(NodeA.NodeName, NodeB.NodeName)){
                F = X * Params.K;
            } else {
                auto ClampedDist = Dist < 1.0 ? 1.0 : Dist;
                F = -Params.Repulsion / (ClampedDist * ClampedDist);
            }
            auto Theta = std::atan2(NodeB.Y - NodeA.Y, NodeB.X - NodeA.X);
            FX += F * std::cos(Theta);
            FY += F * std::sin(Theta);
        }
        Transforms[I].VX += Params.StepSize * FX;
        Transforms[I].VY += Params.StepSize * FY;
    }
}

auto PartialUpdatePos(size_t Start, size_t End, const SpringParams& Params, std::vector<NodeTransform>& Transforms) -> void {
    for(size_t I = Start; I < End; I++){
        Transforms[I].X  += Params.StepSize * Transforms[I].VX;
        Transforms[I].Y  += Params.StepSize * Transforms[I].VY;
        Transforms[I].VX -= Params.StepSize * Params.Friction * Transforms[I].VX;
        Transforms[I].VY -= Params.StepSize * Params.Friction * Transforms[I].VY;
    }
}

auto SpringUpdate(const SpringParams& Params,
                  SpaceNet& SNet) -> void {
    auto& Transforms = SNet.GetNodeTransforms();
    auto N = Transforms.size();
    size_t NumThreads = std::min((size_t)8, N);
    auto NodesPerThread = N / NumThreads;
    auto Rem = N % NumThreads;
    std::vector<std::thread> VelocityThreads;
    for(size_t TI = 0; TI < NumThreads; TI++){
        size_t Start = NodesPerThread*TI;
        size_t End = NodesPerThread*(TI+1);
        if(TI == NumThreads-1) End += Rem;
        VelocityThreads.emplace_back(PartialUpdateVelocity,
                                     Start,
                                     End,
                                     Params,
                                     std::ref(Transforms),
                                     std::ref(SNet));
    }
    for(auto& Thread : VelocityThreads){
        Thread.join();
    }
    
    std::vector<std::thread> PosThreads;
    for(size_t TI = 0; TI < NumThreads; TI++){
        size_t Start = NodesPerThread*TI;
        size_t End = NodesPerThread*(TI+1);
        if(TI == NumThreads-1) End += Rem;
        PosThreads.emplace_back(PartialUpdatePos,
                                 Start,
                                 End,
                                 Params,
                                 std::ref(Transforms));
    }
    for(auto& Thread : PosThreads){
        Thread.join();
    }
}

}
