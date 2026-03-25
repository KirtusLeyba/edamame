#include <vector>
#include <string>
#include <stdexcept>

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "alg.hpp"
#include "rng.hpp"

namespace py = pybind11;

using NodeList = std::vector<std::string>;
using PosDict = std::unordered_map<std::string, std::tuple<double, double>>;
auto SpringLayoutCore(NodeList AllNodes,
                      NodeList NodesA,
                      NodeList NodesB,
                      uint Seed,
                      int Steps,
                      double K,
                      double StepSize,
                      double Equilibrium,
                      double Repulsion,
                      double Friction) -> PosDict {
    if(NodesA.size() != NodesB.size()){
        throw std::invalid_argument("both NodeLists should be equal length");
    }
    auto Params = EDMM::SpringParams{K,
                                     StepSize,
                                     Equilibrium,
                                     Repulsion,
                                     Friction};
    auto SNet = EDMM::SpaceNet{};
    auto RandGen = EDMM::RNG{Seed};
    for(const auto& Node : AllNodes){
        SNet.AddNode(Node);
    }
    for(size_t Idx = 0; Idx < NodesA.size(); Idx++){
        SNet.AddEdge(NodesA[Idx], NodesB[Idx]);
    }

    EDMM::JiggleNodes(SNet, RandGen);
    for(int TS = 0; TS < Steps; TS++){
        EDMM::SpringUpdate(Params,SNet);
    }
    auto Result = PosDict{};
    const auto& FinalTransforms = SNet.GetNodeTransforms();
    for(const auto& T : FinalTransforms){
        Result[T.NodeName] = std::make_tuple(T.X, T.Y);
    }
    return Result;
}

PYBIND11_MODULE(edamamecore, m, py::mod_gil_not_used()) {
    m.doc() = "fast network visualization toolkit";
    m.def("SpringLayoutCore", &SpringLayoutCore, "Uses a spring layout algorithm to place network nodes");
}

