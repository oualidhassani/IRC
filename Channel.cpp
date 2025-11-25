#include "Channel.hpp"
#include "server.hpp"

Channel::Channel() : name(""), userlimit(0), hasKey(false), hasLimitkey(false)
{
}

Channel::Channel(const std::string &channelname) : name(channelname), userlimit(0), hasKey(false), hasLimitkey(false)
{
}

std::string Channel::getName()
{
    return name;
}


std::string Channel::getKey()
{
    return key;
}

void Channel::setKey(const std::string &key)
{
    this->key = key;
    hasKey = true;
}

bool Channel::haskey() const
{
    return hasKey;
}

void Channel::setuserlimit(int limit)
{
    userlimit = limit;

    hasLimitkey = (limit > 0);
}

bool Channel::hasuserlimit() const
{
    return hasLimitkey;
}

int Channel::getuserlimit() const
{
    return userlimit;
}

Channel* Server::get0createchannel(const std::string &channelname)
{
    std::map<std::string, Channel>::iterator it = Channels.find(channelname);

    if(it != Channels.end())
        return (&it->second);
    
    Channels[channelname] = Channel(channelname);

    return &Channels[channelname];
}

void Server::broadcastToChannel(Channel &channel, const std::string &message) 
{

    
    std::map<int, Client>::iterator it;
    for (it = clients.begin(); it != clients.end(); ++it) 
    {
        Client &client = it->second;
        if (client.IsInChannel(channel.getName())) 
        {
            send(client.getfd(), message.c_str(), message.length(), 0);
        }
    }
}


int Server::GetChannelusercount(std::string &channelname)
{
    int count = 0;
    std::map<int, Client>::iterator it;

    for (it = clients.begin(); it != clients.end(); ++it) 
    {
        Client &client = it->second;
        if (client.IsInChannel(channelname)) 
            count++;
    }
    return count;
}


Channel *Server::findchannel(std::string &channelfound)
{
    std::map<std::string, Channel>::iterator it = Channels.find(channelfound);
    if (it != Channels.end())
        return &it->second;
    
    return NULL;
}

std::vector<std::string> Server::getChannelMembers(const std::string& channelName)
{
    std::vector<std::string> members;
    
    for (std::map<int, Client>::iterator it = clients.begin(); it != clients.end(); ++it) 
    {
        Client &client = it->second;
        if (client.isFullyRegistered() && client.IsInChannel(channelName)) 
        {
            members.push_back(client.getNickname());
        }
    }
    return members;
}