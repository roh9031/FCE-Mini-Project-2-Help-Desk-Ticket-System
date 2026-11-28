// Unit tests for Ticket (M1): constructors, getters and the CSV line format
#include <cassert>
#include <iostream>
#include "../src/Ticket.h"

static void testConstructors() {
    Ticket empty;
    assert(empty.getId() == 0 && empty.getName().empty() && empty.getCategory().empty());
    assert(empty.getMinutes() == 0 && empty.getArrival() == 0);

    Ticket t(4, "Mateo Lee", "Printer", 21, 12);
    assert(t.getId() == 4);
    assert(t.getName() == "Mateo Lee");
    assert(t.getCategory() == "Printer");
    assert(t.getMinutes() == 21);
    assert(t.getArrival() == 12);

    Ticket noArrival(1, "Ana", "Wi-Fi", 5);   // arrival defaults to 0
    assert(noArrival.getArrival() == 0);
}

static void testToCSV() {
    assert(Ticket(4, "Mateo Lee", "Printer", 21, 12).toCSV() == "4,Mateo Lee,Printer,21,12");
    // A comma or a quote in a field puts the field in quotes; a quote is doubled
    assert(Ticket(5, "Lee, Mateo", "Wi-Fi", 8, 0).toCSV() == "5,\"Lee, Mateo\",Wi-Fi,8,0");
    assert(Ticket(6, "Ana \"AJ\" Ruiz", "Email", 5, 3).toCSV() == "6,\"Ana \"\"AJ\"\" Ruiz\",Email,5,3");
}

static void testFromCSV() {
    Ticket t;
    assert(Ticket::fromCSV("1,Alice Okafor,Wi-Fi,18,7", t));
    assert(t.getId() == 1 && t.getName() == "Alice Okafor" && t.getCategory() == "Wi-Fi");
    assert(t.getMinutes() == 18 && t.getArrival() == 7);

    // Windows line ending and spaces around fields
    assert(Ticket::fromCSV(" 2 , Kofi Nguyen , Password , 3 , 8\r", t));
    assert(t.getId() == 2 && t.getName() == "Kofi Nguyen" && t.getCategory() == "Password");
    assert(t.getMinutes() == 3 && t.getArrival() == 8);
}

static void testRoundTrip() {
    Ticket names[] = {
        Ticket(1, "Plain Name", "Wi-Fi", 10, 0),
        Ticket(2, "Lee, Mateo", "Printer", 20, 5),
        Ticket(3, "Ana \"AJ\" Ruiz", "Account, Email", 7, 480),
    };
    for (const Ticket& a : names) {
        Ticket b;
        assert(Ticket::fromCSV(a.toCSV(), b));
        assert(b.getId() == a.getId() && b.getName() == a.getName());
        assert(b.getCategory() == a.getCategory());
        assert(b.getMinutes() == a.getMinutes() && b.getArrival() == a.getArrival());
    }
}

static void testBadLines() {
    Ticket t(9, "Keep", "Me", 9, 9);
    const char* bad[] = {
        "",                               // empty
        "id,name,category,minutes,arrival",   // header
        "1,Alice,Wi-Fi,18",               // 4 fields
        "1,Alice,Wi-Fi,18,7,extra",       // 6 fields
        "x,Alice,Wi-Fi,18,7",             // id not a number
        "1,Alice,Wi-Fi,1.5,7",            // minutes not whole
        "1,Alice,Wi-Fi,,7",               // minutes missing
        "0,Alice,Wi-Fi,18,7",             // id must be > 0
        "1,Alice,Wi-Fi,0,7",              // minutes must be > 0
        "1,Alice,Wi-Fi,-5,7",
        "1,Alice,Wi-Fi,18,-1",            // arrival must be >= 0
        "1,,Wi-Fi,18,7",                  // empty name
        "1,   ,Wi-Fi,18,7",
        "1,Alice,Wi-Fi,99999999999,7",    // too large for int
    };
    for (const char* line : bad) {
        assert(!Ticket::fromCSV(line, t));
    }
    // A failed read leaves the ticket unchanged
    assert(t.getId() == 9 && t.getName() == "Keep");
}

static void testToString() {
    assert(Ticket(3, "Zoe Kim", "Password", 3, 8).toString() == "#3  Zoe Kim  [Password]  3 min");
}

int main() {
    testConstructors();
    testToCSV();
    testFromCSV();
    testRoundTrip();
    testBadLines();
    testToString();
    std::cout << "test_ticket: all tests passed\n";
    return 0;
}
