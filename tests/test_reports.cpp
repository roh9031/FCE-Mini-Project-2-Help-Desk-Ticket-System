// Unit tests for search and print (F3, F4)
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include "../src/Reports.h"

// Line of 4: minutes 10, 20, 5, 15 -> waits 0, 10, 30, 35; total 50
static TicketQueue sampleLine() {
    TicketQueue q(10);
    q.enqueue(Ticket(1, "Alice Okafor", "Wi-Fi", 10, 0));
    q.enqueue(Ticket(2, "Kofi Nguyen", "Printer", 20, 1));
    q.enqueue(Ticket(3, "Zoe Kim", "Password", 5, 2));
    q.enqueue(Ticket(4, "Alice Lee", "Email", 15, 3));
    return q;
}

static bool contains(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

static void testSearchById() {
    TicketQueue q = sampleLine();
    SearchHit h;
    assert(searchById(q, 1, h) && h.position == 0 && h.wait == 0);    // front
    assert(searchById(q, 3, h) && h.position == 2 && h.wait == 30);   // middle
    assert(searchById(q, 4, h) && h.position == 3 && h.wait == 35);   // rear
    assert(h.ticket.getName() == "Alice Lee");
    assert(!searchById(q, 99, h));
    assert(!searchById(TicketQueue(3), 1, h));                        // empty queue
}

static void testSearchByName() {
    TicketQueue q = sampleLine();

    std::vector<SearchHit> hits = searchByName(q, "alice");           // upper/lower case ignored
    assert(hits.size() == 2);
    assert(hits[0].ticket.getId() == 1 && hits[0].position == 0 && hits[0].wait == 0);
    assert(hits[1].ticket.getId() == 4 && hits[1].position == 3 && hits[1].wait == 35);

    hits = searchByName(q, "NGUYEN");
    assert(hits.size() == 1 && hits[0].position == 1 && hits[0].wait == 10);

    assert(searchByName(q, "Zoe Kim").size() == 1);                   // full name
    assert(searchByName(q, "Bob").empty());
    assert(searchByName(q, "").empty());
}

static void testSearchAfterWrapAround() {
    // Wait must follow queue positions even when the array has wrapped
    TicketQueue q(3);
    Ticket t;
    q.enqueue(Ticket(1, "A", "Wi-Fi", 10, 0));
    q.enqueue(Ticket(2, "B", "Wi-Fi", 20, 0));
    q.dequeue(t);
    q.dequeue(t);
    q.enqueue(Ticket(3, "C", "Wi-Fi", 7, 0));
    q.enqueue(Ticket(4, "D", "Wi-Fi", 8, 0));
    q.enqueue(Ticket(5, "E", "Wi-Fi", 9, 0));
    SearchHit h;
    assert(searchById(q, 5, h) && h.position == 2 && h.wait == 15);
}

static void testPrintQueue() {
    std::ostringstream out;
    printQueue(out, sampleLine());
    std::string s = out.str();
    assert(contains(s, "4 tickets waiting, 50 minutes of work in total."));
    // Front to rear order
    assert(s.find("Alice Okafor") < s.find("Kofi Nguyen"));
    assert(s.find("Kofi Nguyen") < s.find("Zoe Kim"));
    assert(s.find("Zoe Kim") < s.find("Alice Lee"));

    std::ostringstream one;
    TicketQueue single(2);
    single.enqueue(Ticket(8, "Solo", "Email", 6, 0));
    printQueue(one, single);
    assert(contains(one.str(), "1 ticket waiting, 6 minutes"));

    std::ostringstream none;
    printQueue(none, TicketQueue(2));
    assert(none.str() == "The queue is empty.\n");
}

static void testPrintHitAndServed() {
    std::ostringstream out;
    SearchHit h;
    searchById(sampleLine(), 3, h);
    printHit(out, h);
    assert(out.str() == "#3  Zoe Kim  [Password]  5 min  ->  position 3, estimated wait 30 min\n");

    HelpDesk d;
    std::ostringstream none;
    printServed(none, d);
    assert(none.str() == "No tickets served yet.\n");

    d.addTicket("Ana", "Wi-Fi", 5);
    d.addTicket("Ben", "Email", 7);
    Ticket t;
    d.serveNext(t);
    d.serveNext(t);
    std::ostringstream two;
    printServed(two, d);
    assert(contains(two.str(), "1. #1  Ana"));
    assert(contains(two.str(), "2. #2  Ben"));
    assert(contains(two.str(), "2 served, 12 minutes of work."));
}

static void testPrintSimulation() {
    std::ostringstream out;
    printSimulation(out, {1, 2}, {SimResult{43.9666, 88, 30}, SimResult{5.7333, 27, 30}});
    std::string s = out.str();
    assert(contains(s, "43.97 min") && contains(s, "88 min"));
    assert(contains(s, "5.73 min") && contains(s, "27 min"));
}

int main() {
    testSearchById();
    testSearchByName();
    testSearchAfterWrapAround();
    testPrintQueue();
    testPrintHitAndServed();
    testPrintSimulation();
    std::cout << "test_reports: all tests passed\n";
    return 0;
}
