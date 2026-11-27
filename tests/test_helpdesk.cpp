// Unit tests for HelpDesk (M2, M3): add serve cancel at front/middle/rear and undo
#include <cassert>
#include <iostream>
#include <string>
#include "../src/HelpDesk.h"

// Same ids names and minutes in the same order
static bool sameQueue(const TicketQueue& a, const TicketQueue& b) {
    if (a.size() != b.size()) return false;
    for (int i = 0; i < a.size(); ++i) {
        if (a.at(i).getId() != b.at(i).getId() ||
            a.at(i).getName() != b.at(i).getName() ||
            a.at(i).getMinutes() != b.at(i).getMinutes()) {
            return false;
        }
    }
    return true;
}

static void expectIds(const HelpDesk& d, const std::initializer_list<int>& ids) {
    const TicketQueue& q = d.queue();
    assert(q.size() == static_cast<int>(ids.size()));
    int pos = 0;
    for (int id : ids) assert(q.at(pos++).getId() == id);
}

static HelpDesk deskWith(int n) {
    HelpDesk d(10);
    for (int i = 1; i <= n; ++i) d.addTicket("Student " + std::to_string(i), "Wi-Fi", i * 5);
    return d;
}

static void testAddAndServe() {
    HelpDesk d(3);
    assert(d.addTicket("Alice", "Password", 5) == 1);
    assert(d.addTicket("Bob", "Printer", 20) == 2);
    assert(d.addTicket("Chen", "Wi-Fi", 10) == 3);
    assert(d.addTicket("Diya", "Email", 5) == -1);   // full
    assert(d.addTicket("", "Email", 5) == -1);       // bad input
    assert(d.addTicket("Eve", "Email", 0) == -1);
    expectIds(d, {1, 2, 3});

    Ticket t;
    assert(d.serveNext(t) && t.getId() == 1);
    assert(d.servedCount() == 1 && d.servedAt(0).getId() == 1);
    expectIds(d, {2, 3});
    assert(d.serveNext(t) && d.serveNext(t));
    assert(!d.serveNext(t));                         // empty
    assert(d.servedCount() == 3);
}

static void testCancel() {
    Ticket t;
    HelpDesk d = deskWith(5);
    assert(d.cancelTicket(1, t) && t.getId() == 1);  // front
    expectIds(d, {2, 3, 4, 5});
    assert(d.cancelTicket(3, t) && t.getId() == 3);  // middle
    expectIds(d, {2, 4, 5});
    assert(d.cancelTicket(5, t) && t.getId() == 5);  // rear
    expectIds(d, {2, 4});
    assert(!d.cancelTicket(3, t));                   // already gone
    assert(!d.cancelTicket(99, t));
}

static void testUndoEachAction() {
    Ticket t;
    std::string msg;
    HelpDesk d = deskWith(3);

    // Undo add: ticket leaves the rear and its id is reused
    assert(d.addTicket("Late", "Email", 5) == 4);
    assert(d.undo(msg));
    expectIds(d, {1, 2, 3});
    assert(d.addTicket("Late", "Email", 5) == 4);
    assert(d.undo(msg));

    // Undo serve: ticket goes back to the front and leaves the served list
    d.serveNext(t);
    assert(d.undo(msg));
    expectIds(d, {1, 2, 3});
    assert(d.servedCount() == 0);

    // Undo cancel at the front middle and rear: ticket returns to its old position
    for (int id = 1; id <= 3; ++id) {
        assert(d.cancelTicket(id, t));
        assert(d.undo(msg));
        expectIds(d, {1, 2, 3});
    }
}

static void testThreeUndosRestoreQueue() {   // M3 checkpoint
    Ticket t;
    std::string msg;
    HelpDesk d = deskWith(5);
    TicketQueue before(d.queue());

    d.addTicket("Zoe", "Software", 15);
    d.cancelTicket(3, t);
    d.serveNext(t);
    expectIds(d, {2, 4, 5, 6});

    assert(d.undo(msg));
    assert(d.undo(msg));
    assert(d.undo(msg));
    assert(sameQueue(d.queue(), before));
    assert(d.servedCount() == 0);
    assert(d.nextId() == 6);

    // Another mix: serve serve cancel the rear
    d.serveNext(t); d.serveNext(t); d.cancelTicket(5, t);
    d.undo(msg); d.undo(msg); d.undo(msg);
    assert(sameQueue(d.queue(), before));
}

static void testNothingToUndoAndReplace() {
    std::string msg;
    HelpDesk d;
    assert(!d.undo(msg));
    assert(msg == "Nothing to undo.");

    d.addTicket("Alice", "Password", 5);
    TicketQueue loaded(10);
    loaded.enqueue(Ticket(7, "Bob", "Printer", 20, 0));
    loaded.enqueue(Ticket(12, "Chen", "Wi-Fi", 10, 5));
    d.replaceQueue(loaded);
    assert(sameQueue(d.queue(), loaded));
    assert(!d.undo(msg));                            // history cleared by load
    assert(d.addTicket("Diya", "Email", 5) == 13);   // max id + 1
}

int main() {
    testAddAndServe();
    testCancel();
    testUndoEachAction();
    testThreeUndosRestoreQueue();
    testNothingToUndoAndReplace();
    std::cout << "test_helpdesk: all tests passed\n";
    return 0;
}
