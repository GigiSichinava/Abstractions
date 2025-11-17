#include <iostream>
#include "console.h"
#include "OurQueue.h"

using namespace std;

int mainn() {
    OurQueue q;

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);

    cout << "Front: " << q.front() << endl;   // Should print 10
    cout << "Size: " << q.size() << endl;     // Should print 3

    cout << "Dequeued: " << q.dequeue() << endl; // Should remove 10
    cout << "Front after dequeue: " << q.front() << endl; // Should print 20
    cout << "Size after dequeue: " << q.size() << endl;   // Should print 2

    return 0;
}
