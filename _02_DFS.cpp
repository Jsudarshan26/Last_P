#include <iostream>
#include <vector>
#include <omp.h>

using namespace std;

vector< vector<int> > graph;
vector<bool> visited;

void parallelDFS(int node)
{
    bool alreadyVisited = false;

    #pragma omp critical
    {
        if (visited[node])
        {
            alreadyVisited = true;
        }
        else
        {
            visited[node] = true;
            cout << node << " ";
        }
    }

    if (alreadyVisited)
        return;

    for (int i = 0; i < graph[node].size(); i++)
    {
        int neighbor = graph[node][i];

        #pragma omp task
        parallelDFS(neighbor);
    }
}

int main()
{
    int n = 6;

    graph.resize(n);

    // Graph connections
    graph[0].push_back(1);
    graph[0].push_back(2);

    graph[1].push_back(0);
    graph[1].push_back(3);
    graph[1].push_back(4);

    graph[2].push_back(0);
    graph[2].push_back(5);

    graph[3].push_back(1);

    graph[4].push_back(1);

    graph[5].push_back(2);

    visited.assign(n, false);

    cout << "DFS Traversal: ";

    #pragma omp parallel
    {
        #pragma omp single
        {
            parallelDFS(0);
        }
    }

    cout << endl;

    return 0;
}
