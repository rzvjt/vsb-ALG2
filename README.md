# Algorithms 2

A collection of classic algorithms, data structures and coding problems implemented in C++17 (plus one in Python), using only the standard library. Everything lives in the `alg` namespace.

## Structure

| Folder | Contents |
| --- | --- |
| [algorithms/](algorithms/) | Classic algorithms and data structures |
| [problems/](problems/) | General coding problems |

Each folder holds one topic: its header, its source file (if it is not header-only) and a small `*Test.cpp`. Shared building blocks are included across folders: the graph algorithms use [Graph/](algorithms/Graph/), and Dijkstra, Prim and Huffman use [PriorityQueue/](algorithms/PriorityQueue/).

## Building and testing

```sh
make            # build and run every test
make SAN=1      # same, with AddressSanitizer and UndefinedBehaviorSanitizer
make clean
```

Each `*Test.cpp` is compiled together with the other `.cpp` files in its folder. The Python tests run with `unittest`. Sanitizer builds need `libasan` and `libubsan` installed.

## Algorithms

### Data structures
- **AVLTree**: self-balancing binary search tree with in-, pre- and post-order iterators (each also mirrored). Iterators stay valid until their element is erased, like `std::map`.
- **BTree**: B-tree of configurable order.
- **LRUCache**: fixed-capacity cache that evicts the least recently used entry, O(1) per access.
- **HashMap**: hash map with separate chaining and automatic growth, plus hash functions for numbers, strings, pairs and standard containers (nested ones included).
- **PriorityQueue**: binary heap, and an indexed variant whose priorities can be changed in O(log n).
- **Graph**: shared graph types (adjacency list, edge list, adjacency matrix).

### Algorithms
- **CountingSort**: counting sort for integers, O(n + k) for value range k.
- **DijkstraShortestPath**: single-source shortest paths with an indexed priority queue, O((V + E) log V).
- **FloydWarshallShortestPath**: all-pairs shortest paths with negative-cycle detection, O(V^3).
- **HuffmanCoding**: optimal prefix code for the bytes of a text, O(n + k log k).
- **KruskalMST**: minimum spanning forest using disjoint sets, O(E log E).
- **PrimMST**: minimum spanning forest with an indexed priority queue, O((V + E) log V).
- **MatrixChainMultiplication**: cheapest parenthesization of a matrix product (DP), O(n^3).

## Problems

- **BoxTower**: tallest tower of rotatable 3D boxes (DP), O(n^2).
- **CoinsInGrid**: path collecting the most coins moving right/down through a grid (DP), O(rows · cols).
- **ExpressionEvaluation** (Python): evaluate an arithmetic expression with precedence and parentheses.
- **GraphDependency**: for each node of a directed graph, every node that depends on it (DFS), O(V · (V + E)).
- **Knapsack**: 0-1 knapsack, each item used at most once (DP), O(n · W).
- **NQueen**: all placements of N non-attacking queens (backtracking), and the ones distinct up to symmetry.
- **Parquet**: number of ways to tile an m x n floor with 1x2 planks (bitmask DP).

## License

MIT.
