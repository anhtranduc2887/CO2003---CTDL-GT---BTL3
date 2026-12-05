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

JourneyResult BKMove::findBestJourney(const std::string& fromId,
                                      const std::string& toId,
                                      int maxTransfers) const {
    (void)fromId; (void)toId; (void)maxTransfers;
    return JourneyResult(); // TODO Q6
}
