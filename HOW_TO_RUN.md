# How to Run the Global Humanitarian Aid Distribution System

The project has two components:

1. **C++ Console App** (`src/`) — the actual DSA case study implementation
2. **Web Dashboard** (`index.html`) — visual companion with interactive demos

---

## Part A: C++ Console Application (Primary Deliverable)

### Requirements

- C++17 compiler (g++, clang++, or MSVC)
- No external libraries needed

### Compile & Run

```bash
# From the project root:
cd src

# Compile
g++ -std=c++17 main.cpp -o humanitarian_aid

# Run
./humanitarian_aid
```

Or using CMake:

```bash
mkdir build && cd build
cmake .. && make
./humanitarian_aid
```

### Usage

The menu-driven app demonstrates all 5 DSA concepts:

| Menu Option | DSA Concept | What It Does |
|-------------|-------------|--------------|
| 1 | Queue (FIFO) | Enqueues 5 sample relief requests, dequeues them in order |
| 2 | Merge Sort (O(n log n)) | Sorts 8 regions by severity score descending |
| 3 | Binary Search (O(log n)) | Searches sorted inventory for items |
| 4 | Dijkstra's Algorithm | Finds shortest routes from Central Hub to all regions |
| 5 | BFS | Identifies reachable vs. isolated regions in the network |
| 6 | All Demos | Runs all 5 demos sequentially |

---

## Part B: Web Dashboard (Visual Companion)

A browser-based visualization of the same DSA concepts.

### Option 1: Open Directly

```bash
open index.html
```

### Option 2: Local HTTP Server (Recommended for Canvas)

```bash
# Python 3
python3 -m http.server 8080

# OR Node.js
npx serve .
```

Then open `http://localhost:8080` in your browser.

### Dashboard Tabs

1. **Overview** — presentation hero, key metrics, and algorithm quick links
2. **Queue** — interactive FIFO queue with submit/process buttons
3. **Severity** — Merge Sort visualized as animated bar chart
4. **Inventory** — Binary Search with step-by-step highlighting
5. **Routes** — Dijkstra on an interactive graph (click nodes)
6. **Access** — BFS flood-fill with reachable vs. unreachable regions

Each demo tab uses a two-panel layout: the interactive demo on the left and a "More Info" sidebar explaining the DSA concept.

---

## Project Structure

```
├── index.html          # Web dashboard (visual companion)
├── HOW_TO_RUN.md       # This file
├── README.md           # Project overview
├── src/
│   └── main.cpp        # All 5 DSA concepts + menu system (single file)
└── dsa case study.pdf  # Original scanned case study PDF
```
