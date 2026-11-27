#include <iostream>
#include <string>
using namespace std;
// Campus Food Court System - open ended lab
//planned/designed which data structures to choose for implementation

// Menu (itemCode, dishName, price)
// - insert dish
// - delete dish
// - search dish
// - display list

struct Node
{
    int itemCode;
    Node *left;
    Node *right;
    Node *p;

    string dishName;
    double price;

    Node(int code, string name, double dPrice)
    {
        itemCode = code;
        dishName = name;
        price = dPrice;

        left = nullptr;
        right = nullptr;
        p = nullptr;
    }
};
 
class Menu  //binary search tree - max 600 dishes   
{
private:
    int dishCount;

public:
    Node *root;

    Menu()
    {
        root = nullptr;
        dishCount = 0;
    }

    void insert(int code, string name, double dPrice)
    {
        if (dishCount == 600)
        {
            cout << "Menu is full. Maximum 600 dishes allowed." << endl;
            return;
        }

        Node *y = nullptr;
        Node *x = root;

        while (x != nullptr)
        {
            y = x;

            if (code == x->itemCode)
            {
                cout << "This item code already exists." << endl;
                return;
            }
            else if (code < x->itemCode)
                x = x->left;
            else
                x = x->right;
        }

        Node *z = new Node(code, name, dPrice);
        z->p = y;

        if (y == nullptr)
            root = z;
        else if (code < y->itemCode)
            y->left = z;
        else
            y->right = z;

        dishCount++;
        cout << "Dish successfully inserted." << endl;
    }

    Node *Search(int code)
    {
        Node *x = root;

        while (x != nullptr && x->itemCode != code)
        {
            if (code < x->itemCode)
                x = x->left;
            else
                x = x->right;
        }

        return x;
    }

    void deleteNode(int code)
    {
        Node *z = Search(code);

        if (z == nullptr)
        {
            cout << "Dish not found." << endl;
            return;
        }

        if (z->left == nullptr)
        {
            if (z->p == nullptr)
                root = z->right;
            else if (z == z->p->left)
                z->p->left = z->right;
            else
                z->p->right = z->right;

            if (z->right != nullptr)
                z->right->p = z->p;
        }
        else if (z->right == nullptr)
        {
            if (z->p == nullptr)
                root = z->left;
            else if (z == z->p->left)
                z->p->left = z->left;
            else
                z->p->right = z->left;

            z->left->p = z->p;
        }
        else
        {
            Node *y = z->right;

            while (y->left != nullptr)
                y = y->left;

            if (y->p != z)
            {
                if (y == y->p->left)
                    y->p->left = y->right;
                else
                    y->p->right = y->right;

                if (y->right != nullptr)
                    y->right->p = y->p;

                y->right = z->right;
                y->right->p = y;
            }

            if (z->p == nullptr)
                root = y;
            else if (z == z->p->left)
                z->p->left = y;
            else
                z->p->right = y;

            y->p = z->p;
            y->left = z->left;
            y->left->p = y;
        }

        delete z;
        dishCount--;

        cout << "Dish successfully deleted." << endl;
    }

    void inorder(Node *x)
    {
        if (x != nullptr)
        {
            inorder(x->left);

            cout << "Code: " << x->itemCode
                 << " | Dish: " << x->dishName
                 << " | Price: " << x->price << endl;

            inorder(x->right);
        }
    }

    void display()
    {
        if (root == nullptr)
            cout << "Empty menu!" << endl;
        else
        {
            cout << "Menu list (ascending item codes):" << endl;
            inorder(root);
        }
    }

    void destroyTree(Node *x)
    {
        if (x != nullptr)
        {
            destroyTree(x->left);
            destroyTree(x->right);
            delete x;
        }
    }

    ~Menu()
    {
        destroyTree(root);
    }
};

// clean tray management
// stack - array based
// maximum 3 clean trays

class trayManagement
{
private:
    int top;
    int items[3];
    int nextTrayID;

public:
    trayManagement()
    {
        top = -1;
        nextTrayID = 1;

        for (int i = 0; i < 3; i++)
        {
            top++;
            items[top] = nextTrayID;
            nextTrayID++;
        }
    }

    bool IsEmpty() const
    {
        return (top == -1);
    }

    bool IsFull() const
    {
        return (top == 2);
    }

    int serveNextOrder()
    {
        if (IsEmpty())
            return -1;

        int trayID = items[top];
        top--;

        return trayID;
    }

    void restockCleanTray()
    {
        if (!IsEmpty())
        {
            cout << "Restocking not allowed as trays are not empty." << endl;
            return;
        }

        cout << "Restocking exactly 3 clean trays." << endl;

        for (int i = 0; i < 3; i++)
        {
            top++;
            items[top] = nextTrayID;
            nextTrayID++;
        }

        cout << "3 clean trays successfully added." << endl;
    }

    void displayCleanTrays()
    {
        if (IsEmpty())
            cout << "The stack is empty." << endl;
        else
        {
            cout << "Clean trays: ";

            for (int i = top; i >= 0; i--)
                cout << items[i] << " ";

            cout << endl;
        }
    }
};

// order management
// circular queue - array based
// maximum pending orders = 5

struct NodeType
{
    int orderID;
    int dishCount;
    int dishCodes[5];
    string orderDish[5];
    double dishPrices[5];
    double totalBill;
};

class orderManagement
{
private:
    int front;
    int rear;
    NodeType *items;
    int maxQueue;

public:
    orderManagement(int totalElements = 5)
    {
        maxQueue = totalElements + 1;

        front = maxQueue - 1;
        rear = maxQueue - 1;

        items = new NodeType[maxQueue];
    }
    ~orderManagement()
    {
        delete[] items;
    }
    bool IsEmpty() const
    {
        return (rear == front);
    }
    bool IsFull() const
    {
        return ((rear + 1) % maxQueue == front);
    }
    void placeOrder(int ID, int codes[], int count, Menu &MenuBST)
    {
        if (IsFull())
        {
            cout << "Queue is full. Can't place another order." << endl;
            return;
        }
        if (count < 1 || count > 5)
        {
            cout << "An order must contain 1 to 5 dishes." << endl;
            return;
        }
        // check whether the order ID already exists
        int current = (front + 1) % maxQueue;
        while (!IsEmpty())
        {
            if (items[current].orderID == ID)
            {
                cout << "This order ID already exists." << endl;
                return;
            }
            if (current == rear)
                break;

            current = (current + 1) % maxQueue;
        }

        NodeType newOrder;
        newOrder.orderID = ID;
        newOrder.dishCount = count;
        newOrder.totalBill = 0;
        // validate dishes, store their details and calculate bill
        for (int i = 0; i < count; i++)
        {
            Node *found = MenuBST.Search(codes[i]);
            if (found == nullptr)
            {
                cout << "Invalid item code: " << codes[i] << endl;
                cout << "Order rejected." << endl;
                return;
            }
            newOrder.dishCodes[i] = found->itemCode;
            newOrder.orderDish[i] = found->dishName;
            newOrder.dishPrices[i] = found->price;
            newOrder.totalBill += found->price;
        }
        rear = (rear + 1) % maxQueue;
        items[rear] = newOrder;
        cout << "Order successfully placed." << endl;
        cout << "Total bill: " << newOrder.totalBill << endl;
    }

    void serveNextOrder(trayManagement &TrayStack)
    {
        if (IsEmpty())
        {
            cout << "No pending orders." << endl;
            return;
        }

        if (TrayStack.IsEmpty())
        {
            cout << "No clean trays available." << endl;
            cout << "Order will remain in the queue." << endl;
            return;
        }
        int trayID = TrayStack.serveNextOrder();
       front = (front + 1) % maxQueue;
        cout << "Order successfully served." << endl;
        cout << "Order ID: " << items[front].orderID << endl;
        cout << "Dishes served:" << endl;
        for (int i = 0; i < items[front].dishCount; i++)
        {
            cout << items[front].orderDish[i]
                 << " - " << items[front].dishPrices[i] << endl;
        }
        cout << "Total bill: " << items[front].totalBill << endl;
        cout << "Tray used: " << trayID << endl;
    }

    void DisplayPendingOrder()
    {
        if (IsEmpty())
        {
            cout << "The queue is empty. No pending orders." << endl;
            return;
        }

        int current = (front + 1) % maxQueue;

        cout << "Pending Orders:" << endl;

        while (true)
        {
            cout << "\nOrder ID: " << items[current].orderID << endl;

            for (int i = 0; i < items[current].dishCount; i++)
            {
                cout << "Dish: " << items[current].orderDish[i]
                     << " | Price: " << items[current].dishPrices[i] << endl;
            }

            cout << "Total Bill: " << items[current].totalBill << endl;

            if (current == rear)
                break;

            current = (current + 1) % maxQueue;
        }
    }
};

int main()
{
    Menu MenuBST;
    orderManagement OrderQueue;
    trayManagement TrayStack;
    int choice;
    do
    {
        cout << "\n== Campus Food Court System ==" << endl;
        cout << "1. Add a dish" << endl;
        cout << "2. Remove a dish" << endl;
        cout << "3. Search for a dish" << endl;
        cout << "4. Display the menu" << endl;
        cout << "5. Place an order" << endl;
        cout << "6. Serve next order" << endl;
        cout << "7. Restock clean trays" << endl;
        cout << "8. Display pending orders" << endl;
        cout << "9. Display clean trays" << endl;
        cout << "0. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1)
        {
            string dish;
            int code;
            double price;

            cout << "Enter the code of the dish: ";
            cin >> code;

            cout << "Enter the dish name: ";
            cin >> dish;

            cout << "Enter the price of the dish: ";
            cin >> price;

            MenuBST.insert(code, dish, price);
        }
        else if (choice == 2)
        {
            int code;

            cout << "Enter the code of the dish to delete: ";
            cin >> code;

            MenuBST.deleteNode(code);
        }
        else if (choice == 3)
        {
            int code;

            cout << "Enter the code of the dish to search: ";
            cin >> code;

            Node *found = MenuBST.Search(code);

            if (found == nullptr)
                cout << "Dish not found." << endl;
            else
            {
                cout << "Dish found!" << endl;
                cout << "Item Code: " << found->itemCode << endl;
                cout << "Dish Name: " << found->dishName << endl;
                cout << "Price: " << found->price << endl;
            }
        }
        else if (choice == 4)
        {
            MenuBST.display();
        }
        else if (choice == 5)
        {
            int id;
            int count;
            int codes[5];
            cout << "Enter the order ID: ";
            cin >> id;
            cout << "Enter number of dishes (1 to 5): ";
            cin >> count;

            if (count >= 1 && count <= 5)
            {
                for (int i = 0; i < count; i++)
                {
                    cout << "Enter item code for dish " << i + 1 << ": ";
                    cin >> codes[i];
                }
            }

            OrderQueue.placeOrder(id, codes, count, MenuBST);
        }
        else if (choice == 6)
        {
            OrderQueue.serveNextOrder(TrayStack);
        }
        else if (choice == 7)
        {
            TrayStack.restockCleanTray();
        }
        else if (choice == 8)
        {
            OrderQueue.DisplayPendingOrder();
        }
        else if (choice == 9)
        {
            TrayStack.displayCleanTrays();
        }

    } while (choice != 0);

    cout << "\nexiting...." << endl;

    return 0;
}
