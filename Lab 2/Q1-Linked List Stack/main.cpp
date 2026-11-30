
//Lab 1 — Linked List Stack
//Implement the same operations using Nodes.
//
//Requirements:
//
//Push at head.
//Pop from head.
//Implement destructor.
//Implement clear.
//Prevent unsafe shallow copying.


#include <iostream>

using namespace std;

class NodeStack{
public:
    int data;
    NodeStack* next;

    NodeStack(int data)
    {
        this->data=data;
        this->next=NULL;
    }

};

class Stack{
    NodeStack* Head;

public:
    Stack()
    {
        Head = NULL;
    }

    // Prevent unsafe shallow copying
   Stack(const Stack& S2)
    {
        Head = NULL;

        Stack backup;

        NodeStack* current = S2.Head;
        while (current != NULL)
        {
            backup.Push(current->data); // this -> Push?
            current = current->next;
        }

        int value;
        while (backup.Pop(&value))
            Push(value);
    }

    //Assignment Operator
    Stack& operator=(const Stack& S2)
    {
        if (this == &S2)
            return *this;
        ClrStack();

        Stack backup;

        NodeStack* current = S2.Head;
        while (current != NULL)
        {
            backup.Push(current->data);
            current = current->next;
        }

        int value;
        while (backup.Pop(&value))
            Push(value);

        return *this;
    }

    //Implement destructor.
    ~Stack()
    {
        ClrStack();
    }


    //Push at head.
    void Push(int data)
    {
        NodeStack* newNode = new NodeStack(data);
        newNode->next = Head;
        Head = newNode;
    }

    //Pop from head.
    int Pop(int *data)
    {
        if (Head==NULL)
            return 0;
        else{
                //Backup Pointer
                NodeStack* backup =Head;
                //Backup Data
                *data = Head -> data;
                //Jump
                Head=Head->next;
                //Delete
                delete backup;

                return 1;
        }
    }

    //Implement clear.
    void ClrStack()
    {
        while (Head != NULL)
        {
            NodeStack* backup = Head;
            Head = Head->next;
            delete backup;
        }
    }

};


int main()
{
    int value;

    Stack s;
    s.Push(10);
    s.Push(20);
    s.Push(30);

    cout << "Popped: ";
    while (s.Pop(&value))
        cout << value << " ";      // 30 20 10
    cout << endl;

    // Copy constructor & Assignment operator

    Stack a;
    a.Push(1);
    a.Push(2);
    a.Push(3);

    Stack b = a;
    a.Pop(&value);

    cout << "a elements: ";
    while (a.Pop(&value))
        cout << value << " ";
    cout << endl;

    cout << "b elements: ";
    while (b.Pop(&value))
        cout << value << " ";      // 3 2 1
    cout << endl;


    // Clear
    Stack d;
    d.Push(5);
    d.Push(6);
    d.ClrStack();
    if (d.Pop(&value) == 0)
        cout << "d is empty after clear" << endl;

    return 0;
}
