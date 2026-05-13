#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <string>

using namespace std;

const int INF = INT_MAX;

// Graph Structure
vector< pair<int,int> > graph[20];

// Distance and Parent Arrays
vector<int> dist(20, INF);
vector<int> parent(20, -1);

// Location Names
string locationNames[20] =
{
    "Home",
    "Market",
    "Chowk",
    "City Hospital",
    "Care Hospital",
    "Bus Stand",
    "University",
    "Police Station",
    "Rescue Service",
    "Trauma Center"
};

// Dijkstra Algorithm
void dijkstra(int source)
{
    priority_queue<
    pair<int,int>,
    vector< pair<int,int> >,
    greater< pair<int,int> >
    > pq;

    dist[source] = 0;

    pq.push(make_pair(0, source));

    while(!pq.empty())
    {
        int u = pq.top().second;
        pq.pop();

        for(int i = 0; i < graph[u].size(); i++)
        {
            int v = graph[u][i].first;
            int weight = graph[u][i].second;

            if(dist[u] + weight < dist[v])
            {
                dist[v] = dist[u] + weight;

                parent[v] = u;

                pq.push(make_pair(dist[v], v));
            }
        }
    }
}

// Print Route
void printPath(int node)
{
    if(node == -1)
        return;

    printPath(parent[node]);

    cout << locationNames[node];

    if(parent[node] != -1)
        cout << " -> ";
}

int main()
{
    // ROAD NETWORK WITH TRAFFIC COST

    graph[0].push_back(make_pair(1, 6)); // distance + traffic
    graph[0].push_back(make_pair(2, 3));

    graph[1].push_back(make_pair(3, 5));
    graph[1].push_back(make_pair(5, 7));

    graph[2].push_back(make_pair(3, 4));
    graph[2].push_back(make_pair(6, 5));

    graph[5].push_back(make_pair(4, 3));

    graph[6].push_back(make_pair(4, 4));

    graph[3].push_back(make_pair(7, 2));

    graph[7].push_back(make_pair(8, 1));

    graph[8].push_back(make_pair(9, 3));

    int source;
    int emergencyLevel;

    cout << "============================================================\n";
    cout << "      SMART EMERGENCY AMBULANCE ROUTING SYSTEM\n";
    cout << "============================================================\n\n";

    cout << "PROJECT DESCRIPTION:\n\n";

    cout << "This intelligent emergency routing system helps\n";
    cout << "patients and ambulances find the nearest hospital\n";
    cout << "using Dijkstra Shortest Path Algorithm.\n\n";

   

    cout << "==================== AVAILABLE LOCATIONS ====================\n\n";

    for(int i = 0; i <= 9; i++)
    {
        cout << i << " = " << locationNames[i] << endl;
    }

    cout << "\n============================================================\n\n";

    cout << "Select Emergency Level:\n";
    cout << "1. Normal Emergency\n";
    cout << "2. Critical Emergency\n\n";

    cout << "Enter Emergency Level: ";
    cin >> emergencyLevel;

    cout << "\nEnter Your Current Location Number: ";
    cin >> source;

    if(source < 0 || source > 9)
    {
        cout << "\nInvalid Location Entered!\n";
        return 0;
    }

    // Run Dijkstra
    dijkstra(source);

    // Multiple Hospitals
    int hospitals[3] = {3, 4, 9};

    int nearestHospital = hospitals[0];

    for(int i = 1; i < 3; i++)
    {
        if(dist[hospitals[i]] < dist[nearestHospital])
        {
            nearestHospital = hospitals[i];
        }
    }

    // Estimated Time
    int estimatedTime = dist[nearestHospital] * 2;

    cout << "\n============================================================\n";
    cout << "                 EMERGENCY RESPONSE RESULT\n";
    cout << "============================================================\n\n";

    cout << "Current Location  : "
         << locationNames[source] << endl;

    cout << "Nearest Hospital  : "
         << locationNames[nearestHospital] << endl;

    cout << "Total Route Cost  : "
         << dist[nearestHospital]
         << " Units\n";

    cout << "Estimated Time    : "
         << estimatedTime
         << " Minutes\n\n";

    if(emergencyLevel == 2)
    {
        cout << "Emergency Status  : CRITICAL PRIORITY ACTIVATED\n";
        cout << "Ambulance Service : ON THE WAY\n\n";
    }
    else
    {
        cout << "Emergency Status  : NORMAL EMERGENCY\n\n";
    }

    cout << "Optimal Route     : ";
    printPath(nearestHospital);

 

    cout << "Algorithm Used    : Dijkstra Algorithm\n";
    cout << "Technique Used    : Greedy Method\n";
    cout << "Data Structures   : Graph + Priority Queue\n";

    cout << "\nTime Complexity   : O((V+E) log V)\n";
    cout << "Space Complexity  : O(V+E)\n";

  
    cout << "\n============================================================\n";
    cout << "This project demonstrates the practical application\n";
    cout << "of Graph Algorithms in smart emergency systems.\n";
    cout << "============================================================\n\n";

    system("pause");

    return 0;
}
