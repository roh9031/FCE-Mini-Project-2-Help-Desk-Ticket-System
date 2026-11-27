#include "Simulation.h"
#include <vector>

SimResult simulate(const TicketQueue& day, int agents) {
    SimResult result{0.0, 0, 0};
    if (agents < 1) return result;

    TicketQueue line(day);                // work on a copy the caller's queue is unchanged
    std::vector<int> freeAt(agents, 0);   // minute at which each agent becomes free
    long long totalWait = 0;

    Ticket t;
    while (line.dequeue(t)) {
        // Pick the agent who is free earliest
        int best = 0;
        for (int i = 1; i < agents; ++i) {
            if (freeAt[i] < freeAt[best]) best = i;
        }
        int start = freeAt[best] > t.getArrival() ? freeAt[best] : t.getArrival();
        int wait = start - t.getArrival();
        freeAt[best] = start + t.getMinutes();

        totalWait += wait;
        if (wait > result.longestWait) result.longestWait = wait;
        ++result.served;
    }

    if (result.served > 0) {
        result.averageWait = static_cast<double>(totalWait) / result.served;
    }
    return result;
}
