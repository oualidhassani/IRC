#include "server.hpp"
#include <algorithm>
#include "IrcParser.hpp"
#include "Utils.hpp"
Server::Server(int port, const std::string& password): _port(port), password(password) 
{
    if ((port <= 0 || port > 65535) ) 
        throw std::invalid_argument("Port must be between 1 and 65535");
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) 
        throw std::runtime_error("Failed to create socket");

    fcntl(server_fd, F_SETFL, O_NONBLOCK); // Set the socket to non-blocking mode
    
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) 
    {
        close(server_fd);
        throw std::runtime_error("Failed to set socket options");
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(_port);

    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0)
    {
        close(server_fd);
        throw std::runtime_error("Failed to bind socket");
    }
    if (listen(server_fd, 10) < 0) 
    {
        close(server_fd);
        throw std::runtime_error("Failed to listen on socket");
    }

    pollfd pfd;
    pfd.fd = server_fd;
    pfd.events = POLLIN;
    poll_fds.push_back(pfd);
    std::cout << "Server started on port " << _port << std::endl;
    
}


void Server::onNewClientConnection(Client &client)
{
    std::string prompt = ":localhost NOTICE * :Please enter your PASSWORD using PASS <password>\r\n";
    send(client.getfd(), prompt.c_str(), prompt.length(), 0);
    
    std::cout << "New client connected [fd " << client.getfd() << "], password prompt sent" << std::endl;
}

void Server::start()
{
    while (true) 
    {
        if (poll(&poll_fds[0], poll_fds.size(), -1) < 0)
            throw std::runtime_error("error poll");

        for (size_t i = 0; i < poll_fds.size(); ++i) 
        {
            if (poll_fds[i].revents & POLLIN) 
            {
                if (poll_fds[i].fd == server_fd) 
                    handleNewConnection();
                else 
                    handleClientMessage(poll_fds[i].fd);
            }
        }
    }
}

void Server::handleNewConnection() 
{
    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(client_addr);
    int client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &addr_len);
    
    if (client_fd < 0) 
    {
        std::cerr << "Accept error: " << strerror(errno) << std::endl;
        return;
    }

    fcntl(client_fd, F_SETFL, O_NONBLOCK); 
    pollfd pfd;
    pfd.fd = client_fd;
    pfd.events = POLLIN; 
    poll_fds.push_back(pfd);
    
    clients[client_fd] = Client(client_fd);
    
    // Send password prompt immediately after connection
    onNewClientConnection(clients[client_fd]);
    std::cout << "New connection from " << client_fd << std::endl;
}

void Server::handleClientMessage(int fd) 
{
    char buffer[512];
    std::memset(buffer, 0, sizeof(buffer));
    ssize_t bytes_read = recv(fd, buffer, sizeof(buffer) - 1, 0);
    
    if (bytes_read <= 0)
    {
        std::cout << "Client disconnected: fd " << fd << std::endl;
        close(fd);
        for(size_t i = 1; i < poll_fds.size(); i++)
        {
            if (poll_fds[i].fd == fd)
            {
                poll_fds.erase(poll_fds.begin() + i);
                break;
            }
        }
        clients.erase(fd);
        return;
    }
    
    Client &client = clients[fd];
    client.getbuffer() += std::string(buffer, bytes_read);
    
    // std::cout << "Raw buffer content: '" << client.getbuffer() << "'" << std::endl;
    // std::cout << "-------------------------------------------------------" << std::endl;
    
    size_t pos;
    
    while ((pos = client.getbuffer().find("\r\n")) != std::string::npos) 
    {
        std::string line = client.getbuffer().substr(0, pos);
        client.getbuffer().erase(0, pos + 2);
        inputline(client, line);
    }
    
    while ((pos = client.getbuffer().find("\n")) != std::string::npos) 
    {
        std::string line = client.getbuffer().substr(0, pos);
        client.getbuffer().erase(0, pos + 1);
        
       if (!line.empty() && line[line.size() - 1] == '\r') 
            line.erase(line.size() - 1);
        
        inputline(client, line);
    }
}

void Server::parseParameters(const std::string &line, size_t startPos, std::vector<std::string> &params, std::string &trailing)
{
    size_t pos = startPos;

    const size_t MAX_PARAMS = 15;

    while(line.length() > pos && params.size() < MAX_PARAMS)
    {
        while(line.length() > pos && line[pos] == ' ')
            pos++;
        if(pos > line.length())
            break;
        if(line[pos] == ':')
        {
            pos++;
            if(pos <= line.length())
                trailing = line.substr(pos);
        }
        break;

        size_t params_start = pos;

         while (pos < line.length() && line[pos] != ' ')
            pos++;
            
        if (pos > params_start) 
        {
            std::string param = line.substr(params_start, pos - params_start);
            params.push_back(param);
        }
    }
}

Message Server::ParseLine(const std::string &line)
{
    Message msg;
    std::string working = line;

  while (!working.empty() && (working[working.size() - 1] == '\r' || working[working.size() - 1] == '\n')) 
  {
      working.erase(working.size() - 1);
  }

    
    if(working.empty()) {
        return msg;
    }

    size_t pos = 0;
    
    // Skip leading spaces
    while(pos < working.length() && working[pos] == ' ') 
        pos++;

    // Parse command
    size_t cmdPos = pos;
    while(pos < working.length() && working[pos] != ' ')
        pos++;
    
    if(pos > cmdPos) {
        msg.cmd_class.rwcommand = working.substr(cmdPos, pos - cmdPos);
    }

    // Parse parameters
    while (pos < working.length()) {
        // Skip spaces
        while (pos < working.length() && working[pos] == ' ') 
            pos++;
        
        if (pos >= working.length()) 
            break;
            
        if (working[pos] == ':') {
            // Trailing parameter - everything after ':'
            msg.params.push_back(working.substr(pos + 1));
            break;
        } else {
            // Regular parameter
            size_t param_start = pos;
            while (pos < working.length() && working[pos] != ' ') 
                pos++;
            msg.params.push_back(working.substr(param_start, pos - param_start));
        }
    }

    return msg;
}

void Server::checkClientRegistration(Client &client)
{

    if(client.getpasswordCorrect() &&  client.getNickRegistered() &&  client.getUserRegistered() &&  !client.isFullyRegistered())
    {
        client.setFullyRegistered(true);
        sendWelcomeMessages(client);
    }
}

void Server::sendWelcomeMessages(Client &client)
{
    std::string nickname = client.getNickname();
    std::string username = client.getUsername();
    
    // 001 RPL_WELCOME - This is the most important one!
    std::string msg1 = ":localhost 001 " + nickname + " :Welcome to the IRC Network " + nickname + "!" + username + "@localhost\r\n";
    send(client.getfd(), msg1.c_str(), msg1.length(), 0);
    

    // std::cout << "*** Welcome messages sent to " << nickname << " [fd " << client.getfd() << "] ***" << std::endl;
    // std::cout << "*** " << nickname << " is now fully registered on the IRC server! ***" << std::endl;
}


void Server::inputline(Client &client, const std::string &line) 
{
    std::cout << "[fd " << client.getfd() << "] >> hnnna  " << line << std::endl;

     Message ircmessage = ParseLine(line);

     
    // std::cout << "Parsed message prefix: " << ircmessage.Prefix << std::endl;
        std::string command = ircmessage.cmd_class.rwcommand;
        std::vector<std::string> params = ircmessage.params;
// if (ircmessage.params.size() > 0)
//     std::cout << "parameter: " << ircmessage.params[0] << std::endl;
// if (ircmessage.params.size() > 1)
//     std::cout << "parameter: " << ircmessage.params[1] << std::endl;
// if (ircmessage.params.size() > 2)
//     std::cout << "parameter: " << ircmessage.params[2] << std::endl;
// if (ircmessage.params.size() > 3)
// {
//     std::cout << "parameter: " << ircmessage.params[3] << std::endl;
// }

    std::transform(command.begin(), command.end(), command.begin(), ::toupper);

    // std::cout << "command : " <<  command << std::endl ; 
    // std::cout << client.getNickRegistered() << " " << client.getUserRegistered() << " " << client.isFullyRegistered() << std::endl;


    // same pass 


    // if(command == "CAP")
    //     hand_cap(client, params);

if(command == "PASS" )
{
    hand_pass(client, params);
    return;
}

if(client.getpasswordCorrect() == false)
    return;

if(command == "NICK")
{
    hand_nick(client, params);
    return ;
}
if(command == "USER")
{
    hand_client(client, params);
    return ;
}

if(command == "JOIN")
{
    hand_join(client, params);
    return ;
}

 if(command == "PRIVMSG")
{
    prvmsg(client, params);
    return ;
}
if(command == "PING")
{
    hand_ping(client, params);
    return ;
}
if(command == "MODE")
{
    hand_mode(client, params);
    return ;
}
if(command == "CAP")
{
    hand_cap(client, params);
    return ;
}

    // return;
    // else if(command == "MODE")
    //     hand_mode(client, params);
    // else if(command == "PING")
    //     hand_ping(client, params);

    // std::cout << "USER username " << client.getUsername() << "USER realname" << client.getRealname() << std::endl;
    // if (line.substr(0, 5) == "PASS ") {
    //     std::string pass = line.substr(5);
    //     if (pass != password)
    //         send(client.getfd(), "ERROR :Password incorrect\r\n", 27, 0);
    //     // else: we could store pass flag if needed
    // } else if (line.substr(0, 5) == "NICK ") {
    //     std::string nick = line.substr(5);
    //     client.setNickname(nick);
    // } else if (line.substr(0, 5) == "USER ") {
    //     std::string user = line.substr(5);
    //     client.setUsername(user);
    // }

    if (client.hasnick() && client.hasuser() && !client.hasAuthenticated()) {
        client.setauthenicated();
        // std::string welcome = ":localhost 001 " + client.getNickname() + " :Welcome to the IRC server\r\n";
        // send(client.getfd(), welcome.c_str(), welcome.length(), 0);
    }
    return ;
}

Server::~Server() {
    for (size_t i = 0; i < poll_fds.size(); ++i)
        close(poll_fds[i].fd);
}