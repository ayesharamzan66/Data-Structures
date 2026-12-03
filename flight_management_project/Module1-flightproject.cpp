#include <iostream>
#include <fstream>
using namespace std;

struct flight
{
    int id, deptime, arrtime, ticketprice, delaymin, duration;
    string source, destination, airline, status;
};
struct Node
{
    flight key;
    Node *left;
    Node *right;
    Node *p;

    Node(flight value)
    {
        key = value;
        left = nullptr;
        right = nullptr;
        p = nullptr;
    }
};

class BST
{
public:
    Node *root;

    BST()
    {
        root = nullptr;
    }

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
        {
            x = x->left;
        }

        return x;
    }

    void display(Node *x)
    {
        if (x != nullptr)
        {
            display(x->left);
            cout << "Flight id  " << x->key.id << endl;
            cout << "source " << x->key.source << endl;
            cout << "destination " << x->key.destination << endl;
            cout << "airline " << x->key.airline << endl;
            cout << "departure time " << x->key.deptime << endl;
            cout << "duration " << x->key.duration << endl;
            cout << "ticket price " << x->key.ticketprice << endl;
            cout << "delay " << x->key.delaymin << endl;
            cout << "status " << x->key.status << endl;
            cout << "\n";
            display(x->right);
        }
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

        // CASE 1: z has no left child
        if (z->left == nullptr)
        {
            transplant(z, z->right);
        }

        // CASE 2: z has no right child
        else if (z->right == nullptr)
        {
            transplant(z, z->left);
        }

        // CASE 3 and CASE 4: z has both children
        else
        {
            Node *y = minimum(z->right);

            // CASE 3: Successor is z's direct right child
            if (y->p == z)
            {
                transplant(z, y);

                y->left = z->left;
                y->left->p = y;
            }

            // CASE 4: Successor is deeper in right subtree
            else
            {
                transplant(y, y->right);

                y->right = z->right;
                y->right->p = y;

                transplant(z, y);

                y->left = z->left;
                y->left->p = y;
            }
        }

        delete z;
    }

    void routesearch(Node *x, string source, string destination)
    {
        if (x != nullptr)
        {
            routesearch(x->left, source, destination);

            if (x->key.source == source && x->key.destination == destination)
            {
                cout << "flight id " << x->key.id << endl;
                cout << "from " << x->key.source << endl;
                cout << "to " << x->key.destination << endl;
                cout << "airline " << x->key.airline << endl;
                cout << "ticket price " << x->key.ticketprice << endl;

                cout << "\n";
            }
            routesearch(x->right, source, destination);
        }
    }
    void savefromBST(Node *x, ofstream &file)
    {
        if (x != nullptr)
        {
            savefromBST(x->left, file);

            file << x->key.id <<",";
            file << x->key.source<<",";
            file << x->key.destination <<",";
            file << x->key.airline<<",";
            file << x->key.deptime <<",";
            file << x->key.arrtime <<",";
            file << x->key.duration <<",";
            file << x->key.ticketprice<<",";
            file << x->key.delaymin <<",";
            file << x->key.status <<endl;

            savefromBST(x->right, file);
        }
    }

    void loadfromBST() 
    {
        ifstream file("flights.txt");
        if (!file.is_open())
        {
            cout << "file not found" << endl;
            return; // return stop it here dont go deep in code
        }
        flight f;  // empty f that we will fill using info from the file 
        while(file>>f.id){  //read flight ids from the file
            file.ignore(); 
            getline(file, f.source,',');  //read character until it encounters a comma
        getline(file, f.destination,',');
        getline(file, f.airline,',');
        file >> f.deptime; file.ignore(); //reads the number and skip the comma aftre it
        file >> f.arrtime; file.ignore();
        file >> f.duration; file.ignore();
        file >> f.ticketprice; file.ignore();
        file >> f.delaymin; file.ignore();
        getline(file, f.status);
        if(search(f.id) == nullptr){
            insert(f);   }  // flights in f and insert in bst
        }
        file.close();
        cout << "Flights loaded successfully!" << endl;
    }
};
int main()
{
    BST tree;
    int choice;
    do
    {
        cout << "\nFlight managment system"
             << endl;
        cout << "1. Add New Flight" << endl;
        cout << "2. Search Flight by ID" << endl;
        cout << "3. Delete Flight by ID:" << endl;
        cout << "4. Display All Flights (Ascending Flight ID)" << endl;
        cout << "5. Calculate Flight Duration and ETA" << endl;
        cout << "6. Surprise Feature (route search)" << endl;
        cout << "7. Save Flights to File" << endl;
        cout << "8. Load Flights from File" << endl;
        cout<< "9. update status"<<endl;
        cout << "0. Exit" << endl;
        cout << "enter ur choice" << endl;
        cin >> choice;

        if (choice == 1)
        {   flight f;
            cout << "Enter flight ID to insert: ";
            cin >> f.id;
            if (tree.search(f.id) != nullptr)
            {  cout << "duplicate id!" << endl;    }
            else
            {   cin.ignore();
                cout << "enter source ";
                getline(cin, f.source);
                cout << "enter destination ";
                getline(cin, f.destination);
                cout << "enter airline ";
                getline(cin, f.airline);
                cout << "enter departure time (0-12, 630)";
                cin >> f.deptime;
                cout << "enter duration (630)";
                cin >> f.duration;
                cout << "enter ticket price ";
                cin >> f.ticketprice;
                f.delaymin = 0, f.arrtime = 0, f.status = "scheduled";
                tree.insert(f);
                cout << "inserted" << endl;
            }
        }
        else if (choice == 2) {
            int key;
            cout << "Enter flight ID to search: ";
            cin >> key;
            if (tree.search(key) != nullptr)
            {
                cout << "found" << endl;
            }
            else
            {
                cout << "not found" << endl;
            }
        }
        else if (choice == 3)
        {
            int key;
            cout << "Enter flight ID to search: ";
            cin >> key;
            if (tree.search(key) != nullptr)
            {
                tree.deleteNode(key);
                cout << "deleted successfully";
            }
            else
                cout << "not found" << endl;
        }
        else if (choice == 4)
        {
            tree.display(tree.root);
        }
        else if (choice == 5) 
        {int key;
            cout << "Enter flight ID: ";
            cin >> key;
            
            
            if(tree.search(key)!=nullptr){
                if(tree.search(key)->key.status == "Cancelled" || 
                tree.search(key)->key.status =="cancelled"){
                    cout<<"status: cancelled"<<endl;
                }
                else{
             int hours = tree.search(key)->key.deptime / 100;
               int minutes = tree.search(key)->key.deptime % 100;
               int departure = hours * 60 + minutes;

               int durationHours = tree.search(key)->key.duration / 100;
               int durationMinutes = tree.search(key)->key.duration % 100;
               int duration = durationHours * 60 + durationMinutes;

               int arrival = departure + duration + tree.search(key)->key.delaymin;
               
               int arrivalHours = (arrival / 60) % 24;
               int arrivalMinutes = arrival % 60;
               tree.search(key)->key.arrtime = arrivalHours * 100 + arrivalMinutes;
              cout << "arrival time  " << tree.search(key)->key.arrtime << endl; }
          }
          else{
        cout << "Flight not found!" << endl;
           }
        }             
        else if (choice == 6)
        {
            string destination, source;
            cin.ignore();
            cout << "From ";
            getline(cin, source);
            cout << "To ";
            getline(cin, destination);
            cout << "\n";

            tree.routesearch(tree.root, source, destination);
        }
        else if (choice == 7)
        {
            ofstream file("flights.txt");
            if (file.is_open())
            {
                tree.savefromBST(tree.root, file);
                file.close();
                cout << "flights saved" << endl;
            }
            else
                cout << "file not opening" << endl;
        }
        else if (choice == 8)
        {
            tree.loadfromBST();
        }
        else if(choice == 9){
            int key,choice;
            cout<<"enter flight id ";
            cin>>key;
            if(tree.search(key)!=nullptr){
                cout<<"update status\n";
                cout<<"1. early"<<endl;
                cout<<"2. delay"<<endl;
                cout<<"3. cancelled"<<endl;
            cin>>choice;
            if(choice == 1){
                int minutes;
                cout<<"enter minute early ";
                cin>>minutes;
                tree.search(key)->key.status = "early";
                tree.search(key)->key.delaymin = -minutes;
            }
            else if(choice == 2){
                int minutes;
                cout<<"enter minute delay ";
                cin>>minutes;
                tree.search(key)->key.status = "delay";
                tree.search(key)->key.delaymin = +minutes;
            }
            else if (choice == 3)
        {
            tree.search(key)->key.status = "Cancelled";
            tree.search(key)->key.delaymin = 0;
            tree.search(key)->key.arrtime = 0;
        }
         }
        else {
            cout<<"invalid choice";
        }}
        else if (choice == 0)
        {
            cout << "exiting..." << endl;
        }
    } while (choice != 0);
}