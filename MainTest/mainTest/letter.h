#ifndef LETTER_H
#define LETTER_H

#include <string>
#include "message.h"

class Letter: public Message
{
public:
    Letter();
    Letter(int m_cost, std::string sender, std::string recipient, std::string text, int addres);
    TypeMessage type();

private:
    int addres;
};

#endif // LETTER_H
