/*************************************************************************
**************************************************************************
*Nagham Dweikat queue project, DS course, autumn 2025 , Dr.Ashraf Armoush*
**************************************************************************
**************************************************************************/
#pragma once
#include <iostream>
using namespace std;

template<class T> 
class Node {
public:
    T data;
    Node* next;
    Node(T n = T()) {
        data = n;
        next = nullptr;
    }
};
template <class T>
class QueueList {
    int count;
    Node<T>* front, *rear;
public:
    QueueList();
    ~QueueList();
    void append(T);
    T retrieve();
    void serve();
    bool isEmpty();
    int size();
    void clear();
};

template <class T>
QueueList<T>::QueueList() {
    count = 0;
    front = rear = nullptr;
}

template <class T>
QueueList<T>::~QueueList() {
    clear();
}

template <class T>
void QueueList<T>::append(T val) {
    Node* n = new Node(T);
    if (isEmpty()) {
        rear = front = n;
    }
    else {
        rear->next = n;
        rear = n;
    }
    count++;
}

template <class T>
void QueueList<T>::serve() {
    if (isEmpty()) {
        throw underflow_error();
    }
    Node* p = front;
    front = front->next;
    delete p;
    count--;
    rear = nullptr;
}

template <class T>
void QueueList<T>::clear() {
    Node* p = front;
    while (front) {
        front = front->next;
        delete p;
        p = front;
    }
    rear = nullptr;
    count--;
}

template <class T>
T QueueList<T>::retrieve() {
    if (isEmpty()) {
        throw underflow_error("Access to empty queue");
    }
    return first->data;
}

template <class T>
bool QueueList<T>::isEmpty() {
    return(front == NULL);
}

template <class T>
int QueueList<T>::size() {
    return count;
}


/* 
* all functions in Queue.h that are not written here were included in LinkedListProject in details. 
 */