#include <iostream>
#include <string>
using namespace std;

const int MAX_ITEMS = 100;

//  TICKET

struct Ticket
{
    int ticketID;
    string studentName;
    string issue;
    string priority;
};

// SLL NODE
// Pending tickets MUST be stored in a singly linked list.
// So every node stores one Ticket and a pointer to the next node.

struct NodeType
{
    Ticket info;
    NodeType *next;
};

// PENDING TICKETS - SINGLY LINKED LIST
// This class is used to manage all tickets that are still pending

class PendingTickets
{
private:
    // This pointer points to the first node of the SLL.
    NodeType *listData;

public:
    PendingTickets();
    ~PendingTickets();

    void AddTicket(Ticket ticket);
    bool SearchTicket(int id, Ticket &ticket);
    bool DeleteTicket(int id, Ticket &ticket);
    void DisplayTickets() const;
};

// CONSTRUCTOR
// At the beginning there are no pending tickets.
// So listData is NULL.
PendingTickets::PendingTickets()
{
    listData = NULL;
}

// ADD NEW TICKET
void PendingTickets::AddTicket(Ticket ticket)
{
    NodeType *location;

    // Make a new node for the ticket.
    location = new NodeType;

    // Store the ticket inside the new node.
    location->info = ticket;

    // Connect the new node to the old first node.
    location->next = listData;

    // Now the new node becomes the first node.
    listData = location;
}

// SEARCH TICKET

bool PendingTickets::SearchTicket(int id, Ticket &ticket)
{
    NodeType *location;

    // Start searching from the first node.
    location = listData;

    while (location != NULL)
    {
        // Compare the required ID with the current ticket ID.
        if (location->info.ticketID == id)
        {
            ticket = location->info;

            // Ticket was found.
            return true;
        }

        // Move to the next node.
        location = location->next;
    }

    // Ticket was not found.
    return false;
}

// DELETE / CANCEL TICKET
//Why return a ticket by reference? Because when a ticket is resolved, it must be removed from pending and pushed onto the resolved stack.

bool PendingTickets::DeleteTicket(int id, Ticket &ticket)
{
    NodeType *location;
    NodeType *tempLocation;

    location = listData;

    // Empty list
    if (listData == NULL)
        return false;

    // TICKET IN First node CASE 1
    if (listData->info.ticketID == id)
    {
        tempLocation = listData; // save the first node before deleting it
        ticket = listData->info; // Save the ticket because Resolve may need it.

        listData = listData->next; // Move the first pointer to the next node.

        delete tempLocation;

        return true;
    }

    // Search middle/last node CASE 2
    while (location->next != NULL)
    {
        if (location->next->info.ticketID == id)
        {
            tempLocation = location->next; // Store the node that we want to delete.

            ticket = tempLocation->info; // Save its ticket information.

            location->next = tempLocation->next; // Skip the node that we are deleting.

            delete tempLocation;

            return true;
        }

        location = location->next; // Move to the next node.
    }

    return false;
}

// Display all pending tickets
// We start from the first node and move through the SLL
// until NULL.
void PendingTickets::DisplayTickets() const
{
    NodeType *location;

    location = listData;

    if (location == NULL)
    {
        cout << "\n no pending tickets.\n";
        return;
    }

    cout << "\n== pending tickets ==\n";

    while (location != NULL)
    {
        cout << "ticket id   : " << location->info.ticketID << endl;
        cout << "student name : " << location->info.studentName << endl;
        cout << "issue        : " << location->info.issue << endl;
        cout << "priority     : " << location->info.priority << endl;
        cout << "\n";

        location = location->next;
    }
}

// Destructor
// When the program ends, we delete all nodes so that the
// memory used by the linked list is released.
PendingTickets::~PendingTickets()
{
    NodeType *tempPtr;

    while (listData != NULL)
    {
        tempPtr = listData;
        listData = listData->next;

        delete tempPtr;
    }
}

// STACK
//
// The stack follows LIFO:
// Last In -> First Out.
//
// So the most recently resolved ticket will be on top.

// FullStack is used when we try to Push into a full stack.
// EmptyStack is used when we try to Pop or Top an empty stack.

class FullStack
{
};

class EmptyStack
{
};

class StackType
{
private:
    int top;

    Ticket items[MAX_ITEMS]; // Array used to store resolved tickets.

public:
    StackType();

    bool IsEmpty() const;
    bool IsFull() const;

    void Push(Ticket item);
    void Pop();
    Ticket Top() const;

    void DisplayStack() const;
};

// Constructor

StackType::StackType()
{
    top = -1; // book starts stack with top -1 means no item in stack
}

// IsEmpty
bool StackType::IsEmpty() const
{
    return (top == -1);
}

// IsFull
bool StackType::IsFull() const
{
    return (top == MAX_ITEMS - 1);
}

// Push
void StackType::Push(Ticket newItem)
{
    if (IsFull())
        throw FullStack();

    top++;
    items[top] = newItem;
}

// Pop
void StackType::Pop()
{
    if (IsEmpty())
        throw EmptyStack();

    top--;
}

// Top / Peek
Ticket StackType::Top() const
{
    if (IsEmpty())
        throw EmptyStack();

    return items[top];
}

// Display stack
void StackType::DisplayStack() const
{
    if (IsEmpty())
    {
        cout << "\nNo resolved tickets.\n";
        return;
    }

    cout << "== resolved history ==";

    for (int i = top; i >= 0; i--)
    {
        cout << "Ticket ID    : " << items[i].ticketID << endl;
        cout << "Student Name : " << items[i].studentName << endl;
        cout << "Issue        : " << items[i].issue << endl;
        cout << "Priority     : " << items[i].priority << endl;
        cout << "\n";
    }
}


void DisplayTicket(Ticket ticket)
{
    cout << "\nTicket ID    : " << ticket.ticketID << endl;
    cout << "Student Name : " << ticket.studentName << endl;
    cout << "Issue        : " << ticket.issue << endl;
    cout << "Priority     : " << ticket.priority << endl;
}

int main()
{
    PendingTickets pending;
    StackType resolved;

    int choice;

    do
    {
        
        cout << "\n =UNIVERSITY HELP DESK=\n ";
        cout << "\n1. add new ticket";
        cout << "\n2. search ticket";
        cout << "\n3. delete ticket";
        cout << "\n4. Display Pending tickets";
        cout << "\n5. resolve ticket";
        cout << "\n6. View Last resolved ticket";
        cout << "\n7. Undo last resolution";
        cout << "\n8. display resolved tickets";
        cout << "\n9. Exit";
        cout << "enter your choice: ";
        cin >> choice;

        if (choice == 1)
        {
            Ticket ticket;
            cout << "Enter Ticket ID: ";
            cin >> ticket.ticketID;
            cin.ignore();
            cout << "Enter Student Name: ";
            getline(cin, ticket.studentName);
            cout << "Enter Issue: ";
            getline(cin, ticket.issue);
            cout << "Enter Priority: ";
            getline(cin, ticket.priority);
            pending.AddTicket(ticket);
            cout << "ticket added!";
        }

        else if (choice == 2)
        {
            int id;
            Ticket ticket;
            cout << "Enter Ticket ID to search: ";
            cin >> id;
            if (pending.SearchTicket(id, ticket))
            {
                cout << "Ticket found!";
                DisplayTicket(ticket);
            }
            else
            {
                cout << "Ticket not found.";
            }
        }
        else if (choice == 3)
        {
            int id;
            Ticket ticket;
            cout << "Enter Ticket ID to delete: ";
            cin >> id;
            if (pending.DeleteTicket(id, ticket))
            {
                cout << "ticket deleted!";
            }
            else
            {
                cout << "ticket not found.";
            }
        }

        else if (choice == 4)
        {
            pending.DisplayTickets();
        }
        else if (choice == 5)  //resolve
        {
            int id;
            Ticket ticket;
            cout << "Enter Ticket ID to resolve: ";
            cin >> id;

            if (pending.DeleteTicket(id, ticket))
            {
                try
                {
                    resolved.Push(ticket);

                    cout << "ticket resolved!";
                }
                catch (FullStack)                {
                    // If stack is full, put ticket back into pending list
                    pending.AddTicket(ticket);

                    cout << "Resolved stack is full. Ticket remains pending.";
                }
            }
            else
            {
                cout << "Ticket not found.";
            }
        }
        else if (choice == 6)    //peek
        {
            try
            {
                Ticket ticket = resolved.Top();
                cout << "== last resolved ticket ==";
                DisplayTicket(ticket);
            }
            catch (EmptyStack)
            {
                cout << "No resolved tickets. Stack is empty.";
            }
        }

        else if (choice == 7)   //undo
        {
            try
            {
                Ticket ticket = resolved.Top();

                resolved.Pop();

                pending.AddTicket(ticket);

                cout << "Last resolution undone successfully!";
                cout << "Ticket moved back to pending tickets.";
            }
            catch (EmptyStack)
            {
                cout << "No resolved ticket to undo. Stack is empty.";
            }
        }

        else if (choice == 8)
        {
            resolved.DisplayStack();
        }

        else if (choice == 9) 
        {
            cout << "exiting....";
        }

        else
        {
            cout << "invalid choice";
        }

    } while (choice != 9);

    return 0;
}

// Operation     	Complexity

// SLL Search by ID	O(n)
// SLL Delete by ID	O(n)
// Stack Push	O(1)
// Stack Pop	O(1)
// Stack Peek/Top	O(1)
// Resolve Ticket	O(n)
// Undo Last Resolution	O(1)

// Stack choice justification //array based stack is faster
// > I selected an array-based stack because it uses  a fixed-size array, and Push, Pop, and Top take O(1) time.
//  Since this application has a fixed maximum capacity, and not require advanced stack operations,
//  an array-based implementation is sufficient for storing resolved tickets.

// Pending Tickets  -> Singly Linked List (SLL) A linked list allows us to add or delete tickets efficiently without shifting elements and it allow dynamic memory allocation without needing a fixed maximum size. 
// Resolved Tickets -> Stack (Array-based implementation) LIFO esolved ticket should be at top and we can undo it
