#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <iomanip>
#include <climits>

using namespace std;
using namespace chrono;

#define INF INT_MAX

int n;
int cost[10][10];

// Straightforward Approach
int bestCost1;
long long nodes1;
vector<int> bestPath1;

void tspStraight(vector<int> path, vector<bool> visited,
                 int currentCost)
{
    nodes1++;

    int current = path.back();

    if(path.size() == n)
    {
        int totalCost = currentCost + cost[current][0];

        if(totalCost < bestCost1)
        {
            bestCost1 = totalCost;
            bestPath1 = path;
            bestPath1.push_back(0);
        }

        return;
    }

    for(int i = 1; i < n; i++)
    {
        if(!visited[i])
        {
            visited[i] = true;
            path.push_back(i);

            tspStraight(path, visited,
                        currentCost + cost[current][i]);

            path.pop_back();
            visited[i] = false;
        }
    }
}

// Corrected Minimum Spanning Tree Function
int findMST(vector<bool> visited)
{
    vector<int> key(n, INF);
    vector<bool> used(n, false);

    int total = 0;
    int remaining = 0;
    int first = -1;

    for(int i = 0; i < n; i++)
    {
        if(!visited[i])
        {
            remaining++;

            if(first == -1)
                first = i;
        }
    }

    if(remaining == 0)
        return 0;

    key[first] = 0;

    for(int i = 0; i < remaining; i++)
    {
        int u = -1;

        for(int j = 0; j < n; j++)
        {
            if(!visited[j] && !used[j] &&
               (u == -1 || key[j] < key[u]))
            {
                u = j;
            }
        }

        if(u == -1 || key[u] == INF)
            return INF;

        used[u] = true;
        total += key[u];

        for(int v = 0; v < n; v++)
        {
            if(!visited[v] && !used[v] &&
               cost[u][v] < key[v])
            {
                key[v] = cost[u][v];
            }
        }
    }

    return total;
}

// Calculate Lower Bound
int lowerBound(int current, vector<bool> visited)
{
    int min1 = INF;
    int min2 = INF;
    int remaining = 0;

    for(int i = 0; i < n; i++)
    {
        if(!visited[i])
        {
            remaining++;

            if(cost[current][i] < min1)
                min1 = cost[current][i];

            if(cost[i][0] < min2)
                min2 = cost[i][0];
        }
    }

    if(remaining == 0)
        return cost[current][0];

    int mst = findMST(visited);

    if(mst == INF || min1 == INF || min2 == INF)
        return INF;

    return mst + min1 + min2;
}

// Branch and Bound Approach
int bestCost2;
long long nodes2;
vector<int> bestPath2;

void tspBranchBound(int current, int currentCost,
                    vector<bool> visited,
                    vector<int> path)
{
    nodes2++;

    if(path.size() == n)
    {
        int totalCost = currentCost + cost[current][0];

        if(totalCost < bestCost2)
        {
            bestCost2 = totalCost;
            bestPath2 = path;
            bestPath2.push_back(0);
        }

        return;
    }

    int bound = lowerBound(current, visited);

    if(bound == INF || currentCost + bound >= bestCost2)
        return;

    for(int i = 1; i < n; i++)
    {
        if(!visited[i])
        {
            visited[i] = true;
            path.push_back(i);

            tspBranchBound(i,
                           currentCost + cost[current][i],
                           visited, path);

            path.pop_back();
            visited[i] = false;
        }
    }
}

// Display Route
void displayPath(vector<int> path)
{
    for(int i = 0; i < path.size(); i++)
    {
        cout << path[i];

        if(i != path.size() - 1)
            cout << " -> ";
    }

    cout << endl;
}

// Compare Both Algorithms
void compareAlgorithms(int matrix[10][10], int cities)
{
    n = cities;

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
            cost[i][j] = matrix[i][j];
    }

    bestCost1 = INF;
    nodes1 = 0;
    bestPath1.clear();

    vector<int> path;
    vector<bool> visited(n, false);

    path.push_back(0);
    visited[0] = true;

    auto start1 = high_resolution_clock::now();

    tspStraight(path, visited, 0);

    auto end1 = high_resolution_clock::now();

    double time1 =
        duration<double, micro>(end1 - start1).count();

    bestCost2 = INF;
    nodes2 = 0;
    bestPath2.clear();

    auto start2 = high_resolution_clock::now();

    tspBranchBound(0, 0, visited, path);

    auto end2 = high_resolution_clock::now();

    double time2 =
        duration<double, micro>(end2 - start2).count();

    cout << "\nNumber of Cities: " << n << endl;

    cout << "\nStraightforward Approach\n";
    cout << "Best Route: ";
    displayPath(bestPath1);
    cout << "Minimum Cost: " << bestCost1 << endl;
    cout << "Nodes Explored: " << nodes1 << endl;
    cout << fixed << setprecision(4);
    cout << "Execution Time: " << time1
         << " microseconds\n";

    cout << "\nBranch and Bound Approach\n";
    cout << "Best Route: ";
    displayPath(bestPath2);
    cout << "Minimum Cost: " << bestCost2 << endl;
    cout << "Nodes Explored: " << nodes2 << endl;
    cout << "Execution Time: " << time2
         << " microseconds\n";

    if(bestCost1 == bestCost2)
        cout << "\nBoth approaches give the same minimum cost.\n";
    else
        cout << "\nResults do not match.\n";
}

// Performance Test
void performanceTest()
{
    int sizes[] = {4, 5, 6, 7, 8, 9};

    cout << "\n\n========== PERFORMANCE TABLE ==========\n";

    cout << left
         << setw(12) << "Cities"
         << setw(20) << "Straight Time(us)"
         << setw(20) << "B&B Time(us)"
         << setw(20) << "Straight Nodes"
         << setw(20) << "B&B Nodes"
         << endl;

    for(int k = 0; k < 6; k++)
    {
        int cities = sizes[k];
        int matrix[10][10] = {};

        for(int i = 0; i < cities; i++)
        {
            for(int j = i + 1; j < cities; j++)
            {
                int value = 1 + rand() % 50;

                matrix[i][j] = value;
                matrix[j][i] = value;
            }
        }

        n = cities;

        for(int i = 0; i < n; i++)
        {
            for(int j = 0; j < n; j++)
                cost[i][j] = matrix[i][j];
        }

        bestCost1 = INF;
        nodes1 = 0;
        bestPath1.clear();

        vector<int> path;
        vector<bool> visited(n, false);

        path.push_back(0);
        visited[0] = true;

        auto start1 = high_resolution_clock::now();

        tspStraight(path, visited, 0);

        auto end1 = high_resolution_clock::now();

        double time1 =
            duration<double, micro>(end1 - start1).count();

        bestCost2 = INF;
        nodes2 = 0;
        bestPath2.clear();

        auto start2 = high_resolution_clock::now();

        tspBranchBound(0, 0, visited, path);

        auto end2 = high_resolution_clock::now();

        double time2 =
            duration<double, micro>(end2 - start2).count();

        cout << fixed << setprecision(4);

        cout << left
             << setw(12) << cities
             << setw(20) << time1
             << setw(20) << time2
             << setw(20) << nodes1
             << setw(20) << nodes2
             << endl;
    }
}

int main()
{
    srand(1);

    // TEST CASE 1: Normal Case
    int matrix1[10][10] = {
        {0, 10, 15, 20},
        {10, 0, 35, 25},
        {15, 35, 0, 30},
        {20, 25, 30, 0}
    };

    cout << "TEST CASE 1: NORMAL CASE";
    compareAlgorithms(matrix1, 4);

    // TEST CASE 2: Equal Edge Costs
    int matrix2[10][10] = {
        {0, 10, 10, 10},
        {10, 0, 10, 10},
        {10, 10, 0, 10},
        {10, 10, 10, 0}
    };

    cout << "\nTEST CASE 2: EQUAL EDGE COSTS";
    compareAlgorithms(matrix2, 4);

    // TEST CASE 3: Different Edge Costs
    int matrix3[10][10] = {
        {0, 12, 10, 19},
        {12, 0, 3, 7},
        {10, 3, 0, 6},
        {19, 7, 6, 0}
    };

    cout << "\nTEST CASE 3: DIFFERENT EDGE COSTS";
    compareAlgorithms(matrix3, 4);

    // Performance Comparison
    performanceTest();

    return 0;
}
