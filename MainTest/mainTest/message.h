#ifndef MESSAGE_H
#define MESSAGE_H

#include <string>
#include "typemessage.h"

class Message
{
public:
    Message();
    Message(int m_cost, std::string sender, std::string recipient, std::string text);

    virtual TypeMessage type() = 0;

    int cost();

    void setCost(int newCost);

    std::string getText() const;

    void setText(const std::string &newText);

    std::string getRecipient() const;
    void setRecipient(const std::string &newRecipient);

    std::string getSender() const;
    void setSender(const std::string &newSender);

private:
    std::string sender;
    std::string recipient;
    std::string text;

    int m_cost = 0;

};

#endif // MESSAGE_H
