#pragma once

#include <deque>
#include <string>

#include "message.h"

class MessageService;

class User {
private:
    string name_;
    deque<MessageData> inbox_;

public:
    explicit User(string name);

    const string& name() const;
    int inbox_size() const;
    const deque<MessageData>& inbox() const;

    void receive(MessageData msg);
    void send_message(MessageService& service, MessageData msg);
};