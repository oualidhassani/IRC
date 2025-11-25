#include "IrcParser.hpp"

Message::Message() : Prefix(""), trailing("")
{
}

Command::Command() : rwcommand("") , type(UNKNOWN_COMMAND)
{
}

void Command::setCommand(std::string cmd)
{
    rwcommand = cmd;

    // std::transform(rwcommand.begin(), rwcommand.end(), rwcommand.begin(), ::toupper);

    // if(rwcommand.empty())
    //     type = UNKNOWN_COMMAND;
    // else if (isNumeric(rwcommand))
    //     type = NUMERIC_COMMAND;
    // else if (isString(rwcommand))
    //     type = STRING_COMMAND;
}

Command::Command(std::string cmd)
{
    setCommand(cmd);
}


bool Command::isNumeric() const 
{
    return type == NUMERIC_COMMAND;
}
    
bool Command::isString() const 
{
    return type == STRING_COMMAND;
}
    
bool Command::isUnknown() const 
{
    return type == UNKNOWN_COMMAND;
}

bool Command::isNumeric(const std::string &rwcommand) const
{
    // if(rwcommand.length() != 3)
    //     return false;
    size_t i = 0;
    while(rwcommand.length() > i)
    {
        if(!isdigit(rwcommand[i]))
            return false;
        i++;
    }
    return true;
}

bool Command::isString(const std::string &rwcommand) const
{
    size_t i = 0;
    while(rwcommand.length() > i)
    {
        if(!isalpha(rwcommand[i]))
            return false;
        i++;
    }
    return true;
}
