#include "User.h"

#include <stdexcept>

#include "messageService.h"

User::User(string name) : name_(name) {}

const string& User::name() const { return name_; }

int User::inbox_size() const { return inbox_.size(); }

const deque<MessageData>& User::inbox() const { return inbox_; }

void User::receive(MessageData msg) {
    if (msg.recipient != name_) {
        throw invalid_argument("recipient not found");
    }
    inbox_.push_back(msg);
}

void User::send_message(MessageService& service, MessageData msg) {
    if (msg.sender != name_) {
        throw invalid_argument("sender not found");
    }
    service.enqueue(msg);
}