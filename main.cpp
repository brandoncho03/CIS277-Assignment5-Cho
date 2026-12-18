#include <iostream>
#include <vector>

#include "GraphSearch.h"

namespace
{
    void print(const std::vector<Vertex>& route)
    {
        if (route.empty()) std::cout << " (none)";
        for (Vertex v : route) std::cout << ' ' << static_cast<char>('A' + v);
        std::cout << '\n';
    }

    void demo(const char* title, const std::vector<Edge>& edges, Vertex start, Vertex goal)
    {
        const Graph graph = buildGraph(6, edges);
        const auto path = shortestPathBFS(graph, start, goal);

        std::cout << title << "\n  BFS path:";
        print(path);
        if (!path.empty())
        {
            std::cout << "  Walkways: " << path.size() - 1 << '\n';
        }
        std::cout << "DFS order:";
        print(depthFirstOrder(graph, start));
    }
}

int main()
{
    // A=0 B=1 C=2 D=3 E=4 F=5
    demo("Original campus, A to F", {{0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 4}, {4, 5}}, 0, 5);
    demo("C-E closed, A to F", {{0, 1}, {0, 2}, {1, 3}, {3, 4}, {4, 5}}, 0, 5);
    demo("E-F closed, A to F", {{0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 4}}, 0, 5);
    demo("Original campus, A to A", {{0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 4}, {4, 5}}, 0, 0);
    return 0;
}
