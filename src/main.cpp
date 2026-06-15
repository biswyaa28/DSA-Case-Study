#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <queue>
#include <algorithm>
#include <climits>
#include <cctype>
#include <cstdlib>
#include <stdexcept>

// ============================================================
// 1. QUEUE (FIFO) — Relief Request Processing
// ============================================================

struct Request {
    std::string id, district, type, timestamp;

    void display() const {
        std::cout << id << " | " << district << " | " << type << " | " << timestamp << "\n";
    }
};

class RequestQueue {
    std::vector<Request> items;
public:
    void enqueue(const Request& r) { items.push_back(r); }
    Request dequeue() {
        if (items.empty()) throw std::runtime_error("Queue is empty");
        Request f = items.front(); items.erase(items.begin()); return f;
    }
    Request peek() const {
        if (items.empty()) throw std::runtime_error("Queue is empty");
        return items.front();
    }
    bool empty() const { return items.empty(); }
    int size() const { return items.size(); }
    void display() const {
        if (items.empty()) { std::cout << "  Queue is empty.\n"; return; }
        std::cout << "  FRONT -> ";
        for (size_t i = 0; i < items.size(); i++) {
            std::cout << "[" << items[i].id << ":" << items[i].district << "]";
            if (i < items.size() - 1) std::cout << " <- ";
        }
        std::cout << " <- REAR\n";
    }
};

void demoQueue() {
    std::cout << "\n========== 1. QUEUE (FIFO) ==========\n";
    RequestQueue q;
    std::vector<Request> sample = {
        {"REQ-001", "Coastal City", "Food", "08:12 AM"},
        {"REQ-002", "River Valley", "Medicine", "08:45 AM"},
        {"REQ-003", "Mountain Town", "Water", "09:03 AM"},
        {"REQ-004", "Delta Region", "Shelter", "09:30 AM"},
        {"REQ-005", "Northern Plains", "Rescue Equipment", "10:15 AM"},
    };

    std::cout << "  Enqueuing 5 requests:\n";
    for (const auto& r : sample) { std::cout << "  + "; r.display(); q.enqueue(r); }

    std::cout << "\n  Queue state:\n  "; q.display();
    std::cout << "  Size: " << q.size() << " | Front: " << q.peek().id << "\n";

    std::cout << "\n  Processing (FIFO order):\n";
    while (!q.empty()) { std::cout << "  - Processed: "; q.dequeue().display(); }
    std::cout << "\n  >> FIFO ensures fair processing. No request skipped.\n";
}

// ============================================================
// 2. MERGE SORT — Disaster Severity Ranking
// ============================================================

struct Region {
    std::string name;
    int severity, population;
    std::string damage;

    void display() const {
        std::cout << "  " << name << " | Severity: " << severity
                  << " | Population: " << population << " | Damage: " << damage << "\n";
    }
};

void merge(std::vector<Region>& arr, int l, int m, int r) {
    std::vector<Region> L(arr.begin() + l, arr.begin() + m + 1);
    std::vector<Region> R(arr.begin() + m + 1, arr.begin() + r + 1);
    int i = 0, j = 0, k = l;
    while (i < (int)L.size() && j < (int)R.size())
        arr[k++] = (L[i].severity >= R[j].severity) ? L[i++] : R[j++];
    while (i < (int)L.size()) arr[k++] = L[i++];
    while (j < (int)R.size()) arr[k++] = R[j++];
}

void mergeSort(std::vector<Region>& arr, int l, int r) {
    if (l < r) { int m = l + (r - l) / 2; mergeSort(arr, l, m); mergeSort(arr, m + 1, r); merge(arr, l, m, r); }
}

void demoMergeSort() {
    std::cout << "\n========== 2. MERGE SORT (O(n log n)) ==========\n";
    std::vector<Region> regions = {
        {"Coastal City", 92, 450000, "Extreme"}, {"River Valley", 88, 280000, "Severe"},
        {"Mountain Town", 76, 120000, "High"},   {"Delta Region", 71, 195000, "High"},
        {"Northern Plains", 63, 310000, "Moderate"}, {"East County", 55, 88000, "Moderate"},
        {"West Hills", 42, 65000, "Low"},         {"South Basin", 34, 42000, "Low"},
    };
    std::cout << "  Before:\n"; for (auto& r : regions) r.display();
    mergeSort(regions, 0, regions.size() - 1);
    std::cout << "\n  After (by severity descending):\n"; for (auto& r : regions) r.display();
    std::cout << "\n  >> Top: " << regions[0].name << " (Severity: " << regions[0].severity << ")\n";
}

// ============================================================
// 3. BINARY SEARCH — Inventory Search
// ============================================================

struct InventoryItem {
    std::string name;
    int qty;
    std::string warehouse;
    void display() const { std::cout << "  " << name << " | Qty: " << qty << " | " << warehouse << "\n"; }
};

int binarySearch(const std::vector<InventoryItem>& arr, const std::string& target, int& steps) {
    int lo = 0, hi = arr.size() - 1; steps = 0;
    while (lo <= hi) {
        steps++;
        int mid = lo + (hi - lo) / 2;
        std::string v = arr[mid].name, t = target;
        std::transform(v.begin(), v.end(), v.begin(), ::tolower);
        std::transform(t.begin(), t.end(), t.begin(), ::tolower);
        std::cout << "    Step " << steps << ": lo=" << lo << " mid=" << mid << " hi=" << hi
                  << " (\"" << arr[mid].name << "\")\n";
        if (v == t) return mid;
        if (v < t) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}

void demoBinarySearch() {
    std::cout << "\n========== 3. BINARY SEARCH (O(log n)) ==========\n";
    std::vector<InventoryItem> items = {
        {"Antibiotics", 1200, "Central Hub"}, {"Bandages", 5000, "East Depot"},
        {"Blankets", 3000, "Central Hub"},    {"First Aid Kits", 800, "West Depot"},
        {"Food Packages", 10000, "Central Hub"}, {"Generators", 150, "East Depot"},
        {"Medical Gloves", 8000, "West Depot"},  {"Respirators", 2500, "Central Hub"},
        {"Splints", 600, "East Depot"},       {"Tents", 2000, "West Depot"},
        {"Water Bottles", 50000, "Central Hub"}, {"Water Purifiers", 400, "East Depot"},
    };
    std::sort(items.begin(), items.end(), [](auto& a, auto& b) { return a.name < b.name; });

    std::cout << "  Sorted inventory:\n"; for (auto& i : items) i.display();

    for (auto& target : {"Blankets", "Cholera Kits", "Water Bottles"}) {
        int steps = 0, idx = binarySearch(items, target, steps);
        std::cout << "  \"" << target << "\": ";
        if (idx >= 0) std::cout << "FOUND (index " << idx << ", " << steps << " step(s))\n";
        else std::cout << "NOT FOUND (" << steps << " step(s))\n";
    }
    std::cout << "\n  >> Binary Search finds items in O(log n) time.\n";
}

// ============================================================
// 4. GRAPH + DIJKSTRA — Route Planning
// 5. BFS — Accessibility Analysis
// ============================================================

struct Edge { std::string to; int weight; };

class Graph {
    std::vector<std::string> nodes;
    std::unordered_map<std::string, std::vector<Edge>> adj;
public:
    void addNode(const std::string& n) {
        nodes.push_back(n);
        if (adj.find(n) == adj.end()) adj[n] = {};
    }
    void addEdge(const std::string& f, const std::string& t, int w) {
        adj[f].push_back({t, w}); adj[t].push_back({f, w});
    }

    void display() const {
        std::cout << "\n  Network:\n";
        for (auto& n : nodes) {
            std::cout << "    " << n << " -> ";
            for (auto& e : adj.at(n)) std::cout << e.to << "(" << e.weight << "h) ";
            std::cout << "\n";
        }
    }

    void dijkstra(const std::string& start) const {
        std::unordered_map<std::string, int> dist;
        for (auto& n : nodes) dist[n] = INT_MAX;
        dist[start] = 0;
        auto cmp = [&](auto& a, auto& b) { return dist[a] > dist[b]; };
        std::priority_queue<std::string, std::vector<std::string>, decltype(cmp)> pq(cmp);
        pq.push(start);
        while (!pq.empty()) {
            std::string u = pq.top(); pq.pop();
            for (auto& e : adj.at(u)) {
                int alt = dist[u] + e.weight;
                if (alt < dist[e.to]) { dist[e.to] = alt; pq.push(e.to); }
            }
        }
        std::cout << "\n  Shortest distances from " << start << ":\n";
        for (auto& n : nodes) {
            if (n == start) continue;
            std::cout << "    " << start << " -> " << n << " : ";
            if (dist[n] == INT_MAX) std::cout << "UNREACHABLE\n";
            else std::cout << dist[n] << " hours\n";
        }
    }

    void bfs(const std::string& start) const {
        std::unordered_map<std::string, bool> vis;
        for (auto& n : nodes) vis[n] = false;
        std::queue<std::string> q;
        q.push(start); vis[start] = true;
        std::vector<std::string> order;
        while (!q.empty()) {
            std::string u = q.front(); q.pop();
            order.push_back(u);
            for (auto& e : adj.at(u))
                if (!vis[e.to]) { vis[e.to] = true; q.push(e.to); }
        }
        std::cout << "\n  BFS from " << start << ": ";
        for (auto& n : order) std::cout << n << " -> ";
        std::cout << "END\n";
        std::cout << "  Reachable: " << order.size() << "/" << nodes.size();
        std::cout << " | Unreachable: ";
        bool first = true;
        for (auto& n : nodes) {
            if (!vis[n]) { if (!first) std::cout << ", "; std::cout << n; first = false; }
        }
        if (first) std::cout << "None";
        std::cout << "\n";
    }
};

Graph buildReliefGraph() {
    Graph g;
    for (auto& n : {"Central Hub", "East Depot", "West Depot", "Coastal City",
                     "River Valley", "Mountain Town", "Delta Region", "Northern Plains"})
        g.addNode(n);
    g.addEdge("Central Hub", "East Depot", 4);    g.addEdge("Central Hub", "West Depot", 3);
    g.addEdge("Central Hub", "Coastal City", 5);   g.addEdge("Central Hub", "River Valley", 6);
    g.addEdge("Central Hub", "Mountain Town", 7);  g.addEdge("East Depot", "River Valley", 3);
    g.addEdge("East Depot", "Northern Plains", 5); g.addEdge("West Depot", "Mountain Town", 4);
    g.addEdge("Coastal City", "Delta Region", 4);  g.addEdge("River Valley", "Delta Region", 3);
    g.addEdge("River Valley", "Northern Plains", 4); g.addEdge("Mountain Town", "Delta Region", 6);
    g.addEdge("Delta Region", "Northern Plains", 5);
    return g;
}

Graph buildAccessGraph() {
    Graph g = buildReliefGraph();
    g.addNode("Remote Island"); g.addNode("Highland Pass");
    return g;
}

void demoDijkstra() {
    std::cout << "\n========== 4. DIJKSTRA'S ALGORITHM ==========\n";
    Graph g = buildReliefGraph();
    g.display();
    std::cout << "\n  Routing from Central Hub:\n";
    g.dijkstra("Central Hub");
    std::cout << "\n  >> Dijkstra finds shortest delivery routes.\n";
}

void demoBFS() {
    std::cout << "\n========== 5. BFS — ACCESSIBILITY ANALYSIS ==========\n";
    std::cout << "  (Remote Island and Highland Pass have no roads)\n";
    Graph g = buildAccessGraph();
    g.display();
    g.bfs("Central Hub");
    std::cout << "\n  >> BFS identifies isolated regions needing alternative transport.\n";
}

// ============================================================
// MAIN
// ============================================================

int main() {
    int choice;
    do {
        std::cout << "\n========================================\n";
        std::cout << "  GLOBAL HUMANITARIAN AID DISTRIBUTION\n";
        std::cout << "  DSA with C++\n";
        std::cout << "========================================\n";
        std::cout << "  1. Relief Request Processing  (Queue)\n";
        std::cout << "  2. Disaster Severity Ranking  (Merge Sort)\n";
        std::cout << "  3. Inventory Search           (Binary Search)\n";
        std::cout << "  4. Route Planning             (Dijkstra)\n";
        std::cout << "  5. Accessibility Analysis     (BFS)\n";
        std::cout << "  6. Run All\n";
        std::cout << "  0. Exit\n";
        std::cout << "  Choice: ";
        std::cin >> choice;
        switch (choice) {
            case 1: demoQueue(); break;
            case 2: demoMergeSort(); break;
            case 3: demoBinarySearch(); break;
            case 4: demoDijkstra(); break;
            case 5: demoBFS(); break;
            case 6: demoQueue(); demoMergeSort(); demoBinarySearch(); demoDijkstra(); demoBFS(); break;
        }
    } while (choice != 0);
    return 0;
}
