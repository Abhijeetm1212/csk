// Parallel BFS and DFS using OpenMP in C++

// Compile Command:
// g++ -fopenmp -std=c++11 bfs_dfs.cpp -o bfs_dfs

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <omp.h>

using namespace std;

// Graph class
class Graph {

    int V;
    vector<vector<int> > adj;

public:

    // Constructor
    Graph(int vertices) {

        V = vertices;

        adj.resize(V);
    }

    // Add edge
    void addEdge(int u, int v) {

        adj[u].push_back(v);

        adj[v].push_back(u);
    }

    // Parallel BFS
    void parallelBFS(int start) {

        vector<bool> visited(V, false);

        queue<int> q;

        visited[start] = true;

        q.push(start);

        cout << "\nParallel BFS Traversal: ";

        while (!q.empty()) {

            int node = q.front();

            q.pop();

            cout << node << " ";

            #pragma omp parallel for
            for (int i = 0; i < adj[node].size(); i++) {

                int neighbor = adj[node][i];

                if (!visited[neighbor]) {

                    #pragma omp critical
                    {
                        if (!visited[neighbor]) {

                            visited[neighbor] = true;

                            q.push(neighbor);
                        }
                    }
                }
            }
        }

        cout << endl;
    }

    // Parallel DFS
    void parallelDFS(int start) {

        vector<bool> visited(V, false);

        stack<int> st;

        st.push(start);

        cout << "\nParallel DFS Traversal: ";

        while (!st.empty()) {

            int node = st.top();

            st.pop();

            if (!visited[node]) {

                visited[node] = true;

                cout << node << " ";

                #pragma omp parallel for
                for (int i = 0; i < adj[node].size(); i++) {

                    int neighbor = adj[node][i];

                    if (!visited[neighbor]) {

                        #pragma omp critical
                        {
                            st.push(neighbor);
                        }
                    }
                }
            }
        }

        cout << endl;
    }
};

int main() {

    int vertices, edges;

    cout << "Enter number of vertices: ";
    cin >> vertices;

    cout << "Enter number of edges: ";
    cin >> edges;

    Graph g(vertices);

    cout << "\nEnter edges (u v):\n";

    for (int i = 0; i < edges; i++) {

        int u, v;

        cin >> u >> v;

        g.addEdge(u, v);
    }

    int start;

    cout << "\nEnter starting vertex: ";
    cin >> start;

    g.parallelBFS(start);

    g.parallelDFS(start);

    return 0;
}














































































































































































































































































































































// // Parallel BFS and DFS using OpenMP in C++

// // Compile Command:
// // g++ -fopenmp -std=c++11 bfs_dfs.cpp -o bfs_dfs


// // Library for input and output
// #include <iostream>

// // Library for vector
// #include <vector>

// // Library for queue used in BFS
// #include <queue>

// // Library for stack used in DFS
// #include <stack>

// // Library for OpenMP
// #include <omp.h>

// // Use standard namespace
// using namespace std;


// // Graph class
// class Graph {

//     // Variable to store number of vertices
//     int V;

//     // Adjacency list
//     // Stores graph connections
//     vector<vector<int> > adj;

// public:

//     // Constructor
//     // Automatically called when object created
//     Graph(int vertices) {

//         // Store total vertices
//         V = vertices;

//         // Resize adjacency list
//         // Creates space for all vertices
//         adj.resize(V);
//     }

//     // Function to add edge between nodes
//     void addEdge(int u, int v) {

//         // Connect u to v
//         adj[u].push_back(v);

//         // Connect v to u
//         // Because graph is undirected
//         adj[v].push_back(u);
//     }

//     // Function for Parallel BFS
//     void parallelBFS(int start) {

//         // Visited array
//         // Keeps track of visited nodes
//         vector<bool> visited(V, false);

//         // Queue used in BFS
//         queue<int> q;

//         // Mark starting node visited
//         visited[start] = true;

//         // Insert start node into queue
//         q.push(start);

//         // Print heading
//         cout << "\nParallel BFS Traversal: ";

//         // Loop runs until queue becomes empty
//         while (!q.empty()) {

//             // Get front node from queue
//             int node = q.front();

//             // Remove front node
//             q.pop();

//             // Print current node
//             cout << node << " ";

//             // Parallel loop
//             // Multiple threads process neighbors together
//             #pragma omp parallel for
//             for (int i = 0; i < adj[node].size(); i++) {

//                 // Get neighbor node
//                 int neighbor = adj[node][i];

//                 // Check if neighbor not visited
//                 if (!visited[neighbor]) {

//                     // Critical section
//                     // Only one thread allowed at a time
//                     #pragma omp critical
//                     {

//                         // Double check
//                         // Prevent duplicate insertion
//                         if (!visited[neighbor]) {

//                             // Mark neighbor visited
//                             visited[neighbor] = true;

//                             // Insert neighbor into queue
//                             q.push(neighbor);
//                         }
//                     }
//                 }
//             }
//         }

//         // Move cursor to next line
//         cout << endl;
//     }

//     // Function for Parallel DFS
//     void parallelDFS(int start) {

//         // Visited array
//         vector<bool> visited(V, false);

//         // Stack used in DFS
//         stack<int> st;

//         // Push starting node into stack
//         st.push(start);

//         // Print heading
//         cout << "\nParallel DFS Traversal: ";

//         // Loop runs until stack becomes empty
//         while (!st.empty()) {

//             // Get top element
//             int node = st.top();

//             // Remove top element
//             st.pop();

//             // Check if node not visited
//             if (!visited[node]) {

//                 // Mark node visited
//                 visited[node] = true;

//                 // Print node
//                 cout << node << " ";

//                 // Parallel loop
//                 // Multiple neighbors processed together
//                 #pragma omp parallel for
//                 for (int i = 0; i < adj[node].size(); i++) {

//                     // Get neighbor node
//                     int neighbor = adj[node][i];

//                     // Check if neighbor not visited
//                     if (!visited[neighbor]) {

//                         // Critical section
//                         // Prevents multiple threads
//                         // modifying stack together
//                         #pragma omp critical
//                         {

//                             // Push neighbor into stack
//                             st.push(neighbor);
//                         }
//                     }
//                 }
//             }
//         }

//         // Move cursor to next line
//         cout << endl;
//     }
// };


// // Main function
// int main() {

//     // Variable for number of vertices
//     int vertices;

//     // Variable for number of edges
//     int edges;

//     // Ask user to enter vertices
//     cout << "Enter number of vertices: ";

//     // Store vertices
//     cin >> vertices;

//     // Ask user to enter edges
//     cout << "Enter number of edges: ";

//     // Store edges
//     cin >> edges;

//     // Create graph object
//     Graph g(vertices);

//     // Ask user to enter edges
//     cout << "\nEnter edges (u v):\n";

//     // Loop to take edge input
//     for (int i = 0; i < edges; i++) {

//         // Variables for nodes
//         int u, v;

//         // Take input
//         cin >> u >> v;

//         // Add edge into graph
//         g.addEdge(u, v);
//     }

//     // Variable for starting node
//     int start;

//     // Ask user for starting vertex
//     cout << "\nEnter starting vertex: ";

//     // Store starting vertex
//     cin >> start;

//     // Call BFS function
//     g.parallelBFS(start);

//     // Call DFS function
//     g.parallelDFS(start);

//     // Return 0 means successful execution
//     return 0;
// }
































































// HOW THE CODE WORKS

// STEP 1:
// User enters:
// - Number of vertices
// - Number of edges
// - Connections between nodes

// Example:
// 0 1
// 0 2
// 1 3
// 1 4
// 2 5

// Graph becomes:
//
//        0
//      /   \
//     1     2
//    / \     \
//   3   4     5


// STEP 2:
// BFS starts from given node

// BFS means:
// Visit nodes level by level

// Example order:
// 0 ? 1 ? 2 ? 3 ? 4 ? 5

// Queue is used in BFS

// Queue works on FIFO:
// First In First Out

// Example:
// First person entering line
// exits first


// STEP 3:
// DFS starts from given node

// DFS means:
// Go deep first

// Example order:
// 0 ? 2 ? 5 ? 1 ? 4 ? 3

// Stack is used in DFS

// Stack works on LIFO:
// Last In First Out

// Example:
// Stack of plates


// STEP 4:
// OpenMP Concepts

// #pragma omp parallel for

// This divides loop work among
// multiple CPU threads

// So neighbors are processed
// simultaneously


// STEP 5:
// Critical Section

// #pragma omp critical

// Prevents multiple threads from
// modifying queue/stack together

// Only one thread allowed inside













// CONCEPTS USED

// 1. Graph
// Collection of nodes and edges

// 2. BFS
// Breadth First Search
// Level wise traversal

// 3. DFS
// Depth First Search
// Deep traversal first

// 4. Queue
// FIFO structure

// 5. Stack
// LIFO structure

// 6. OpenMP
// Used for parallel programming

// 7. Parallel Processing
// Multiple tasks executed together


// ADVANTAGES

// Faster execution
// Uses multiple CPU cores
// Efficient for large graphs


// APPLICATIONS

// Google Maps
// Social Networks
// AI Path Finding
// Web Crawlers
// Network Routing









// SAMPLE INPUT

// Enter number of vertices: 6
// Enter number of edges: 5

// Enter edges (u v):
// 0 1
// 0 2
// 1 3
// 1 4
// 2 5

// Enter starting vertex: 0



// GRAPH STRUCTURE

//         0
//       /   \
//      1     2
//     / \     \
//    3   4     5



// SAMPLE OUTPUT

// Parallel BFS Traversal: 0 1 2 3 4 5

// Parallel DFS Traversal: 0 2 5 1 4 3



// HOW BFS OUTPUT IS OBTAINED

// Start from node 0

// Queue = [0]

// Visit 0
// Add neighbors 1 and 2

// Queue = [1, 2]

// Visit 1
// Add neighbors 3 and 4

// Queue = [2, 3, 4]

// Visit 2
// Add neighbor 5

// Queue = [3, 4, 5]

// Visit remaining nodes

// Final BFS Order:
// 0 1 2 3 4 5



// HOW DFS OUTPUT IS OBTAINED

// Start from node 0

// Stack = [0]

// Visit 0
// Push neighbors

// Go deep first

// Possible traversal:

// 0 ? 2 ? 5

// Backtrack to 0

// Then visit:
// 1 ? 4 ? 3

// Final DFS Order:
// 0 2 5 1 4 3



// NOTE

// DFS output may change slightly
// because parallel threads execute
// in different order each run.
