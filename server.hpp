#ifndef SERVER_HPP
#define SERVER_HPP

#include <cstring>
#include <stdexcept>
#include <fcntl.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <poll.h>
#include <netinet/in.h>
#include <cerrno>
#include <stdlib.h>
#include "Client.hpp"
#include "IrcParser.hpp" 
#include "Channel.hpp"

class Server {
    private:
        int _port;
        std::string password;
        int server_fd;
        std::map<int, Client> clients;
        std::vector<struct pollfd> poll_fds;
        std::map<std::string, Channel> Channels;
        
    public:
        Server(int port, const std::string& password);
        ~Server();
        Message ParseLine(const std::string &line);
        
        void start();
        void handleNewConnection();
        void handleClientMessage(int fd);
        void inputline(Client &client, const std::string &line);
        void parseParameters(const std::string &line, size_t startPos, std::vector<std::string> &params, std::string &trailing);
        void hand_nick(Client &client, std::vector<std::string> &params);
        void hand_client(Client &client, std::vector<std::string> &params);
        void hand_pass(Client &client, std::vector<std::string> &params);
        void hand_join(Client &client, std::vector<std::string> &params);
        void hand_ping(Client &client, std::vector<std::string> &params);
        void ProcessChannelJoin(Client &client, std::string &channel, std::string &key);
        void addClientToChannel(Client &client, Channel &channel);
        void removeClientFromChannel(Client &client, const std::string &channelName);
        Channel* get0createchannel(const std::string &channelname);
        Channel *findchannel(std::string &Channelfound);
        void broadcastToChannel(Channel &channel, const std::string &message);
        bool canjoin(Client &client, Channel &Channel, std::string &key);
        int GetChannelusercount(std::string &channelname);
        void onNewClientConnection(Client &client);
        void checkClientRegistration(Client &client);
        void sendWelcomeMessages(Client &client);
        void prvmsg(Client &client, std::vector<std::string> &params);
        void hand_channel_msg(Client &sender, std::string &channelname, std::string &message);
        void hand_client_msg(Client &sender, std::string &target, std::string &emssage);
        std::vector<std::string> getChannelMembers(const std::string& channelName);
        Client* findClientByNickname(const std::string &nickname) ;
        void hand_cap(Client &client, std::vector<std::string> &params) ;
        void hand_mode(Client &client, std::vector<std::string> &params) ;
        
        // void broadcastMessage(const std::string& message);

        // void removeClient(int client_fd);
        // void setNonBlocking(int fd);
};


#endif