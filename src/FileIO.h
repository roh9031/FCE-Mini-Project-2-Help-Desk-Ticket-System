#pragma once
#include <string>
#include "TicketQueue.h"

// Result of reading a CSV file of tickets
struct LoadReport {
    int loaded = 0;          // tickets put in the queue
    int skipped = 0;         // lines that were not a valid ticket (bad fields or repeated id)
    bool tooMany = false;    // the file had more tickets than the queue can hold
};

// Reads a day of tickets (id,name,category,minutes,arrival) into `out`, in file order.
// The header line and blank lines are ignored. Bad lines and repeated ids are skipped and counted.
// `out` is replaced by a new queue with room for `capacity` tickets.
// Returns false (and leaves `out` unchanged) only if the file cannot be opened.
bool loadCSV(const std::string& path, TicketQueue& out, LoadReport& report, int capacity = 100);

// Writes the waiting tickets front to rear, with a header line.
// Loading the file back gives the same queue. Returns false if the file cannot be written.
bool saveCSV(const std::string& path, const TicketQueue& q);
