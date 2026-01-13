/*************************************************************************
**************************************************************************
*Nagham Dweikat queue project, DS course, autumn 2025 , Dr.Ashraf Armoush*
**************************************************************************
**************************************************************************/
#include <iostream>
#include "Queue.h"
using namespace std;
int main()
{
    Queue<int> q;
    q.append(2);
    q.append(4);
    q.append(1);
    q.append(0);
    q.append(5);
    q.sort();
    while (!q.isEmpty()) {
        cout << q.retrieve() << " ";
        q.serve();
    }
    cout << endl;

    q.append(1);
    q.append(2);
    q.append(3);
    q.append(3);
    q.append(2);
    cout << q.countOcc(3) << endl;
    q.remove(3);
    cout << q.countOcc(3) << endl;
    while (!q.isEmpty()) {
        cout << q.retrieve() << " ";
        q.serve();
    }
    cout << endl;
    
    Queue<char> q1;
    q1.append('n');
    q1.append('a');
    q1.append('g');
    
    Queue<char> q2;
    q2.append('n');
    q2.append('a');
    q2.append('g');

    Queue<char> q3;
    q3.append('n');
    q3.append('a');
    q3.append('n');

    cout << (q1.compare(q2) ? "first and second queues are identical\n" : "First and second queues are not identical\n");
    cout << (q1.compare(q3) ? "first and third queues are identical\n" : "First and third queues are not identical\n");

    Queue<int> q4;
    q4.append(1);
    q.append(2);
    q4.append(3);
    q.append(4);
    q4.append(5);
    Queue<int> merged = q.mergeSorted(q4);
    while (!merged.isEmpty()) {
        cout << merged.retrieve() << " ";
        merged.serve();
    }
    cout << endl;
    q4.append(2);
    cout << (q4.contains(2) ? "Yes\n" : "No\n");

}
