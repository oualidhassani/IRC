#ifndef UTILS_HPP
#define UTILS_HPP
#include <iostream>
#include <cstdio>
bool isNumeric(std::string &name);
bool isString(const std::string &rwcommand);
bool IsValidName(const std::string &name);
bool isValidUsername(const std::string &username) ;
std::vector<std::string> Splitchannel(std::string &channelParam);
std::vector<std::string> SplitKeys(std::string &key);
bool isValidChannelName(std::string &ChannelName);
std::string trim(const std::string& str) ;
#endif 