#ifndef NET_H
#define NET_H
#include <string>
#include <vector>
#define FS '\x1f'
#define RS '\x1e'
bool sendMsg(int fd, const std::string &msg);
bool recvMsg(int fd, std::string &out);
int connectTo(const std::string &ip, int port);
int listenOn(const std::string &ip, int port);
std::vector<std::string> split(const std::string &s, char delim);
std::string trim(const std::string &s);
#endif
