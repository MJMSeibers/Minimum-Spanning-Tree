#include <iostream>
#include <climits>
#include <vector>
using namespace std; //took off define V 5

bool createsMST(int u, int v, vector<bool> inMST) 
{
    if (u == v)
        return false;
    if (inMST[u] == false && inMST[v] == false)
        return false;
    else if (inMST[u] == true && inMST[v] == true)
        return false;
    return true;
}
void printMinSpanningTree(vector<vector<int>>& cost, int V) //changed condition inputs
{
    vector<bool> inMST(V, false);
    inMST[0] = true;
    int edgeNo = 0, MSTcost = 0;
    while (edgeNo < V - 1) {
        int min = INT_MAX, a = -1, b = -1;
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (cost[i][j] < min) {
                    if (createsMST(i, j, inMST)) {
                        min = cost[i][j];
                        a = i;
                        b = j;
                    }
                }
            }
        }
        if (a != -1 && b != -1) {
            cout << "Edge " << edgeNo++ << " : (" << a << " , " << b << " ) : cost = " << min << endl;
            MSTcost += min;
            inMST[b] = inMST[a] = true;
        }
    }
    cout << "Cost of Minimum spanning tree = " << MSTcost;
}
int main() 
{
    //user input for vertices
    int V;
    cout << "Enter number of vertices: ";
    cin >> V;

    //initialize a cost matrix with INT_MAX for no edge
    vector<vector<int>> cost(V, vector<int>(V, INT_MAX));

    //user input for weights, -1 for no edge
    cout << "Enter the weight of edges in the graph (enter -1 if no edge exists):" << endl;
    for (int i = 0; i < V; i++)
    {
        for (int j = i+1; j < V; j++)
        {
            int weight;
            cout << "Weight of edge between vertex " << i << " and vertex " << j << ": ";
            cin >> weight;
            if (weight != -1) 
            {
                cost[i][j] = weight;
                cost[j][i] = weight; //both ways for undirected graph
            }
        }
    }
    cout << "The Minimum spanning tree for the given tree is:\n";
    printMinSpanningTree(cost, V); //added V for vertices
    return 0;
}
