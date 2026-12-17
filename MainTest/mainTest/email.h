#ifndef EMAIL_H
#define EMAIL_H

#include "message.h"

class Email: public Message
{
public:
    Email();
    Email(int m_cost, std::string sender, std::string recipient, std::string text, std::string subject);

    TypeMessage type();
    std::string preview();
    void setSubject(const std::string &newSubject);

private:
    std::string subject;
};

#endif // EMAIL_H
