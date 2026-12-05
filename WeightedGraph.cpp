#include "WeightedGraph.h"
const long long UNREACHABLE = LLONG_MAX;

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
    int n = (int)adj.size();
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

void WeightedGraph::helper(int source, vector<long long>& dis, vector<int>& parent) const {
    int n = (int)adj.size();
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> q;
    dis.assign(n, UNREACHABLE);
    parent.assign(n, -1);
    dis[source] = 0;
    q.push({0, source});
    while(!q.empty()){
        pair<long long, int> top = q.top();
        q.pop();
        long long d = top.first;
        int u = top.second;
        if(d > dis[u]) continue;
        for(int i = 0; i < (int)adj[u].size(); ++i){
            long long newDis = d + adj[u][i].minutes;
            if(newDis < dis[adj[u][i].to]){
                dis[adj[u][i].to] = newDis;
                parent[adj[u][i].to] = u;
                q.push({newDis, adj[u][i].to});
            }
        }
    }
}

PathResult WeightedGraph::dijkstra(int source, int target) const {
    // TODO Q4
    int n = (int)adj.size();
    if(source < 0 || source >= n || target < 0 || target >= n) return PathResult();
    if(source == target){
        PathResult res;
        res.vertices.push_back(source);
        res.totalMinutes = 0;
        return res;
    }
    vector<long long> dis(n, -1);
    vector<int> parent(n, -1);
    helper(source, dis, parent);
    if(dis[target] == UNREACHABLE) return PathResult();
    int cur = target;
    vector<int> vertex;
    while(cur != source){
        vertex.push_back(cur);
        cur = parent[cur];
    }
    vertex.push_back(source);
    reverse(vertex.begin(), vertex.end());
    PathResult res;
    res.vertices = vertex;
    res.totalMinutes = dis[target];
    return res;
}

std::vector<long long> WeightedGraph::shortestTimesFrom(int source) const {
    // TODO Q4
    int n = (int)adj.size();
    if(source < 0 || source >= n) return vector<long long>(n, -1);
    vector<long long> dis(n, -1);
    vector<int> parent(n, -1);
    helper(source, dis, parent);
    for(int i = 0; i < n; ++i){
        if(dis[i] == UNREACHABLE) dis[i] = -1;
    }
    return dis;
}
