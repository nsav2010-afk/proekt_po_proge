#pragma once

#include <deque>
#include <string>
#include <unordered_map>

#include "message.h"
#include "user.h"

class MessageService {
private:
    deque<MessageData> message_queue_;
    unordered_map<string, User> users_;

public:
    void add_user(User user);
    void enqueue(MessageData msg);

    int pending_count() const;
    double total_cost() const;

    MessageData deliver_next();

    User& user(const string& name);
    const User& user(const string& name) const;
};