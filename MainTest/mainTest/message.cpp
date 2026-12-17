#include "message.h"

Message::Message() {}

Message::Message(int m_cost, std::string sender, std::string recipient, std::string text):sender(sender), recipient(recipient), text(text), m_cost(m_cost)
{

}

int Message::cost()
{
    return m_cost;
}

void Message::setCost(int newCost)
{
    m_cost = newCost;
}

std::string Message::getText() const
{
    return text;
}

void Message::setText(const std::string &newText)
{
    text = newText;
}

std::string Message::getRecipient() const
{
    return recipient;
}

void Message::setRecipient(const std::string &newRecipient)
{
    recipient = newRecipient;
}

std::string Message::getSender() const
{
    return sender;
}

void Message::setSender(const std::string &newSender)
{
    sender = newSender;
}
