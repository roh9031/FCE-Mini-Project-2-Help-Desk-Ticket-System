// Unit tests for ActionStack (M1): empty one element full LIFO order
#include <cassert>
#include <iostream>
#include "../src/ActionStack.h"

static Action make(int id, ActionType type = ActionType::Add, int position = 0) {
    Action a;
    a.type = type;
    a.ticket = Ticket(id, "Student", "Printer", 10, 0);
    a.position = position;
    return a;
}

static void testEmpty() {
    ActionStack s(3);
    Action a;
    assert(s.isEmpty());
    assert(!s.isFull());
    assert(s.size() == 0);
    assert(!s.pop(a));
    assert(!s.peek(a));
}

static void testOneElement() {
    ActionStack s(3);
    Action a;
    s.push(make(7, ActionType::Cancel, 2));
    assert(s.size() == 1);
    assert(s.peek(a) && a.ticket.getId() == 7);
    assert(s.size() == 1);   // peek does not remove
    assert(s.pop(a));
    assert(a.ticket.getId() == 7 && a.type == ActionType::Cancel && a.position == 2);
    assert(s.isEmpty());
}

static void testLifo() {
    ActionStack s(5);
    Action a;
    s.push(make(1)); s.push(make(2)); s.push(make(3));
    assert(s.pop(a) && a.ticket.getId() == 3);
    assert(s.pop(a) && a.ticket.getId() == 2);
    assert(s.pop(a) && a.ticket.getId() == 1);
    assert(!s.pop(a));
}

static void testFullDropsOldest() {
    ActionStack s(3);
    Action a;
    s.push(make(1)); s.push(make(2)); s.push(make(3));
    assert(s.isFull());
    s.push(make(4));                 // drops 1 keeps the newest three
    assert(s.isFull() && s.size() == 3);
    assert(s.pop(a) && a.ticket.getId() == 4);
    assert(s.pop(a) && a.ticket.getId() == 3);
    assert(s.pop(a) && a.ticket.getId() == 2);
    assert(s.isEmpty());

    // Keep overflowing many times then refill after emptying
    for (int id = 1; id <= 20; ++id) s.push(make(id));
    assert(s.pop(a) && a.ticket.getId() == 20);
    s.push(make(21));
    assert(s.pop(a) && a.ticket.getId() == 21);
    assert(s.pop(a) && a.ticket.getId() == 19);
    assert(s.pop(a) && a.ticket.getId() == 18);
    assert(s.isEmpty());
}

static void testClearAndCopy() {
    ActionStack s(3);
    Action a;
    s.push(make(1)); s.push(make(2)); s.push(make(3)); s.push(make(4));
    ActionStack copy(s);
    s.clear();
    assert(s.isEmpty());
    assert(copy.size() == 3);
    assert(copy.pop(a) && a.ticket.getId() == 4);
    assert(copy.pop(a) && a.ticket.getId() == 3);
}

int main() {
    testEmpty();
    testOneElement();
    testLifo();
    testFullDropsOldest();
    testClearAndCopy();
    std::cout << "test_stack: all tests passed\n";
    return 0;
}
