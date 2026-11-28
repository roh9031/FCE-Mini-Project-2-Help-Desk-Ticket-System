// Unit tests for loadCSV / saveCSV (M3, F7). Run from the repository's root folder
// (the last test reads data/day1.csv). Temporary files are written next to the program.
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include "../src/FileIO.h"
#include "../src/HelpDesk.h"

static void writeFile(const std::string& path, const std::string& text) {
    std::ofstream f(path);
    f << text;
}

static bool sameQueue(const TicketQueue& a, const TicketQueue& b) {
    if (a.size() != b.size()) return false;
    for (int i = 0; i < a.size(); ++i) {
        const Ticket& x = a.at(i);
        const Ticket& y = b.at(i);
        if (x.getId() != y.getId() || x.getName() != y.getName() ||
            x.getCategory() != y.getCategory() || x.getMinutes() != y.getMinutes() ||
            x.getArrival() != y.getArrival()) {
            return false;
        }
    }
    return true;
}

static void testMissingFile() {
    TicketQueue q(5);
    q.enqueue(Ticket(1, "Ana", "Wi-Fi", 5, 0));
    LoadReport rep;
    assert(!loadCSV("no_such_file_12345.csv", q, rep));
    assert(q.size() == 1);   // unchanged
}

static void testSaveLoadRoundTrip() {
    TicketQueue q(10);
    q.enqueue(Ticket(3, "Zoe Kim", "Password", 3, 8));
    q.enqueue(Ticket(7, "Lee, Mateo", "Printer", 21, 12));        // comma in the name
    q.enqueue(Ticket(9, "Ana \"AJ\" Ruiz", "Email", 6, 13));      // quotes in the name
    Ticket dropped;
    q.dequeue(dropped);                                           // make the array wrap around
    q.enqueue(Ticket(12, "Omar Khan", "Wi-Fi", 15, 20));

    assert(saveCSV("tmp_roundtrip.csv", q));
    TicketQueue back;
    LoadReport rep;
    assert(loadCSV("tmp_roundtrip.csv", back, rep));
    assert(rep.loaded == 3 && rep.skipped == 0 && !rep.tooMany);
    assert(sameQueue(q, back));
    std::remove("tmp_roundtrip.csv");
}

static void testEmptyQueue() {
    TicketQueue q(5);
    assert(saveCSV("tmp_empty.csv", q));
    TicketQueue back(5);
    back.enqueue(Ticket(1, "Old", "Wi-Fi", 5, 0));
    LoadReport rep;
    assert(loadCSV("tmp_empty.csv", back, rep));   // only the header
    assert(back.isEmpty() && rep.loaded == 0 && rep.skipped == 0);
    std::remove("tmp_empty.csv");
}

static void testBadLinesAndDuplicates() {
    writeFile("tmp_bad.csv",
              "id,name,category,minutes,arrival\r\n"   // header with Windows line ending
              "1,Alice Okafor,Wi-Fi,18,7\r\n"
              "\n"                                      // blank line: ignored, not counted
              "2,Kofi Nguyen,Wi-Fi,eleven,8\n"          // bad minutes
              "3,Zoe Kim,Password,3,8\n"
              "1,Someone Else,Email,5,9\n"              // repeated id
              "4,Mateo Lee,Printer\n"                   // missing fields
              "5,Tara Nguyen,Password,8,13\n");
    TicketQueue q;
    LoadReport rep;
    assert(loadCSV("tmp_bad.csv", q, rep));
    assert(rep.loaded == 3 && rep.skipped == 3);
    assert(q.at(0).getId() == 1 && q.at(1).getId() == 3 && q.at(2).getId() == 5);
    std::remove("tmp_bad.csv");
}

static void testNoHeaderAndTooMany() {
    writeFile("tmp_many.csv",
              "1,A,Wi-Fi,5,0\n2,B,Wi-Fi,5,1\n3,C,Wi-Fi,5,2\n4,D,Wi-Fi,5,3\n");
    TicketQueue q;
    LoadReport rep;
    assert(loadCSV("tmp_many.csv", q, rep, 3));   // room for only 3
    assert(rep.tooMany && rep.loaded == 3 && q.isFull());
    assert(q.at(0).getId() == 1 && q.at(2).getId() == 3);
    std::remove("tmp_many.csv");
}

static void testLoadIntoHelpDesk() {
    // After load the undo history is empty and the next id follows the highest id in the file
    writeFile("tmp_desk.csv", "id,name,category,minutes,arrival\n4,A,Wi-Fi,5,0\n17,B,Printer,10,3\n");
    HelpDesk desk;
    desk.addTicket("Before", "Email", 5);
    TicketQueue q;
    LoadReport rep;
    assert(loadCSV("tmp_desk.csv", q, rep));
    desk.replaceQueue(q);
    std::string msg;
    assert(!desk.undo(msg));
    assert(desk.addTicket("After", "Email", 5) == 18);
    std::remove("tmp_desk.csv");
}

static void testSampleDay() {
    TicketQueue day;
    LoadReport rep;
    assert(loadCSV("data/day1.csv", day, rep));   // run from the repository root
    assert(rep.loaded == 30 && rep.skipped == 0);
    for (int i = 0; i < day.size(); ++i) {
        assert(day.at(i).getId() == i + 1);
        if (i > 0) assert(day.at(i).getArrival() >= day.at(i - 1).getArrival());   // arrival order
    }
}

int main() {
    testMissingFile();
    testSaveLoadRoundTrip();
    testEmptyQueue();
    testBadLinesAndDuplicates();
    testNoHeaderAndTooMany();
    testLoadIntoHelpDesk();
    testSampleDay();
    std::cout << "test_fileio: all tests passed\n";
    return 0;
}
