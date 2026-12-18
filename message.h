#pragma once

#include <string>

using namespace std;

enum class MsgType {
    Email,
    Letter
};

string type_name(MsgType t);

struct MessageData {
    MsgType type;
    string sender;
    string recipient;
    string text;
    string extra;
    double cost() const;
};

class Message {
private:
    string sender_;
    string recipient_;
    string text_;

public:
    Message(string sender, string recipient, string text);
    virtual ~Message() = default;

    const string& sender() const;
    const string& recipient() const;
    const string& text() const;

    virtual string type() const = 0;
    virtual double cost() const = 0;
};

class Email : public Message {
private:
    string subject_;

public:
    Email(string sender, string recipient, string text,
          string subject);

    string type() const override;
    double cost() const override;

    const string& subject() const;
    string preview() const;

    MessageData to_data() const;
};

class Letter : public Message {
private:
    string address_;

public:
    Letter(string sender, string recipient, string text,
           string address);

    string type() const override;
    double cost() const override;

    const string& address() const;

    MessageData to_data() const;
};