// Unit tests for TicketQueue (M1): empty one element full wrap around
// and removeAt / insertAt at the front middle and rear
#include <cassert>
#include <iostream>
#include <stdexcept>
#include "../src/TicketQueue.h"

static Ticket make(int id, int minutes = 10) {
    return Ticket(id, "Student " + std::to_string(id), "Wi-Fi", minutes, 0);
}

// Checks that the queue holds exactly these ids front to rear
static void expectIds(const TicketQueue& q, const std::initializer_list<int>& ids) {
    assert(q.size() == static_cast<int>(ids.size()));
    int pos = 0;
    for (int id : ids) {
        assert(q.at(pos).getId() == id);
        ++pos;
    }
}

static void testEmpty() {
    TicketQueue q(5);
    Ticket t;
    assert(q.isEmpty());
    assert(!q.isFull());
    assert(q.size() == 0);
    assert(q.capacity() == 5);
    assert(!q.dequeue(t));
    assert(!q.peek(t));
    assert(!q.removeAt(0, t));
    assert(!q.removeRear(t));
    assert(q.findById(1) == -1);
    assert(q.totalMinutes() == 0);
    assert(q.waitBefore(0) == 0);
    bool threw = false;
    try { q.at(0); } catch (const std::out_of_range&) { threw = true; }
    assert(threw);
}

static void testOneElement() {
    TicketQueue q(5);
    Ticket t;
    assert(q.enqueue(make(1, 7)));
    assert(!q.isEmpty());
    assert(q.size() == 1);
    assert(q.peek(t) && t.getId() == 1);
    assert(q.findById(1) == 0);
    assert(q.totalMinutes() == 7);
    assert(q.dequeue(t) && t.getId() == 1 && t.getMinutes() == 7);
    assert(q.isEmpty());
}

static void testFull() {
    TicketQueue q(3);
    assert(q.enqueue(make(1)));
    assert(q.enqueue(make(2)));
    assert(q.enqueue(make(3)));
    assert(q.isFull());
    assert(!q.enqueue(make(4)));
    assert(!q.insertAt(1, make(4)));
    assert(!q.pushFront(make(4)));
    expectIds(q, {1, 2, 3});
}

static void testWrapAround() {
    TicketQueue q(3);
    Ticket t;
    int nextIn = 1, nextOut = 1;
    // Push the front and rear around the array several times
    for (int round = 0; round < 10; ++round) {
        while (!q.isFull()) assert(q.enqueue(make(nextIn++)));
        assert(q.dequeue(t) && t.getId() == nextOut++);
        assert(q.dequeue(t) && t.getId() == nextOut++);
    }
    expectIds(q, {nextOut});
}

static void testRemoveAt() {
    Ticket t;
    // Front middle rear on a fresh queue
    TicketQueue q(10);
    for (int id = 1; id <= 5; ++id) q.enqueue(make(id));
    assert(q.removeAt(0, t) && t.getId() == 1);
    expectIds(q, {2, 3, 4, 5});
    assert(q.removeAt(1, t) && t.getId() == 3);
    expectIds(q, {2, 4, 5});
    assert(q.removeAt(2, t) && t.getId() == 5);
    expectIds(q, {2, 4});
    assert(!q.removeAt(2, t));
    assert(!q.removeAt(-1, t));

    // Same after the queue has wrapped around the end of the array
    TicketQueue w(4);
    for (int id = 1; id <= 4; ++id) w.enqueue(make(id));
    w.dequeue(t); w.dequeue(t);
    w.enqueue(make(5)); w.enqueue(make(6));   // array now wraps: [5 6 3 4]
    expectIds(w, {3, 4, 5, 6});
    assert(w.removeAt(1, t) && t.getId() == 4);
    expectIds(w, {3, 5, 6});
}

static void testInsertAt() {
    TicketQueue q(10);
    q.enqueue(make(2));
    q.enqueue(make(4));
    assert(q.insertAt(0, make(1)));   // front
    expectIds(q, {1, 2, 4});
    assert(q.insertAt(2, make(3)));   // middle
    expectIds(q, {1, 2, 3, 4});
    assert(q.insertAt(4, make(5)));   // rear (== size)
    expectIds(q, {1, 2, 3, 4, 5});
    assert(!q.insertAt(7, make(9)));  // past the rear

    // After wrap around
    TicketQueue w(4);
    Ticket t;
    for (int id = 1; id <= 3; ++id) w.enqueue(make(id));
    w.dequeue(t); w.dequeue(t);
    w.enqueue(make(4)); w.enqueue(make(6));
    assert(w.insertAt(2, make(5)));
    expectIds(w, {3, 4, 5, 6});
}

static void testPushFrontRemoveRear() {
    TicketQueue q(4);
    Ticket t;
    q.enqueue(make(2));
    assert(q.pushFront(make(1)));     // front wraps from index 0 to the end
    expectIds(q, {1, 2});
    assert(q.removeRear(t) && t.getId() == 2);
    expectIds(q, {1});
}

static void testWaits() {
    TicketQueue q(5);
    q.enqueue(make(1, 5));
    q.enqueue(make(2, 10));
    q.enqueue(make(3, 20));
    assert(q.waitBefore(0) == 0);
    assert(q.waitBefore(1) == 5);
    assert(q.waitBefore(2) == 15);
    assert(q.totalMinutes() == 35);
}

static void testCopy() {
    TicketQueue q(3);
    Ticket t;
    q.enqueue(make(1)); q.enqueue(make(2)); q.dequeue(t); q.enqueue(make(3)); q.enqueue(make(4));
    TicketQueue copy(q);
    TicketQueue assigned(1);
    assigned = q;
    q.clear();
    assert(q.isEmpty());
    expectIds(copy, {2, 3, 4});        // deep copies are unaffected
    expectIds(assigned, {2, 3, 4});
    assert(assigned.capacity() == 3);
}

int main() {
    testEmpty();
    testOneElement();
    testFull();
    testWrapAround();
    testRemoveAt();
    testInsertAt();
    testPushFrontRemoveRear();
    testWaits();
    testCopy();
    std::cout << "test_queue: all tests passed\n";
    return 0;
}
