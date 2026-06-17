# Global Humanitarian Aid Distribution System

A DSA case study implementing 5 core algorithms for disaster response logistics.

## Components

| Component | Description | How to Run |
|-----------|-------------|------------|
| **C++ App** (`src/main.cpp`) | Menu-driven console app with all 5 DSA concepts | `g++ -std=c++17 src/main.cpp -o humanitarian_aid && ./humanitarian_aid` |
| **Web Dashboard** (`index.html`) | Presentation-first visual companion with interactive demos and dark premium theme | `open index.html` or `python3 -m http.server 8080` |

## DSA Concepts

| # | Concept | Application in Humanitarian Aid |
|---|---------|--------------------------------|
| 1 | **Queue** (FIFO) | Relief request processing in order of arrival |
| 2 | **Merge Sort** (O(n log n)) | Ranking disaster regions by severity |
| 3 | **Binary Search** (O(log n)) | Fast inventory lookup for supplies |
| 4 | **Dijkstra's Algorithm** | Shortest route planning from Central Hub |
| 5 | **BFS** | Accessibility analysis — identifying isolated regions |

## Screenshots (Preview)

| Overview | Queue (FIFO) |
|:---:|:---:|
| ![Overview](screenshots/overview.png) | ![Queue](screenshots/queue.png) |

| Severity (Merge Sort) | Inventory (Binary Search) |
|:---:|:---:|
| ![Severity](screenshots/severity.png) | ![Inventory](screenshots/inventory.png) |

| Routes (Dijkstra) | Access (BFS) |
|:---:|:---:|
| ![Routes](screenshots/routes.png) | ![Access](screenshots/access.png) |

## Project Structure

```
├── index.html          # Web dashboard (single-file, no deps)
├── src/main.cpp        # C++ implementation (single-file, no deps)
├── tests/              # Node.js test harness for dashboard
├── HOW_TO_RUN.md       # Detailed run instructions
└── dsa case study.pdf  # Original case study PDF
```

No external libraries or frameworks required.
