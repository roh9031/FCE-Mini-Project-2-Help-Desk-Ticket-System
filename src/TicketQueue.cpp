#include "TicketQueue.h"
#include <stdexcept>

TicketQueue::TicketQueue(int capacity)
    : data_(nullptr), capacity_(capacity < 1 ? 1 : capacity), front_(0), count_(0) {
    data_ = new Ticket[capacity_];
}

TicketQueue::TicketQueue(const TicketQueue& other)
    : data_(new Ticket[other.capacity_]), capacity_(other.capacity_), front_(0), count_(other.count_) {
    // Copy in queue order so the copy starts at index 0
    for (int i = 0; i < count_; ++i) {
        data_[i] = other.at(i);
    }
}

TicketQueue& TicketQueue::operator=(const TicketQueue& other) {
    if (this != &other) {
        Ticket* fresh = new Ticket[other.capacity_];
        for (int i = 0; i < other.count_; ++i) {
            fresh[i] = other.at(i);
        }
        delete[] data_;
        data_ = fresh;
        capacity_ = other.capacity_;
        front_ = 0;
        count_ = other.count_;
    }
    return *this;
}

TicketQueue::~TicketQueue() {
    delete[] data_;
}

int TicketQueue::index(int pos) const {
    return (front_ + pos) % capacity_;
}

bool TicketQueue::isEmpty() const { return count_ == 0; }
bool TicketQueue::isFull() const { return count_ == capacity_; }
int TicketQueue::size() const { return count_; }
int TicketQueue::capacity() const { return capacity_; }

bool TicketQueue::enqueue(const Ticket& t) {
    if (isFull()) return false;
    data_[index(count_)] = t;
    ++count_;
    return true;
}

bool TicketQueue::dequeue(Ticket& out) {
    if (isEmpty()) return false;
    out = data_[front_];
    front_ = (front_ + 1) % capacity_;
    --count_;
    return true;
}

bool TicketQueue::peek(Ticket& out) const {
    if (isEmpty()) return false;
    out = data_[front_];
    return true;
}

const Ticket& TicketQueue::at(int pos) const {
    if (pos < 0 || pos >= count_) {
        throw std::out_of_range("TicketQueue::at: position out of range");
    }
    return data_[index(pos)];
}

int TicketQueue::findById(int id) const {
    for (int pos = 0; pos < count_; ++pos) {
        if (data_[index(pos)].getId() == id) return pos;
    }
    return -1;
}

int TicketQueue::waitBefore(int pos) const {
    if (pos < 0) pos = 0;
    if (pos > count_) pos = count_;
    int sum = 0;
    for (int i = 0; i < pos; ++i) {
        sum += data_[index(i)].getMinutes();
    }
    return sum;
}

int TicketQueue::totalMinutes() const {
    return waitBefore(count_);
}

bool TicketQueue::removeAt(int pos, Ticket& out) {
    if (pos < 0 || pos >= count_) return false;
    out = data_[index(pos)];
    // Close the gap shift every ticket behind pos one step toward the front
    for (int i = pos; i < count_ - 1; ++i) {
        data_[index(i)] = data_[index(i + 1)];
    }
    --count_;
    return true;
}

bool TicketQueue::insertAt(int pos, const Ticket& t) {
    if (isFull() || pos < 0 || pos > count_) return false;
    // Open a gap shift every ticket from pos to the rear one step back
    for (int i = count_; i > pos; --i) {
        data_[index(i)] = data_[index(i - 1)];
    }
    data_[index(pos)] = t;
    ++count_;
    return true;
}

bool TicketQueue::pushFront(const Ticket& t) {
    if (isFull()) return false;
    front_ = (front_ - 1 + capacity_) % capacity_;
    data_[front_] = t;
    ++count_;
    return true;
}

bool TicketQueue::removeRear(Ticket& out) {
    if (isEmpty()) return false;
    out = data_[index(count_ - 1)];
    --count_;
    return true;
}

void TicketQueue::clear() {
    front_ = 0;
    count_ = 0;
}
