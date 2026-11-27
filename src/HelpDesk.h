#pragma once
#include <string>
#include <vector>
#include "Ticket.h"
#include "TicketQueue.h"
#include "ActionStack.h"

// The help desk: the waiting line (TicketQueue) the served tickets
// and the undo history (ActionStack) add / serve / cancel each push an Action; undo pops one
class HelpDesk {
public:
    explicit HelpDesk(int capacity = 100);

    // Returns the new ticket's id, or -1 if the queue is full,
    // the name is empty or minutes <= 0.
    int  addTicket(const std::string& name, const std::string& category,
                   int minutes, int arrival = 0);
    bool serveNext(Ticket& out);                 // false if nobody is waiting
    bool cancelTicket(int id, Ticket& out);      // false if id is not waiting
    bool undo(std::string& message);             // false if there is nothing to undo

    const TicketQueue& queue() const;
    void replaceQueue(const TicketQueue& q);     // after load: clears undo history next id = max id + 1
    int  servedCount() const;
    const Ticket& servedAt(int i) const;         // 0 = first served today; throws std::out_of_range
    int  nextId() const;

private:
    TicketQueue queue_;
    ActionStack history_;
    std::vector<Ticket> served_;
    int nextId_;
};
