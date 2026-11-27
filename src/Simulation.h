#pragma once
#include "TicketQueue.h"

struct SimResult {
    double averageWait;   // minutes from arrival until an agent starts on the ticket
    int    longestWait;   // minutes
    int    served;        // tickets served
};

// Serves a day of tickets in queue order (first come first served) with `agents` agents
// Each ticket goes to the agent who is free first; it starts at max(arrival, agent free time)
// The day's tickets must be in arrival order (as in the CSV). agents < 1 -> all zeros
SimResult simulate(const TicketQueue& day, int agents);
