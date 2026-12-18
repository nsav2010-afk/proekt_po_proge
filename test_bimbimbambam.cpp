#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "message.h"
#include "messageService.h"
#include "user.h"

bool approx(double a, double b) {
    return fabs(a - b) < 1e-9;
}

TEST_CASE("Email: поля, стоимость, превью, to_data") {
    Email e("alice", "bob",
            "Hello world, this is a long text for preview testing.",
            "Greetings");
    CHECK(e.type() == "Email");
    CHECK(e.sender() == "alice");
    CHECK(e.recipient() == "bob");
    CHECK(e.subject() == "Greetings");
    CHECK(approx(e.cost(), 1.0 + 0.01 * (double)(e.text().size())));
    CHECK(e.preview() == "Greetings " + e.text().substr(0, 20) + "...");

    const Message& m = e;
    CHECK(m.type() == "Email");
    CHECK(approx(m.cost(), e.cost()));

    MessageData d = e.to_data();
    CHECK(d.type == MsgType::Email);
    CHECK(d.sender == "alice");
    CHECK(d.recipient == "bob");
    CHECK(d.extra == "Greetings");
    CHECK(approx(d.cost(), e.cost()));

    Email e2("a", "b", "short", "Sub");
    CHECK(e2.preview() == "Sub short...");
}

TEST_CASE("Letter: поля, стоимость, to_data") {
    Letter l("alice", "bob", "Some letter text", "123456");

    CHECK(l.type() == "Letter");
    CHECK(l.sender() == "alice");
    CHECK(l.recipient() == "bob");
    CHECK(l.address() == "123456");
    CHECK(approx(l.cost(), 1.0 + 0.01 * (double)(l.text().size())));

    const Message& m = l;
    CHECK(m.type() == "Letter");

    MessageData d = l.to_data();
    CHECK(d.type == MsgType::Letter);
    CHECK(d.sender == "alice");
    CHECK(d.recipient == "bob");
    CHECK(d.extra == "123456");
    CHECK(approx(d.cost(), l.cost()));
}

TEST_CASE("type_name") {
    CHECK(type_name(MsgType::Email) == "Email");
    CHECK(type_name(MsgType::Letter) == "Letter");
}

TEST_CASE("User: receive") {
    User u("bob");
    CHECK(u.name() == "bob");
    CHECK(u.inbox_size() == 0);

    u.receive(Email("alice", "bob", "text", "subj").to_data());
    CHECK(u.inbox_size() == 1);
    CHECK(u.inbox()[0].type == MsgType::Email);
    CHECK(u.inbox()[0].sender == "alice");

    u.receive(Letter("alice", "bob", "letter", "addr").to_data());
    CHECK(u.inbox_size() == 2);
    CHECK(u.inbox()[1].type == MsgType::Letter);
    CHECK(u.inbox()[1].extra == "addr");

    CHECK_THROWS_AS(
            u.receive(Email("alice", "charlie", "text", "subj").to_data()),
            invalid_argument);
    CHECK_THROWS_AS(
            u.receive(Letter("alice", "charlie", "text", "addr").to_data()),
            invalid_argument);
}

TEST_CASE("MessageService: регистрация и крайние случаи") {
    MessageService service;
    service.add_user(User("alice"));
    service.add_user(User("bob"));

    CHECK_THROWS_AS(service.add_user(User("bob")), runtime_error);
    CHECK_THROWS_AS(
            service.enqueue(Email("alice", "charlie", "text", "subj").to_data()),
            runtime_error);
    CHECK_THROWS_AS(
            service.enqueue(Letter("alice", "charlie", "text", "addr").to_data()),
            runtime_error);

    CHECK_THROWS_AS(service.deliver_next(), runtime_error);

    CHECK_THROWS_AS(service.user("nobody"), out_of_range);
}

TEST_CASE("MessageService: FIFO, стоимость, доставка") {
    MessageService service;
    service.add_user(User("alice"));
    service.add_user(User("bob"));

    Email e1("alice", "bob", "hello", "subj");
    Letter l1("bob", "alice", "letter", "addr");
    double expected = e1.cost() + l1.cost();
    service.enqueue(e1.to_data());
    service.enqueue(l1.to_data());

    CHECK(service.pending_count() == 2);
    CHECK(approx(service.total_cost(), expected));

    MessageData d1 = service.deliver_next();
    CHECK(d1.type == MsgType::Email);
    CHECK(service.pending_count() == 1);
    CHECK(approx(service.total_cost(), l1.cost()));

    const User& bob = service.user("bob");
    CHECK(bob.inbox_size() == 1);
    CHECK(bob.inbox()[0].type == MsgType::Email);
    CHECK(bob.inbox()[0].sender == "alice");

    MessageData d2 = service.deliver_next();
    CHECK(d2.type == MsgType::Letter);

    const User& alice = service.user("alice");
    CHECK(alice.inbox_size() == 1);
    CHECK(alice.inbox()[0].type == MsgType::Letter);

    CHECK(service.pending_count() == 0);
    CHECK_THROWS_AS(service.deliver_next(), runtime_error);
}

TEST_CASE("Интеграция: User::send_message + MessageService") {
    MessageService service;
    service.add_user(User("alice"));
    service.add_user(User("bob"));

    User& alice = service.user("alice");
    alice.send_message(service,
                       Email("alice", "bob", "via send", "subj").to_data());

    CHECK(service.pending_count() == 1);

    MessageData d = service.deliver_next();
    CHECK(d.type == MsgType::Email);
    CHECK(service.user("bob").inbox_size() == 1);

    CHECK_THROWS_AS(
            alice.send_message(service,
                               Email("charlie", "bob", "x", "s").to_data()),
            invalid_argument);
    CHECK_THROWS_AS(
            alice.send_message(service,
                               Letter("charlie", "bob", "x", "addr").to_data()),
            invalid_argument);
}