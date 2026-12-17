#ifndef USER_H
#define USER_H

#include <string>
#include <vector>

class Message;

class User
{
public:
    User(std::string name);


    void send_message(std::string text, std::string recipient, int cost, std::string subject);
    void send_message(std::string text, std::string recipient, int cost, int addres);

    bool operator>(const User& user) const;

    void put_inbox(Message& message);
    std::string getName() const;

private:
    std::string name;
    std::vector<Message*> inbox;
};


#endif // USER_H
