#include <iostream>
#include <string>
#include <limits> // Kept for numeric_limits, a fundamental C++ feature

// No standard library data structures (like vector, list, map) are used.
// All data structures are built from scratch below.

using namespace std;

// =======================================================================================
// FORWARD DECLARATIONS & UI HELPER FUNCTIONS
// =======================================================================================
class User;
class Document;
class Task;

int max(int a, int b) {
    return (a > b) ? a : b;
}

void clearScreen() {
    for (int i = 0; i < 10; ++i) {
        cout << endl;
    }
}

// =======================================================================================
// SECTION 1: FROM-SCRATCH DATA STRUCTURES
// =======================================================================================

// --- Singly Linked List (The Foundational Building Block) ---
template<typename T>
class SinglyLinkedList {
public:
    struct Node {
        T data;
        Node* next;
        Node(T d) : data(d), next(NULL) {}
    };
private:
    Node* head;
public:
    SinglyLinkedList() : head(NULL) {}
    ~SinglyLinkedList() {
        Node* current = head;
        while (current != NULL) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }
    bool isEmpty() const {
        return head == NULL;
    }
    void push_front(T data) {
        Node* n = new Node(data);
        n->next = head;
        head = n;
    }
    void pop_front() {
        if (isEmpty()) {
            return;
        }
        Node* t = head;
        head = head->next;
        delete t;
    }
    T& front() {
        if (isEmpty()) {
            cout << "FATAL ERROR: List empty." << endl;
            exit(1);
        }
        return head->data;
    }
    void push_back(T data) {
        Node* n = new Node(data);
        if (isEmpty()) {
            head = n;
            return;
        }
        Node* c = head;
        while (c->next != NULL) {
            c = c->next;
        }
        c->next = n;
    }
    Node* getHead() {
        return head;
    }
};

// --- Stack (LIFO - for Undo feature) ---
template<typename T>
class Stack {
private:
    SinglyLinkedList<T> list;
public:
    void push(T data) {
        list.push_front(data);
    }
    void pop() {
        if (isEmpty()) {
            return;
        }
        list.pop_front();
    }
    T& top() {
        if (isEmpty()) {
            cout << "FATAL ERROR: Stack empty." << endl;
            exit(1);
        }
        return list.front();
    }
    bool isEmpty() const {
        return list.isEmpty();
    }
};

// --- Queue (FIFO - for Notification system) ---
template<typename T>
class Queue {
private:
    SinglyLinkedList<T> list;
public:
    void push(T data) {
        list.push_back(data);
    }
    void pop() {
        if (isEmpty()) {
            return;
        }
        list.pop_front();
    }
    T& front() {
        if (isEmpty()) {
            cout << "FATAL ERROR: Queue empty." << endl;
            exit(1);
        }
        return list.front();
    }
    bool isEmpty() const {
        return list.isEmpty();
    }
};

// --- Simple Dynamic Array (A custom, basic version of std::vector) ---
template<typename T>
class SimpleVector {
private:
    T* arr;
    int count;
    int capacity;
    void resize() {
        capacity *= 2;
        T* newArr = new T[capacity];
        for (int i = 0; i < count; i++) {
            newArr[i] = arr[i];
        }
        delete[] arr;
        arr = newArr;
    }
public:
    SimpleVector() : count(0), capacity(8) {
        arr = new T[capacity];
    }
    ~SimpleVector() {
        delete[] arr;
    }
    void push_back(T data) {
        if (count == capacity) {
            resize();
        }
        arr[count++] = data;
    }
    int size() const {
        return count;
    }
    T& operator[](int i) {
        return arr[i];
    }
    void swap(int i, int j) {
        T temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
    void pop_back() {
        if (count > 0) {
            count--;
        }
    }
};

// --- Hash Tables (Separate Chaining and Linear Probing) ---
template<typename K, typename V> struct Pair {
    K first;
    V second;
};
unsigned int customHash(string key) {
    unsigned long hash = 5381;
    for (int i = 0; i < key.length(); i++) {
        hash = ((hash << 5) + hash) + key[i];
    }
    return hash;
}
unsigned int customHash(int key) {
    return key;
}

template<typename K, typename V>
class HashTableSC {
private:
    SinglyLinkedList< Pair<K, V> >* table;
    int tableSize;
    int hashFunction(K key) {
        return customHash(key) % tableSize;
    }
public:
    HashTableSC(int size = 10) : tableSize(size) {
        table = new SinglyLinkedList< Pair<K, V> >[tableSize];
    }
    ~HashTableSC() {
        delete[] table;
    }
    void insert(K key, V value) {
        int i = hashFunction(key);
        typename SinglyLinkedList< Pair<K, V> >::Node* c = table[i].getHead();
        while (c != NULL) {
            if (c->data.first == key) {
                c->data.second = value;
                return;
            }
            c = c->next;
        }
        table[i].push_back({key, value});
    }
    V* get(K key) {
        int i = hashFunction(key);
        typename SinglyLinkedList< Pair<K, V> >::Node* c = table[i].getHead();
        while (c != NULL) {
            if (c->data.first == key) {
                return &(c->data.second);
            }
            c = c->next;
        }
        return NULL;
    }
    SimpleVector<V> getAllItems() {
        SimpleVector<V> items;
        for(int i = 0; i < tableSize; ++i) {
            typename SinglyLinkedList< Pair<K, V> >::Node* c = table[i].getHead();
            while(c != NULL) {
                items.push_back(c->data.second);
                c = c->next;
            }
        }
        return items;
    }
};

template<typename K, typename V>
class HashTableLP {
private:
    struct HashNode {
        K key;
        V value;
        bool isOccupied;
    };
    HashNode* table;
    int tableSize;
    int hashFunction(K key) {
        return customHash(key) % tableSize;
    }
public:
    HashTableLP(int size = 10) : tableSize(size) {
        table = new HashNode[tableSize];
        for(int i=0; i<tableSize; ++i) {
            table[i].isOccupied = false;
        }
    }
    ~HashTableLP() {
        delete[] table;
    }
    void insert(K key, V value) {
        int index = hashFunction(key);
        int originalIndex = index;
        while(table[index].isOccupied && table[index].key != key) {
            index = (index + 1) % tableSize;
            if(index == originalIndex) {
                cout << "      Error: Hash Table is full.\n";
                return;
            }
        }
        table[index] = {key, value, true};
    }
    V* get(K key) {
        int index = hashFunction(key);
        int originalIndex = index;
        while(table[index].isOccupied) {
            if(table[index].key == key) {
                return &table[index].value;
            }
            index = (index + 1) % tableSize;
            if(index == originalIndex) {
                break;
            }
        }
        return NULL;
    }
};

// --- AVL Tree (Self-Balancing BST) ---
template<typename T> struct AVLTreeNode {
    string key;
    T data;
    AVLTreeNode* left;
    AVLTreeNode* right;
    int height;
    int leftSize;
    AVLTreeNode(string k, T d) : key(k), data(d), left(NULL), right(NULL), height(1), leftSize(0) {}
};

template<typename T>
class AVLTree {
private:
    AVLTreeNode<T>* root;
    int getHeight(AVLTreeNode<T>* n) {
        return n == NULL ? 0 : n->height;
    }
    int getLeftSize(AVLTreeNode<T>* n) {
        return n == NULL ? 0 : n->leftSize;
    }
    AVLTreeNode<T>* rightRotate(AVLTreeNode<T>* y) {
        AVLTreeNode<T>* x = y->left;
        AVLTreeNode<T>* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        y->leftSize = getLeftSize(y->left);
        x->leftSize = getLeftSize(x->left);
        return x;
    }
    AVLTreeNode<T>* leftRotate(AVLTreeNode<T>* x) {
        AVLTreeNode<T>* y = x->right;
        AVLTreeNode<T>* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        x->leftSize = getLeftSize(x->left);
        y->leftSize = 1 + getLeftSize(y->left) + getLeftSize(x);
        return y;
    }
    AVLTreeNode<T>* insertNode(AVLTreeNode<T>* n, string k, T d) {
        if (n == NULL) {
            return new AVLTreeNode<T>(k, d);
        }
        if (k < n->key) {
            n->left = insertNode(n->left, k, d);
            n->leftSize++;
        } else if (k > n->key) {
            n->right = insertNode(n->right, k, d);
        } else {
            return n;
        }
        n->height = 1 + max(getHeight(n->left), getHeight(n->right));
        int b = getHeight(n->left) - getHeight(n->right);
        if (b > 1 && k < n->left->key) {
            return rightRotate(n);
        }
        if (b < -1 && k > n->right->key) {
            return leftRotate(n);
        }
        if (b > 1 && k > n->left->key) {
            n->left = leftRotate(n->left);
            return rightRotate(n);
        }
        if (b < -1 && k < n->right->key) {
            n->right = rightRotate(n->right);
            return leftRotate(n);
        }
        return n;
    }
    void inOrderTraversal(AVLTreeNode<T>* n) {
        if (n != NULL) {
            inOrderTraversal(n->left);
            cout << "      - " << n->key << endl;
            inOrderTraversal(n->right);
        }
    }
    AVLTreeNode<T>* findKthSmallestNode(AVLTreeNode<T>* n, int k) {
        if (n == NULL) {
            return NULL;
        }
        int c = getLeftSize(n);
        if (k == c + 1) {
            return n;
        }
        if (k <= c) {
            return findKthSmallestNode(n->left, k);
        }
        return findKthSmallestNode(n->right, k - c - 1);
    }
public:
    AVLTree() : root(NULL) {}
    void insert(string key, T data) {
        root = insertNode(root, key, data);
    }
    void displayInOrder() {
        if (root == NULL) {
            cout << "      (No users)\n";
        } else {
            inOrderTraversal(root);
        }
    }
    T findKthSmallest(int k) {
        AVLTreeNode<T>* n = findKthSmallestNode(root, k);
        if (n == NULL) {
            cout << "      Error: Invalid k.\n";
            return T();
        }
        return n->data;
    }
};

// --- Graph ---
struct Edge {
    string src, dest;
    int weight;
};
struct Vertex {
    string name;
    SinglyLinkedList<Edge> adjList;
};

// --- Disjoint Set Union (DSU for Kruskal's) ---
class DSU {
private:
    HashTableSC<string, string> parent;
public:
    string find(string i) {
        if (*(parent.get(i)) == i) {
            return i;
        }
        return find(*(parent.get(i)));
    }
    void unite(string i, string j) {
        string root_i = find(i);
        string root_j = find(j);
        if (root_i != root_j) {
            parent.insert(root_i, root_j);
        }
    }
    void makeSet(string name) {
        parent.insert(name, name);
    }
};

class Graph {
private:
    SinglyLinkedList<Vertex*> vertices;
public:
    ~Graph() {
        typename SinglyLinkedList<Vertex*>::Node* c = vertices.getHead();
        while (c != NULL) {
            delete c->data;
            c = c->next;
        }
    }
    void addVertex(string name) {
        typename SinglyLinkedList<Vertex*>::Node* c = vertices.getHead();
        while (c != NULL) {
            if (c->data->name == name) {
                return;
            }
            c = c->next;
        }
        Vertex* n = new Vertex();
        n->name = name;
        vertices.push_back(n);
    }
    void addEdge(string src, string dest, int w) {
        Vertex* srcV = NULL;
        bool destE = false;
        typename SinglyLinkedList<Vertex*>::Node* c = vertices.getHead();
        while (c != NULL) {
            if (c->data->name == src) {
                srcV = c->data;
            }
            if (c->data->name == dest) {
                destE = true;
            }
            c = c->next;
        }
        if (srcV == NULL || !destE) {
            return;
        }
        srcV->adjList.push_back({src, dest, w});
    }
    void primsMST() {
        cout << "\n      --- MST (Prim's Algorithm) ---\n";
        if (vertices.isEmpty()) {
            return;
        }
        HashTableSC<string, int> key;
        HashTableSC<string, string> parent;
        HashTableSC<string, bool> inMST;
        int totalWeight = 0;
        typename SinglyLinkedList<Vertex*>::Node* n = vertices.getHead();
        while(n != NULL) {
            key.insert(n->data->name, numeric_limits<int>::max());
            parent.insert(n->data->name, "");
            inMST.insert(n->data->name, false);
            n = n->next;
        }
        key.insert(vertices.front()->name, 0);
        for (int count = 0; count < 100; ++count) {
            string u_name = "";
            int minKey = numeric_limits<int>::max();
            n = vertices.getHead();
            while(n != NULL) {
                if (!(*(inMST.get(n->data->name))) && *(key.get(n->data->name)) < minKey) {
                    minKey = *(key.get(n->data->name));
                    u_name = n->data->name;
                }
                n = n->next;
            }
            if (u_name == "") {
                break;
            }
            inMST.insert(u_name, true);
            Vertex* u_v = NULL;
            n = vertices.getHead();
            while(n != NULL) {
                if(n->data->name == u_name) {
                    u_v = n->data;
                    break;
                }
                n = n->next;
            }
            if(u_v) {
                typename SinglyLinkedList<Edge>::Node* e = u_v->adjList.getHead();
                while(e != NULL) {
                    string v_name = e->data.dest;
                    if (!(*(inMST.get(v_name))) && e->data.weight < *(key.get(v_name))) {
                        parent.insert(v_name, u_name);
                        key.insert(v_name, e->data.weight);
                    }
                    e = e->next;
                }
            }
        }
        cout << "      Edges:\n";
        n = vertices.getHead();
        while(n != NULL) {
            string u = n->data->name;
            string p = *(parent.get(u));
            if (p != "") {
                cout << "        " << p << " - " << u << " (Cost: " << *(key.get(u)) << ")" << endl;
                totalWeight += *(key.get(u));
            }
            n = n->next;
        }
        cout << "\n      Total Cost: " << totalWeight << endl;
    }
    void kruskalMST() {
        cout << "\n      --- MST (Kruskal's Algorithm) ---\n";
        if (vertices.isEmpty()) {
            return;
        }
        SimpleVector<Edge> allEdges;
        DSU dsu;
        int totalWeight = 0;
        typename SinglyLinkedList<Vertex*>::Node* n = vertices.getHead();
        while(n != NULL) {
            dsu.makeSet(n->data->name);
            typename SinglyLinkedList<Edge>::Node* e = n->data->adjList.getHead();
            while(e != NULL) {
                allEdges.push_back(e->data);
                e = e->next;
            }
            n = n->next;
        }
        // Simple Bubble Sort for demonstration purposes
        for (int i = 0; i < allEdges.size() - 1; ++i) {
            for (int j = 0; j < allEdges.size() - i - 1; ++j) {
                if (allEdges[j].weight > allEdges[j+1].weight) {
                    allEdges.swap(j, j+1);
                }
            }
        }
        cout << "      Edges:\n";
        for (int i = 0; i < allEdges.size(); ++i) {
            Edge e = allEdges[i];
            if (dsu.find(e.src) != dsu.find(e.dest)) {
                dsu.unite(e.src, e.dest);
                totalWeight += e.weight;
                cout << "        " << e.src << " - " << e.dest << " (Cost: " << e.weight << ")" << endl;
            }
        }
        cout << "\n      Total Cost: " << totalWeight << endl;
    }
    void dijkstra(string startName) {
        cout << "\n      --- Dijkstra's Shortest Path from " << startName << " ---\n";
        HashTableSC<string, int> dist;
        HashTableSC<string, bool> visited;
        int vCount = 0;
        typename SinglyLinkedList<Vertex*>::Node* n = vertices.getHead();
        while(n != NULL) {
            dist.insert(n->data->name, numeric_limits<int>::max());
            visited.insert(n->data->name, false);
            vCount++;
            n = n->next;
        }
        dist.insert(startName, 0);
        for (int i = 0; i < vCount; ++i) {
            string u_name = "";
            int minD = numeric_limits<int>::max();
            n = vertices.getHead();
            while(n != NULL) {
                if (!(*(visited.get(n->data->name))) && *(dist.get(n->data->name)) <= minD) {
                    minD = *(dist.get(n->data->name));
                    u_name = n->data->name;
                }
                n = n->next;
            }
            if (u_name == "") {
                break;
            }
            visited.insert(u_name, true);
            Vertex* u_v = NULL;
            n = vertices.getHead();
            while(n != NULL) {
                if(n->data->name == u_name) {
                    u_v = n->data;
                    break;
                }
                n = n->next;
            }
            if(u_v) {
                typename SinglyLinkedList<Edge>::Node* e = u_v->adjList.getHead();
                while(e != NULL) {
                    string v_name = e->data.dest;
                    int w = e->data.weight;
                    if (*(dist.get(u_name)) != numeric_limits<int>::max() && *(dist.get(u_name)) + w < *(dist.get(v_name))) {
                        dist.insert(v_name, *(dist.get(u_name)) + w);
                    }
                    e = e->next;
                }
            }
        }
        n = vertices.getHead();
        while(n != NULL) {
            cout << "      Distance to " << n->data->name << ": " << *(dist.get(n->data->name)) << endl;
            n = n->next;
        }
    }
};

// --- Heap (Max-Heap) ---
template<typename T>
class Heap {
private:
    SimpleVector<T> data;
    void heapifyUp(int i) {
        if (i == 0) {
            return;
        }
        int p = (i - 1) / 2;
        if (data[p] < data[i]) {
            data.swap(p, i);
            heapifyUp(p);
        }
    }
    void heapifyDown(int i) {
        int l = 2*i + 1;
        int r = 2*i + 2;
        int g = i;
        if (l < data.size() && data[g] < data[l]) {
            g = l;
        }
        if (r < data.size() && data[g] < data[r]) {
            g = r;
        }
        if (g != i) {
            data.swap(i, g);
            heapifyDown(g);
        }
    }
public:
    void push(T v) {
        data.push_back(v);
        heapifyUp(data.size() - 1);
    }
    void pop() {
        if (isEmpty()) {
            return;
        }
        data[0] = data[data.size()-1];
        data.pop_back();
        if(!isEmpty()) {
            heapifyDown(0);
        }
    }
    T& top() {
        if (isEmpty()) {
            cout << "FATAL ERROR: Heap empty." << endl;
            exit(1);
        }
        return data[0];
    }
    bool isEmpty() {
        return data.size() == 0;
    }
};

// =======================================================================================
// SECTION 2: APPLICATION MODELS
// =======================================================================================
class User {
public:
    string username;
    User(string n="") : username(n) {}
};
class Document {
public:
    int id;
    string title, owner, content;
    Stack<string> undoStack;
    Document(int i=0, string t="", string o="") : id(i), title(t), owner(o) {}
};
class Task {
public:
    string description;
    int priority;
    Task(string d="", int p=0) : description(d), priority(p) {}
    bool operator<(const Task& o) const {
        return priority < o.priority;
    }
};

// =======================================================================================
// SECTION 3: MAIN APPLICATION CLASS (CONTROLLER)
// =======================================================================================
class ProjectHub {
private:
    HashTableSC<string, User*> users;
    HashTableLP<int, Document*> documents;
    AVLTree<User*> userTree;
    Graph userNetwork;
    Heap<Task> taskManager;
    int nextDocId;

    void registerUser() {
        cout << "\n      --- Register New User ---\n";
        string n;
        cout << "      Enter username: ";
        getline(cin, n);
        if (users.get(n) != NULL) {
            cout << "\n      Error: User exists.\n";
            return;
        }
        User* u = new User(n);
        users.insert(n, u);
        userTree.insert(n, u);
        userNetwork.addVertex(n);
        cout << "\n      Success: User '" << n << "' registered.\n";
    }
    void createDocument() {
        cout << "\n      --- Create New Document ---\n";
        string t, o;
        cout << "      Enter title: ";
        getline(cin, t);
        cout << "      Enter owner: ";
        getline(cin, o);
        if (users.get(o) == NULL) {
            cout << "\n      Error: Owner DNE.\n";
            return;
        }
        Document* d = new Document(nextDocId, t, o);
        documents.insert(nextDocId, d);
        cout << "\n      Success: Document '" << t << "' (ID " << nextDocId++ << ") created.\n";
    }
    void addTask() {
        cout << "\n      --- Add New Task ---\n";
        string d;
        int p;
        cout << "      Desc: ";
        getline(cin, d);
        cout << "      Priority: ";
        cin >> p;
        cin.ignore();
        taskManager.push(Task(d, p));
        cout << "\n      Success: Task added.\n";
    }
    void processTask() {
        cout << "\n      --- Process Next Task ---\n";
        if (taskManager.isEmpty()) {
            cout << "      Info: No tasks.\n";
            return;
        }
        Task t = taskManager.top();
        taskManager.pop();
        cout << "      Processing: '" << t.description << "' (Priority: " << t.priority << ")\n";
    }
    void findKthUser() {
        cout << "\n      --- Find K-th User ---\n";
        int k;
        cout << "      Enter k: ";
        cin >> k;
        cin.ignore();
        User* u = userTree.findKthSmallest(k);
        if(u != NULL && u->username != "") {
            cout << "\n      Result: The " << k << "-th user is: " << u->username << endl;
        }
    }
    void addConnection() {
        cout << "\n      --- Add User Connection ---\n";
        string u1, u2;
        int w;
        cout << "      Enter source user: ";
        getline(cin, u1);
        cout << "      Enter destination user: ";
        getline(cin, u2);
        cout << "      Enter connection cost: ";
        cin >> w;
        cin.ignore();
        userNetwork.addEdge(u1, u2, w);
        userNetwork.addEdge(u2, u1, w); // Make it undirected for MSTs
        cout << "\n      Success: Connection added.\n";
    }
    void runDijkstra() {
        cout << "\n      --- Run Dijkstra's Algorithm ---\n";
        string u;
        cout << "      Enter starting user: ";
        getline(cin, u);
        userNetwork.dijkstra(u);
    }
    void displayTitleScreen() {
        cout << "*************************************************\n";
        cout << "* *                                           * *\n";
        cout << "*     A Real-Time Collaborative Project Hub     *\n";
        cout << "* *                                           * *\n";
        cout << "*************************************************\n";
    }

public:
    ProjectHub() : nextDocId(1) {}
    ~ProjectHub() {
        SimpleVector<User*> allUsers = users.getAllItems();
        for(int i=0; i<allUsers.size(); ++i) {
            delete allUsers[i];
        }
    }
    void run() {
        clearScreen();
        displayTitleScreen();
        cout << "\nPress Enter to start...";
        cin.get();
        int choice;
        do {
            clearScreen();
            cout << "+----------------------------------------------------+\n";
            cout << "|         PROJECT MANAGEMENT HUB MAIN MENU           |\n";
            cout << "+----------------------------------------------------+\n";
            cout << "| 1. Register User         | --- GRAPH ANALYSIS ---  |\n";
            cout << "| 2. Create Document       | 8. Run Prim's MST       |\n";
            cout << "| 3. Add Connection        | 9. Run Kruskal's MST   |\n";
            cout << "| 4. Add Task              | 10. Run Dijkstra's      |\n";
            cout << "| 5. Process Next Task     |                         |\n";
            cout << "| 6. Show Users (Sorted)   |                         |\n";
            cout << "| 7. Find K-th User        |                         |\n";
            cout << "+----------------------------------------------------+\n";
            cout << "| 0. Exit                                            |\n";
            cout << "+----------------------------------------------------+\n";
            cout << "\nEnter your choice > ";
            
            cin >> choice;
            if(cin.fail()){
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                choice = -1;
            } else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            switch (choice) {
                case 1:
                    registerUser();
                    break;
                case 2:
                    createDocument();
                    break;
                case 3:
                    addConnection();
                    break;
                case 4:
                    addTask();
                    break;
                case 5:
                    processTask();
                    break;
                case 6:
                    cout << "\n      --- Users Sorted by Name ---\n";
                    userTree.displayInOrder();
                    break;
                case 7:
                    findKthUser();
                    break;
                case 8:
                    userNetwork.primsMST();
                    break;
                case 9:
                    userNetwork.kruskalMST();
                    break;
                case 10:
                    runDijkstra();
                    break;
                case 0:
                    cout << "\n      Exiting...\n";
                    break;
                default:
                    cout << "\n      Error: Invalid choice.\n";
            }
            if(choice != 0) {
                cout << "\nPress Enter to return...";
                cin.get();
            }
        } while (choice != 0);
    }
};

// =======================================================================================
// MAIN FUNCTION
// =======================================================================================
int main() {
    ProjectHub app;
    app.run();
    return 0;
}


