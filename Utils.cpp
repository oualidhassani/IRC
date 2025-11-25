#include "server.hpp"
#include "Client.hpp"

bool isNumeric(std::string &name) 
{
    size_t i = 0;
    while(name.length() > i)
    {
        if(!isdigit(name[i]))
            return false;
        i++;
    }
    return true;
}

bool isString(const std::string &rwcommand)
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


bool IsValidName(const std::string &name)
{
    if(name.empty() || name.length() > 9)
        return false;
    
    char first = name[0];
    if (!std::isalpha(first) && first != '[' && first != ']' && first != '{' && 
        first != '}' && first != '\\' && first != '|') 
        return false;
    
    for(size_t i = 1; i < name.length(); ++i)
    {
        char c = name[i];
        if (!std::isalnum(c) && c != '[' && c != ']' && c != '{' &&  
            c != '}' && c != '\\' && c != '|' && c != '-' && c != '_') 
            return false;
    }
    return true;
}


bool isValidUsername(const std::string &username) 
{
    if (username.empty() || username.length() > 10) 
        return false;

    for (size_t i = 0; i < username.length(); ++i) 
    {
        char c = username[i];
        if (c == ' ' || c == '@' || c == '!' || c == ':' || c == '#') 
            return false;
    }

    return true;
}


std::string trim(const std::string& str) 
{
    size_t first = 0;
    while (first < str.size() && std::isspace(str[first])) 
        ++first;

    size_t last = str.size();
    while (last > first && std::isspace(str[last - 1])) 
        --last;

    return str.substr(first, last - first);
}

std::vector<std::string> Splitchannel(std::string &channelParam)
{
    std::vector<std::string> channels;

    std::stringstream ss(channelParam);
    std::string channel;
    while(std::getline(ss, channel, ','))
    {
        channel = trim(channel);
        if(!channel.empty())
            channels.push_back(channel);
    }
    return channels;
}


std::vector<std::string> SplitKeys( std::string &key)
{

    std::vector<std::string> keys;

    if(key.empty())
        return keys;

    std::stringstream ss(key);
    std::string Key;
    while(std::getline(ss, Key, ','))
    {
        Key = trim(Key);

        keys.push_back(Key);
    }
    return(keys);
}


bool  isValidChannelName(std::string &ChannelName)
{
    if(ChannelName.empty())
        return false;

    if(ChannelName[0] != '#' && ChannelName[0] != '&')
        return false;

    if (ChannelName.length() < 2 || ChannelName.length() > 50) 
        return false;
    
    for(size_t i = 0; ChannelName.size() > i; ++i)
    {
        char c = ChannelName[i];

         if (c == ' ' || c == ',' || c == ':' || c == '\r' || c == '\n') 
            return false;
    }
    return true;
}