// Unit tests for simulate() (M4) using small days that are easy to check on paper
#include <cassert>
#include <cmath>
#include <iostream>
#include "../src/Simulation.h"

static bool near(double a, double b) { return std::fabs(a - b) < 1e-9; }

static void testEmptyDay() {
    TicketQueue day(5);
    SimResult r = simulate(day, 1);
    assert(r.served == 0 && r.longestWait == 0 && near(r.averageWait, 0.0));
}

static void testSameArrival() {
    // Three 10 minute tickets all arriving at minute 0
    TicketQueue day(5);
    day.enqueue(Ticket(1, "A", "Wi-Fi", 10, 0));
    day.enqueue(Ticket(2, "B", "Wi-Fi", 10, 0));
    day.enqueue(Ticket(3, "C", "Wi-Fi", 10, 0));

    // 1 agent: waits 0 10 20 -> average 10 longest 20
    SimResult one = simulate(day, 1);
    assert(one.served == 3 && one.longestWait == 20 && near(one.averageWait, 10.0));

    // 2 agents: waits 0 0 10 -> average 10/3 longest 10
    SimResult two = simulate(day, 2);
    assert(two.served == 3 && two.longestWait == 10 && near(two.averageWait, 10.0 / 3));

    assert(day.size() == 3);   // the caller's queue is not changed
}

static void testIdleAgent() {
    // Agent is idle between tickets: nobody waits
    TicketQueue day(5);
    day.enqueue(Ticket(1, "A", "Printer", 5, 0));
    day.enqueue(Ticket(2, "B", "Printer", 5, 30));
    SimResult r = simulate(day, 1);
    assert(r.served == 2 && r.longestWait == 0 && near(r.averageWait, 0.0));
}

static void testTwoNeverWorse() {
    TicketQueue day(20);
    int arrivals[] = {0, 1, 2, 2, 3, 10, 11, 40, 41, 42};
    int minutes[]  = {12, 5, 20, 8, 15, 3, 25, 10, 10, 6};
    for (int i = 0; i < 10; ++i) day.enqueue(Ticket(i + 1, "S", "Software", minutes[i], arrivals[i]));
    SimResult one = simulate(day, 1);
    SimResult two = simulate(day, 2);
    assert(two.averageWait <= one.averageWait);
    assert(two.longestWait <= one.longestWait);
    assert(simulate(day, 0).served == 0);   // invalid agent count
}

int main() {
    testEmptyDay();
    testSameArrival();
    testIdleAgent();
    testTwoNeverWorse();
    std::cout << "test_simulation: all tests passed\n";
    return 0;
}
