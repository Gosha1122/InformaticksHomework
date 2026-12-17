#include "email.h"

Email::Email() {}

Email::Email(int m_cost, std::string sender, std::string recipient, std::string text, std::string subject):Message(m_cost, sender, recipient, text), subject(subject)
{

}

TypeMessage Email::type()
{
    return TypeMessage::EMAIL;
}

std::string Email::preview()
{
    return subject + " " + getText().substr(0, 20) + "...";
}

void Email::setSubject(const std::string &newSubject)
{
    subject = newSubject;
}
