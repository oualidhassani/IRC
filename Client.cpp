#include "Client.hpp"

Client::Client() : fd(-1), nickname(""),hasnickname(false), hasusername(false), authenicated(false) , hasrealname(false), nickRegistered(false), userRegistered(false), fullyRegistered(false),PassConfirm(false), FailedAttempt(0), first_pass_ignored(false)
{
}

Client::Client(int fd) : fd(fd),nickname(""),hasnickname(false), hasusername(false), authenicated(false) , hasrealname(false), nickRegistered(false), userRegistered(false), fullyRegistered(false),PassConfirm(false), FailedAttempt(0), first_pass_ignored(false)
{
}

Client::~Client()
{
}
void Client::setFirstPassIgnored(bool ignored) { first_pass_ignored = ignored; }

bool Client::isFirstPassIgnored() const { return first_pass_ignored; }
void Client::setNickname(const std::string &nick)
{
    nickname = nick;
    hasnickname = true;
}

void Client::setRealname(const std::string &real)
{
    realname = real;
    hasrealname = true;
}

void Client::setUsername(const std::string &user)
{
    username = user;
    hasusername = true;
}

void Client::setauthenicated()
{
    authenicated = true;
}

std::string Client::getNickname() const
{
    return(nickname);
}

std::string Client::getRealname() const
{
    return(realname);
}

std::string Client::getUsername() const
{
    return (username);
}

std::string &Client::getbuffer()
{
    return (buffer);
}

int Client::getfd() const
{
    return(fd);
}

bool Client::hasnick() const
{
    return(hasnickname);
}

bool Client::hasuser() const
{
    return(hasusername);
}

bool Client::hasAuthenticated() const
{
    return(authenicated);
}

void  Client::setNickRegistered(bool registered)
{
    nickRegistered = registered;
}

bool Client::getNickRegistered() const
{
    return nickRegistered;
}

void Client::setUserRegistered(bool registered)
{
    userRegistered = registered;
}

bool Client::getUserRegistered() const
{
    return userRegistered;
}

void Client::setFullyRegistered(bool registred)
{
    fullyRegistered = registred;
}

void Client::SetPasswordCorrect(bool valid)
{
    PassConfirm = valid;
}

bool Client::isFullyRegistered() const
{
    return fullyRegistered;
}

bool Client::isNickRegistered() const
{
    return nickRegistered;
}

bool Client::isUserRegistered() const
{
    return userRegistered;
}

 bool Client::canBeFullyRegistered() const 
 {
        return nickRegistered && userRegistered && 
               !nickname.empty() && !username.empty();
}

void Client::incrementFailedAttempt() 
{
    FailedAttempt++;
}

void Client::ResetAttempt()
{
    FailedAttempt = 0;
}

int Client::getFailedAttempts()
{
    return FailedAttempt;
}


const std::vector<std::string> &Client::getJoinedChannels() const
{
    return JoinnedChannel;
}


bool Client::IsInChannel(const std::string &channelname) const
{
   std::vector<std::string>::const_iterator it;

   for(it = JoinnedChannel.begin() ; it !=JoinnedChannel.end(); ++it)
   {
        if(*it == channelname)
            return true;
   }
   return false;

}


void Client::addchannel(const std::string &channelAdd)
{
    if(IsInChannel(channelAdd) == false)
        JoinnedChannel.push_back(channelAdd);
}


void Client::removeChannel(const std::string &chaneelRem)
{
    std::vector<std::string>::iterator it;

    for(it = JoinnedChannel.begin() ; it !=JoinnedChannel.end(); ++it)
    {
            if(*it == chaneelRem)
            {
                JoinnedChannel.erase(it);
                break;
            }
            
    }
}   

size_t Client::GetChannelcount() const
{
    return JoinnedChannel.size();
}

