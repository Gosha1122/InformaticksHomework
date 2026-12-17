#include "messageservice.h"
#include "message.h"
#include "user.h"
#include <stdexcept>

MessageService* MessageService::getMessageService()
{
    static MessageService serv;
    return &serv;
}

void MessageService::enqueue(Message& message)
{
    message_queue.push_back(&message);
    costs += message.cost();
}

int MessageService::pending_count()
{
    return message_queue.size();
}

int MessageService::total_cost()
{
    return costs;
}

void MessageService::deliver_next()
{
    if (message_queue.empty()) {
        throw std::runtime_error("Queue is empty");
    }

    Message* message = message_queue.front();
    message_queue.pop_front();

    auto it = users.find(message->getRecipient());
    if (it == users.end()) {
        message_queue.push_front(message);
        throw std::runtime_error("Unknown recipient");
    }

    it->second->put_inbox(*message);
    costs -= message->cost();
}

void MessageService::addUser(User& user)
{
    users[user.getName()] = &user;
}

void MessageService::clear()
{
    message_queue.clear();
    users.clear();
    costs = 0;
}