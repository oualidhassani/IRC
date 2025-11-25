#include "server.hpp"
#include "Client.hpp"
#include "Utils.hpp"


bool IsNickInUse(const std::map<int, Client>& all_clients, const std::string &name, int current_client_fd)
{
    (void)current_client_fd;
    for(std::map<int, Client>::const_iterator it = all_clients.begin(); it != all_clients.end(); ++it)
    {
        std::string ss = it->second.getNickname();
        if(it->second.getNickname() == name)
            return true;  
    }
    return false;
}


void Server::hand_nick(Client &client, std::vector<std::string> &params)
{
    if(params.empty())
    {
        std::string error = ":localhost 431 * :No nickname given\r\n";
        send(client.getfd(), error.c_str(), error.length(), 0);
        return;
    }

    std::string nick = params[0];

    if(!IsValidName(nick))
    {
        std::string error = ":localhost 432 * " + nick + " :Erroneous nickname\r\n";
        send(client.getfd(), error.c_str(), error.length(), 0);
        return;
    }

    if(IsNickInUse(clients, nick, client.getfd()))
    {
        std::string error = ":localhost 433 * " + nick + " :Nickname is already in use\r\n";
        send(client.getfd(), error.c_str(), error.length(), 0);
        return;
    }

    client.setNickname(nick);
    client.setNickRegistered(true);
    checkClientRegistration(client);

    // if (client.canBeFullyRegistered() && !client.isFullyRegistered()) 
    //         client.setFullyRegistered(true);

}


void Server::hand_client(Client &client, std::vector<std::string> &params)
{
    if (params.size() < 4) 
    {
        std::string error = ":localhost 461 " + client.getNickname() + " USER :Not enough parameters\r\n";
        send(client.getfd(), error.c_str(), error.length(), 0);
        return;
    }
    std::string username = params[0];
    std::string hostname = params[1];
    std::string servername = params[2];
    std::string realname = params[3];

    if (!realname.empty() && realname[0] == ':') 
        realname = realname.substr(1);
    

      if (!isValidUsername(username)) 
      {
            std::string error = ":localhost 432 " + client.getNickname() + " " + username + " :Erroneous username\r\n";
                send(client.getfd(), error.c_str(), error.length(), 0);
                return;
        }
      if (realname.empty()) 
      {
        std::string error = ":localhost 461 " + client.getNickname() + " USER :Not enough parameters\r\n";
        send(client.getfd(), error.c_str(), error.length(), 0);
        return;
    }
    client.setUsername(username);
    client.setRealname(realname);
    client.setUserRegistered(true);
    checkClientRegistration(client);
}   

void Server::hand_pass(Client &client, std::vector<std::string> &params)
{
    // std::cout << "i dont know what to do with this pass command" << std::endl;
    // if (!client.isFirstPassIgnored()) 
    // {
    //     client.setFirstPassIgnored(true);
    //     return;
    // }

    if (params.empty()) 
    {
        std::string error = ":localhost 461 " + client.getNickname() + " PASS :Not enough parameters\r\n";
        send(client.getfd(), error.c_str(), error.length(), 0);
        return;
    }

    std::string RegularPass;
    if (!params[0].empty() && params[0][0] == ':') 
        RegularPass = params[0].substr(1);
    else if (params.size() == 1) 
        RegularPass = params[0];
    else 
    {
        RegularPass = params[0];
        for (size_t i = 1; i < params.size(); ++i) 
        {
            RegularPass += " " + params[i];
        }
    }

    if(RegularPass != password)
    {
        std::string error = ":localhost 464 " + client.getNickname() + " :Password incorrect\r\n";
        send(client.getfd(), error.c_str(), error.length(), 0);
        client.SetPasswordCorrect(false);

        client.incrementFailedAttempt();
    
    if (client.getFailedAttempts() >= 3) 
    {
            std::string disconnect = "ERROR :Too many failed password attempts\r\n";
            send(client.getfd(), disconnect.c_str(), disconnect.length(), 0);
            return;
    }
    }
    else
        {
        client.SetPasswordCorrect(true);
            client.ResetAttempt();
        std::cout << "Client [fd " << client.getfd() << "] authenticated successfully" << std::endl;
        
        std::string success = ":localhost NOTICE * :Password accepted. You may now register with NICK and USER.\r\n";
        send(client.getfd(), success.c_str(), success.length(), 0);
        
        checkClientRegistration(client);

        }    
}


void Server::hand_join(Client &client, std::vector<std::string> &params)
{
     std::cout << "Client nickname: '" << client.getNickname() << "'" << std::endl;
    // std::cout << "Client fully registered: " << client.isFullyRegistered() << std::endl;
    // std::cout << "Client nick registered: " << client.getNickRegistered() << std::endl;
    // std::cout << "Client user registered: " << client.getUserRegistered() << std::endl;

//    if (client.getNickname().empty() || !client.getNickRegistered() || !client.getUserRegistered()) 
//     {
//         std::string nick = client.getNickname().empty() ? "*" : client.getNickname();
//         std::string error = ":localhost 451 " + nick + " :You have not registered\r\n";
//         send(client.getfd(), error.c_str(), error.length(), 0);
//         std::cout << "JOIN REJECTED - Client not properly registered!" << std::endl;
//         return;
//     }
    
    if (params.empty()) 
    {
        std::string error = ":localhost 461 " + client.getNickname() + " JOIN :Not enough parameters\r\n";
        send(client.getfd(), error.c_str(), error.length(), 0);
        return;
    }

    std::string channelParam = params[0];
    std::string keyParam = "";

    if(params.size() >= 2)
        keyParam = params[1];
    
    std::cout << channelParam << std::endl;
    std::vector<std::string > channels = Splitchannel(channelParam);
    std::vector<std::string > keys = SplitKeys(keyParam);

    std::cout << channels.size() << " channels provided for JOIN command." << std::endl;
    std::cout << keys.size() << " keys provided for JOIN command." << std::endl;
    if (channels.empty()) 
    {
        std::cout <<"No channels provided for JOIN command." << std::endl;
        return;
    }
    for(size_t i = 0; channels.size() > i ; ++i)
    {
        std::string channel = channels[i];
        std::string key = "";

        if(keys.size() > i)
            key = keys[i];
        
        ProcessChannelJoin(client, channel, key);
    }

}


void Server::addClientToChannel(Client &client, Channel &channel)
{
    client.addchannel(channel.getName());  
}

void Server::removeClientFromChannel(Client &client, const std::string &channelName) 
{
    client.removeChannel(channelName);     
}

void Server::ProcessChannelJoin(Client &client, std::string &channel, std::string &key)
{
    std::cout << "Processing JOIN for channel: " << channel << " with key: " << key << std::endl;
      if (!isValidChannelName(channel)) 
      {
        std::string error = ":localhost 403 " + client.getNickname() + " " + channel + " :No such channel\r\n";
        send(client.getfd(), error.c_str(), error.length(), 0);
        return;
    }
     
    if(client.IsInChannel(channel))
    {
        std::cout << "im on the channel " << channel << std::endl;
        return ;
    }
    

    Channel *chan = get0createchannel(channel);

    if (!canjoin(client, *chan, key)) 
        return;

    addClientToChannel(client, *chan);

    
     broadcastToChannel(*chan, ":" + client.getNickname() + "!" + client.getUsername() + " JOIN :" + channel + "\r\n");

}


bool Server::canjoin(Client &client, Channel &Channel, std::string &key)
{
    std::string nick = client.getNickname();
    std::string channelname = Channel.getName();

    if (Channel.haskey() && Channel.getKey() != key) 
    {
        std::string error = ":localhost 475 " + nick + " " + channelname + " :Cannot join channel (bad key)\r\n";
        send(client.getfd(), error.c_str(), error.length(), 0);
        return false;
    }

    if(!key.empty() && !Channel.haskey())
    {
        Channel.setKey(key);
    }

    if (Channel.hasuserlimit() && GetChannelusercount(channelname) >= Channel.getuserlimit()) 
    {
        std::string error = ":localhost 471 " + nick + " " + channelname + " :Cannot join channel (channel full)\r\n";
        send(client.getfd(), error.c_str(), error.length(), 0);
        return false;
    }

    return true;
   

}

void Server::prvmsg(Client &client, std::vector<std::string> &params)
{

  if (!client.isFullyRegistered()) 
  {
        std::string error = ":localhost 451 * :You have not registered\r\n";
        send(client.getfd(), error.c_str(), error.length(), 0);
        return;
  }
    
    if (params.size() < 1) 
    {
        // 411 ERR_NORECIPIENT
        std::string error = ":localhost 411 " + client.getNickname() + " :No recipient given (PRIVMSG)\r\n";
        send(client.getfd(), error.c_str(), error.length(), 0);
        return;
    }
    
    if (params.size() < 2 || params[1].empty()) 
    {
        // 412 ERR_NOTEXTTOSEND  
        std::string error = ":localhost 412 " + client.getNickname() + " :No text to send\r\n";
        send(client.getfd(), error.c_str(), error.length(), 0);
        return;
    }

    std::string target = params[0];
    std::string message = params[1];

    if(!message.empty() && message[0] == ':')
    {
        message = message.substr(1);
    }


    if(target[0] == '#' || target[0] == '&')
        hand_channel_msg(client, target, message);
    else
        hand_client_msg(client, target, message);
}



void Server::hand_channel_msg(Client &sender, std::string &channelname, std::string &message)
{
    Channel *channel = findchannel(channelname);

    if (!channel) 
    {
            std::string error = ":localhost 403 " + sender.getNickname() + " " + channelname + " :No such channel\r\n";
            send(sender.getfd(), error.c_str(), error.length(), 0);
            return;
    }    
    if(!sender.IsInChannel(channelname))
    {
        std::string error = ":localhost 404 " + sender.getNickname() + " " + channelname + " :Cannot send to channel\r\n";
        send(sender.getfd(), error.c_str(), error.length(), 0);
        return;
    }

    std::string MSG = ":" + sender.getNickname() + "!" + sender.getUsername() + "@localhost PRIVMSG " + channelname + " :" + message + "\r\n";


    std::vector<std::string > members = getChannelMembers(channelname);

    for(std::vector<std::string>::const_iterator it = members.begin(); it != members.end(); ++it)
    {
        std::string memberNick = *it;
        if (memberNick != sender.getNickname()) 
        {
            Client* memberClient = findClientByNickname(memberNick);
            if (memberClient)  
                send(memberClient->getfd(), MSG.c_str(), MSG.length(), 0);
        }
    }


}

void Server::hand_client_msg(Client &sender, std::string &target, std::string &message)
{
    Client *Target = findClientByNickname(target);

      if (!Target) 
      {
        std::string error = ":localhost 401 " + sender.getNickname() + " " + target + " :No such nick/channel\r\n";
        send(sender.getfd(), error.c_str(), error.length(), 0);
        return;
      }

    std::string MSG = ":" + sender.getNickname() + "!" + sender.getUsername() + "@localhost PRIVMSG " + target + " :" + message + "\r\n";
    send(Target->getfd(), MSG.c_str(), MSG.length(), 0);

}


Client* Server::findClientByNickname(const std::string &nickname) 
{
    for (std::map<int, Client>::iterator it = clients.begin(); it != clients.end(); ++it) {
        if (it->second.getNickname() == nickname && it->second.isFullyRegistered()) {
            return &(it->second);
        }
    }
    return NULL;
}

void Server::hand_cap(Client &client, std::vector<std::string> &params) 
{
    (void)params;
    std::string response = ":localhost CAP * LS :\r\n";
    send(client.getfd(), response.c_str(), response.length(), 0);
}

void Server::hand_mode(Client &client, std::vector<std::string> &params) 
{
    if (params.size() >= 1) 
    {
        if (params[0] == client.getNickname()) 
        {
            std::string response = ":localhost 221 " + client.getNickname() + " +i\r\n";
            send(client.getfd(), response.c_str(), response.length(), 0);
        }
    }
}

void Server::hand_ping(Client &client, std::vector<std::string> &params) 
{
    if (params.size() >= 1) 
    {
        std::string response = ":localhost PONG localhost :" + params[0] + "\r\n";
        send(client.getfd(), response.c_str(), response.length(), 0);
        std::cout << "Responded to PING with PONG" << std::endl;
    }
}

