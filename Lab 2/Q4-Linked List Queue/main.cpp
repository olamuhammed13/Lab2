
//Lab 4 — Linked List Queue
//Implement the same operations using Nodes.
//
//Requirements:
//Maintain front and rear pointers.
//Enqueue at rear.
//Enqueue from front.
//Handle the empty Queue.
//Handle removing the final node.
//Implement clear and destructor.
//Define a safe copying policy.

#include <iostream>

using namespace std;

class NodeQueue{
public:
    int data;
    NodeQueue* next;

    NodeQueue(int data)
    {
        this->data=data;
        this->next=NULL;
    }

};

class Queue{
    NodeQueue* Front;
    NodeQueue* Rear;

public:
    Queue()
    {
        Front = NULL;
        Rear = NULL;
    }

    // Prevent unsafe shallow copying
   Queue(const Queue& q2)
    {
        Front = NULL;
        Rear = NULL;


        NodeQueue* current = q2.Front;
        while (current != NULL)
        {
            Enqueue(current->data); // this -> Enqueue?
            current = current->next;
        }

    }

    //Assignment Operator
    Queue& operator=(const Queue& q2)
    {
        if (this == &q2)
            return *this;
        ClrQueue();


        NodeQueue* current = q2.Front;
        while (current != NULL)
        {
            Enqueue(current->data);
            current = current->next;
        }

        return *this;
    }

    //Implement destructor.
    ~Queue()
    {
        ClrQueue();
    }


    //Enqueue
    void Enqueue(int data)
    {
        NodeQueue* newNode = new NodeQueue(data);

        if (Rear == NULL)
        {
            Front=Rear= newNode;

        }
        else
        {
            Rear->next = newNode;
            Rear = newNode;
        }

    }

    //Dequeue
    int Dequeue(int *data)
    {
        if (Front==NULL)
        {
            Rear = NULL;
            return 0;
        }

        else{
                //Backup Pointer
                NodeQueue* backup =Front;
                //Backup Data
                *data = Front -> data;
                //Jump
                Front=Front->next;
                //Delete
                delete backup;

                return 1;
        }
    }

    //Implement clear.
    void ClrQueue()
    {
        while (Front != NULL)
        {
            NodeQueue* backup = Front;
            Front = Front->next;
            delete backup;
        }
        Rear = NULL;
    }

};


int main()
{
    int value;

    Queue s;
    s.Enqueue(10);
    s.Enqueue(20);
    s.Enqueue(30);

    cout << "Queue: ";
    while (s.Dequeue(&value))
        cout << value << " ";      // 30 20 10
    cout << endl;

    // Copy constructor & Assignment operator

    Queue a;
    a.Enqueue(1);
    a.Enqueue(2);
    a.Enqueue(3);

    Queue b = a;

    cout << "a elements: ";
    while (a.Dequeue(&value))       //1 2 3
        cout << value << " ";
    cout << endl;

    cout << "b elements: ";
    while (b.Dequeue(&value))
        cout << value << " ";      // 1 2 3
    cout << endl;


    // Clear
    Queue d;
    d.Enqueue(5);
    d.Enqueue(6);
    d.ClrQueue();
    if (d.Dequeue(&value) == 0)
        cout << "d is empty after clear" << endl;

    return 0;
}
