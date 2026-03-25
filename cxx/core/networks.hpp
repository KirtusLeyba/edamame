#pragma once
#include <vector>
#include <string>
#include <string_view>
#include <unordered_set>
#include <unordered_map>

namespace EDMM {

enum class ErrorType {
    DuplicateNode,
    NodeNotInAdj
};

//boiler plate so we can use std::string_view
//to check NodeSets and AdjMaps
struct NodeHash {
  using is_transparent = void;
  auto operator()(std::string_view NodeName) const -> size_t {
      return std::hash<std::string_view>{}(NodeName);
  }
};
struct NodeEqual{
    using is_transparent = void;
    auto operator()(std::string_view A, std::string_view B) const -> bool {
        return A == B;
    }
};
using NodeSet = std::unordered_set<std::string, NodeHash, NodeEqual>;
using AdjMap = std::unordered_map<std::string, NodeSet, NodeHash, NodeEqual>;

struct NodeTransform{
    std::string NodeName;
    double X = 0.0;
    double Y = 0.0;
    double VX = 0.0;
    double VY = 0.0;
};

class SpaceNet{
    public:
    auto Clear() -> void;
    auto HasNode(std::string_view NodeName) const -> bool;
    auto HasEdge(std::string_view NodeAName,
                 std::string_view NodeBName) const -> bool;
    auto AddNode(std::string_view NodeName) -> void;
    auto AddNodeIfMissing(std::string_view NodeName) -> void;
    auto AddEdge(std::string_view NodeAName,
                 std::string_view NodeBName) -> void;
    auto GetNodeTransforms() -> std::vector<NodeTransform>&;
    auto GetNodeTransforms() const -> const std::vector<NodeTransform>&;
    private:
    NodeSet m_Nodes;
    AdjMap m_Adj;
    std::vector<NodeTransform> m_NodeTransforms;
};

}
