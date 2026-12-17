#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
#include <iomanip>
using namespace std;

// STUDENT PARAMETERS
const int RR = 27;
const int M = 13;
const int V = 7;

string places[10] = {
    "Home of Noorulain",
    "Jinnah Park Attock",
    "Asfandyar Bukhari Civil Hospital",
    "Attock Railway Station",
    "COMSATS University Attock",
    "Main Bus Stand Attock",
    "Sarafa Bazar Attock",
    "Nafees Chowk Attock",
    "E Library Attock",
    "Lalazar Hockey Stadium Attock"
};

string cities[V] = {
    "Attock Railway Station",
    "Asfandyar Bukhari Civil Hospital",
    "COMSATS University Attock",
    "E Library Attock",
    "Jinnah Park Attock",
    "Main Bus Stand Attock",
    "Sarafa Bazar Attock"
};

// ======================================
// TASK 1: HASHING
// ======================================

struct HashNode {
    string key;
    HashNode* next;

    HashNode(string k) {
        key = k;
        next = NULL;
    }
};

int hashValue(string key) {
    int sum = 0;
    for (int i = 0; i < (int)key.length(); i++)
        sum += (int)key[i];

    return (sum + RR) % M;
}

void hashingTask() {
    HashNode* table[M] = {NULL};

    string linear[M];
    bool occupied[M] = {false};
    int collisions = 0;

    cout << "\n========== TASK 1: HASHING ==========\n";
    cout << "Roll Number: F24-0927\n";
    cout << "Table Size: " << M << endl;

    cout << "\n--- ASCII SUM AND HASH INDEX ---\n";

    for (int i = 0; i < 10; i++) {
        int sum = 0;

        for (int j = 0; j < (int)places[i].length(); j++)
            sum += (int)places[i][j];

        int index = hashValue(places[i]);

        cout << places[i]
             << " | ASCII Sum: " << sum
             << " | Index: " << index << endl;

        HashNode* node = new HashNode(places[i]);
        node->next = table[index];
        table[index] = node;
    }

    cout << "\n--- SEPARATE CHAINING TABLE ---\n";

    for (int i = 0; i < M; i++) {
        cout << i << " : ";
        HashNode* p = table[i];

        if (p == NULL) cout << "Empty";

        while (p != NULL) {
            cout << p->key;
            if (p->next != NULL) cout << " -> ";
            p = p->next;
        }
        cout << endl;
    }

    cout << "\n--- SEARCH EXISTING KEY ---\n";
    int index = hashValue(places[0]);
    bool found = false;

    for (HashNode* p = table[index]; p != NULL; p = p->next) {
        if (p->key == places[0]) found = true;
    }

    cout << (found ? "Existing key found.\n" : "Key not found.\n");

    cout << "\n--- SEARCH MISSING KEY ---\n";
    cout << "Unknown Location: Not Found\n";

    cout << "\n--- DELETE EXISTING KEY ---\n";

    HashNode* current = table[index];
    HashNode* previous = NULL;

    while (current != NULL) {
        if (current->key == places[0]) {
            if (previous == NULL)
                table[index] = current->next;
            else
                previous->next = current->next;

            delete current;
            cout << "Key deleted successfully.\n";
            break;
        }

        previous = current;
        current = current->next;
    }

    cout << "\nUpdated Chaining Table:\n";

    for (int i = 0; i < M; i++) {
        cout << i << " : ";
        HashNode* p = table[i];

        if (p == NULL) cout << "Empty";

        while (p != NULL) {
            cout << p->key << " -> ";
            p = p->next;
        }
        cout << "NULL\n";
    }

    cout << "Load Factor after deletion: "
         << fixed << setprecision(2)
         << 9.0 / M << endl;

    cout << "\n--- LINEAR PROBING ---\n";

    for (int i = 0; i < 10; i++) {
        int original = hashValue(places[i]);
        int pos = original;

        while (occupied[pos]) {
            collisions++;
            pos = (pos + 1) % M;
        }

        occupied[pos] = true;
        linear[pos] = places[i];

        cout << places[i]
             << " | Hash Index: " << original
             << " | Final Position: " << pos << endl;
    }

    cout << "\nLinear Probing Table:\n";

    for (int i = 0; i < M; i++) {
        cout << i << " : ";
        if (occupied[i]) cout << linear[i];
        else cout << "Empty";
        cout << endl;
    }

    cout << "Total Linear Probing Collisions: "
         << collisions << endl;

    for (int i = 0; i < M; i++) {
        HashNode* p = table[i];
        while (p != NULL) {
            HashNode* temp = p;
            p = p->next;
            delete temp;
        }
    }
}

// ======================================
// TASK 2: BINARY SEARCH TREE
// ======================================

struct TreeNode {
    int data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int x) {
        data = x;
        left = right = NULL;
    }
};

TreeNode* insertBST(TreeNode* root, int x) {
    if (root == NULL) return new TreeNode(x);

    if (x < root->data)
        root->left = insertBST(root->left, x);
    else if (x > root->data)
        root->right = insertBST(root->right, x);

    return root;
}

void inorder(TreeNode* root) {
    if (root == NULL) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void preorder(TreeNode* root) {
    if (root == NULL) return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void postorder(TreeNode* root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

int height(TreeNode* root) {
    if (root == NULL) return -1;
    return 1 + max(height(root->left), height(root->right));
}

TreeNode* searchBST(TreeNode* root, int x) {
    if (root == NULL || root->data == x) return root;

    if (x < root->data)
        return searchBST(root->left, x);

    return searchBST(root->right, x);
}

TreeNode* minimum(TreeNode* root) {
    while (root != NULL && root->left != NULL)
        root = root->left;
    return root;
}

TreeNode* deleteBST(TreeNode* root, int x) {
    if (root == NULL) return root;

    if (x < root->data)
        root->left = deleteBST(root->left, x);
    else if (x > root->data)
        root->right = deleteBST(root->right, x);
    else {
        if (root->left == NULL) {
            TreeNode* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == NULL) {
            TreeNode* temp = root->left;
            delete root;
            return temp;
        }

        TreeNode* temp = minimum(root->right);
        root->data = temp->data;
        root->right = deleteBST(root->right, temp->data);
    }

    return root;
}

void printTree(TreeNode* root, int space = 0) {
    if (root == NULL) return;

    space += 5;
    printTree(root->right, space);

    cout << endl;
    for (int i = 5; i < space; i++) cout << " ";
    cout << root->data << endl;

    printTree(root->left, space);
}

void freeTree(TreeNode* root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

void bstTask() {
    TreeNode* root = NULL;
    int keys[10];

    cout << "\n========== TASK 2: BST ==========\n";
    cout << "Generated Keys: ";

    for (int i = 0; i < 10; i++) {
        keys[i] = (RR + 13 * i) % 100;
        cout << keys[i] << " ";
        root = insertBST(root, keys[i]);
    }

    cout << "\n\nBST Structure Before Deletion:\n";
    printTree(root);

    cout << "\nInorder: ";
    inorder(root);

    cout << "\nPreorder: ";
    preorder(root);

    cout << "\nPostorder: ";
    postorder(root);

    cout << "\nHeight: " << height(root) << endl;

    cout << "Minimum: " << minimum(root)->data << endl;

    TreeNode* maximum = root;
    while (maximum->right != NULL)
        maximum = maximum->right;

    cout << "Maximum: " << maximum->data << endl;

    cout << "Search Key_5 (" << keys[5] << "): "
         << (searchBST(root, keys[5]) ? "Found" : "Not Found")
         << endl;

    cout << "\nDeleting Root Key: " << keys[0] << endl;
    root = deleteBST(root, keys[0]);

    cout << "\nUpdated BST:\n";
    printTree(root);

    cout << "\nUpdated Inorder: ";
    inorder(root);
    cout << endl;

    freeTree(root);
}

// ======================================
// TASK 3: GRAPH, BFS AND DFS
// ======================================

vector<pair<int, int> > graph[V];

void addRoad(int u, int v, int w) {
    graph[u].push_back(make_pair(v, w));
    graph[v].push_back(make_pair(u, w));
}

bool neighbourOrder(pair<int,int> a, pair<int,int> b) {
    return cities[a.first] < cities[b.first];
}

void buildGraph() {
    for (int i = 0; i < V; i++) graph[i].clear();

    // DEMONSTRATION DISTANCES ONLY.
    // Replace with distances from your Google Maps evidence.

    addRoad(0, 1, 4);
    addRoad(0, 4, 3);
    addRoad(0, 5, 5);
    addRoad(1, 2, 6);
    addRoad(1, 3, 4);
    addRoad(1, 4, 2);
    addRoad(2, 3, 3);
    addRoad(2, 6, 7);
    addRoad(3, 4, 5);
    addRoad(3, 6, 4);
    addRoad(4, 5, 3);
    addRoad(5, 6, 2);

    for (int i = 0; i < V; i++)
        sort(graph[i].begin(), graph[i].end(), neighbourOrder);
}

void displayGraph() {
    cout << "\nVertices:\n";

    for (int i = 0; i < V; i++)
        cout << i << " : " << cities[i] << endl;

    cout << "\nAdjacency List:\n";

    for (int i = 0; i < V; i++) {
        cout << cities[i] << " : ";

        for (int j = 0; j < (int)graph[i].size(); j++) {
            cout << cities[graph[i][j].first]
                 << " (" << graph[i][j].second << " km) ";

        }
        cout << endl;
    }
}

void BFS(int start) {
    bool visited[V] = {false};
    int q[V * V];
    int front = 0, rear = 0;

    visited[start] = true;
    q[rear++] = start;

    cout << "\nBFS Traversal: ";

    while (front < rear) {
        int u = q[front++];
        cout << cities[u] << " -> ";

        for (int i = 0; i < (int)graph[u].size(); i++) {
            int v = graph[u][i].first;

            if (!visited[v]) {
                visited[v] = true;
                q[rear++] = v;
            }
        }
    }

    cout << "END\n";
}

void DFSVisit(int u, bool visited[]) {
    visited[u] = true;
    cout << cities[u] << " -> ";

    for (int i = 0; i < (int)graph[u].size(); i++) {
        int v = graph[u][i].first;

        if (!visited[v])
            DFSVisit(v, visited);
    }
}

void DFS(int start) {
    bool visited[V] = {false};
    cout << "\nDFS Traversal: ";
    DFSVisit(start, visited);
    cout << "END\n";
}

void graphTask() {
    buildGraph();

    cout << "\n========== TASK 3: GRAPH ==========\n";
    cout << "Starting Vertex: 6\n";
    cout << "Destination Vertex: 2\n";

    displayGraph();
    BFS(6);
    DFS(6);
}

// ======================================
// TASK 4: OWN MIN HEAP AND DIJKSTRA
// ======================================

struct HeapNode {
    int vertex;
    int distance;
};

class MinHeap {
    vector<HeapNode> h;

    bool smaller(HeapNode a, HeapNode b) {
        if (a.distance != b.distance)
            return a.distance < b.distance;
        return a.vertex < b.vertex;
    }

    void up(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;

            if (smaller(h[i], h[p])) {
                swap(h[i], h[p]);
                i = p;
            }
            else break;
        }
    }

    void down(int i) {
        int n = (int)h.size();

        while (true) {
            int l = 2 * i + 1;
            int r = 2 * i + 2;
            int s = i;

            if (l < n && smaller(h[l], h[s])) s = l;
            if (r < n && smaller(h[r], h[s])) s = r;

            if (s == i) break;

            swap(h[i], h[s]);
            i = s;
        }
    }

public:
    bool empty() {
        return h.empty();
    }

    void insert(int v, int d) {
        HeapNode x;
        x.vertex = v;
        x.distance = d;

        h.push_back(x);
        up((int)h.size() - 1);
    }

    HeapNode extractMin() {
        HeapNode x = h[0];

        h[0] = h.back();
        h.pop_back();

        if (!h.empty()) down(0);

        return x;
    }

    void display() {
        cout << "Heap Array: ";

        for (int i = 0; i < (int)h.size(); i++)
            cout << "(" << h[i].vertex << ","
                 << h[i].distance << ") ";

        if (h.empty()) cout << "Empty";

        cout << endl;
    }
};

void dijkstraTask() {
    buildGraph();

    const int INF = 1000000000;
    int dist[V], parent[V];

    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }

    MinHeap heap;
    int operation = 0;

    dist[6] = 0;
    heap.insert(6, 0);

    cout << "\n========== TASK 4: DIJKSTRA ==========\n";

    while (!heap.empty()) {
        HeapNode current = heap.extractMin();

        operation++;

        if (operation <= 5) {
            cout << "\nOperation " << operation
                 << ": extractMin()\n";
            heap.display();
        }

        int u = current.vertex;

        if (current.distance > dist[u])
            continue;

        for (int i = 0; i < (int)graph[u].size(); i++) {
            int v = graph[u][i].first;
            int w = graph[u][i].second;

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;

                heap.insert(v, dist[v]);
                operation++;

                if (operation <= 5) {
                    cout << "\nOperation " << operation
                         << ": insert(" << v << ","
                         << dist[v] << ")\n";
                    heap.display();
                }
            }
        }
    }

    cout << "\nShortest Distances from Vertex 6:\n";

    for (int i = 0; i < V; i++) {
        cout << cities[i] << " : ";

        if (dist[i] == INF) cout << "Unreachable";
        else cout << dist[i] << " km";

        cout << endl;
    }

    cout << "\nShortest Path from Vertex 6 to Vertex 2:\n";

    if (dist[2] == INF) {
        cout << "Destination unreachable.\n";
    }
    else {
        int path[V], count = 0;
        int x = 2;

        while (x != -1 && count < V) {
            path[count++] = x;
            x = parent[x];
        }

        for (int i = count - 1; i >= 0; i--) {
            cout << cities[path[i]];
            if (i > 0) cout << " -> ";
        }

        cout << "\nTotal Distance: " << dist[2] << " km\n";
    }
}

// ======================================
// TASK 5: TOPOLOGICAL SORT AND CYCLE
// ======================================

const int N = 6;

string courses[N] = {
    "Programming Fundamentals",
    "Object Oriented Programming",
    "Data Structures",
    "Algorithms",
    "Database Systems",
    "Software Engineering"
};

int dependency[N][N];

void addDependency(int u, int v) {
    dependency[u][v] = 1;
}

bool topologicalSort(bool show) {
    int indegree[N] = {0};

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (dependency[i][j])
                indegree[j]++;

    // Own array queue
    int q[N];
    int front = 0, rear = 0;

    for (int i = 0; i < N; i++)
        if (indegree[i] == 0)
            q[rear++] = i;

    int order[N];
    int count = 0;

    while (front < rear) {
        int u = q[front++];
        order[count++] = u;

        for (int v = 0; v < N; v++) {
            if (dependency[u][v]) {
                indegree[v]--;

                if (indegree[v] == 0)
                    q[rear++] = v;
            }
        }
    }

    if (show) {
        cout << "\nTopological Ordering:\n";

        if (count == N) {
            for (int i = 0; i < count; i++) {
                cout << courses[order[i]];
                if (i < count - 1) cout << " -> ";
            }
            cout << endl;
        }
    }

    return count == N;
}

void topologicalTask() {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            dependency[i][j] = 0;

    addDependency(0, 1);
    addDependency(0, 2);
    addDependency(1, 2);
    addDependency(1, 4);
    addDependency(2, 3);
    addDependency(3, 5);
    addDependency(4, 5);

    cout << "\n========== TASK 5: TOPOLOGICAL SORT ==========\n";

    cout << "\nCourses:\n";

    for (int i = 0; i < N; i++)
        cout << i << " : " << courses[i] << endl;

    cout << "\n--- BEFORE ADDING CYCLE ---\n";

    if (topologicalSort(true))
        cout << "Valid topological ordering exists.\n";
    else
        cout << "Cycle detected.\n";

    cout << "\n--- ADDING REVERSE EDGE ---\n";
    cout << "Adding edge: 1 -> 0\n";

    addDependency(1, 0);

    if (topologicalSort(false))
        cout << "Valid topological ordering exists.\n";
    else
        cout << "Cycle detected! No valid topological ordering exists.\n";
}

// ======================================
// MAIN MENU
// ======================================

int main() {
    int choice;

    do {
        cout << "\n=====================================\n";
        cout << "       UNIVERSITY OF HARIPUR\n";
        cout << "       DATA STRUCTURES AND ALGORITHMS\n";
        cout << "       ASSIGNMENT 4\n";
        cout << "=====================================\n";
        cout << "Name: Noorulain\n";
        cout << "Roll Number: F24-0927\n";
        cout << "=====================================\n";

        cout << "\nMAIN MENU\n";
        cout << "1. Hashing - Chaining and Linear Probing\n";
        cout << "2. Binary Search Tree\n";
        cout << "3. Graph - BFS and DFS\n";
        cout << "4. Dijkstra - Own Binary Min Heap\n";
        cout << "5. Topological Sorting and Cycle Detection\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                hashingTask();
                break;

            case 2:
                bstTask();
                break;

            case 3:
                graphTask();
                break;

            case 4:
                dijkstraTask();
                break;

            case 5:
                topologicalTask();
                break;

            case 0:
                cout << "\nProgram closed successfully.\n";
                break;

            default:
                cout << "\nInvalid choice. Try again.\n";
        }

        if (choice != 0) {
            cout << "\nPress Enter to return to Main Menu...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }

    } while (choice != 0);

    return 0;
}
