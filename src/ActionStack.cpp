#include "ActionStack.h"

ActionStack::ActionStack(int capacity)
    : data_(nullptr), capacity_(capacity < 1 ? 1 : capacity), bottom_(0), count_(0) {
    data_ = new Action[capacity_];
}

ActionStack::ActionStack(const ActionStack& other)
    : data_(new Action[other.capacity_]), capacity_(other.capacity_), bottom_(0), count_(other.count_) {
    for (int i = 0; i < count_; ++i) {
        data_[i] = other.data_[(other.bottom_ + i) % other.capacity_];
    }
}

ActionStack& ActionStack::operator=(const ActionStack& other) {
    if (this != &other) {
        Action* fresh = new Action[other.capacity_];
        for (int i = 0; i < other.count_; ++i) {
            fresh[i] = other.data_[(other.bottom_ + i) % other.capacity_];
        }
        delete[] data_;
        data_ = fresh;
        capacity_ = other.capacity_;
        bottom_ = 0;
        count_ = other.count_;
    }
    return *this;
}

ActionStack::~ActionStack() {
    delete[] data_;
}

bool ActionStack::isEmpty() const { return count_ == 0; }
bool ActionStack::isFull() const { return count_ == capacity_; }
int ActionStack::size() const { return count_; }
int ActionStack::capacity() const { return capacity_; }

void ActionStack::push(const Action& a) {
    if (isFull()) {
        // Overwrite the oldest action and move the bottom up by one
        data_[bottom_] = a;
        bottom_ = (bottom_ + 1) % capacity_;
        return;
    }
    data_[(bottom_ + count_) % capacity_] = a;
    ++count_;
}

bool ActionStack::pop(Action& out) {
    if (isEmpty()) return false;
    out = data_[(bottom_ + count_ - 1) % capacity_];
    --count_;
    return true;
}

bool ActionStack::peek(Action& out) const {
    if (isEmpty()) return false;
    out = data_[(bottom_ + count_ - 1) % capacity_];
    return true;
}

void ActionStack::clear() {
    bottom_ = 0;
    count_ = 0;
}
