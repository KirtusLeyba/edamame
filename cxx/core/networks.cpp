#include "networks.hpp"
#include <stdexcept>

namespace EDMM {

auto SpaceNet::Clear() -> void {
    m_Nodes.clear();
    m_Adj.clear();
    m_NodeTransforms.clear();
}
auto SpaceNet::HasNode(std::string_view NodeName) const -> bool {
    if(m_Nodes.contains(NodeName)){
        if(!m_Adj.contains(NodeName)) {
            throw std::runtime_error("net has node, but it is not in adj");
        }
        return true;
    }
    return false;
}
auto SpaceNet::AddNode(std::string_view NodeName) -> void {
    if(m_Nodes.contains(NodeName)) {
        throw std::runtime_error("node already exists");
    }
    m_Nodes.emplace(NodeName);
    m_Adj.emplace(NodeName, NodeSet{});
    m_NodeTransforms.emplace_back(std::string{NodeName},
                                  0.0, 0.0, 0.0, 0.0);
}
auto SpaceNet::AddNodeIfMissing(std::string_view NodeName) -> void {
    if(!m_Nodes.contains(NodeName)) {
        m_Nodes.emplace(NodeName);
        m_Adj.emplace(NodeName, NodeSet{});
        m_NodeTransforms.emplace_back(std::string{NodeName}, 0.0, 0.0, 0.0, 0.0);
    }
}
auto SpaceNet::AddEdge(std::string_view NodeAName,
                       std::string_view NodeBName) -> void {
    if(!HasNode(NodeAName) || !HasNode(NodeBName)) {
        throw std::runtime_error("cannot add edge: one or both nodes do not exist");
    }
    if(HasEdge(NodeAName, NodeBName)) {
        throw std::runtime_error("edge already exists");
    }
    m_Adj.find(NodeAName)->second.emplace(NodeBName);
    m_Adj.find(NodeBName)->second.emplace(NodeAName);
}
auto SpaceNet::GetNodeTransforms() -> std::vector<NodeTransform>& {
    return m_NodeTransforms;
}
auto SpaceNet::GetNodeTransforms() const -> const std::vector<NodeTransform>& {
    return m_NodeTransforms;
}
auto SpaceNet::HasEdge(std::string_view NodeAName,
                       std::string_view NodeBName) const -> bool {
    if(!HasNode(NodeAName) || !HasNode(NodeBName)) return false;
    if(m_Adj.find(NodeAName)->second.contains(NodeBName)){
        if(!m_Adj.find(NodeBName)->second.contains(NodeAName)){
            throw std::runtime_error("net should be undirected but has asymetric nodes in adj map");
        }
        return true;
    }
    return false;
}

}
