#include <iostream>
#include "simpio.h"
#include "console.h"
#include "vector.h"
#include <algorithm>

using namespace std;

const int SENTINEL = -1;

struct bookingT {
    int start;
    int end;
    int value;
};

bool compareByStart(const bookingT& a, const bookingT& b) {
    return a.start < b.start;
}

int recurse(Vector<bookingT>& bookings, int index, int lastEndDate) {
    if (index == bookings.size()) return 0;

    int skip = recurse(bookings, index + 1, lastEndDate);

    int take = 0;
    if (bookings[index].start > lastEndDate) {
        take = bookings[index].value + recurse(bookings, index + 1, bookings[index].end);
    }

    return max(skip, take);
}

int bestBookings(Vector<bookingT>& bookings) {
    sort(bookings.begin(), bookings.end(), compareByStart);
    return recurse(bookings, 0, 0);
}

void fillBookings(Vector<bookingT>& v, bookingT* arr, int len) {
    for (int i = 0; i < len; i++) {
        v.add(arr[i]);
    }
}

int mainmidt24s1() {
    Vector<bookingT> v;
    bookingT* arr;
    arr = new bookingT[4]{ {1, 3, 2}, {3, 5, 3}, {2, 4, 4}, {1, 2, 2} };
    fillBookings(v, arr, 4);

    cout << bestBookings(v) << endl;

    return 0;
}
