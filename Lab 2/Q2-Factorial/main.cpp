
//Lab 2 — Compute Factorial Using an Explicit Stack (No Recursion)
//Given a non-negative integer n, write a program to compute its factorial (n!)
//using an explicit stack data structure (without using recursion).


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

int factorialWithStack(int n)
    {
    if (n < 0)
    {
        cout << "You Entered a negative number!" << endl;
        return 0;
    }

    Stack st;

    for (int i = n; i >= 1; i--)
        st.Push(i);

    int result = 1;
    int value;
    while (st.Pop(&value))
        result *= value;

    return result;
    }


int main() {
    int n;
    cout << "Enter a non-negative integer: ";
    cin >> n;
    cout << n << "! = " << factorialWithStack(n) << endl;
    return 0;
}
