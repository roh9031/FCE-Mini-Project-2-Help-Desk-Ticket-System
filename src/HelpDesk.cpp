#include "HelpDesk.h"
#include <stdexcept>

HelpDesk::HelpDesk(int capacity)
    : queue_(capacity), history_(1000), nextId_(1) {}

int HelpDesk::addTicket(const std::string& name, const std::string& category,
                        int minutes, int arrival) {
    if (name.empty() || minutes <= 0 || queue_.isFull()) return -1;

    Ticket t(nextId_, name, category, minutes, arrival);
    queue_.enqueue(t);

    Action a;
    a.type = ActionType::Add;
    a.ticket = t;
    a.position = queue_.size() - 1;
    history_.push(a);

    return nextId_++;
}

bool HelpDesk::serveNext(Ticket& out) {
    if (!queue_.dequeue(out)) return false;
    served_.push_back(out);

    Action a;
    a.type = ActionType::Serve;
    a.ticket = out;
    a.position = 0;
    history_.push(a);
    return true;
}

bool HelpDesk::cancelTicket(int id, Ticket& out) {
    int pos = queue_.findById(id);
    if (pos < 0) return false;
    queue_.removeAt(pos, out);

    Action a;
    a.type = ActionType::Cancel;
    a.ticket = out;
    a.position = pos;
    history_.push(a);
    return true;
}

bool HelpDesk::undo(std::string& message) {
    Action a;
    if (!history_.pop(a)) {
        message = "Nothing to undo.";
        return false;
    }

    // Undo runs in reverse order so the queue is exactly as it was right after
    // this action That makes each reversal safe
    //   add    -> the ticket is still at the rear
    //   serve  -> the ticket is the last one in served_ and goes back to the front
    //   cancel -> its old position is valid again
    const std::string label = "#" + std::to_string(a.ticket.getId()) + " (" + a.ticket.getName() + ")";
    Ticket removed;
    switch (a.type) {
        case ActionType::Add:
            queue_.removeRear(removed);
            --nextId_;   // the id is free again so the next add reuses it
            message = "Undid add of ticket " + label + ".";
            break;
        case ActionType::Serve:
            served_.pop_back();
            queue_.pushFront(a.ticket);
            message = "Undid serve: ticket " + label + " is back at the front.";
            break;
        case ActionType::Cancel:
            queue_.insertAt(a.position, a.ticket);
            message = "Undid cancel: ticket " + label + " is back at position "
                      + std::to_string(a.position + 1) + ".";
            break;
    }
    return true;
}

const TicketQueue& HelpDesk::queue() const {
    return queue_;
}

void HelpDesk::replaceQueue(const TicketQueue& q) {
    queue_ = q;
    history_.clear();

    int maxId = 0;
    for (int i = 0; i < queue_.size(); ++i) {
        if (queue_.at(i).getId() > maxId) maxId = queue_.at(i).getId();
    }
    for (const Ticket& t : served_) {
        if (t.getId() > maxId) maxId = t.getId();
    }
    nextId_ = maxId + 1;
}

int HelpDesk::servedCount() const {
    return static_cast<int>(served_.size());
}

const Ticket& HelpDesk::servedAt(int i) const {
    if (i < 0 || i >= servedCount()) {
        throw std::out_of_range("HelpDesk::servedAt: index out of range");
    }
    return served_[i];
}

int HelpDesk::nextId() const {
    return nextId_;
}
