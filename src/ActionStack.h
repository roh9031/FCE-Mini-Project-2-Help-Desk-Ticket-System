#pragma once
#include "Ticket.h"

enum class ActionType { Add, Serve, Cancel };

// One undoable action: what happened to which ticket and where it was in the queue
struct Action {
    ActionType type = ActionType::Add;
    Ticket ticket;
    int position = 0;   // queue position before the action (used to undo a cancel)
};

// LIFO stack of actions in a fixed capacity circular array
// When full pushing drops the OLDEST action so the newest actions stay undoable
class ActionStack {
public:
    explicit ActionStack(int capacity = 1000);
    ActionStack(const ActionStack& other);
    ActionStack& operator=(const ActionStack& other);
    ~ActionStack();

    bool isEmpty() const;
    bool isFull() const;
    int  size() const;
    int  capacity() const;

    void push(const Action& a);    // drops the oldest action if full
    bool pop(Action& out);         // false if empty
    bool peek(Action& out) const;  // false if empty
    void clear();

private:
    Action* data_;
    int capacity_;
    int bottom_;   // array index of the oldest action
    int count_;
};
