#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <string>
#include <vector>
#include <iostream>
#include <iterator>

class Client
{
private:
    int fd;
    std::string nickname;
    std::string username;
    std::string realname;
    std::string buffer;
    bool hasnickname;
    bool hasusername;
    bool authenicated;
    bool hasrealname;
    bool nickRegistered;
    bool userRegistered;
    bool fullyRegistered;
    bool PassConfirm;
    int FailedAttempt;
    bool first_pass_ignored;
    std::vector<std::string> JoinnedChannel;

public:
    Client();
    Client(int fd);
    ~Client();

    void setNickname(const std::string &nick);
    void setUsername(const std::string &user);
    void setRealname(const std::string &realname);
    void setauthenicated();
    int getfd() const;
    std::string &getbuffer();
    std::string getNickname() const;
    std::string getUsername() const;
    std::string getRealname() const;
    bool hasnick() const;
    bool hasuser() const;
    bool hasAuthenticated() const;
    void setNickRegistered(bool registered);
    void setUserRegistered(bool registered);
    void setFullyRegistered(bool registered);
    bool getNickRegistered() const;
    bool getUserRegistered() const;
    bool getpasswordCorrect() const { return PassConfirm; }
    void SetPasswordCorrect(bool valid);
    bool isNickRegistered() const;
    bool isUserRegistered() const;
    bool isFullyRegistered() const;
    bool canBeFullyRegistered() const;
    void incrementFailedAttempt() ; 
    void ResetAttempt() ;
    int getFailedAttempts() ;
    const std::vector<std::string>& getJoinedChannels() const;
    bool  IsInChannel(const std::string &channelname) const;
    void  addchannel(const std::string &channelAdd) ;
    
    void removeChannel(const std::string &chaneelRem);
    void setFirstPassIgnored(bool ignored);
    bool isFirstPassIgnored() const ;
    size_t GetChannelcount() const;

};



#endif