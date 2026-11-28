#pragma once
#include <ostream>
#include <string>
#include <vector>
#include "TicketQueue.h"
#include "HelpDesk.h"
#include "Simulation.h"

// Where a ticket is in the line and how long it will wait
struct SearchHit {
    int position = -1;   // 0 based (0 = front); printed as position + 1
    int wait = 0;        // estimated wait = sum of minutes of the tickets in front of it
    Ticket ticket;
};

// search id: false if no waiting ticket has this id
bool searchById(const TicketQueue& q, int id, SearchHit& hit);

// search name: every waiting ticket whose name contains `text`, ignoring upper/lower case,
// front to rear (one student can have more than one ticket)
std::vector<SearchHit> searchByName(const TicketQueue& q, const std::string& text);

// print: waiting tickets front to rear with each one's wait, then the count and total minutes
void printQueue(std::ostream& os, const TicketQueue& q);

// One search result line
void printHit(std::ostream& os, const SearchHit& hit);

// served: tickets served today, in the order they were served
void printServed(std::ostream& os, const HelpDesk& desk);

// simulate: table of tickets served, average wait and longest wait for each agent count
void printSimulation(std::ostream& os, const std::vector<int>& agents,
                     const std::vector<SimResult>& results);
