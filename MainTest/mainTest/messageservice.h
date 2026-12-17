#ifndef MESSAGESERVICE_H
#define MESSAGESERVICE_H

#include <deque>
#include <map>
#include <string>

class Message;
class User;

class MessageService
{
public:
    MessageService(const MessageService&) = delete;
    MessageService& operator=(const MessageService&) = delete;
    MessageService(MessageService&&) = delete;
    MessageService& operator=(MessageService&&) = delete;

    static MessageService* getMessageService();

    void enqueue(Message& message);
    int pending_count();
    int total_cost();
    void deliver_next();

    void addUser(User& user);
    void clear();

private:
    MessageService() = default;
    ~MessageService() = default;

    std::deque<Message*> message_queue;
    std::map<std::string, User*> users;

    int costs = 0;
};

#endif