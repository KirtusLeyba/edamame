#include "networks.hpp"
#include <print>

constexpr auto GREEN = "\033[32m";
constexpr auto RED   = "\033[31m";
constexpr auto RESET = "\033[0m";

auto TestClear() -> bool {
    auto SNet = EDMM::SpaceNet{};
    SNet.AddNode("A");
    SNet.AddNode("B");
    SNet.AddNode("C");
    SNet.Clear();
    if(SNet.HasNode("A") ||
       SNet.HasNode("B") ||
       SNet.HasNode("C")){
        return false;
    }
    if(SNet.GetNodeTransforms().size() != 0) return false;
    return true;
}

auto TestHasNode() -> bool {
    auto SNet = EDMM::SpaceNet{};
    SNet.AddNode("A");
    if(!SNet.HasNode("A")) return false;
    if(SNet.HasNode("B")) return false;
    return true;
}

auto TestAddNodeDuplicateThrows() -> bool {
    auto SNet = EDMM::SpaceNet{};
    SNet.AddNode("A");
    try {
        SNet.AddNode("A");
        return false;
    } catch(const std::runtime_error&) {
        return true;
    }
}

auto TestAddNodeIfMissing() -> bool {
    auto SNet = EDMM::SpaceNet{};
    SNet.AddNodeIfMissing("A");
    if(!SNet.HasNode("A")) return false;
    // should not throw on duplicate
    try {
        SNet.AddNodeIfMissing("A");
    } catch(...) {
        return false;
    }
    if(!SNet.HasNode("A")) return false;
    return true;
}

auto TestHasEdge() -> bool {
    auto SNet = EDMM::SpaceNet{};
    SNet.AddNode("A");
    SNet.AddNode("B");
    SNet.AddEdge("A", "B");
    if(!SNet.HasEdge("A", "B")) return false;
    if(!SNet.HasEdge("B", "A")) return false; // undirected
    if(SNet.HasEdge("A", "A")) return false;  // self-edge not added
    return true;
}

auto TestHasEdgeMissingNodes() -> bool {
    auto SNet = EDMM::SpaceNet{};
    SNet.AddNode("A");
    if(SNet.HasEdge("A", "B")) return false;
    if(SNet.HasEdge("B", "A")) return false;
    return true;
}

auto TestAddEdgeDuplicateThrows() -> bool {
    auto SNet = EDMM::SpaceNet{};
    SNet.AddNode("A");
    SNet.AddNode("B");
    SNet.AddEdge("A", "B");
    try {
        SNet.AddEdge("A", "B");
        return false;
    } catch(const std::runtime_error&) {
        return true;
    }
}

auto TestAddNodeIfMissingAddsTransform() -> bool {
    auto SNet = EDMM::SpaceNet{};
    SNet.AddNodeIfMissing("A");
    SNet.AddNodeIfMissing("A"); // duplicate, should not add a second transform
    const auto& Transforms = SNet.GetNodeTransforms();
    if(Transforms.size() != 1) return false;
    if(Transforms[0].NodeName != "A") return false;
    return true;
}

auto TestGetNodeTransformsMutable() -> bool {
    auto SNet = EDMM::SpaceNet{};
    SNet.AddNode("A");
    SNet.AddNode("B");
    auto& Transforms = SNet.GetNodeTransforms();
    if(Transforms.size() != 2) return false;
    Transforms[0].X = 5.0;
    if(SNet.GetNodeTransforms()[0].X != 5.0) return false;
    return true;
}

auto TestGetNodeTransformsConst() -> bool {
    auto SNet = EDMM::SpaceNet{};
    SNet.AddNode("A");
    SNet.AddNode("B");
    const auto& CSNet = SNet;
    const auto& Transforms = CSNet.GetNodeTransforms();
    if(Transforms.size() != 2) return false;
    if(Transforms[0].NodeName != "A") return false;
    if(Transforms[1].NodeName != "B") return false;
    return true;
}

auto TestGetNodeTransformsDefaultValues() -> bool {
    auto SNet = EDMM::SpaceNet{};
    SNet.AddNode("A");
    const auto& T = SNet.GetNodeTransforms()[0];
    if(T.X != 0.0 || T.Y != 0.0 || T.VX != 0.0 || T.VY != 0.0) return false;
    return true;
}

auto TestAddEdgeMissingNodeThrows() -> bool {
    auto SNet = EDMM::SpaceNet{};
    SNet.AddNode("A");
    try {
        SNet.AddEdge("A", "B");
        return false;
    } catch(const std::runtime_error&) {
        return true;
    }
}

int main(){
    auto NumTests = 0;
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

    RunTest(TestClear(),                    "TestClear()");
    RunTest(TestHasNode(),                  "TestHasNode()");
    RunTest(TestAddNodeDuplicateThrows(),   "TestAddNodeDuplicateThrows()");
    RunTest(TestAddNodeIfMissing(),         "TestAddNodeIfMissing()");
    RunTest(TestHasEdge(),                  "TestHasEdge()");
    RunTest(TestHasEdgeMissingNodes(),      "TestHasEdgeMissingNodes()");
    RunTest(TestAddEdgeDuplicateThrows(),   "TestAddEdgeDuplicateThrows()");
    RunTest(TestAddEdgeMissingNodeThrows(),    "TestAddEdgeMissingNodeThrows()");
    RunTest(TestAddNodeIfMissingAddsTransform(), "TestAddNodeIfMissingAddsTransform()");
    RunTest(TestGetNodeTransformsMutable(),      "TestGetNodeTransformsMutable()");
    RunTest(TestGetNodeTransformsConst(),      "TestGetNodeTransformsConst()");
    RunTest(TestGetNodeTransformsDefaultValues(),"TestGetNodeTransformsDefaultValues()");

    std::println("{}Passed {} of {} tests!{}", RESET, NumPassed, NumTests, RESET);
}
