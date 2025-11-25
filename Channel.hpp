#ifndef CHANNEL_HPP
#define CHANNEL_HPP
#include <iostream>
#include <vector>
#include <iterator>
#include <map>

class Channel
{
    private :
        std::string name;
        int userlimit;
        bool hasKey;
        bool hasLimitkey;
        std::string key;
    public :
        bool haskey() const;
        Channel(const std::string &channelname);
        Channel();
        std::string getName();
        std::string getKey() ;
        bool hasuserlimit() const;
        void setKey(const std::string &key);
        void setuserlimit(int limit);
        int getuserlimit() const;
        
};


#endif







