#ifndef IRCPARSER_HPP
#define IRCPARSER_HPP
#include <string>
#include <vector>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <cctype>

class Command
{
    public:
    enum CommandType 
    {
        STRING_COMMAND,   // nick , join  
        NUMERIC_COMMAND,  // 001 , 002
        UNKNOWN_COMMAND
    };
    
    public :
        std::string rwcommand;
        CommandType type;
    Command();
    Command(std::string cmd);
    void setCommand(std::string cmd);
    bool isNumeric() const ;
    bool isString() const ;
    bool isUnknown() const ;
    private :
        bool isNumeric(const std::string &rwcommand) const;
        bool isString(const std::string &rwcommand) const;
};

class Message
{
    public :
        std::string Prefix;
        Command cmd_class;
        std::vector<std::string> params;
        std::string trailing;
        Message();   
};

// class IrcParser
// {

// };









#endif