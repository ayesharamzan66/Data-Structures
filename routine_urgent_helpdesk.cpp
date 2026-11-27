// circular list with priority handling

#include <iostream>
#include <string>
using namespace std;

struct NodeType
{
    int studentID;
    string name;
    string issue;
    string priority;  // milestone 3 m  urgent or routine krnahh
    int requeueCount; // milestone 4 mn student ko 2 time requeue krna hh
    NodeType *next;   // pointer to next node
};

class CircularQueue
{
private:
    NodeType *front;
    NodeType *rear;  // pointer to last student
    int totalServed; // total std served so farr

public:
    CircularQueue();
    ~CircularQueue();
    //-------------------------------------------------
    // MILESTONE 01

    // Add a student.
    void addStudent(int id, string name, string issue, string priority);
    // Serve the student at the front.
    void serveStudent();
    // Display all students in the queue.
    void displayQueue();

    //----------------------------------------------------
    // MILESTONE 02
    // Show the student at the front without removing.
    void peekNext();
    // Remove front student and put the same student at rear.
    void requeueStudent();

    //-------------------------------------------------------
    // MILESTONE 04

    // Display statistics.
    void displayStatistics();
    // Check whether queue is empty.
    bool isEmpty() const;
};

CircularQueue::CircularQueue() // constructor
{
    // Initially there are no students.
    front = NULL;
    rear = NULL;

    // No student has been served yet.
    totalServed = 0;
}

// destructor here when program ends all dynamically nodes must be delete to prevent memeory leakk
CircularQueue::~CircularQueue()
{
    while (!isEmpty()) // or we can write while front == rear then empty but for easy i wrote this !isempty
    {
        NodeType *tempPtr;
        // Save the front node.
        tempPtr = front;
        // Move front to the next node.
        front = front->next;
        // Delete the old front node.
        delete tempPtr;
        // If queue becomes empty, stop.
        if (front == rear->next)
        {
            break;
        }
    }
    front = NULL;
    rear = NULL;
}

// isempty
bool CircularQueue::isEmpty() const
{
    // If front is NULL, queue is empty.
    return (front == NULL);
}

// ADD STUDENT ---------
//----------------------------------------
// Milestone 1:
//     Routine student -> add at rear.
//------------------------------------------
// Milestone 3:
//     Urgent student -> place after the last urgent student.
//
// The queue remains circular after every insertion.

void CircularQueue::addStudent(int id, string name,
string issue, string priority)
{
    // Create a new node dynamically.
    NodeType *newNode;
    newNode = new NodeType;
    // Store student information.
    newNode->studentID = id;
    newNode->name = name;
    newNode->issue = issue;
    newNode->priority = priority;
    // New student has not been re-queued yet.
    newNode->requeueCount = 0;

    // CASE 01 WHEN QUEUE IS EMPTY
    if (isEmpty())
    {
        // The new node becomes both front and rear.
        front = newNode;
        rear = newNode;
        // Since the queue is circular, the only node points
        // back to itself.
        newNode->next = newNode;
        return;
    }

    // CASE 02 WHEN NEW STUDENT IS ROUTINE
    //  they go to rear like after urgent
    if (priority == "Routine" || priority == "routine")
    {
        newNode->next = front;
        rear->next = newNode;
        rear = newNode;
        return;
    }

    // CASE 03 WHEN NEW STUDENT IS URGENT

    // they must come before routine studnt
    // we walk thru alll queue and find last urgent studnt then weinsert new studnt after last urgent
    //  this will preserve arrival order for urgent student

    NodeType *current;
    NodeType *lastUrgent = NULL;
    current = front;
    do
    {
        if (current->priority == "Urgent" ||
            current->priority == "urgent")
        {
            // Remember the most recent urgent student.
            lastUrgent = current;
        }
        current = current->next;
    } while (current != front);

    // No urgent student currently exists.
    // Therefore, this urgent student becomes the FIRST student.
    if (lastUrgent == NULL)
    {
        newNode->next = front;
        rear->next = newNode;
        front = newNode;
        return;
    }
    // At least one urgent student exists.
    // Insert after the last urgent student.
    newNode->next = lastUrgent->next;
    lastUrgent->next = newNode;
    // If lastUrgent happened to be rear, the new node becomes
    // the rear.
    if (lastUrgent == rear)
    {
        rear = newNode;
    }
}

// serve student----------------
// remove the student at front
//  first in first out
void CircularQueue::serveStudent()
{
    // -----if only empty queue
    if (isEmpty())
    {
        cout << "Queue is empty. No student to serve.\n";
        return;
    }
    // Save the front node.
    NodeType *tempPtr;
    tempPtr = front;
    // Show who is being served.
    cout << "\n = Served Students =";
    cout << "\nID       : " << tempPtr->studentID << endl;
    cout << "name     : " << tempPtr->name << endl;
    cout << "issue    : " << tempPtr->issue << endl;
    cout << "priority : " << tempPtr->priority << endl;

    // -----if 0nly one node in the queue
    if (front == rear)
    {
        // After deleting it, queue becomes empty.
        front = NULL;
        rear = NULL;
    }
    // -----More than one node
    else
    {
        // Move front to the next node.
        front = front->next;
        // Rear must still point back to the new front.
        rear->next = front;
    }
    // Free the removed node.
    delete tempPtr;
    // One more student has been served.
    totalServed++;
    cout << "students are served!\n";
}

// PEEK NEXT
// Shows the front student WITHOUT removing the node.

void CircularQueue::peekNext()
{
    if (isEmpty())
    {
        cout << "queue is empty, no student is waiting.\n";
        return;
    }

    cout << "\npeeking at next student";
    cout << "\nID            : " << front->studentID << endl;
    cout << "Name          : " << front->name << endl;
    cout << "Issue         : " << front->issue << endl;
    cout << "Priority      : " << front->priority << endl;
    cout << "Re-queue Count : " << front->requeueCount << endl;
}

// RE-QUEUE STUDENT
// The current front student is removed and re-inserted at
// the REAR. a student can be successfully re-queued only TWO times.
// in third attempt: Escalate the student and delete the node.
void CircularQueue::requeueStudent()
{
    //----empty queue
    if (isEmpty())
    {
        cout << "Queue is empty. No student to re-queue.\n";
        return;
    }

    // Save the current front node.
    NodeType *tempPtr;
    tempPtr = front;

    // THIRD RE-QUEUE ATTEMPT
    // If count is already 2, another re-queue would make it 3.
    if (tempPtr->requeueCount >= 2)
    {
        cout << "\nescalation!!";
        cout << "\nStudent " << tempPtr->studentID << " has already been re-queued twice.\n";
        cout << "The student will NOT be re-added to the queue.\n";

        // Only one node in queue.
        if (front == rear)
        {
            front = NULL;
            rear = NULL;
        }

        // More than one node.
        else
        {
            front = front->next;
            rear->next = front;
        }

        // Free the escalated node.
        delete tempPtr;

        return;
    }
    // Save the student's data before deleting the node.
    int id = tempPtr->studentID;
    string name = tempPtr->name;
    string issue = tempPtr->issue;
    string priority = tempPtr->priority;
    int newCount = tempPtr->requeueCount + 1;

    // Remove current front node.
    if (front == rear)
    {
        front = NULL;
        rear = NULL;
    }
    else
    {
        front = front->next;
        rear->next = front;
    }
    delete tempPtr;
    // Create a new node at the REAR.
    //
    // We do NOT call addStudent() here because addStudent()
    // applies priority insertion.
    NodeType *newNode;
    newNode = new NodeType;
    newNode->studentID = id;
    newNode->name = name;
    newNode->issue = issue;
    newNode->priority = priority;

    // Increase re-queue count.
    newNode->requeueCount = newCount;

    // Queue was empty after removing the front.
    // This happens when there was only one student.

    if (isEmpty())
    {
        front = newNode;
        rear = newNode;

        newNode->next = newNode;
    }
    // Queue still contains students.
    // Add new node at rear.
    else
    {
        newNode->next = front;
        rear->next = newNode;
        rear = newNode;
    }
    cout << "\nstudent requeued!\n";
    cout << "Re-queue count: " << newCount << endl;
}

// display queue we cant use current!=null cz there is no null after last node
// instead we start from front and stop when we return to front
void CircularQueue::displayQueue()
{
    if (isEmpty())
    {
        cout << "Queue is empty.\n";
        return;
    }
    NodeType *current;
    current = front;
    int number = 1;
    do
    {
        cout << "\nStudent " << number << endl;
        cout << "ID             : " << current->studentID << endl;
        cout << "Name           : " << current->name << endl;
        cout << "Issue          : " << current->issue << endl;
        cout << "Priority       : " << current->priority << endl;
        cout << "Re-queue Count : "<< current->requeueCount << endl;
        current = current->next;
        number++;
    } while (current != front);
}

// display stats
void CircularQueue::displayStatistics()
{
    int urgentCount = 0;
    int routineCount = 0;
    // If queue is not empty, traverse the circular queue.
    if (!isEmpty())
    {
        NodeType *current;
        current = front;
        do
        {
            if (current->priority == "Urgent" ||
                current->priority == "urgent")
            {
                urgentCount++;
            }
            else
            {
                routineCount++;
            }
            current = current->next;
        } while (current != front);
    }
    cout << "\nTotal students served : "<< totalServed << endl;
    cout << "Urgent students waiting : " << urgentCount << endl;
    cout << "Routine students waiting: "<< routineCount << endl;
}

int main()
{
    CircularQueue queue;
    int choice;
    do
    {
        cout << " \n== Univeristy IT help desk ==\n";
        cout << "1. Add a routine student\n";
        cout << "2. Add an urgent student\n";
        cout << "3. Serve next student\n";
        cout << "4. Re-queue current student\n";
        cout << "5. Peek at next student\n";
        cout << "6. Display waiting students\n";
        cout << "7. Display statistics\n";
        cout << "8. Exit\n";

        cout << "\nenter your choice: ";
        cin >> choice;

        if (choice == 1) // add routine student
        {
            int id;
            string name;
            string issue;
            cout << "\nEnter Student ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Student Name: ";
            getline(cin, name);
            cout << "Enter Issue: ";
            getline(cin, issue);
            queue.addStudent(id, name, issue, "Routine");
            cout << "\nRoutine student added !\n";
        }

        else if (choice == 2) // add urgent student
        {
            int id;
            string name;
            string issue;

            cout << "\nEnter Student ID: ";
            cin >> id;

            cin.ignore();

            cout << "Enter Student Name: ";
            getline(cin, name);

            cout << "Enter Issue: ";
            getline(cin, issue);

            queue.addStudent(id, name, issue, "Urgent");

            cout << "\nUrgent student added successfully.\n";
        }

        else if (choice == 3) // serve next student
        {
            queue.serveStudent();
        }

        else if (choice == 4) // requeue current student
        {
            queue.requeueStudent();
        }

        else if (choice == 5) // peek
        {
            queue.peekNext();
        }

        else if (choice == 6) // displayqueue
        {
            queue.displayQueue();
        }

        else if (choice == 7) // statistics
        {
            queue.displayStatistics();
        }
        else if (choice == 8) // program ends
        {
            cout << "\nexiting....";
        }

        else
        {
            cout << "invalid choice\n";
        }

    } while (choice != 8);

    return 0;
}


//about question breakingdown into pieces----------
// let routine student join the back of line like normal.

// urgent will skip ahead of routine student butstill wait thier turn behind other
// urent student who came first

// staf can peekat and also send unresolved student to be back again

// student can only be requeued 2 times on 3rd attempt they removed with warning
//  instead of being sent to the backagain forever

// in this queue last node point to null, it points back to first node means front
// urgent pointer points to most recently urgent student trick to add fast
// instead of walking thru the whole queue
