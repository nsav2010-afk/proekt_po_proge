#include "message.h"


string type_name(MsgType t) {
    if (t == MsgType::Email) {
        return "email";
    }
    return "letter";
}

double MessageData::cost() const {
    if (type == MsgType::Email) {
        return 1.0 + 0.01 * (double)(text.size());
    }
    return 1.0 + 0.01 * (double)(text.size());
}

Message::Message(string sender, string recipient, string text)
        : sender_(sender),
          recipient_(recipient),
          text_(text) {}

const string& Message::sender() const { return sender_; }
const string& Message::recipient() const { return recipient_; }
const string& Message::text() const { return text_; }

Email::Email(string sender, string recipient, string text,
             string subject)
        : Message(sender, recipient, text),
          subject_(subject) {}

string Email::type() const { return "email"; }

double Email::cost() const {
    return 1.0 + 0.01 * (double)(text().size());
}

const string& Email::subject() const { return subject_; }

string Email::preview() const {
    string first = text().substr(0, 20);
    return subject_ + " " + first + "...";
}

MessageData Email::to_data() const {
    return {MsgType::Email, sender(), recipient(), text(), subject_};
}

Letter::Letter(string sender, string recipient, string text,
               string address)
        : Message(sender, recipient, text),
          address_(address) {}

string Letter::type() const { return "letter"; }

double Letter::cost() const {
    return 1.0 + 0.01 * (double)(text().size());
}

const string& Letter::address() const { return address_; }

MessageData Letter::to_data() const {
    return {MsgType::Letter, sender(), recipient(), text(), address_};
}