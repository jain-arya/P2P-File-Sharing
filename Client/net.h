#ifndef NET_H
#define NET_H
#include <string>
#include <vector>
#define FS '\x1f'
#define RS '\x1e'
using namespace std;
bool sendMsg(int fd, const string &msg);
bool recvMsg(int fd, string &out);
int connectTo(const string &ip, int port);
int listenOn(const string &ip, int port);
vector<string> split(const string &s, char delim);
string trim(const string &s);
#endif
