/*************************************************************************
**************************************************************************
*Nagham Dweikat queue project, DS course, autumn 2025 , Dr.Ashraf Armoush*
**************************************************************************
**************************************************************************/
#pragma once
#include <iostream>
using namespace std;
template <class T>
class Queue {
    int front, rear, count, capacity;
    T* array;
    int minIndex(int); // helper function for sort
    void insertMinToRear(int ); // helper function for sort
public:
    Queue(const Queue<T>& other); // copy constructor
    Queue<T>& operator=(const Queue<T>& other); // assignment operator overloading
    Queue(int n = 100); // default constructor
    ~Queue(); // destructor
    /*1*/ void append(T); //appends an element to the queue
    /*2*/ T retrieve(); // returns the front of the queue
    /*3*/ void serve(); // removes the front of the queue
    /*4*/ bool isEmpty(); // returns whether the queue is empty
    /*5*/ bool isFull(); // return whether the queue is full
    /*6*/ int size(); // returns the size of the queue
    /*7*/ void clear(); // clears the entire queue
    /*8*/ void reverse(); // reverses the queue
    /*9*/ void interleave(); // takes the first element from the right side of the queue, the first from the second, then the second from the first and the second from the second and so on
    /*10*/void sort(); // sorts the queue using selection sort, bubble sort can work but then the implementation is on the internal array, where selection sort can work with basc queue functions
    /*11*/void rotateRight(int); // rotates the queue k positions to the right
    /*12*/void rotateLeft(int); // rotates the queue k positions to the left
    /*13*/T findMiddle(); // returns the middle element in the queue
    /*14*/void remove(T); // removes all occurences of the passed parameter
    /*15*/int countOcc(T); // returns the number of times the passed parameter occured in the queue 
    /*16*/bool compare(Queue<T>); // returns whether two queues share same values
    /*17*/Queue<T> mergeSorted(Queue<T>); // merges two sorted queues into new sorted one
    /*18*/bool contains(T val); //returns whether the passed parameter occured in the queue
};

template <class T>
Queue<T>::Queue(const Queue<T>& other) {
    capacity = other.capacity;
    count = other.count;
    front = other.front;
    rear = other.rear;
    array = new T[capacity];
    for (int i = 0; i < capacity; ++i)
        array[i] = other.array[i];
}

template <class T>
Queue<T>& Queue<T>::operator=(const Queue<T>& other) {
    if (this != &other) {
        delete[] array;
        capacity = other.capacity;
        count = other.count;
        front = other.front;
        rear = other.rear;
        array = new T[capacity];
        for (int i = 0; i < capacity; ++i)
            array[i] = other.array[i];
    }
    return *this;
}

template <class T>
Queue<T>::Queue(int n) {
    front = rear = count = 0;
    capacity = (n > 0 ? n : 100);
    array = new T[capacity];
}
template <class T>
Queue<T>::~Queue() {
    delete[] array;
}

template <class T>
bool Queue<T>::isFull() {
    return (count == capacity);
}

template <class T>
bool Queue<T>::isEmpty() {
    return(count == 0);
}

template <class T>
void Queue<T>::append(T val) {
    if (isFull()) {
        throw overflow_error("Appending to full queue");
    }
    array[rear] = val;
    rear = (rear + 1) % capacity;
    count++;
}

template <class T>
T Queue<T>::retrieve() {
    if (isEmpty()) {
        throw underflow_error("Retrieve from empty queue");
    }
    return array[front];
}

template <class T>
void Queue<T>::serve() {
    if (isEmpty()) throw underflow_error("Serve from empty queue");
    front = (front + 1) % capacity;
    count--;
}

template <class T>
int Queue<T>::size() {
    return count;
}

template <class T>
void Queue<T>::clear() {
    front = rear = count = 0;
}

template <class T>
void Queue<T>::reverse() {
    if (isEmpty()) return;
    T x = retrieve();
    serve();
    reverse();
    append(x);
}

template <class T>
void Queue<T>::interleave() {
    Queue<T> q1, q2;
    int len = size() / 2;
    while (len--) {
        q1.append(retrieve());
        serve();
    }
    len = size();
    while (len--) {
        q2.append(retrieve());
        serve();
    }
    while (q1.size() && q2.size()) {
        append(q1.retrieve());
        append(q2.retrieve());
        q1.serve();
        q2.serve();
    }
}

template <class T> 
void Queue<T>::sort() {
    for (int i = 1; i <= size(); i++)
    {
        int min_index = minIndex(size() - i);
        insertMinToRear(min_index);
    }
}

template <class T>
void Queue<T>::insertMinToRear(int MinIndex) {
    T min_val;
    int n = size();
    for (int i = 0; i < n; i++)
    {
        T curr = retrieve();
        serve();
        if (i != MinIndex)
            append(curr);
        else
            min_val = curr;
    }
    append(min_val);
}
template <class T>
int Queue<T>::minIndex(int SortedIndex) {
    int MinIndex = -1, n = size();
    T min = retrieve();
    for (int i = 0; i < n; i++) {
        T curr = retrieve();
        serve();
        if ((curr <= min || MinIndex == -1) && i <= SortedIndex) {
            min = curr;
            MinIndex = i;
        }
        append(curr);
    }
    return MinIndex;
}

template <class T>
void Queue<T>::rotateLeft(int k) {
    if (isEmpty()) return;
    k = k % count;
    front = (front + k) % capacity;
    rear = (front + count - 1) % capacity;
}

template <class T>
void Queue<T>::rotateRight(int k) {
    if (isEmpty()) return;
    k = k % count;
    front = (front - k + capacity) % capacity;
    rear = (front + count - 1) % capacity;
}

template <class T>
T Queue<T>::findMiddle() {
    if (isEmpty()) throw runtime_error("Queue is empty");
    int mid = count / 2;
    return array[(front + mid) % capacity];
}

template <class T>
void Queue<T>::remove(T key) {
    Queue<T> temp;
    while (!isEmpty()) {
        T x = retrieve();
        serve();
        if (x != key) {
            temp.append(x);
        }
    }
    while (!temp.isEmpty()) {
        append(temp.retrieve());
        temp.serve();
    }
}

template <class T>
int Queue<T>::countOcc(T key) {
    Queue<T> temp;
    int count = 0;
    while (!isEmpty()) {
        T x = retrieve();
        serve();
        temp.append(x);
        if(x == key)
        count++;
    }
    while (!temp.isEmpty()) {
        append(temp.retrieve());
        temp.serve();
    }
    return count;
}

template <class T>
bool Queue<T>::compare(Queue<T> q) {
    if (size() != q.size()) return false;
    while (!q.isEmpty() && !isEmpty()) {
        if (q.retrieve() != retrieve()) return false;
        q.serve();
        serve();
    }
    return true;
}

template <class T>
Queue<T> Queue<T>::mergeSorted(Queue<T> q) {
    Queue<T> temp(size() + q.size());
    while (!q.isEmpty() && !isEmpty()) {
        if (retrieve() < q.retrieve()) {
            temp.append(retrieve());
            serve();
        }
        else {
            temp.append(q.retrieve());
            q.serve();
        }
    }
    while (!q.isEmpty()) {
        temp.append(q.retrieve());
        q.serve();
    }
    while (!isEmpty()) {
        temp.append(retrieve());
        serve();
    }
    return temp;
}

template <class T>
bool Queue<T>::contains(T val)
{
    Queue<T> temp = *this;
    while (!temp.isEmpty()) {
        if (temp.retrieve() == val) return true;
        temp.serve();
    }
    return false;
}



