#include "project/graph.h"

#include <algorithm>
#include <queue>
#include <stack>
#include <stdexcept>
#include <unordered_set>

Graph::Graph() = default;

bool Graph::empty() const noexcept {
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept {
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept {
    std::size_t count = 0;
    for (const auto& [vertex, neighbors] : adjacency_) {
        count += neighbors.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex& vertex) {
    //if vertex exists return false
    if(adjacency_.count(vertex)==1) return false;
    adjacency_[vertex]={};
    return true;
}

bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
    addVertex(from);
    addVertex(to);

    if(adjacency_.at(from).count(to)==1) return false;

    adjacency_[from][to]=weight;
    return true;
}

bool Graph::removeVertex(const Vertex& vertex) {
    if(adjacency_.find(vertex)==adjacency_.end()) return false;

    adjacency_.erase(vertex);

    for(auto& [v, ads] : adjacency_){
        ads.erase(vertex);
    }

    return true;
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    if(adjacency_.count(from)==0) return false;
    if(adjacency_[from].count(to)==0) return false;
    adjacency_[from].erase(to);
    return true;

}

bool Graph::containsVertex(const Vertex& vertex) const {
    return adjacency_.count(vertex)!=0;
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    if(adjacency_.count(from)==0) return false;
    return adjacency_.at(from).count(to)!=0;
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
    std::vector<Vertex> res;
    if(adjacency_.count(vertex)==0) return {};
    for(const auto& [v,_]: adjacency_.at(vertex)){
        res.push_back(v);
    }
    return res;

}

int Graph::weight(const Vertex& from, const Vertex& to) const {
    if(containsEdge(from,to)){
        return(adjacency_.at(from).at(to));
    }
    return 0;

}

std::size_t Graph::inDegree(const Vertex& vertex) const {
    std::size_t sum=0;

    for(const auto& [v,n] : adjacency_){
        sum+=n.count(vertex);
    }

    return sum;
}

std::size_t Graph::outDegree(const Vertex& vertex) const {
    if(!containsVertex(vertex)) return 0;

    return adjacency_.at(vertex).size();
}
std::vector<Graph::Vertex> Graph::vertices() const {
    std::vector<Vertex> result;
    for (const auto& [vertex, _] : adjacency_) {
        result.push_back(vertex);
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const {
    std::vector<std::pair<Vertex, Vertex>> result;
    for (const auto& [from, neighbors] : adjacency_) {
        for (const auto& [to, _] : neighbors) {
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex& start) const {
    if (!containsVertex(start))
        return {};

    std::vector<Vertex> result;
    std::queue<Vertex> q;
    std::unordered_set<Vertex> visited;

    q.push(start);
    visited.insert(start);

    while (!q.empty()) {
        for (const auto&[v,_] : adjacency_.at(q.front())) {
            if (visited.count(v) == 0) {
                q.push(v);
                visited.insert(v);
            }
        }

        result.push_back(q.front());
        q.pop();
    }

    return result;

}

std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    if (!containsVertex(start))
        return {};

    std::vector<Vertex> result;
    std::stack<Vertex> s;
    std::unordered_set<Vertex> visited;

    s.push(start);

    while(!s.empty()){
        Vertex curr=s.top();
        s.pop();

        if(visited.count(curr)!=0) continue;

        result.push_back(curr);
        visited.insert(curr);

        for(const auto& [v,_] : adjacency_.at(curr)){
            if(visited.count(v)==0){
                s.push(v);
            }
        }
    }
    return result;
}

bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    std::vector<Graph::Vertex> k=bfs(from);
    return (std::find(k.begin(),k.end(),to) != k.end());
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from))
        return {};

    std::vector<Vertex> result;
    std::queue<Vertex> q;
    std::unordered_set<Vertex> visited;
    std::unordered_map<Vertex, Vertex> parent;
    q.push(from);
    visited.insert(from);

    while (!q.empty()) {
        for (const auto&[v,_] : adjacency_.at(q.front())) {
            if (visited.count(v) == 0) {
                q.push(v);
                visited.insert(v);
                parent[v]=q.front();
            }
        }

        q.pop();
    }
        if (visited.count(to) == 0) {
        return {};
    }

    // Reconstruct shortest path
    Vertex current = to;

    while (current != from) {
        result.push_back(current);
        current = parent.at(current);
    }

    result.push_back(from);

    std::reverse(result.begin(), result.end());

    return result;
    
}

std::vector<std::vector<Graph::Vertex>>
Graph::stronglyConnectedComponents() const {
    std::vector<std::vector<Vertex>> result;
    std::vector<Vertex> order = topologicalOrder();
    Graph reversed = transpose();
    std::unordered_map<Vertex, bool> visited;

    for(const Vertex& v : order){
        if(!visited[v]){
            result.push_back(reversed.dfsVisit(v,visited));
        }
    }

    return result;
}
bool Graph::isStronglyConnected() const {
    return stronglyConnectedComponents().size()==1;
}

std::vector<Graph::Vertex> Graph::dfsVisit(
    const Vertex& vertex,
    std::unordered_map<Vertex, bool>& visited
) const {
    std::vector<Vertex> result;
    std::stack<Vertex> s;

    s.push(vertex);

    while(!s.empty()){
        Vertex curr=s.top();
        s.pop();

        if(visited[curr]) continue;

        visited[curr]=true;
        result.push_back(curr);

        for(const auto& [v,w] : adjacency_.at(curr)){
            if(!visited[v]){
                s.push(v);
            }
        }
    }

    return result;
}

std::vector<Graph::Vertex> Graph::topologicalOrder() const {
    std::vector<Vertex> result;
    std::unordered_set<Vertex> visited;

    std::function<void(const Vertex&)> visit = [&](const Vertex& curr){
        visited.insert(curr);

        for(const auto& [to,w] : adjacency_.at(curr)){
            if(visited.count(to)==0){
                visit(to);
            }
        }

        result.push_back(curr);
    };

    for(const auto& [v,neighbors] : adjacency_){
        if(visited.count(v)==0){
            visit(v);
        }
    }

    std::reverse(result.begin(),result.end());
    return result;
}

Graph Graph::transpose() const {
    Graph res;

    for(const auto& [from, neighbors] : adjacency_){
        res.addVertex(from);

        for(const auto& [to, w] : neighbors){
            // Insert the reversed edge 
            res.addEdge(to,from,w);
        }
    }

    return res;
}