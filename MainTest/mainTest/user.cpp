#include "user.h"
#include "message.h"
#include "letter.h"
#include "email.h"
#include "messageservice.h"

User::User(std::string name):name(name)
{
    MessageService::getMessageService()->addUser(*this);
}

void User::send_message(std::string text, std::string recipient, int cost, std::string subject)
{
    Message* message = new Email(cost, name, recipient, text, subject);
    MessageService::getMessageService()->enqueue(*message);
}

void User::send_message(std::string text, std::string recipient, int cost, int addres)
{
    Message* message = new Letter(cost, name, recipient, text, addres);
    MessageService::getMessageService()->enqueue(*message);
}

bool User::operator>(const User &user) const
{
    return this->name > user.getName();
}

void User::put_inbox(Message &message)
{
    inbox.push_back(&message);
}

std::string User::getName() const
{
    return name;
}
