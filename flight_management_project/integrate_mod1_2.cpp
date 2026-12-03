#include <iostream>
#include <fstream>
using namespace std;

struct flight {
    int id, deptime, ticketprice, delaymin, duration, priority, arrtime;
    string source, destination, airline, status;
};

struct Node { // MODULE 1 -BST
    flight key;
    Node *left, *right, *p;
    Node(flight value) {
        key = value;
        left = right = p = nullptr;
    }
};

class BST {
public:
    Node *root = nullptr;

    void insert(flight key) {
        Node *z = new Node(key), *y = nullptr, *x = root;
        while (x != nullptr) {
         y = x;
         x = (z->key.id < x->key.id) ? x->left : x->right;
        }
        z->p = y;
        if (y == nullptr) root = z;
        else if (z->key.id < y->key.id) y->left = z;
        else y->right = z;
    }

    Node* search(int key) {
        Node *x = root;
        while (x != nullptr && x->key.id != key)
         x = (key < x->key.id) ? x->left : x->right;
        return x;
    }

    Node* minimum(Node *x) {
        while (x->left != nullptr) x = x->left;
        return x;
    }

    void transplant(Node *u, Node *v) {
        if (u->p == nullptr) root = v;
        else if (u == u->p->left) u->p->left = v;
        else u->p->right = v;
        if (v != nullptr) v->p = u->p;
    }

    void deleteNode(int key) {
        Node *z = search(key);
        if (z == nullptr) { cout << "Key not found.\n"; return; }
        if (z->left == nullptr) transplant(z, z->right);
        else if (z->right == nullptr) transplant(z, z->left);
        else {
            Node *y = minimum(z->right);
            if (y->p != z) {
                transplant(y, y->right);
                y->right = z->right;
                y->right->p = y;
            }
            transplant(z, y);
            y->left = z->left;
            if (y->left != nullptr) y->left->p = y;
        }
        delete z;
    }
    void display(Node *x) {
        if (x == nullptr) return;
        display(x->left);
        cout << "\nFlight id " << x->key.id << "\nsource " << x->key.source
        << "\ndestination " << x->key.destination << "\nairline " << x->key.airline
          << "\ndeparture time " << x->key.deptime << "\nduration " << x->key.duration
          << "\nticket price " << x->key.ticketprice << "\ndelay " << x->key.delaymin
          << "\nstatus " << x->key.status << "\n";
        display(x->right);
    }

    void routesearch(Node *x, string source, string destination) {
        if (x == nullptr) return;
        routesearch(x->left, source, destination);
        if (x->key.source == source && x->key.destination == destination) {
            cout << "\nflight id " << x->key.id << "\nfrom " << x->key.source
          << "\nto " << x->key.destination << "\nairline " << x->key.airline
             << "\nticket price " << x->key.ticketprice << "\n";
        }
        routesearch(x->right, source, destination);
    }

    void savefromBST(Node *x, ofstream &file) {
        if (x == nullptr) return;
        savefromBST(x->left, file);
        file << x->key.id << "," << x->key.source << "," << x->key.destination << ","
         << x->key.airline << "," << x->key.deptime << "," << x->key.arrtime << ","
          << x->key.duration << "," << x->key.ticketprice << "," << x->key.delaymin << ","
          << x->key.status << endl;
        savefromBST(x->right, file);
    }

    void loadfromBST() {
        ifstream file("flights.txt");
        if (!file.is_open()) { cout << "file not found\n"; return; } // return stop it here dont go deep in code
        flight f; // empty f that we will fill using info from the file
        while (file >> f.id) { //read flight ids from the file
            file.ignore();
            getline(file, f.source, ','); //read character until it encounters a comma
            getline(file, f.destination, ',');
            getline(file, f.airline, ',');
            file >> f.deptime; file.ignore(); //reads the number and skip the comma aftre it
            file >> f.arrtime; file.ignore();
            file >> f.duration; file.ignore();
            file >> f.ticketprice; file.ignore();
            file >> f.delaymin; file.ignore();
            getline(file, f.status);
            if (search(f.id) == nullptr) insert(f); // flights in f and insert in bst
        }
        file.close();
        cout << "flights loaded!\n";
    }
};

struct maxheap { // module 2 Heap
    flight f[101]; 
    int count = 0;

    int searchflight(int id) {
    for (int i = 1; i <= count; i++) { // <= count taake aakhri element bhi check ho
        if (f[i].id == id)
            return i;
    }
    return -1;
}
    void calcpriority(flight &fl) {
        if (fl.status == "Emergency") fl.priority = 300 + fl.delaymin;
     else if (fl.status == "Delayed") fl.priority = 200 + fl.delaymin;
      else fl.priority = 100 + fl.delaymin;  }

    bool highpriority(flight a, flight b) {
      if (a.priority != b.priority) return a.priority > b.priority; //highest score first
     if (a.deptime != b.deptime) return a.deptime < b.deptime; //earliest departure first
       return a.id < b.id; //smaller ids first
}
  void swapflight(int a, int b)
    {
        flight temp = f[a];
        f[a] = f[b];
        f[b] = temp;
    }

   void heapifyup(int child) {
      while (child > 1) {
        int parent = child / 2;
      if (highpriority(f[child], f[parent])) {
        swap(f[child], f[parent]);
          child = parent;
        } else break;   }   }

    void heapifydown(int parent) {
      while (true) {
      int left = 2 * parent, right = 2 * parent + 1, largest = parent;
         if (left <= count && highpriority(f[left], f[largest])) largest = left;
       if (right <= count && highpriority(f[right], f[largest])) largest = right;
         if (largest == parent) break;
      swap(f[parent], f[largest]);
     parent = largest;   }   }

    bool insertflight(flight newfl) {
       if (count == 100) { cout << "heap is full\n"; return false; }
       if (searchflight(newfl.id) != -1) { cout << "id already exist\n"; return false; }
     calcpriority(newfl); count++;
       f[count] = newfl;
      heapifyup(count);
      cout << "flights registered!\n";
       return true;  }

    void removemax() {
      if (count == 0) { cout << "heap is empty\n"; return; }
      cout << "flight " << f[1].id << " cleared for takeoff\n";
       f[1] = f[count]; count--;
       if (count > 0) heapifydown(1);
    }

    int calcarrival(int deptime, int duration, int delaymin) {
        int dep = (deptime / 100) * 60 + (deptime % 100);
       int dur = (duration / 100) * 60 + (duration % 100);
       int arr = dep + dur + delaymin;
       return ((arr / 60) % 24) * 100 + (arr % 60);
    }

    void savefromHeap() {
        ofstream file("priority_flights.txt");
        if (!file.is_open()) { cout << "file cant open\n"; return; }
        for (int i = 1; i <= count; i++) { // <= count taake aakhri flight bhi save ho
           file << f[i].id << "," << f[i].source << "," << f[i].destination << ","
             << f[i].airline << "," << f[i].deptime << "," << f[i].duration << ","
              << f[i].ticketprice << "," << f[i].status << "," << f[i].delaymin << ","
             << f[i].priority << endl;
        }
        file.close();
        cout << "flights saved\n";   }

    void loadfromHeap() {
        ifstream file("priority_flights.txt");
        if (!file.is_open()) { cout << "file not found\n"; return; } // return stop it here dont go deep in code
        flight heap; // empty f that we will fill using info from the file
        while (file >> heap.id) { //read flight ids from the file
            file.ignore();
            getline(file, heap.source, ','); //read character until it encounters a comma
            getline(file, heap.destination, ',');
           getline(file, heap.airline, ',');
           file >> heap.deptime; file.ignore(); //reads the number and skip the comma aftre it
           file >> heap.duration; file.ignore();
           file >> heap.ticketprice; file.ignore();
         getline(file, heap.status, ',');
            file >> heap.delaymin; file.ignore();
            file >> heap.priority;
            if (count < 99 && searchflight(heap.id) == -1) {
                calcpriority(heap); count++;
                f[count] = heap;
                heapifyup(count);  }}
        file.close();
        cout << "flights loaded!\n";
    }
    void printFlight(flight fl) {
        cout << "\nflight id " << fl.id << "\nfrom :" << fl.source << " to :" << fl.destination
        << "\nairline " << fl.airline << "\ndeparture " << fl.deptime
          << "\narrival time " << calcarrival(fl.deptime, fl.duration, fl.delaymin)
        << "\nstatus " << fl.status << "\npriority " << fl.priority << "\n";
    }
  };

int main() {
    BST tree;
    maxheap h;
    tree.loadfromBST();
    h.loadfromHeap();

    int choice;
    do {
        cout << "\nFlight managment system\n"
          << "1. Add New Flight\n2. Search Flight by ID\n3. Delete Flight by ID\n"
       << "4. Display All Flights\n5. Calculate arrival time\n6. Route search\n7. Save Flights to File\n"
         << "\n== Priority runway command ==\n"
         << "8. register new flight\n9. view next flight\n10. clear flight for takeoff\n"
          << "11. declare emergency\n12. report delay on flight\n13. display departure board\n0. exit\n"
         << "enter ur choice ";
        cin >> choice;

        if (choice == 1) {
            flight f;
            cout << "enter flight id ";
            cin >> f.id;
            if (tree.search(f.id) != nullptr) {
                cout << "duplicate id!\n";
            } else {
                cin.ignore();
                cout << "enter source "; getline(cin, f.source);
              cout << "enter destination "; getline(cin, f.destination);
              cout << "enter airline "; getline(cin, f.airline);
              cout << "enter departure time (0-12, 630)"; cin >> f.deptime;
                cout << "enter duration (630)"; cin >> f.duration;
               cout << "enter ticket price "; cin >> f.ticketprice;
               f.delaymin = f.arrtime = 0;
                f.status = "Scheduled";
                tree.insert(f);
             cout << "inserted\n";
            }        }
        else if (choice == 2) {
            int key; cout << "enter flight ID to search: "; cin >> key;
        if(tree.search(key) != nullptr){
            cout<<"found\n";    }
            else cout<<"not found\n";
        }
        else if (choice == 3) {
            int key; cout << "enter flight ID to delete: "; cin >> key;
           if (tree.search(key) != nullptr) { tree.deleteNode(key); cout << "deleted successfully\n"; }
            else cout << "not found\n";
        }
        else if (choice == 4) {
            if (tree.root == nullptr) cout << "no flight in data base\n";
           else tree.display(tree.root);
        }
      else if (choice == 5) {
      int key; cout << "enter flight ID: "; cin >> key;
        if (!tree.search(key)) cout << "flight not found!\n";
        else if (tree.search(key)->key.status == "Cancelled" || tree.search(key)->key.status == "cancelled") cout << "status: cancelled\n";
         else {
             tree.search(key)->key.arrtime = h.calcarrival(tree.search(key)->key.deptime, tree.search(key)->key.duration, tree.search(key)->key.delaymin);
              cout << "arrival time  " << tree.search(key)->key.arrtime << "\n";
            }
             }
        else if (choice == 6) {
            string src, dst; cin.ignore();
           cout << "from "; getline(cin, src);
          cout << "to "; getline(cin, dst);
           tree.routesearch(tree.root, src, dst);
           }
        else if (choice == 7) {
            ofstream file("flights.txt");
           if (!file.is_open()) cout << "file not opening\n";
          else { tree.savefromBST(tree.root, file); file.close(); cout << "flights saved\n"; }
            h.savefromHeap();
             }
        else if (choice == 8)
        {   flight f;
          cout << "enter flight id ";
           cin >> f.id;
           if (h.searchflight(f.id) != -1) { cout << "duplicate id!\n";              
          } else if(tree.search(f.id)!=nullptr){ f=tree.search(f.id)->key;  h.insertflight(f);} 
          else {
            cin.ignore();
           cout << "enter source "; getline(cin, f.source);
           cout << "enter destination "; getline(cin, f.destination);
             cout << "enter airline "; getline(cin, f.airline);
           cout << "enter departure time (0-12, 630)"; cin >> f.deptime;
         cout << "enter duration (630)"; cin >> f.duration;
           cout << "enter ticket price "; cin >> f.ticketprice;
           f.delaymin = f.arrtime = 0;  f.status = "Scheduled";
              tree.insert(f);    h.insertflight(f);
            }        }
        else if (choice == 9) {
            if (h.count == 0) cout << "no waiting flight!\n";
           else h.printFlight(h.f[1]);
                  }
        else if (choice == 10) {
            h.removemax();
        }      
        else if (choice == 11) {
            int id; cout << "enter flight id "; cin >> id;
          int find = h.searchflight(id);
           if (find == -1) cout << "flight not found\n";
           else {
                h.f[find].status = "Emergency";
               h.calcpriority(h.f[find]);
               h.heapifyup(find);
                // Node* node = tree.search(id); // bst mein bhi status sync
                // if (node) node->key.status = "Emergency";
                // cout << "emergency declared\n";
              }   }
        else if (choice == 12) {
            int id, delay; cout << "enter flight id "; cin >> id;
           int find = h.searchflight(id);
           if (find == -1) cout << "flight not found\n";
            else {
                cout << "enter delay in minutes "; cin >> delay;
                h.f[find].delaymin += delay;
               if (h.f[find].status != "Emergency") h.f[find].status = "Delayed";
                h.calcpriority(h.f[find]);
               h.heapifyup(find);
                // Node* node = tree.search(id); // bst mein bhi delay & status sync
                // if (node) {
                //     node->key.delaymin = h.f[find].delaymin;
                //     node->key.status = h.f[find].status;
                // }
               cout << "delay updated\n";
            } }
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
        else if (choice == 0) cout << "exiting....\n";
        else cout << "Invalid choice\n";
    } while (choice != 0);

    return 0;
}