#include "letter.h"

Letter::Letter() {}

Letter::Letter(int m_cost, std::string sender, std::string recipient, std::string text, int addres):Message(m_cost, sender, recipient, text), addres(addres)
{

}

TypeMessage Letter::type()
{
    return TypeMessage::LETTER;
}
