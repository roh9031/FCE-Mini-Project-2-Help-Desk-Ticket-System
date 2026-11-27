#pragma once
#include "Ticket.h"

// FIFO queue of tickets stored in a fixed-capacity circular array
// Positions are 0 based 0 is the front (next to be served) size()-1 is the rear
class TicketQueue {
public:
    explicit TicketQueue(int capacity = 100);
    TicketQueue(const TicketQueue& other);
    TicketQueue& operator=(const TicketQueue& other);
    ~TicketQueue();

    bool isEmpty() const;
    bool isFull() const;
    int  size() const;
    int  capacity() const;

    bool enqueue(const Ticket& t);           // add at rear false if full
    bool dequeue(Ticket& out);               // remove from front false if empty
    bool peek(Ticket& out) const;            // copy of front false if empty

    const Ticket& at(int pos) const;         // throws std::out_of_range if pos not in [0 size())
    int  findById(int id) const;             // position of the ticket or -1
    int  waitBefore(int pos) const;          // sum of minutes of tickets at 0..pos-1
    int  totalMinutes() const;               // sum of minutes of all waiting tickets

    bool removeAt(int pos, Ticket& out);     // remove from any position, others keep their order
    bool insertAt(int pos, const Ticket& t); // insert so the ticket ends up at pos (0..size())
    bool pushFront(const Ticket& t);         // put a ticket back at the front
    bool removeRear(Ticket& out);            // take the last ticket off
    void clear();

private:
    Ticket* data_;
    int capacity_;
    int front_;   // array index of position 0
    int count_;

    int index(int pos) const;                // position -> array index
};
