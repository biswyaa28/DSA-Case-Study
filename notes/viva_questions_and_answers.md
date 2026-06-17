# Viva Questions & Answers
## Global Humanitarian Aid Distribution System — DSA Case Study (C++)

> **How to use this**: Read the question, try answering aloud, then check the answer. Questions marked ⭐ are *high-probability* — expect these. Questions marked 🔥 are *advanced* — shows deeper understanding.

---

# SECTION 1: OVERVIEW & ARCHITECTURE

### Q1 ⭐: What is this case study about? Give me a 30-second elevator pitch.
**Answer**: This case study demonstrates how 5 core Data Structures and Algorithms — Queue, Merge Sort, Binary Search, Dijkstra's Algorithm, and BFS — can be applied to solve real-world logistical challenges in a Global Humanitarian Aid Distribution System. The system processes relief requests, ranks disaster regions by severity, searches inventory, plans shortest delivery routes, and identifies isolated areas. It's implemented as a C++ console application.

### Q2: What are the two components of this project and how do they relate?
**Answer**: The project has two components:
1. **C++ Console App** (`src/main.cpp`) — the primary deliverable containing all 5 DSA implementations. It's menu-driven, uses only the C++ standard library, and demonstrates the algorithms with sample data.
2. **Web Dashboard** (`index.html`) — a visual companion built with vanilla HTML/CSS/JavaScript. It provides interactive, real-time visualizations of all 5 algorithms.

Both implement the same algorithms using identical data. The C++ is the core implementation; the JS is for visualization.

### Q3: What data structures from the C++ standard library did you use?
**Answer**: I used:
- `std::vector` — for the Queue's internal storage, storing regions, inventory items, and graph nodes
- `std::unordered_map` — for the adjacency list (mapping region names to their edges) and Dijkstra's distance/visited tracking
- `std::queue` — for BFS traversal
- `std::priority_queue` — for Dijkstra's min-heap
- `std::string` — for names and labels
- `std::sort` — to sort inventory alphabetically before binary search
- `std::transform` + `::tolower` — for case-insensitive string comparison

### Q4: How is the project structured as a single-file application? What are the trade-offs?
**Answer**: `main.cpp` is a single-file application with zero external dependencies.

**Pros**: Simplicity of compilation (`g++ main.cpp -o app`), easy to review, no build system needed, easy submission for evaluation.

**Cons**: Poor separation of concerns (all code in one file), harder to maintain at scale, namespace pollution if it grew larger.

---

# SECTION 2: QUEUE (FIFO)

### Q5 ⭐: Your dequeue function uses `vector::erase(begin())` which is O(n). Why not use a proper `std::queue` or a linked list?
**Answer**: That's a great observation. The implementation wraps `std::vector` for simplicity and educational clarity — the FIFO logic is clear to see. In production code, I would use:
- **`std::queue`** (which by default wraps `std::deque`) — gives O(1) push/pop
- **`std::list`** — O(1) pop_front
- **A circular buffer** — O(1) amortized

The O(n) dequeue is a **known trade-off** made to keep the code self-contained and the FIFO mechanics explicit. I can discuss this trade-off in the viva to show deeper understanding.

For a disaster scenario handling millions of requests, the linked list or circular buffer approach would be essential.

### Q6: How does your program handle the edge case of dequeuing from an empty queue?
**Answer**: The `dequeue()` and `peek()` functions both check `items.empty()` first and throw a `std::runtime_error("Queue is empty")` if the queue is empty. This prevents undefined behavior or segmentation faults. In the demo function, this doesn't happen because we only dequeue as many items as we enqueued, but the guard is in place for robustness.

### Q7: In a real disaster, would a strict FIFO queue be ideal? What about prioritization?
**Answer**: A strict FIFO is fair but not always optimal. In real disaster triage, higher-priority requests (e.g., a hospital running out of oxygen vs. a school needing blankets) should jump the queue. This is called **Priority Queue** (implemented with a Heap).

However, the case study uses a simple Queue to demonstrate the FIFO concept clearly. I could extend it by wrapping the queue in a priority system or using multiple queues (Critical, High, Normal).

---

# SECTION 3: MERGE SORT

### Q8 ⭐: Walk me through the merge sort implementation. What is the base case?
**Answer**: The function `mergeSort(arr, l, r)` sorts the subarray from index `l` to `r`.
- **Base case**: If `l >= r`, do nothing (single or zero elements).
- **Divide**: Find midpoint `m = l + (r - l) / 2`.
- **Conquer**: Recursively sort `[l, m]` and `[m+1, r]`.
- **Combine**: Call `merge(arr, l, m, r)` which creates temporary left and right vectors, then merges them back in sorted order (descending by severity) by comparing elements pairwise.

The `merge()` function:
1. Copies `arr[l..m]` into vector `L` and `arr[m+1..r]` into vector `R`
2. Uses two pointers (`i` for L, `j` for R) comparing `L[i].severity >= R[j].severity`
3. Copies the larger element back to `arr[k]`
4. Appends any remaining elements from L or R

### Q9: Why is the comparison `L[i].severity >= R[j].severity` and not `>`?
**Answer**: Using `>=` ensures **stability** — if two regions have the same severity score, the one from the left half appears first in the sorted output, preserving their original relative order. Stability matters when the input has a meaningful original ordering (e.g., tied regions could be ordered by timestamp of report).

### Q10: Why do you sort in descending order (highest severity first)?
**Answer**: In humanitarian logistics, the most critical regions need attention **first**. Sorting descending means `regions[0]` is the highest priority area. This is a human-centric design choice — when you read the list top-to-bottom, you see the most urgent cases first.

### Q11: What is the space complexity of your merge sort, and where does the extra space come from?
**Answer**: O(n) extra space. Each call to `merge()` creates two temporary vectors `L` and `R` whose total size equals `r - l + 1` (the size of the subarray being merged). At the deepest recursion level, we could have O(n) temporary storage in use. This is the main disadvantage of Merge Sort compared to in-place algorithms like Heap Sort (O(1) space) or Quick Sort (O(log n) space for recursion stack).

---

# SECTION 4: BINARY SEARCH

### Q12 ⭐: Your binary search does case-insensitive matching. How exactly is that implemented?
**Answer**: In `binarySearch()` (line 130–132), I copy the array value `arr[mid].name` and the target string into local variables, then use:
```cpp
std::transform(v.begin(), v.end(), v.begin(), ::tolower);
std::transform(t.begin(), t.end(), t.begin(), ::tolower);
```
This converts **both** strings to lowercase character-by-character before comparing. The `::tolower` (global scope) version is used instead of `std::tolower` to avoid ambiguity with overloaded versions. This ensures "BLANKETS", "blankets", and "Blankets" all match. The `std::transform` applies `::tolower` to every character using the range `[begin, end)`.

### Q13: What happens if I search for an item that doesn't exist in the inventory?
**Answer**: The `binarySearch()` function returns `-1`. In the demo, the search for "Cholera Kits" demonstrates this — the function exhausts the search space (lo exceeds hi) and returns -1, and the demo prints "NOT FOUND" along with the number of steps taken. This is a standard binary search failure path.

### Q14: How many steps does binary search take in the worst case for 12 items? 1000 items? 1 million?
**Answer**: Binary search takes `⌈log₂(n+1)⌉` steps in the worst case.
- 12 items: ⌈log₂(13)⌉ = 4 steps
- 1000 items: ⌈log₂(1001)⌉ = 10 steps
- 1,000,000 items: ⌈log₂(1,000,001)⌉ = 20 steps

Compare with linear search: 1,000,000 steps for 1 million items. Binary search is **exponentially faster** — going from 1,000 to 1,000,000 only adds 10 steps.

### Q15: Why sort the inventory? Why not use a Hash Map for O(1) lookup?
**Answer**: The project is a **DSA case study** specifically demonstrating Binary Search. Using a `std::unordered_map` for O(1) average lookup would defeat the educational purpose. However, in a real humanitarian inventory system, you would likely use a **combination**: a hash map for instant point-lookup (find "Antibiotics") and a sorted array + binary search for range queries (find "all items between A and M").

---

# SECTION 5: GRAPH & DIJKSTRA

### Q16 ⭐: How is the transportation network represented in your code? Compare Adjacency List vs Adjacency Matrix.
**Answer**: The network uses an **Adjacency List**: `unordered_map<string, vector<Edge>>` where each node maps to a list of its neighbors (target node + weight).

| Feature | Adjacency List | Adjacency Matrix |
|---------|---------------|-----------------|
| Space | O(V + E) — efficient for sparse graphs | O(V²) — wastes space on missing edges |
| Edge lookup | O(degree) — iterate neighbor list | O(1) — direct index |
| Iterating neighbors | O(degree) — fast | O(V) — must scan entire row |
| Adding edge | O(1) | O(1) |
| Best for | Sparse graphs (most real-world networks) | Dense graphs or when edge existence checks dominate |

My graph has 8 nodes and 13 edges (density ≈ 46%). For this sparsity level, an adjacency list is far more memory-efficient.

### Q17 ⭐: Explain exactly how Dijkstra's algorithm works in your code. Walk me through the priority queue usage.
**Answer**: Let me trace through the code:

```cpp
// Line 196-198: Min-heap based on distance
auto cmp = [&](auto& a, auto& b) { return dist[a] > dist[b]; };
priority_queue<string, vector<string>, decltype(cmp)> pq(cmp);
```

The lambda comparator `dist[a] > dist[b]` makes this a **min-heap** — the element with the *smallest* distance value is at the top. `std::priority_queue` is a max-heap by default, so the custom comparator reverses it.

Algorithm steps:
1. Initialize all distances to `INT_MAX`, set source distance to 0, push source.
2. While priority queue isn't empty:
   - Pop the node `u` with smallest distance
   - For each neighbor `e` of `u`:
     - Calculate `alt = dist[u] + e.weight`
     - If `alt < dist[e.to]` (found a shorter path):
       - Update `dist[e.to] = alt`
       - Push `e.to` into the priority queue (duplicates are possible but harmless — the smaller distance is processed first)
3. Print results — distances that remain `INT_MAX` are unreachable.

Note: There is no explicit "visited" check. Instead, if a node is popped with a distance larger than its current best distance, the `alt < dist[e.to]` check implicitly skips it (because a shorter path was already discovered).

### Q18: Can Dijkstra handle negative weights? What would you use instead?
**Answer**: No. Dijkstra's greedy "visit closest unvisited node first" assumption breaks with negative edges — a node that appears "far" early on could become "close" later via a negative edge.

For negative weights, use **Bellman-Ford** (O(VE)), which relaxes all edges V-1 times and then checks for negative cycles. For directed acyclic graphs, **DAG relaxation** works in O(V+E).

In my project, all edge weights are positive (travel times), so Dijkstra is the correct choice.

---

# SECTION 6: BFS

### Q19 ⭐: Why do you need BFS when Dijkstra already traverses the graph?
**Answer**: Dijkstra solves a **different problem** — it finds *shortest paths* based on edge weights. BFS solves a *simpler problem* — it finds **which nodes are reachable at all**, ignoring edge weights.

In a disaster scenario:
- **Dijkstra** tells you: "It takes 5 hours to reach Coastal City" (optimization)
- **BFS** tells you: "Remote Island has no roads at all" (accessibility)

BFS is computationally cheaper (O(V+E) vs O((V+E)log V)) and the right tool when you don't need distances, just connectivity.

### Q20 ⭐: How does your BFS detect and report isolated regions?
**Answer**: The `bfs()` function:
1. Initializes `vis` map with all nodes set to `false`
2. Starts BFS from the given node, marking each visited node as `true`
3. After BFS completes, iterates through all nodes checking `vis[n]`
4. Any node with `vis[n] == false` is **unreachable/isolated**
5. Output shows: "Reachable: X/Y | Unreachable: Z" and lists isolated region names

In `buildAccessGraph()`, two nodes — "Remote Island" and "Highland Pass" — are added to the graph but given **no edges**, making them permanently isolated. This demonstrates BFS's detection capability.

### Q21: Could BFS be used for shortest paths in some scenarios?
**Answer**: Yes! If the graph is **unweighted** (or all edges have equal weight), BFS finds the shortest path (in terms of number of edges) because it explores level-by-level — the first time a node is reached, it's via the shortest path. This is essentially Dijkstra's algorithm with all edge weights = 1.

However, my graph has weighted edges (travel times vary from 3h to 7h), so BFS cannot determine shortest paths. Only Dijkstra can account for the varying distances.

---

# SECTION 7: COMPARISON & ANALYSIS

### Q22 ⭐: Summarize all 5 time and space complexities.
**Answer**:

| Algorithm | Time Complexity | Space Complexity |
|-----------|---------------|-----------------|
| Queue (enqueue/dequeue) | O(1) / O(n)* | O(n) |
| Merge Sort | O(n log n) | O(n) |
| Binary Search | O(log n) | O(1) |
| Dijkstra | O((V+E) log V) | O(V) |
| BFS | O(V + E) | O(V) |

*Dequeue is O(n) due to vector erase — can be O(1) with `std::queue` or linked list.

### Q23: Which algorithms on paper are optimal and which have room for improvement?
**Answer**:
- **Binary Search**: Optimal for searching in sorted data — O(log n) is the information-theoretic lower bound for comparison-based search.
- **Merge Sort**: Optimal for comparison-based sorting — O(n log n) is the proven lower bound.
- **Dijkstra**: Optimal for single-source shortest paths in graphs with non-negative weights — O((V+E) log V) is optimal using a Fibonacci heap (theoretically O(E + V log V)).
- **Queue**: The *concept* is optimal for FIFO, but my vector-based implementation has O(n) dequeue. Using `std::deque` or a linked list gives O(1).
- **BFS**: Optimal for graph traversal — O(V+E) is the best possible since every vertex and edge must be visited at least once.

### Q24 🔥: If you had to add a 6th algorithm, what would it be and why?
**Answer**: I would add **Disjoint Set Union (DSU / Union-Find)** for network connectivity analysis. After a disaster, some roads may be blocked, fragmenting the network. DSU can efficiently:
- Determine if the road network is still connected after random road closures
- Track which regions are in which connected component
- Support quick queries: "Can we reach Region X from Central Hub?"

This complements BFS's one-time accessibility analysis with dynamic connectivity tracking as new road closures are reported.

Other candidates:
- **Heap / Priority Queue** — for triaging requests by urgency instead of just FIFO
- **Kruskal's MST** — for building minimum-cost supply line networks
- **DFS** — for exploring specific regions or detecting cycles in the road network

---

# SECTION 8: CODE-SPECIFIC QUESTIONS

### Q25: In the Graph class, why do both `addEdge` calls use the same weight?
```cpp
adj[f].push_back({t, w}); adj[t].push_back({f, w});
```
**Answer**: This makes the graph **undirected** (bidirectional) — roads connecting two regions can be traveled in both directions with the same travel cost. For a symmetrically weighted undirected graph, both entries must be added to the adjacency list. If the graph were directed (one-way roads, e.g., due to landslides blocking eastbound traffic), only one direction would be added.

### Q26: On line 129, why `mid = lo + (hi - lo) / 2` instead of `(lo + hi) / 2`?
**Answer**: The expression `lo + (hi - lo) / 2` avoids **integer overflow**. If `lo` and `hi` are both large (e.g., near `INT_MAX`), `lo + hi` could overflow the signed integer range before the division. The alternative formula computes the same midpoint safely. While overflow isn't a concern with 12 inventory items, it's a best practice that scales to any input size.

### Q27: What does the `demoQueue()` function do step by step?
**Answer**:
1. Instantiate a `RequestQueue`
2. Define 5 sample requests as a vector (REQ-001 through REQ-005)
3. Loop through the vector, calling `enqueue()` on each (with `+` prefix for clear output)
4. Display the queue state showing front-to-rear chain with arrows
5. Display size and front element
6. Loop while queue isn't empty, calling `dequeue()` on each (with `-` prefix)
7. Each dequeue displays the processed request details
8. Print "FIFO ensures fair processing" message

The output is formatted with colored mental markers (`+` for enqueue, `-` for dequeue, `>>` for conclusion).

---

# SECTION 9: REAL-WORLD APPLICATION

### Q28: What real-world humanitarian logistics systems inspired this design?
**Answer**: The system is inspired by frameworks used by:
- **UN OCHA (Office for the Coordination of Humanitarian Affairs)**: Coordinates emergency response globally, manages requests from affected regions
- **FEMA's Logistics Supply Chain**: Manages inventory staging areas and distribution routes during US disasters
- **WFP (World Food Programme)**: Uses supply chain optimization algorithms for food delivery in crisis zones
- **UNICEF's Supply Division**: Manages prepositioned stock and delivery routing for emergency supplies

The simplified algorithms in this case study demonstrate the core computational principles that power these large-scale systems.

### Q29: How would this system scale to handle a real disaster with thousands of regions and millions of supply items?
**Answer**: Several optimizations would be needed:
1. **Queue**: Replace vector-based implementation with a circular buffer or dedicated `std::queue` for O(1) dequeue
2. **Merge Sort**: For millions of regions, external merge sort (disk-based) would be needed since data wouldn't fit in memory
3. **Binary Search**: Replace string-based alphabetical search with a B-tree or trie for prefix matching
4. **Dijkstra**: For continent-scale routing, use **A*** with a geographic heuristic, or **contraction hierarchies** for real-time queries
5. **BFS**: For large graphs, use bidirectional BFS or parallel BFS with GPU acceleration

The current implementation demonstrates the *core concept* — production systems use these same algorithms but with domain-specific optimizations.

### Q30: What are the ethical considerations of this system?
**Answer**: Several:
1. **Fairness**: Queue-based request processing ensures no region is systematically ignored. However, strict FIFO could delay critical urgent requests — a priority system would need careful ethical design.
2. **Transparency**: The algorithm outputs (which regions get aid first, which routes are chosen) should be explainable to human operators.
3. **Equity**: Severity ranking by numerical score could overlook vulnerable populations if the scoring metric is biased.
4. **Failure modes**: What happens if Dijkstra routes all supplies through a single road that then collapses? The system needs redundancy awareness.

In short: the algorithms are tools that support human decision-making, not replace it.

---

# SECTION 10: RAPID-FIRE (SHORT ANSWERS)

### Q31: What header files does main.cpp include?
**Answer**: `<iostream>`, `<vector>`, `<string>`, `<unordered_map>`, `<queue>`, `<algorithm>`, `<climits>`, `<cctype>`, `<cstdlib>`, `<stdexcept>` — 10 headers, all from the C++ standard library.

### Q32: What is the graph density of your relief network?
**Answer**: 8 nodes, 13 undirected edges (each counted once). Maximum possible edges = V(V-1)/2 = 28. Density = 13/28 ≈ 46%. Moderately sparse.

### Q33: What is `INT_MAX` used for in Dijkstra's implementation?
**Answer**: It represents "infinity" — the initial distance to all nodes except the source. Any actual path will be shorter than `INT_MAX`, so unreachable nodes remain at `INT_MAX` after the algorithm completes.

### Q34: Does your BFS use an explicit visited check? Why?
**Answer**: Yes, it maintains a `unordered_map<string, bool> vis`. Without it, BFS could loop infinitely in a graph with cycles (e.g., Central Hub → East Depot → River Valley → Central Hub). The visited check ensures each node is processed exactly once.

### Q35: How would you add a Priority Queue feature for emergency triage?
**Answer**: Create a `TriageQueue` class that wraps a `std::priority_queue<Request>` with a custom comparator based on severity level. Critical requests (oxygen, medicine) would be dequeued before normal requests (blankets, food), regardless of arrival order. This could be combined with the existing FIFO queue for fair processing within each priority tier.

### Q36: Why does `buildAccessGraph()` call `buildReliefGraph()` first?
**Answer**: To avoid duplicating the code for the 8-node base network. `buildAccessGraph()` constructs the relief graph, then calls `addNode()` for the two isolated regions (Remote Island, Highland Pass). It doesn't need to call `addEdge()` for them because they're intentionally disconnected — this is a clean reuse pattern.

### Q37: What would happen if a region name contained uppercase letters in the Binary Search?
**Answer**: Binary search would still work correctly because the comparison converts **both** the array value and the target to lowercase before comparing. So `"BLANKETS"`, `"blankets"`, and `"Blankets"` would all find the correct item.
