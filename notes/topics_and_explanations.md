# Global Humanitarian Aid Distribution System — DSA Case Study
## Topics & Explanations (C++ Only)

---

# PART 1: SYSTEM OVERVIEW

## Project Structure
```
DSA-case-study/
├── src/
│   └── main.cpp            # C++ console app (1 file, 310 lines)
├── README.md               # Project overview
├── HOW_TO_RUN.md           # Detailed run instructions
├── notes/                  # These notes
└── dsa case study.pdf      # Original problem statement
```

The project is a **single-file C++ console application** demonstrating 5 core Data Structures and Algorithms applied to humanitarian aid logistics.

## Architecture
- **Menu-driven** (`do-while` loop with `switch`), pure C++ standard library (no external dependencies)
- Uses `std::vector`, `std::unordered_map`, `std::queue`, `std::priority_queue`
- Dataset: 8 regions, 12 inventory items, 5 sample requests, 8-node graph

## Compilation & Execution
```bash
g++ -std=c++17 src/main.cpp -o humanitarian_aid && ./humanitarian_aid
```

---

# PART 2: CORE DATA STRUCTURES & ALGORITHMS

## 1. Queue (FIFO) — Relief Request Processing

### What it is
A Queue is a linear data structure operating on the **First-In-First-Out** principle. Elements are inserted at the **rear** (enqueue) and removed from the **front** (dequeue).

### Code Implementation Details
- **File**: `src/main.cpp`, lines 24–47
- **Class**: `RequestQueue` (wraps `std::vector<Request>` internally)
  - `enqueue()`: `push_back` on vector (O(1) amortized)
  - `dequeue()`: returns `front()`, then `erase(begin())` — this is O(n) since vector elements shift on removal (a linked list approach would be O(1), discussed in Q&A)
  - `peek()`: returns `front()` without removal
- **Struct**: `Request` (lines 16–22) stores `id`, `district`, `type`, `timestamp`
- **Demo** (lines 49–69): Enqueues 5 sample requests, displays the chain visually (`FRONT -> [REQ-001] <- [REQ-002] <- ... <- REAR`), then processes all in FIFO order

### Real-World Mapping
In actual disaster logistics (e.g., UN OCHA, FEMA), requests from affected areas are queued and triaged by arrival time. The Queue enforces order preservation so earlier requests aren't starved by later ones.

### Why not Stack (LIFO)?
A Stack would process the *most recent* request first. In disasters, this means older requests are ignored indefinitely — the earliest, most desperate calls for help would never be answered. This is both logically wrong and ethically unacceptable.

### Edge Cases
| Scenario | Behavior |
|----------|----------|
| Dequeue from empty queue | Throws `std::runtime_error("Queue is empty")` |
| Peek from empty queue | Throws `std::runtime_error("Queue is empty")` |
| Large number of requests | O(n) dequeue due to vector `erase()` — discuss linked list optimization |

### Complexity
| Operation | Time | Space |
|-----------|------|-------|
| Enqueue | O(1) amortized | O(1) |
| Dequeue | O(n) (vector shift) | O(1) |
| Peek | O(1) | O(1) |
| Display | O(n) | O(1) |

---

## 2. Merge Sort — Disaster Severity Ranking

### What it is
A **divide-and-conquer** sorting algorithm: divide the array into halves, recursively sort each half, then merge the sorted halves.

### Code Implementation Details
- **File**: `src/main.cpp`, lines 86–98
- **Functions**: `merge()` (lines 86–94), `mergeSort()` (lines 96–98)
- **Struct**: `Region` (lines 75–84) — stores `name`, `severity` (int), `population`, `damage` (string)
- **Comparison**: `L[i].severity >= R[j].severity` — descending order (highest severity first)
- **Sorting direction**: *Descending* so the most critical regions appear at index 0
- **Demo** (lines 100–112): Sorts 8 regions across severity range 34–92

### Merge Sort Trace (example: first 4 regions)
```
[92, 88, 76, 71]           ← original
  ├── [92, 88]             ← split left
  │   ├── [92] [88]        ← split, then merge → [92, 88]
  └── [76, 71]             ← split right
      ├── [76] [71]        ← split, then merge → [76, 71]
[92, 88, 76, 71]           ← merge halves → sorted!
```

### Why Merge Sort over Quick Sort?
| Criteria | Merge Sort | Quick Sort |
|----------|-----------|------------|
| Worst-case | O(n log n) | O(n²) — bad pivot choice |
| Average-case | O(n log n) | O(n log n) |
| Stable? | Yes (preserves equal-key order) | No (typically) |
| Space | O(n) auxiliary | O(log n) (in-place) |
| Predictability | Guaranteed — critical for safety software | Variable — risky for time-critical decisions |

In a life-or-death system, **predictable worst-case performance** trumps memory efficiency. Merge Sort guarantees no catastrophic slowdowns.

### Complexity
| Metric | Value |
|--------|-------|
| Time (all cases) | O(n log n) |
| Space (auxiliary) | O(n) — temporary left/right arrays in `merge()` |
| Comparisons | n log n |

### Edge Cases
- Single element: returns immediately (base case)
- Already sorted: still does full n log n comparisons
- All equal severities: stable sort preserves relative order

---

## 3. Binary Search — Inventory Lookup

### What it is
A search algorithm that finds a target in a **sorted** array by repeatedly dividing the search range in half. At each step, compare the middle element with the target and eliminate the half where the target cannot exist.

### Code Implementation Details
- **File**: `src/main.cpp`, lines 125–139
- **Function**: `binarySearch()` (lines 125–139)
- **Struct**: `InventoryItem` (lines 118–123) — `name`, `qty`, `warehouse`
- **Critical detail**: Search is *case-insensitive* — both the array values and target are converted to lowercase via `std::transform` + `::tolower`
- **Prerequisite**: `std::sort` is called on the array first (line 151), sorting alphabetically by `name`
- **Demo** (lines 141–162): Searches for "Blankets" (found), "Cholera Kits" (not found), "Water Bottles" (found), each showing step-by-step indices

### Binary Search Trace (finding "Blankets" among 12 items)
```
Sorted: [Antibiotics, Bandages, Blankets, First Aid Kits, Food Packages, Generators, Medical Gloves, Respirators, Splints, Tents, Water Bottles, Water Purifiers]

Step 1: lo=0, mid=5 (Generators), hi=11  →  "Blankets" < "Generators" → go left
Step 2: lo=0, mid=2 (Blankets), hi=4      →  "Blankets" == "Blankets" → FOUND at index 2 (2 steps)
```

Compare with Linear Search (would take 3 steps for "Blankets", 12 for "Water Purifiers").

### Complexity
| Metric | Binary Search | Linear Search |
|--------|--------------|---------------|
| Best case | O(1) — mid is target | O(1) — first element |
| Worst case | O(log n) | O(n) |
| Prerequisite | Sorted data | None |

With 12 items: Binary Search takes maximum **4 steps** (log₂12 ≈ 3.58). Linear Search takes up to **12 steps**.

### Edge Cases
| Scenario | Behavior |
|----------|----------|
| Target not found | Returns -1 (demo prints "NOT FOUND") |
| Empty array | lo=0, hi=-1 → loop never executes → returns -1 |
| Duplicate names | Returns first match (not guaranteed which index) |
| Case mismatch | Handled via tolower normalization |
| Single element | Compares directly, returns 0 or -1 |

---

## 4. Dijkstra's Algorithm — Shortest Route Planning

### What it is
A **greedy algorithm** that finds the shortest path from a single source node to all other nodes in a **weighted, non-negative** graph. It maintains a set of unvisited nodes with tentative distances, always expanding the closest unvisited node.

### Code Implementation Details
- **File**: `src/main.cpp`, lines 169–238 (shared Graph class)
- **Graph Class** (lines 171–238):
  - `nodes`: `std::vector<std::string>` — stores region names
  - `adj`: `std::unordered_map<std::string, std::vector<Edge>>` — adjacency list
  - `addEdge()` is **undirected** — adds edge in both directions (line 180)
- **Edge struct** (line 169): `{string to; int weight;}` — weight = travel time in hours
- **Dijkstra function** (lines 192–213):
  - Uses `std::priority_queue` as a **Min-Heap** (lines 196–198)
  - Custom comparator: `dist[a] > dist[b]` — smallest distance gets highest priority
  - Uses `INT_MAX` as "infinity" for unreachable nodes
  - **No `visited` array** — the priority queue may push duplicates, but the check is implicit (if `alt >= dist[e.to]`, we skip)

### The Relief Network (8 nodes, 13 edges)
```
                    West Depot(3)───Mountain Town(7)
                         |  \              |
                    (3)  |   \             |(6)
                         |    \            |
                    Central Hub───Coastal City(5)
                    /    |    \          |
                 (4)    (6)   (7)       |
                /       |      \        |
          East Depot  River Val.   Delta Region
             /    \    /    \         /
          (5)     (3)(3)   (4)      (5)
         /         \/        \     /
Northern Plains  Delta      N. Plains
```
*(Edge weights shown in parentheses, representing hours of travel time)*

### Dijkstra Trace (from Central Hub)
```
Initialize: dist[Central Hub] = 0, all others = ∞

Step 1: Visit Central Hub (dist=0)
         Update: East Depot=4, West Depot=3, Coastal City=5, River Valley=6, Mountain Town=7
Step 2: Visit West Depot (dist=3) — smallest in priority queue
         Update: Mountain Town=7 (3+4=7, same as existing)
Step 3: Visit East Depot (dist=4)
         Update: River Valley=7 (4+3=7), Northern Plains=9 (4+5=9)
Step 4: Visit Coastal City (dist=5)
         Update: Delta Region=9 (5+4=9)
Step 5: Visit Mountain Town (dist=7)
         Update: Delta Region=11 (7+6=13, worse than 9, skip)
Step 6: Visit River Valley (dist=7)
         Update: Delta Region=10 (7+3=10, worse than 9, skip), Northern Plains=11 (7+4=11, worse than 9, skip)
Step 7: Visit Delta Region (dist=9)
         Update: Northern Plains=14 (9+5=14, worse than 9, skip)
Step 8: Visit Northern Plains (dist=9)

Final distances: Coastal City=5h, East Depot=4h, West Depot=3h, River Valley=6h, Mountain Town=7h, Delta Region=9h, Northern Plains=9h
```

### Why Dijkstra? Why not Bellman-Ford or A*?
| Algorithm | Pros | Cons | Fit for this project? |
|-----------|------|------|-----------------------|
| **Dijkstra** | O((V+E)logV), simple | No negative weights | ✅ Perfect — travel times are always positive |
| Bellman-Ford | Handles negative weights | O(VE) — slower | ❌ Overkill — no negative edges exist |
| A* | Heuristic-guided, fast | Needs admissible heuristic | ❌ Overkill for small graphs |

### Complexity
| Metric | Value |
|--------|-------|
| Time | O((V + E) log V) with binary heap |
| Space | O(V) for distance map, O(V) for priority queue |

### Edge Cases
- **Isolated node with no roads**: Distance stays `INT_MAX`, printed as `UNREACHABLE`
- **Source = destination**: Distance 0
- **Multiple paths, same cost**: First discovered path is kept (greedy — doesn't matter)
- **Graph with single node**: Only node is visited, empty loop

---

## 5. BFS — Accessibility Analysis

### What it is
**Breadth-First Search** is a graph traversal algorithm that explores vertices level-by-level: visit the start node, then all its direct neighbors, then their neighbors, etc.

### Code Implementation Details
- **File**: `src/main.cpp`, lines 215–238
- **Function**: `bfs()` (lines 215–238)
- **Data structure**: `std::queue<std::string>` for the BFS frontier
- **Tracking**: `std::unordered_map<std::string, bool>` `vis` — visited tracking
- **Accessibility graph**: `buildAccessGraph()` (lines 256–259) adds 2 **isolated nodes** — `"Remote Island"` and `"Highland Pass"` — that have *zero edges connecting them to the network*

### BFS Trace (from Central Hub)
```
Queue: [Central Hub]
Visited: {Central Hub}

Step 1: Dequeue Central Hub → visit neighbors: East Depot, West Depot, Coastal City, River Valley, Mountain Town
Queue: [East Depot, West Depot, Coastal City, River Valley, Mountain Town]
Visited: {Central Hub}

Step 2: Dequeue East Depot → visit neighbors: River Valley (already in queue), Northern Plains
Queue: [West Depot, Coastal City, River Valley, Mountain Town, Northern Plains]
...

Final reachable: {Central Hub, East Depot, West Depot, Coastal City, River Valley, Mountain Town, Delta Region, Northern Plains} — 8/10 regions
Isolated: Remote Island, Highland Pass — 2/10 regions
```

### BFS vs Dijkstra — What's the Difference?
| Aspect | BFS | Dijkstra |
|--------|-----|----------|
| Purpose | Is there a path? (existence) | What is the shortest path? (optimization) |
| Edge weights | Ignores them (treats all as 1) | Uses them for distance calculation |
| Data structure | Simple Queue (FIFO) | Priority Queue (Min-Heap) |
| Output | Visited set + traversal order | Distance map + predecessor map |
| Complexity | O(V + E) | O((V+E) log V) |
| Use case here | Finding isolated regions | Finding fastest routes |

### Complexity
| Metric | Value |
|--------|-------|
| Time | O(V + E) |
| Space | O(V) — queue + visited |

---

# PART 3: C++ STANDARD LIBRARY USAGE

| Library | Header | Used For |
|---------|--------|----------|
| `std::vector` | `<vector>` | Queue internal storage, region/inventory arrays, graph node list |
| `std::unordered_map` | `<unordered_map>` | Adjacency list, Dijkstra distance map, BFS visited map |
| `std::queue` | `<queue>` | BFS frontier |
| `std::priority_queue` | `<queue>` | Dijkstra min-heap |
| `std::sort` | `<algorithm>` | Sort inventory alphabetically for binary search |
| `std::transform` | `<algorithm>` | Case-insensitive string conversion |
| `INT_MAX` | `<climits>` | "Infinity" sentinel in Dijkstra |
| `std::runtime_error` | `<stdexcept>` | Empty queue exception |

---

# PART 4: KEY VOCABULARY FOR VIVA

| Term | Definition |
|------|------------|
| **FIFO** | First-In-First-Out — queue discipline |
| **Divide and Conquer** | Algorithm paradigm: split, solve, combine |
| **Stable Sort** | Equal elements retain original relative order |
| **Greedy Algorithm** | Makes locally optimal choice at each step |
| **Relaxation** | Updating a distance when a shorter path is found |
| **Adjacency List** | Graph representation: each node stores a list of neighbors |
| **Flood Fill** | BFS used to explore all reachable nodes |
| **Predecessor Map** | Stores previous node on shortest path (for path reconstruction) |
