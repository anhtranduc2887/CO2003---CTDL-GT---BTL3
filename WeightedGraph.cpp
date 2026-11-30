#include "WeightedGraph.h"

WeightedGraph::WeightedGraph() {}
int WeightedGraph::addVertex() {
    // TODO Q2
    adj.push_back(vector<Edge>());
    return (int)(adj.size() - 1);
}

bool WeightedGraph::addEdge(int from, int to, int minutes, int routeId) {
    // TODO Q2
    int n = (int)adj.size();
    if(from < 0 || from >= n || to < 0 || to >= n 
        || from == to || minutes <= 0 || routeId < 0) return false;
    for(int i = 0; i < (int)adj[from].size(); ++i){
        if(adj[from][i].to == to && adj[from][i].routeId == routeId){
            adj[from][i].minutes = minutes;
            return true;
        }
    }
    Edge newEdge(to, minutes, routeId);
    adj[from].push_back(newEdge);
    return true;
}

std::vector<Edge> WeightedGraph::neighbors(int from) const {
    // TODO Q2
    if(from < 0 || from >= (int)adj.size()) return vector<Edge>();
    return adj[from];
}

PathResult WeightedGraph::bfs(int source, int target) const {
    (void)source; (void)target;
    return PathResult(); // TODO Q3
}
PathResult WeightedGraph::dijkstra(int source, int target) const {
    (void)source; (void)target;
    return PathResult(); // TODO Q4
}
std::vector<long long> WeightedGraph::shortestTimesFrom(int source) const {
    (void)source;
    return {}; // TODO Q4
}
