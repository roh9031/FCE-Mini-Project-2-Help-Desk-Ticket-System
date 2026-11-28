#pragma once
#include <string>

// One help desk request: who asked, what kind of problem, how long it takes
// and when it arrived (minutes after opening, 0 = 9:00)
class Ticket {
public:
    Ticket();
    Ticket(int id, const std::string& name, const std::string& category,
           int minutes, int arrival = 0);

    int         getId() const;
    std::string getName() const;
    std::string getCategory() const;
    int         getMinutes() const;
    int         getArrival() const;

    // One CSV line in the format id,name,category,minutes,arrival
    // A name or category with a comma or a quote is written inside double quotes
    std::string toCSV() const;

    // Reads one CSV line written by toCSV (or by tools/generate_tickets.py)
    // Returns false and leaves out unchanged if the line is not a valid ticket:
    // wrong number of fields, id/minutes/arrival not whole numbers,
    // id <= 0, minutes <= 0, arrival < 0 or an empty name
    static bool fromCSV(const std::string& line, Ticket& out);

    // One line for the screen, e.g. "#3  Zoe Kim  [Password]  3 min"
    std::string toString() const;

private:
    int id_;
    std::string name_;
    std::string category_;
    int minutes_;
    int arrival_;
};
