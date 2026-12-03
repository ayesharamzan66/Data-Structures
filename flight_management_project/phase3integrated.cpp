
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// FLIGHT STRUCTURE

struct flight
{
    int id, deptime, ticketprice, delaymin, duration, priority, arrtime;
    string source, destination, airline, status;
};

// MODULE 1 - BINARY SEARCH TREE

struct Node
{
    flight key;
    Node *left, *right, *p;

    Node(flight value)
    {
        key = value;
        left = right = p = nullptr;
    }
};

class BST
{
public:
    Node *root = nullptr;

    void insert(flight key)
    {
        Node *z = new Node(key);
        Node *y = nullptr;
        Node *x = root;

        while (x != nullptr)
        {
            y = x;

            if (z->key.id < x->key.id)
                x = x->left;
            else
                x = x->right;
        }

        z->p = y;

        if (y == nullptr)
            root = z;
        else if (z->key.id < y->key.id)
            y->left = z;
        else
            y->right = z;
    }

    Node *search(int key)
    {
        Node *x = root;

        while (x != nullptr && x->key.id != key)
        {
            if (key < x->key.id)
                x = x->left;
            else
                x = x->right;
        }

        return x;
    }

    Node *minimum(Node *x)
    {
        while (x->left != nullptr)
            x = x->left;

        return x;
    }

    void transplant(Node *u, Node *v)
    {
        if (u->p == nullptr)
            root = v;
        else if (u == u->p->left)
            u->p->left = v;
        else
            u->p->right = v;

        if (v != nullptr)
            v->p = u->p;
    }

    void deleteNode(int key)
    {
        Node *z = search(key);

        if (z == nullptr)
        {
            cout << "Key not found.\n";
            return;
        }

        if (z->left == nullptr)
            transplant(z, z->right);

        else if (z->right == nullptr)
            transplant(z, z->left);

        else
        {
            Node *y = minimum(z->right);

            if (y->p != z)
            {
                transplant(y, y->right);
                y->right = z->right;
                y->right->p = y;
            }

            transplant(z, y);
            y->left = z->left;

            if (y->left != nullptr)
                y->left->p = y;
        }

        delete z;
    }

    void display(Node *x)
    {
        if (x == nullptr)
            return;

        display(x->left);

        cout << "\nFlight ID: " << x->key.id
             << "\nSource: " << x->key.source
             << "\nDestination: " << x->key.destination
             << "\nAirline: " << x->key.airline
             << "\nDeparture: " << x->key.deptime
             << "\nDuration: " << x->key.duration
             << "\nTicket Price: " << x->key.ticketprice
             << "\nDelay: " << x->key.delaymin
             << "\nStatus: " << x->key.status << "\n";

        display(x->right);
    }

    void routesearch(Node *x, string source, string destination)
    {
        if (x == nullptr)
            return;

        routesearch(x->left, source, destination);

        if (x->key.source == source &&
            x->key.destination == destination)
        {

            cout << "\nFlight ID: " << x->key.id
                 << "\nFrom: " << x->key.source
                 << "\nTo: " << x->key.destination
                 << "\nAirline: " << x->key.airline
                 << "\nTicket Price: " << x->key.ticketprice << "\n";
        }

        routesearch(x->right, source, destination);
    }

    void savefromBST(Node *x, ofstream &file)
    {
        if (x == nullptr)
            return;

        savefromBST(x->left, file);

        file << x->key.id << ","
             << x->key.source << ","
             << x->key.destination << ","
             << x->key.airline << ","
             << x->key.deptime << ","
             << x->key.arrtime << ","
             << x->key.duration << ","
             << x->key.ticketprice << ","
             << x->key.delaymin << ","
             << x->key.status << endl;

        savefromBST(x->right, file);
    }

    void loadfromBST()
    {
        ifstream file("flights.txt");

        if (!file.is_open())
        {
            cout << "BST file not found\n";
            return;
        }

        flight f;

        while (file >> f.id)
        {
            file.ignore(10000, ',');

            getline(file, f.source, ',');
            getline(file, f.destination, ',');
            getline(file, f.airline, ',');

            file >> f.deptime;
            file.ignore();

            file >> f.arrtime;
            file.ignore();

            file >> f.duration;
            file.ignore();

            file >> f.ticketprice;
            file.ignore();

            file >> f.delaymin;
            file.ignore();

            getline(file, f.status);

            if (search(f.id) == nullptr)
                insert(f);
        }

        file.close();

        cout << "BST flights loaded!\n";
    }
};

// MODULE 2 - MAX HEAP

struct maxheap
{
    flight f[101];
    int count = 0;

    int searchflight(int id)
    {
        for (int i = 1; i <= count; i++)
        {
            if (f[i].id == id)
                return i;
        }

        return -1;
    }

    void calcpriority(flight &fl)
    {
        if (fl.status == "Emergency")
            fl.priority = 300 + fl.delaymin;

        else if (fl.status == "Delayed")
            fl.priority = 200 + fl.delaymin;

        else
            fl.priority = 100 + fl.delaymin;
    }

    bool highpriority(flight a, flight b)
    {
        if (a.priority != b.priority)
            return a.priority > b.priority;

        if (a.deptime != b.deptime)
            return a.deptime < b.deptime;

        return a.id < b.id;
    }

    void swapflight(int a, int b)
    {
        flight temp = f[a];
        f[a] = f[b];
        f[b] = temp;
    }

    void heapifyup(int child)
    {
        while (child > 1)
        {
            int parent = child / 2;

            if (highpriority(f[child], f[parent]))
            {
                swapflight(child, parent);
                child = parent;
            }
            else
                break;
        }
    }

    void heapifydown(int parent)
    {
        while (true)
        {
            int left = 2 * parent;
            int right = 2 * parent + 1;
            int largest = parent;

            if (left <= count &&
                highpriority(f[left], f[largest]))
                largest = left;

            if (right <= count &&
                highpriority(f[right], f[largest]))
                largest = right;

            if (largest == parent)
                break;

            swapflight(parent, largest);
            parent = largest;
        }
    }

    bool insertflight(flight newfl)
    {
        if (count == 100)
        {
            cout << "Heap is full\n";
            return false;
        }

        if (searchflight(newfl.id) != -1)
        {
            cout << "ID already exists in heap\n";
            return false;
        }

        calcpriority(newfl);

        count++;
        f[count] = newfl;

        heapifyup(count);

        cout << "Flight registered!\n";
        return true;
    }

    void removeFlight(int id)
    {
        int index = searchflight(id);

        if (index == -1)
            return;

        f[index] = f[count];
        count--;

        if (index <= count)
        {
            if (index > 1 &&
                highpriority(f[index], f[index / 2]))
                heapifyup(index);
            else
                heapifydown(index);
        }
    }

    int heapextract()
    {
        if (count == 0)
        {
            cout << "Heap is empty\n";
            return -1;
        }

        int clearedID = f[1].id;

        cout << "Flight " << clearedID
             << " cleared for takeoff\n";

        f[1] = f[count];
        count--;

        if (count > 0)
            heapifydown(1);

        return clearedID;
    }

    int calcarrival(int deptime, int duration, int delaymin)
    {
        int dep = (deptime / 100) * 60 + (deptime % 100);
        int dur = (duration / 100) * 60 + (duration % 100);

        int arr = dep + dur + delaymin;

        return ((arr / 60) % 24) * 100 + (arr % 60);
    }

    void savefromHeap()
    {
        ofstream file("priority_flights.txt");

        if (!file.is_open())
        {
            cout << "File cannot open\n";
            return;
        }

        for (int i = 1; i <= count; i++)
        {
            file << f[i].id << ","
                 << f[i].source << ","
                 << f[i].destination << ","
                 << f[i].airline << ","
                 << f[i].deptime << ","
                 << f[i].duration << ","
                 << f[i].ticketprice << ","
                 << f[i].status << ","
                 << f[i].delaymin << ","
                 << f[i].priority << endl;
        }

        file.close();

        cout << "Heap flights saved\n";
    }

    void loadfromHeap()
    {
        ifstream file("priority_flights.txt");

        if (!file.is_open())
        {
            cout << "Heap file not found\n";
            return;
        }

        flight fl;

        while (file >> fl.id)
        {
            file.ignore(10000, ',');

            getline(file, fl.source, ',');
            getline(file, fl.destination, ',');
            getline(file, fl.airline, ',');

            file >> fl.deptime;
            file.ignore();

            file >> fl.duration;
            file.ignore();

            file >> fl.ticketprice;
            file.ignore();

            getline(file, fl.status, ',');

            file >> fl.delaymin;
            file.ignore();

            file >> fl.priority;

            if (count < 100 && searchflight(fl.id) == -1)
            {
                calcpriority(fl);

                count++;
                f[count] = fl;

                heapifyup(count);
            }
        }

        file.close();

        cout << "Heap flights loaded!\n";
    }

    void printFlight(flight fl)
    {
        cout << "\nFlight ID: " << fl.id
             << "\nFrom: " << fl.source
             << "\nTo: " << fl.destination
             << "\nAirline: " << fl.airline
             << "\nDeparture: " << fl.deptime
             << "\nArrival: "
             << calcarrival(fl.deptime, fl.duration, fl.delaymin)
             << "\nStatus: " << fl.status
             << "\nPriority: " << fl.priority << "\n";
    }
};

// MODULE 3 - GRAPH
// ADJACENCY LIST

struct Edge
{
    int destination;
    int flightID;
    Edge *next;

    Edge(int d, int id)
    {
        destination = d;
        flightID = id;
        next = nullptr;
    }
};

class Graph
{
public:
    string airport[100];
    Edge *head[100];
    int V;

    Graph()
    {
        V = 0;

        for (int i = 0; i < 100; i++)
            head[i] = nullptr;
    }

    // Remove old graph connections
    void clearGraph()
    {
        for (int i = 0; i < V; i++)
        {
            Edge *current = head[i];

            while (current != nullptr)
            {
                Edge *temp = current;
                current = current->next;

                delete temp;
            }

            head[i] = nullptr;
        }

        V = 0;
    }

    // Find airport index
    int getIndex(string name)
    {
        for (int i = 0; i < V; i++)
        {
            if (airport[i] == name)
                return i;
        }

        return -1;
    }

    // Add a new airport
    int addAirport(string name)
    {
        int index = getIndex(name);

        if (index != -1)
            return index;

        if (V == 100)
        {
            cout << "Airport limit reached\n";
            return -1;
        }

        airport[V] = name;
        head[V] = nullptr;

        V++;

        return V - 1;
    }

    // Add edge in ascending Flight ID order
    void addEdge(int source, int destination, int id)
    {
        Edge *newEdge = new Edge(destination, id);

        if (head[source] == nullptr ||
            id < head[source]->flightID)
        {

            newEdge->next = head[source];
            head[source] = newEdge;

            return;
        }

        Edge *current = head[source];

        while (current->next != nullptr &&
               current->next->flightID < id)
        {

            current = current->next;
        }

        newEdge->next = current->next;
        current->next = newEdge;
    }

    // Build graph using heap flights
    void buildGraph(BST &tree, maxheap &h)
    {
        clearGraph();

        cout << "\nBuilding airport network...\n";

        for (int i = 1; i <= h.count; i++)
        {
            int id = h.f[i].id;

            Node *found = tree.search(id);

            if (found == nullptr)
            {
                cout << "Flight " << id
                     << " skipped: not found in BST\n";
                continue;
            }

            int source = addAirport(found->key.source);
            int destination = addAirport(found->key.destination);

            if (source != -1 && destination != -1)
                addEdge(source, destination, id);
        }

        cout << "Graph built successfully!\n";
    }

    // Display graph
    void displayGraph(BST &tree)
    {
        if (V == 0)
        {
            cout << "Network is empty\n";
            return;
        }

        cout << "\n== AIRPORT NETWORK ==\n";

        for (int i = 0; i < V; i++)
        {
            cout << "\n"
                 << airport[i] << " : ";

            Edge *current = head[i];

            if (current == nullptr)
                cout << "No outgoing flights";

            while (current != nullptr)
            {
                Node *fl = tree.search(current->flightID);

                if (fl != nullptr)
                {
                    cout << "(Flight " << current->flightID
                         << " -> "
                         << airport[current->destination]
                         << ") ";
                }

                current = current->next;
            }

            cout << endl;
        }
    }

    // BFS - Reachable Airports
    void reachableAirports(string sourceName)
    {
        int source = getIndex(sourceName);

        if (source == -1)
        {
            cout << "Airport not found\n";
            return;
        }

        bool visited[100] = {false};
        int queue[100];

        int front = 0;
        int rear = 0;

        visited[source] = true;
        queue[rear++] = source;

        cout << "\nReachable airports from "
             << sourceName << ":\n";

        while (front < rear)
        {
            int currentAirport = queue[front++];

            Edge *edge = head[currentAirport];

            while (edge != nullptr)
            {
                int nextAirport = edge->destination;

                if (!visited[nextAirport])
                {
                    visited[nextAirport] = true;

                    queue[rear++] = nextAirport;

                    cout << airport[nextAirport] << endl;
                }

                edge = edge->next;
            }
        }

        cout << "BFS completed\n";
    }

    // BFS - Fewest Leg Route
    void fewestLegRoute(string sourceName,
                        string destinationName,
                        BST &tree)
    {

        int source = getIndex(sourceName);
        int destination = getIndex(destinationName);

        if (source == -1 || destination == -1)
        {
            cout << "Airport not found\n";
            return;
        }

        bool visited[100] = {false};

        int parent[100];
        int d[100];
        int parentFlight[100];

        for (int i = 0; i < V; i++)
        {
            parent[i] = -1;
            d[i] = -1;
            parentFlight[i] = -1;
        }

        int queue[100];

        int front = 0;
        int rear = 0;

        visited[source] = true;
        d[source] = 0;

        queue[rear++] = source;

        while (front < rear)
        {
            int currentAirport = queue[front++];

            Edge *edge = head[currentAirport];

            while (edge != nullptr)
            {
                int nextAirport = edge->destination;

                if (!visited[nextAirport])
                {
                    visited[nextAirport] = true;

                    parent[nextAirport] = currentAirport;

                    d[nextAirport] = d[currentAirport] + 1;

                    parentFlight[nextAirport] = edge->flightID;

                    queue[rear++] = nextAirport;
                }

                edge = edge->next;
            }
        }

        if (d[destination] == -1)
        {
            cout << "No route available\n";
            return;
        }

        // Reconstruct route without recursion
        int pathAirports[100];
        int pathFlights[100];

        int n = 0;
        int current = destination;

        pathAirports[n++] = current;

        while (current != source)
        {
            pathFlights[n - 1] = parentFlight[current];

            current = parent[current];

            pathAirports[n++] = current;
        }

        int totalFare = 0;

        cout << "\n= FEWEST LEG ROUTE =\n";

        for (int i = n - 1; i >= 0; i--)
        {
            cout << airport[pathAirports[i]];

            if (i > 0)
            {
                int id = pathFlights[i - 1];

                cout << " Flight " << id << "-> ";

                Node *fl = tree.search(id);

                if (fl != nullptr)
                    totalFare += fl->key.ticketprice;
            }
        }

        cout << "\nFlight IDs: ";

        for (int i = n - 2; i >= 0; i--)
            cout << pathFlights[i] << " ";

        cout << "\nNumber of legs: " << d[destination];

        cout << "\nTotal fare: PKR " << totalFare << endl;
    }

    // Print a route
    void printRoute(int pathAirports[],
                    int pathFlights[],
                    int legs,
                    int fare)
    {

        for (int i = 0; i <= legs; i++)
        {
            cout << airport[pathAirports[i]];

            if (i < legs)
                cout << " Flight "
                     << pathFlights[i] << "-> ";
        }

        cout << "\nFlight IDs: ";

        for (int i = 0; i < legs; i++)
            cout << pathFlights[i] << " ";

        cout << "\nLegs: " << legs;
        cout << "\nFare: PKR " << fare << "\n\n";
    }

    // DFS with backtracking
    void dfsVisit(int current,
                  int destination,
                  int legs,
                  int fare,
                  int pathAirports[],
                  int pathFlights[],
                  bool visited[],
                  BST &tree,
                  int &routeCount,
                  int &bestFare,
                  int bestFlights[],
                  int bestAirports[],
                  int &bestLegs)
    {

        // Stop at destination
        if (current == destination)
        {
            routeCount++;

            cout << "\nRoute " << routeCount << ":\n";

            printRoute(pathAirports, pathFlights, legs, fare);

            // Store lowest fare route
            if (fare < bestFare)
            {
                bestFare = fare;
                bestLegs = legs;

                for (int i = 0; i < legs; i++)
                    bestFlights[i] = pathFlights[i];

                for (int i = 0; i <= legs; i++)
                    bestAirports[i] = pathAirports[i];
            }

            return;
        }

        // Maximum four legs
        if (legs == 4)
            return;

        Edge *edge = head[current];

        while (edge != nullptr)
        {
            int nextAirport = edge->destination;

            // Do not repeat an airport
            if (!visited[nextAirport])
            {
                Node *fl = tree.search(edge->flightID);

                if (fl != nullptr)
                {
                    visited[nextAirport] = true;

                    pathAirports[legs + 1] = nextAirport;
                    pathFlights[legs] = edge->flightID;

                    dfsVisit(nextAirport,
                             destination,
                             legs + 1,
                             fare + fl->key.ticketprice,
                             pathAirports,
                             pathFlights,
                             visited,
                             tree,
                             routeCount,
                             bestFare,
                             bestFlights,
                             bestAirports,
                             bestLegs);

                    // Backtracking
                    visited[nextAirport] = false;
                }
            }

            edge = edge->next;
        }
    }

    // All Routes - DFS
    void allRoutes(string sourceName,
                   string destinationName,
                   BST &tree)
    {

        int source = getIndex(sourceName);
        int destination = getIndex(destinationName);

        if (source == -1 || destination == -1)
        {
            cout << "Airport not found\n";
            return;
        }

        bool visited[100] = {false};

        int pathAirports[5];
        int pathFlights[4];

        int bestAirports[5];
        int bestFlights[4];

        int routeCount = 0;
        int bestFare = 999999999;
        int bestLegs = 0;

        visited[source] = true;
        pathAirports[0] = source;

        cout << "\n= ALL ROUTES (DFS) =\n";

        dfsVisit(source,
                 destination,
                 0,
                 0,
                 pathAirports,
                 pathFlights,
                 visited,
                 tree,
                 routeCount,
                 bestFare,
                 bestFlights,
                 bestAirports,
                 bestLegs);

        if (routeCount == 0)
        {
            cout << "No route available\n";
            return;
        }

        cout << "\n= LOWEST FARE ROUTE =\n";

        for (int i = 0; i <= bestLegs; i++)
        {
            cout << airport[bestAirports[i]];

            if (i < bestLegs)
                cout << " Flight "
                     << bestFlights[i] << "-> ";
        }

        cout << "\nFlight IDs: ";

        for (int i = 0; i < bestLegs; i++)
            cout << bestFlights[i] << " ";

        cout << "\nLegs: " << bestLegs;
        cout << "\nLowest fare: PKR " << bestFare << endl;
    }

    ~Graph()
    {
        clearGraph();
    }
};

// SAVE BOTH FILES

void saveAll(BST &tree, maxheap &h)
{
    ofstream file("flights.txt");

    if (!file.is_open())
    {
        cout << "BST file cannot open\n";
        return;
    }

    tree.savefromBST(tree.root, file);

    file.close();

    h.savefromHeap();

    cout << "All data saved successfully\n";
}

// MAIN FUNCTION

int main()
{

    BST tree;
    maxheap h;
    Graph g;

    // Startup
    tree.loadfromBST();
    h.loadfromHeap();

    // Build graph from heap
    g.buildGraph(tree, h);

    int choice;

    do
    {
        cout << "\n= FLIGHT MANAGEMENT SYSTEM =\n";

        cout << "\n== PHASE 1: BST ==\n";
        cout << "1. Add New Flight\n";
        cout << "2. Search Flight by ID\n";
        cout << "3. Delete Flight by ID\n";
        cout << "4. Display All Flights\n";
        cout << "5. Calculate Arrival Time\n";
        cout << "6. Route Search\n";
        cout << "7. Save Flights to File\n";

        cout << "\n== PHASE 2: MAX HEAP ==\n";
        cout << "8. Register New Flight\n";
        cout << "9. View Next Flight\n";
        cout << "10. Clear Flight for Takeoff\n";
        cout << "11. Declare Emergency\n";
        cout << "12. Report Delay on Flight\n";
        cout << "13. Display Departure Board\n";

        cout << "\n== PHASE 3: GRAPH ==\n";
        cout << "14. Display Network Graph\n";
        cout << "15. Reachable Airports (BFS)\n";
        cout << "16. Fewest-Leg Route (BFS)\n";
        cout << "17. All Routes (DFS)\n";

        cout << "\n18. Cancel Flight\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        // OPTION 1 - ADD NEW FLIGHT TO BST

        if (choice == 1)
        {
            flight fl;

            cout << "Enter flight ID: ";
            cin >> fl.id;

            if (tree.search(fl.id) != nullptr)
            {
                cout << "Duplicate ID!\n";
            }
            else
            {
                cin.ignore(10000, '\n');

                cout << "Enter source: ";
                getline(cin, fl.source);

                cout << "Enter destination: ";
                getline(cin, fl.destination);

                cout << "Enter airline: ";
                getline(cin, fl.airline);

                cout << "Enter departure time: ";
                cin >> fl.deptime;

                cout << "Enter duration: ";
                cin >> fl.duration;

                cout << "Enter ticket price: ";
                cin >> fl.ticketprice;

                fl.delaymin = 0;
                fl.arrtime = 0;
                fl.priority = 0;
                fl.status = "Scheduled";

                tree.insert(fl);

                cout << "Flight inserted in BST\n";
            }
        }

        // OPTION 2 - SEARCH

        else if (choice == 2)
        {
            int key;

            cout << "Enter flight ID: ";
            cin >> key;

            if (tree.search(key) != nullptr)
                cout << "Flight found\n";
            else
                cout << "Flight not found\n";
        }

        // OPTION 3 - DELETE FROM ALL STRUCTURES
        else if (choice == 3)
        {
            int key;

            cout << "Enter flight ID to delete: ";
            cin >> key;

            if (tree.search(key) != nullptr)
            {
                h.removeFlight(key);

                tree.deleteNode(key);

                g.buildGraph(tree, h);

                cout << "Deleted from BST, heap and graph\n";
            }
            else
            {
                cout << "Flight not found\n";
            }
        }

        // OPTION 4 - DISPLAY BST

        else if (choice == 4)
        {
            if (tree.root == nullptr)
                cout << "No flights in database\n";
            else
                tree.display(tree.root);
        }

        // OPTION 5 - ARRIVAL TIME

        else if (choice == 5)
        {
            int key;

            cout << "Enter flight ID: ";
            cin >> key;

            Node *found = tree.search(key);

            if (found == nullptr)
            {
                cout << "Flight not found\n";
            }
            else
            {
                found->key.arrtime =
                    h.calcarrival(found->key.deptime,
                                  found->key.duration,
                                  found->key.delaymin);

                cout << "Arrival time: "
                     << found->key.arrtime << endl;
            }
        }

        // OPTION 6 - BST ROUTE SEARCH

        else if (choice == 6)
        {
            string src, dst;

            cin.ignore(10000, '\n');

            cout << "From: ";
            getline(cin, src);

            cout << "To: ";
            getline(cin, dst);

            tree.routesearch(tree.root, src, dst);
        }

        // OPTION 7 - SAVE FILES

        else if (choice == 7)
        {
            saveAll(tree, h);
        }

        // OPTION 8 - REGISTER FLIGHT

        else if (choice == 8)
        {
            int id;

            cout << "Enter flight ID: ";
            cin >> id;

            if (tree.search(id) == nullptr)
            {
                cout << "Flight does not exist in BST\n";
            }
            else if (h.searchflight(id) != -1)
            {
                cout << "Flight already registered in heap\n";
            }
            else
            {
                flight fl = tree.search(id)->key;

                if (h.insertflight(fl))
                    g.buildGraph(tree, h);
            }
        }

        // OPTION 9 - VIEW NEXT FLIGHT

        else if (choice == 9)
        {
            if (h.count == 0)
                cout << "No waiting flight\n";
            else
                h.printFlight(h.f[1]);
        }

        // OPTION 10 - CLEAR FLIGHT

        else if (choice == 10)
        {
            int id;
            cout << "Enter flight ID to clear: ";
            cin >> id;

            if (h.searchflight(id) == -1)
            {
                cout << "Flight not registered in heap" << endl;
            }
            else
            {
                h.removeFlight(id);
                g.buildGraph(tree, h);
                cout << "Flight cleared from heap and graph. BST record retained." << endl;
            }
        }

        // OPTION 11 - DECLARE EMERGENCY

        else if (choice == 11)
        {
            int id;

            cout << "Enter flight ID: ";
            cin >> id;

            int index = h.searchflight(id);

            if (index == -1)
            {
                cout << "Flight not found in heap\n";
            }
            else
            {
                h.f[index].status = "Emergency";

                h.calcpriority(h.f[index]);
                h.heapifyup(index);

                Node *found = tree.search(id);

                if (found != nullptr)
                    found->key.status = "Emergency";

                cout << "Emergency declared\n";
            }
        }

        // OPTION 12 - REPORT DELAY

        else if (choice == 12)
        {
            int id, delay;

            cout << "Enter flight ID: ";
            cin >> id;

            int index = h.searchflight(id);

            if (index == -1)
            {
                cout << "Flight not found in heap\n";
            }
            else
            {
                cout << "Enter delay in minutes: ";
                cin >> delay;

                h.f[index].delaymin += delay;

                if (h.f[index].status != "Emergency")
                    h.f[index].status = "Delayed";

                h.calcpriority(h.f[index]);
                h.heapifyup(index);

                Node *found = tree.search(id);

                if (found != nullptr)
                {
                    found->key.delaymin = h.f[index].delaymin;
                    found->key.status = h.f[index].status;
                }

                cout << "Delay updated\n";
            }
        }

        // OPTION 13 - DEPARTURE BOARD

        else if (choice == 13)
        {
            if (h.count == 0)
            {
                cout << "no flights" << endl;
            }
            else
            {
                maxheap temp = h;
                while (temp.count > 0)
                {
                    flight fl = temp.f[1];
                    cout << "\nflight id " << fl.id
                         << "\nfrom :" << fl.source << " to :" << fl.destination
                         << "\nairline " << fl.airline
                         << "\ndeparture " << fl.deptime
                         << "\narrival time " << temp.calcarrival(fl.deptime, fl.duration, fl.delaymin)
                         << "\nstatus " << fl.status
                         << "\npriority " << fl.priority << endl;
                    temp.f[1] = temp.f[temp.count];
                    temp.count--;
                    if (temp.count > 0)
                        temp.heapifydown(1);
                }
            }
        }

        // OPTION 14 - DISPLAY GRAPH

        else if (choice == 14)
        {
            g.displayGraph(tree);
        }

        // OPTION 15 - REACHABLE AIRPORTS BFS

        else if (choice == 15)
        {
            string source;

            cin.ignore(10000, '\n');

            cout << "Enter source airport: ";
            getline(cin, source);

            g.reachableAirports(source);
        }

        // OPTION 16 - FEWEST LEG ROUTE BFS

        else if (choice == 16)
        {
            string source, destination;

            cin.ignore(10000, '\n');

            cout << "Enter source airport: ";
            getline(cin, source);

            cout << "Enter destination airport: ";
            getline(cin, destination);

            g.fewestLegRoute(source, destination, tree);
        }

        // OPTION 17 - ALL ROUTES DFS

        else if (choice == 17)
        {
            string source, destination;

            cin.ignore(10000, '\n');

            cout << "Enter source airport: ";
            getline(cin, source);

            cout << "Enter destination airport: ";
            getline(cin, destination);

            g.allRoutes(source, destination, tree);
        }

        // OPTION 18 - CANCEL FLIGHT

        else if (choice == 18)
        {
            int id;

            cout << "Enter flight ID to cancel: ";
            cin >> id;

            if (tree.search(id) == nullptr)
            {
                cout << "Flight not found\n";
            }
            else
            {
                h.removeFlight(id);

                tree.deleteNode(id);

                g.buildGraph(tree, h);

                cout << "Flight cancelled and removed from all structures\n";
            }
        }

        // EXIT

        else if (choice == 0)
        {
            cout << "Exiting...\n";
        }

        else
        {
            cout << "Invalid choice\n";
        }

    } while (choice != 0);

    return 0;
}
