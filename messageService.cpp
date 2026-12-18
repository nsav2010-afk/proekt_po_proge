#include "messageService.h"

#include <stdexcept>

void MessageService::add_user(User user) {
    string name = user.name();
    if (users_.find(name) != users_.end()) {
        throw runtime_error("this user already exists");
    }
    users_.emplace(name, user);
}

void MessageService::enqueue(MessageData msg) {
    if (users_.find(msg.recipient) == users_.end()) {
        throw runtime_error("recipient not registered");
    }
    message_queue_.push_back(msg);
}

int MessageService::pending_count() const {
    return message_queue_.size();
}

double MessageService::total_cost() const {
    double sum = 0.0;
    for (const MessageData& msg : message_queue_) {
        sum += msg.cost();
    }
    return sum;
}

MessageData MessageService::deliver_next() {
    if (message_queue_.empty()) {
        throw runtime_error("queue is empty");
    }

    MessageData msg = message_queue_.front();
    message_queue_.pop_front();

    auto it = users_.find(msg.recipient);
    if (it == users_.end()) {
        throw runtime_error("recipient not registered");
    }

    it->second.receive(msg);
    return it->second.inbox().back();
}

User& MessageService::user(const string& name) {
    auto it = users_.find(name);
    if (it == users_.end()) {
        throw out_of_range("user not found");
    }
    return it->second;
}

const User& MessageService::user(const string& name) const {
    auto it = users_.find(name);
    if (it == users_.end()) {
        throw out_of_range("user not found");
    }
    return it->second;
}