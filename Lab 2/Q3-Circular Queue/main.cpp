
//Lab 3 — Circular Queue
//Implement:
//
//void enqueue(int value);
//void dequeue();
//int front();
//int back();
//bool empty();
//bool full();
//int size();
//Requirements:
//Use a fixed array.
//Start with capacity 5.*
//Use modulo for wrap-around.
//Track the number of elements.
//Avoid shifting elements.

#include <iostream>

#define Size 5

using namespace std;


class CircQueue
{
    int Arr[Size];
    int Front , Rear;

public:

    CircQueue()
    {
        Front = Rear = -1;
    }

    void enqueue(int value)
    {
    if (full())
    {
        cout << "Queue is full" << endl;
        return;
    }

    if (empty())
    {
        Front = Rear = 0;
    }
    else
    {
        Rear = (Rear + 1) % Size;

    }

    Arr[Rear] = value;
    }

    void dequeue()
    {
        if (empty())
        {
            cout << "Queue is empty" << endl;
        }

        if (Front == Rear)
            Front = Rear = -1;
        else
            Front = (Front + 1) % Size;
    }

    int front()
    {
        if (empty())
        {
            cout << "Queue is empty" << endl;
            return -1;
        }
        return Arr[Front];
    }

    int back()
    {
        if (empty())
        {
            cout << "Queue is empty" << endl;
            return -1;
        }
        return Arr[Rear];
    }


    bool full()
    {
        if (Front == (Rear+1)%Size)
            return true;
        else
            return false;
    }

    bool empty()
    {
        if (Rear == -1 && Front == -1)
            return true;
        else
            return false;
    }

    int size()
    {
        if (empty())
            return 0;
        return (Rear - Front + Size) % Size + 1;
    }
};



int main()
{
    CircQueue q;

    for (int i = 1; i <= 5; i++)
        q.enqueue(i * 10);          // 10 20 30 40 50
    q.enqueue(60);                  // full

    cout << "front: " << q.front() << ", back: " << q.back()
         << ", size: " << q.size() << endl;     // 10, 50, 5

    q.dequeue();
    q.dequeue();

    q.enqueue(60);
    q.enqueue(70);                  // wrap-around

    cout << "front: " << q.front() << ", back: " << q.back()
         << ", size: " << q.size() << endl;     // 30, 70, 5
    cout << "full? " << q.full() << endl;       // 1

    cout << "q elements: ";
    while (!q.empty())
    {
        cout << q.front() << " ";
        q.dequeue();
    }
    cout << endl;                               // 30 40 50 60 70


    return 0;
}
