#include "BKMove.h"

BKMove::BKMove(std::size_t maxStops) : stopIdtoIndex(maxStops) {} // TODO Q5

bool BKMove::addStop(const std::string& stopId) {
    // TODO Q5
    int n = (int)indextoStopId.size();
    if(stopIdtoIndex.insert(stopId, n)){
        graph.addVertex();
        indextoStopId.push_back(stopId);
        return true;
    }
    return false;
}

bool BKMove::addConnection(const std::string& fromId, const std::string& toId,
                           int minutes, int routeId) {
    // TODO Q5
    int u, v;
    bool check1 = stopIdtoIndex.find(fromId, u);
    bool check2 = stopIdtoIndex.find(toId, v);
    if (check1 && check2){
        return graph.addEdge(u, v, minutes, routeId);
    }
    return false;
}

RouteResult BKMove::findRoute(PathResult path) const {
    RouteResult res;
    if(!path.reachable()) return res;
    for(int i = 0; i < (int)path.vertices.size(); ++i){
        res.stopIds.push_back(indextoStopId[path.vertices[i]]);
    }
    res.totalMinutes = path.totalMinutes;
    return res;
}

RouteResult BKMove::findFewestSegments(const std::string& fromId,
                                       const std::string& toId) const {
    // TODO Q5
    int u, v;
    bool check1 = stopIdtoIndex.find(fromId, u);
    bool check2 = stopIdtoIndex.find(toId, v);
    if(check1 && check2){
        PathResult path = graph.bfs(u, v);
        return findRoute(path);
    }
    return RouteResult();
}

RouteResult BKMove::findFastestRoute(const std::string& fromId,
                                    const std::string& toId) const {
    // TODO Q5
    int u, v;
    bool check1 = stopIdtoIndex.find(fromId, u);
    bool check2 = stopIdtoIndex.find(toId, v);
    if(check1 && check2){
        PathResult path = graph.dijkstra(u, v);
        return findRoute(path);
    }
    return RouteResult();
}

std::vector<ReachableStop> BKMove::findReachableStops(
    const std::string& fromId, long long maxMinutes) const {
    // TODO Q5
    int source;
    if(!stopIdtoIndex.find(fromId, source) || maxMinutes < 0) return {};
    vector<ReachableStop> res;
    vector<long long> dist = graph.shortestTimesFrom(source);
    for(int i = 0; i < (int)indextoStopId.size(); ++i){
        if(i == source) continue;
        if(dist[i] == -1) continue;
        if(dist[i] > maxMinutes) continue;
        res.push_back(ReachableStop(indextoStopId[i], dist[i]));
    }
    sort(res.begin(), res.end(), [](const ReachableStop& a, const ReachableStop& b) {
        if(a.travelMinutes != b.travelMinutes) return a.travelMinutes < b.travelMinutes;
        return a.stopId < b.stopId;
    });
    return res;
}

bool BKMove::helper(int source, int target, int maxTransfers, 
    map<tuple<int, int, int>, long long>& dist, map<tuple<int, int, int>, tuple<int, int, int>>& parent,
    tuple<int, int, int>& endState) const {
    priority_queue<pair<long long, tuple<int, int, int>>, vector<pair<long long, tuple<int, int, int>>>, greater<pair<long long, tuple<int, int, int>>>> pq;
    tuple<int, int, int> start = make_tuple(source, -1, 0);
    dist.clear();
    parent.clear();
    dist[start] = 0;
    pq.push({0, start});
    map<pair<int, int>, int> removeDominator;
    while(!pq.empty()){
        pair<long long, tuple<int, int, int>> cur = pq.top();
        pq.pop();
        long long d = cur.first;
        tuple<int, int, int> state = cur.second;
        int u = get<0>(state);
        int r = get<1>(state);
        int t = get<2>(state);
        if(d > dist[state]) continue;
        pair<int, int> key = {u, r};
        if(removeDominator.find(key) == removeDominator.end()){
            removeDominator[key] = t;
        }
        else{
            if(removeDominator[key] <= t) continue;
            else removeDominator[key] = t;
        }
        if(u == target){
            endState = state;
            return true;
        }
        vector<Edge> neighbors = graph.neighbors(u);
        for(int i = 0; i < (int)neighbors.size(); ++i){
            Edge e = neighbors[i];
            int nt;
            if(r == -1 || e.routeId == r) nt = t;
            else nt = t + 1;
            if(nt > maxTransfers)continue;
            tuple<int, int, int> newState = make_tuple(e.to, e.routeId, nt);
            long long newDist = d + e.minutes;
            if(dist.find(newState) == dist.end() || newDist < dist.find(newState)->second){
                dist[newState] = newDist;
                parent[newState] = state;
                pq.push({newDist, newState});
            }
        }
    }
    return false;
}

JourneyResult BKMove::findBestJourney(const std::string& fromId,
                                      const std::string& toId,
                                      int maxTransfers) const {
    // TODO Q6
    JourneyResult res;
    if(maxTransfers < 0) return res;
    int u, v;
    bool check1 = stopIdtoIndex.find(fromId, u);
    bool check2 = stopIdtoIndex.find(toId, v);
    if(!(check1 && check2)) return res;
    if(u == v){
        res.stopIds.push_back(fromId);
        res.totalMinutes = 0;
        return res;
    }
    int n = (int)indextoStopId.size();
    maxTransfers = std::min(maxTransfers, n);
    map<tuple<int , int , int>, long long> dist;
    map<tuple<int , int , int>, tuple<int , int , int>> parent;
    tuple<int, int, int> endState;
    if(!helper(u, v, maxTransfers, dist, parent, endState)) return res;
    vector<int> vertex;
    vector<int> route;
    tuple<int, int, int> cur = endState;
    while(get<1>(cur) != -1){
        vertex.push_back(get<0>(cur));
        route.push_back(get<1>(cur));
        cur = parent[cur];
    }
    vertex.push_back(get<0>(cur));
    reverse(vertex.begin(), vertex.end());
    reverse(route.begin(), route.end());
    for(int i = 0; i < (int)vertex.size(); ++i){
        res.stopIds.push_back(indextoStopId[vertex[i]]);
    }
    res.routeIds = route;
    res.totalMinutes = dist[endState];
    return res;
}
