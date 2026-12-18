#include "GraphSearch.h"

#include <algorithm>
#include <queue>

namespace
{
    void visit(const Graph& graph, Vertex current,
               std::vector<bool>& visited, std::vector<Vertex>& order)
    {
        visited[current] = true;
        order.push_back(current);
        for (Vertex next : graph[current])
        {
            if (!visited[next])
            {
                visit(graph, next, visited, order);
            }
        }
    }
}

Graph buildGraph(std::size_t vertexCount, const std::vector<Edge>& edges)
{
    Graph graph(vertexCount);
    for (const auto& [from, to] : edges)
    {
        graph[from].push_back(to);
        graph[to].push_back(from);
    }
    for (auto& neighbors : graph)
    {
        std::sort(neighbors.begin(), neighbors.end());
        neighbors.erase(std::unique(neighbors.begin(), neighbors.end()), neighbors.end());
    }
    return graph;
}

std::vector<Vertex> shortestPathBFS(const Graph& graph, Vertex start, Vertex goal)
{
    std::vector<bool> visited(graph.size(), false);
    std::vector<Vertex> parent(graph.size(), start);
    std::queue<Vertex> waiting;

    visited[start] = true;
    waiting.push(start);

    while (!waiting.empty())
    {
        const Vertex current = waiting.front();
        waiting.pop();
        for (Vertex next : graph[current])
        {
            if (!visited[next])
            {
                visited[next] = true;
                parent[next] = current;
                waiting.push(next);
            }
        }
    }

    if (!visited[goal])
    {
        return {};
    }

    // follow parents from the goal back to the start and then reverse
    std::vector<Vertex> path{goal};
    while (path.back() != start)
    {
        path.push_back(parent[path.back()]);
    }
    std::reverse(path.begin(), path.end());
    return path;
}

std::vector<Vertex> depthFirstOrder(const Graph& graph, Vertex start)
{
    std::vector<bool> visited(graph.size(), false);
    std::vector<Vertex> order;
    visit(graph, start, visited, order);
    return order;
}
