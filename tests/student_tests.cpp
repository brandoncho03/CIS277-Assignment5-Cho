#include <cassert>
#include <iostream>
#include <vector>

#include "GraphSearch.h"

using V = std::vector<Vertex>;

int main()
{
    std::vector<Edge> edges{{0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 4}, {4, 5}};
    const Graph campus = buildGraph(6, edges);
    assert((campus == Graph{{1, 2}, {0, 3}, {0, 4}, {1, 4}, {2, 3, 5}, {4}}));
    assert((shortestPathBFS(campus, 0, 5) == V{0, 2, 4, 5}));
    assert((depthFirstOrder(campus, 0) == V{0, 1, 3, 4, 2, 5}));
    assert((shortestPathBFS(campus, 0, 0) == V{0}));

    const Graph noCE = buildGraph(6, {{0, 1}, {0, 2}, {1, 3}, {3, 4}, {4, 5}});
    assert((shortestPathBFS(noCE, 0, 5) == V{0, 1, 3, 4, 5}));
    assert((depthFirstOrder(noCE, 0) == V{0, 1, 3, 4, 5, 2}));

    const Graph noEF = buildGraph(6, {{0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 4}});
    assert(shortestPathBFS(noEF, 0, 5).empty());
    assert((depthFirstOrder(noEF, 0) == V{0, 1, 3, 4, 2}));

    // changed the input to include a direct walkway A-F.
    edges.push_back({0, 5});
    const Graph shortcut = buildGraph(6, edges);
    assert((shortestPathBFS(shortcut, 0, 5) == V{0, 5}));
    assert((depthFirstOrder(shortcut, 0) == V{0, 1, 3, 4, 2, 5}));

    // repeated and reversed edges plus an isolated vertex.
    assert((buildGraph(3, {{0, 1}, {1, 0}, {0, 1}}) == Graph{{1}, {0}, {}}));
    assert(buildGraph(0, {}).empty());

    std::cout << "All student tests passed\n";
}
