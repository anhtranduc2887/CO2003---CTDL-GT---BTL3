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
    // TODO Q3
    int n = adj.size();
    if(source < 0 || source >= n || target < 0 || target >= n) return PathResult();
    if(source == target){
        PathResult res;
        res.vertices.push_back(source);
        res.totalMinutes = 0;
        return res;
    }

    vector<bool> visited(n, false);
    vector<int> parent(n);
    vector<int> parentMinutes(n);
    queue<int> q;
    q.push(source);
    visited[source] = true;

    while(!q.empty()){
        int u = q.front();
        q.pop();
        for(int i = 0; i < (int)adj[u].size(); ++i){
            if(!visited[adj[u][i].to]){
                visited[adj[u][i].to] = true;
                parent[adj[u][i].to] = u;
                parentMinutes[adj[u][i].to] = adj[u][i].minutes;
                q.push(adj[u][i].to);
            }
        }
    }

    if(!visited[target]) return PathResult();
    int cur = target;
    vector<int> vertex;
    long long sumMin = 0;
    while(cur != source){
        vertex.push_back(cur);
        sumMin += parentMinutes[cur];
        cur = parent[cur];
    }
    vertex.push_back(source);
    reverse(vertex.begin(), vertex.end());
    PathResult res;
    res.vertices = vertex;
    res.totalMinutes = sumMin;
    return res;
}

PathResult WeightedGraph::dijkstra(int source, int target) const {
    (void)source; (void)target;
    return PathResult(); // TODO Q4
}
std::vector<long long> WeightedGraph::shortestTimesFrom(int source) const {
    (void)source;
    return {}; // TODO Q4
}
