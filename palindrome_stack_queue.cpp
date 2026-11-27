#include <iostream>
#include <string>
using namespace std;

// stack se: L E V E L
// queue se: L E V E L   -> sab match, Palindrome

// stack se: O L L E H
// queue se: H E L L O   -> O != H, Not a palindrome

// ======STACK ========
const int MAX_ITEMS = 100;
typedef char StackItemType;
class FullStack
{
};
class EmptyStack
{
};
class StackType
{
public:
    StackType();
    bool IsEmpty() const;
    bool IsFull() const;
    void Push(StackItemType item);
    void Pop();
    StackItemType Top() const;
private:
    int top;
    StackItemType items[MAX_ITEMS];
};
StackType::StackType()
{
    top = -1;
}
bool StackType::IsEmpty() const
{
    return (top == -1);
}
bool StackType::IsFull() const
{
    return (top == MAX_ITEMS - 1);
}
void StackType::Push(StackItemType newItem)
{
    if (IsFull())
        throw FullStack();
    top++;
    items[top] = newItem;
}
void StackType::Pop()
{
    if (IsEmpty())
        throw EmptyStack();
    top--;
}
StackItemType StackType::Top() const
{
    if (IsEmpty())
        throw EmptyStack();
    return items[top];
}
// ===== QUEUE =======
typedef char QueueItemType;
class FullQueue
{
};

class EmptyQueue
{
};

class QueType
{
public:
    QueType(int max);
    QueType();
    ~QueType();
    void MakeEmpty();
    bool IsEmpty() const;
    bool IsFull() const;
    void Enqueue(QueueItemType newItem);
    void Dequeue(QueueItemType& item);
private:
    int front;
    int rear;
    QueueItemType* items;
    int maxQue;
};

QueType::QueType(int max)
{
    maxQue = max + 1;
    front = maxQue - 1;
    rear = maxQue - 1;
    items = new QueueItemType[maxQue];
}
QueType::QueType()
{
    maxQue = 501;
    front = maxQue - 1;
    rear = maxQue - 1;
    items = new QueueItemType[maxQue];
}
QueType::~QueType()
{
    delete[] items;
}
void QueType::MakeEmpty()
{
    front = maxQue - 1;
    rear = maxQue - 1;
}

bool QueType::IsEmpty() const
{
    return (rear == front);
}

bool QueType::IsFull() const
{
    return ((rear + 1) % maxQue == front);
}

void QueType::Enqueue(QueueItemType newItem)
{
    if (IsFull())
        throw FullQueue();

    rear = (rear + 1) % maxQue;
    items[rear] = newItem;
}

void QueType::Dequeue(QueueItemType& item)
{
    if (IsEmpty())
        throw EmptyQueue();

    front = (front + 1) % maxQue;
    item = items[front];
}


// ===== PALINDROME ======
bool IsPalindrome(string text)
{
    StackType stack;
    QueType queue;
    char stackChar;
    char queueChar;
    // Put all characters into stack and queue
    for (int i = 0; i < text.length(); i++)
    {
        stack.Push(text[i]);
        queue.Enqueue(text[i]);
    }
    // Compare stack and queue
    while (!stack.IsEmpty())
    {
        stackChar = stack.Top();
        stack.Pop();
        queue.Dequeue(queueChar);

        if (stackChar != queueChar)
        {
            return false;
        }
    }
    return true;
}

int main()
{
    string text;
    while (true)
    {
        cout << "Enter a string (DONE to stop): ";
        getline(cin, text);
        if (text == "DONE" ||
            text == "done" ||
            text == "Done")
        {
            break;
        }
        if (IsPalindrome(text))
        {
            cout << "Palindrome" << endl;
        }
        else
        {
            cout << "Not a palindrome" << endl;
        }
    }
    return 0;
}
