#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include <string>
#include <type_traits>

#include "message.h"
#include "email.h"
#include "letter.h"
#include "user.h"
#include "messageservice.h"
#include "typemessage.h"

TEST_CASE("Message - абстрактный")
{
    static_assert(std::is_abstract<Message>::value, "Message must be abstract");
    static_assert(std::is_base_of<Message, Email>::value, "Email must inherit Message");
    static_assert(std::is_base_of<Message, Letter>::value, "Letter must inherit Message");
    CHECK(true);
}

TEST_CASE("Поля и методы Email")
{
    Email email(15, "alice", "bob", "01234567890123456789012345", "Subj");

    CHECK(email.type() == TypeMessage::EMAIL);
    CHECK(email.cost() == 15);
    CHECK(email.getSender() == "alice");
    CHECK(email.getRecipient() == "bob");
    CHECK(email.getText() == "01234567890123456789012345");
    CHECK(email.preview() == "Subj 01234567890123456789...");

    email.setCost(20);
    email.setSender("carol");
    email.setRecipient("dave");
    email.setText("short");
    email.setSubject("New");

    CHECK(email.cost() == 20);
    CHECK(email.getSender() == "carol");
    CHECK(email.getRecipient() == "dave");
    CHECK(email.getText() == "short");
    CHECK(email.preview() == "New short...");
}

TEST_CASE("Поля и методы объекта Letter")
{
    Letter letter(25, "alice", "bob", "text", 123456);

    CHECK(letter.type() == TypeMessage::LETTER);
    CHECK(letter.cost() == 25);
    CHECK(letter.getSender() == "alice");
    CHECK(letter.getRecipient() == "bob");
    CHECK(letter.getText() == "text");

    letter.setCost(30);
    letter.setSender("carol");
    letter.setRecipient("dave");
    letter.setText("new text");

    CHECK(letter.cost() == 30);
    CHECK(letter.getSender() == "carol");
    CHECK(letter.getRecipient() == "dave");
    CHECK(letter.getText() == "new text");
}

TEST_CASE("Сравнение пользователя")
{
    User a("user_a");
    User b("user_b");

    CHECK(a.getName() == "user_a");
    CHECK(b.getName() == "user_b");
    CHECK(b > a);
    CHECK_FALSE(a > b);
}

TEST_CASE("Пользователь создает сообщения")
{
    MessageService* service = MessageService::getMessageService();
    service->clear();

    User sender("user_sender_send_message");
    User recipient("user_recipient_send_message");

    int before = service->total_cost();

    sender.send_message("hello", "user_recipient_send_message", 7, std::string("subj"));
    CHECK(service->total_cost() == before + 7);

    before = service->total_cost();

    sender.send_message("hello", "user_recipient_send_message", 9, 123456);
    CHECK(service->total_cost() == before + 9);
}

TEST_CASE("MessageService: постановка в очередь, количество ожидающих задач и общая стоимость")
{
    MessageService* service = MessageService::getMessageService();
    service->clear();

    User sender("service_sender");
    User recipient("service_recipient");
    service->addUser(recipient);

    Email email(11, "service_sender", "service_recipient", "text", "subj");
    Letter letter(22, "service_sender", "service_recipient", "text", 123456);

    CHECK(service->pending_count() == 0);
    CHECK(service->total_cost() == 0);

    service->enqueue(email);
    CHECK(service->pending_count() == 1);
    CHECK(service->total_cost() == 11);

    service->enqueue(letter);
    CHECK(service->pending_count() == 2);
    CHECK(service->total_cost() == 33);
}

TEST_CASE("MessageService deliver_next")
{
    MessageService* service = MessageService::getMessageService();
    service->clear();

    User sender("deliver_sender");
    User recipient("deliver_recipient");
    service->addUser(recipient);

    Email email(13, "deliver_sender", "deliver_recipient", "text", "subj");
    service->enqueue(email);

    CHECK(service->pending_count() == 1);
    CHECK(service->total_cost() == 13);

    service->deliver_next();

    CHECK(service->pending_count() == 0);
    CHECK(service->total_cost() == 0);
}

TEST_CASE("MessageService deliver_next удаляет сообщение из очереди")
{
    MessageService* service = MessageService::getMessageService();
    service->clear();

    User sender("deliver_multi_sender");
    User recipient("deliver_multi_recipient");
    service->addUser(recipient);

    Email first(10, "deliver_multi_sender", "deliver_multi_recipient", "one", "s1");
    Letter second(20, "deliver_multi_sender", "deliver_multi_recipient", "two", 111111);
    service->enqueue(first);
    service->enqueue(second);

    CHECK(service->pending_count() == 2);
    CHECK(service->total_cost() == 30);

    service->deliver_next();
    CHECK(service->pending_count() == 1);
    CHECK(service->total_cost() == 20);

    service->deliver_next();
    CHECK(service->pending_count() == 0);
    CHECK(service->total_cost() == 0);
}

TEST_CASE("Граничные случаи для MessageService")
{
    MessageService* service = MessageService::getMessageService();
    service->clear();

    CHECK_THROWS(service->deliver_next());

    User recipient("extreme_recipient");
    service->addUser(recipient);

    Email email(5, "extreme_sender", "unknown_recipient", "text", "subj");
    service->enqueue(email);

    CHECK(service->pending_count() == 1);
    CHECK(service->total_cost() == 5);

    CHECK_THROWS(service->deliver_next());

    CHECK(service->pending_count() == 1);
    CHECK(service->total_cost() == 5);
}

TEST_CASE("MessageService clear сбрасывает количество пользователей очереди и стоимость.")
{
    MessageService* service = MessageService::getMessageService();
    service->clear();

    User recipient("clear_recipient");
    service->addUser(recipient);

    Email email(7, "clear_sender", "clear_recipient", "text", "subj");
    service->enqueue(email);

    CHECK(service->pending_count() == 1);
    CHECK(service->total_cost() == 7);

    service->clear();

    CHECK(service->pending_count() == 0);
    CHECK(service->total_cost() == 0);
    CHECK_THROWS(service->deliver_next());
}