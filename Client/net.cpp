#include "net.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cerrno>
#include <cstring>
#include <cstdint>
#include <cstdlib>
#include <algorithm>
#ifndef MSG_NOSIGNAL
#define MSG_NOSIGNAL 0
#endif
using namespace std;
static bool sendAll(int fd, const char* b, size_t n){
    size_t o=0;
    while(o < n){ 
        ssize_t k = send(fd,b+o,n-o,MSG_NOSIGNAL);
        if(k < 0){ 
            if(errno == EINTR) 
                continue; 
            return false; 
        } 
        if(k == 0) 
            return false; 
        o += (size_t)k; 
    }
    return true;
}
static bool recvAll(int fd, char* b, size_t n){
    size_t o=0;
    while(o < n){ 
        ssize_t k = recv(fd,b+o,n-o,0);
        if(k < 0){ 
            if(errno == EINTR) 
                continue; 
            return false; 
        } 
        if(k == 0) 
            return false; 
        o += (size_t)k; 
    }
    return true;
}
bool sendMsg(int fd, const string &msg){
    if(msg.size() > 128ULL*1024ULL*1024ULL) 
        return false;
    uint32_t n = htonl((uint32_t)msg.size());
    return sendAll(fd,(char*)&n,4) && (msg.empty() || sendAll(fd,msg.data(),msg.size()));
}
bool recvMsg(int fd, string &out){
    uint32_t n=0; 
    if(!recvAll(fd,(char*)&n,4)) 
        return false; 
    n = ntohl(n);
    if(n > 128U*1024U*1024U) 
        return false;
    out.assign(n,'\0'); 
    return n==0 || recvAll(fd,&out[0],n);
}
int connectTo(const string &ip, int port){
    int fd = socket(AF_INET,SOCK_STREAM,0); 
    if(fd < 0) 
        return -1;
    sockaddr_in a{}; 
    a.sin_family = AF_INET; 
    a.sin_port = htons((uint16_t)port);
    if(inet_pton(AF_INET,ip.c_str(),&a.sin_addr) != 1){ 
        close(fd); 
        return -1; 
    }
    if(connect(fd,(sockaddr*)&a,sizeof(a)) < 0){ 
        close(fd); 
        return -1; 
    } 
    return fd;
}
int listenOn(const string &ip, int port){
    int fd = socket(AF_INET,SOCK_STREAM,0); 
    if(fd < 0) 
        return -1;
    int one = 1; 
    setsockopt(fd,SOL_SOCKET,SO_REUSEADDR,&one,sizeof(one));
    sockaddr_in a{}; 
    a.sin_family = AF_INET; 
    a.sin_port = htons((uint16_t)port);
    if(inet_pton(AF_INET,ip.c_str(),&a.sin_addr) != 1){
        close(fd); 
        return -1; 
    }
    if(bind(fd,(sockaddr*)&a,sizeof(a)) < 0){ 
        close(fd); 
        return -1; 
    }
    if(listen(fd,64) < 0){ 
        close(fd); 
        return -1; 
    } 
    return fd;
}
vector <string>split(const string&s, char d){
    vector <string> v; 
    size_t p = 0;
    while(true){ 
        size_t q = s.find(d,p); 
        if(q == string::npos){
            v.push_back(s.substr(p));
            break;
        }
        v.push_back(s.substr(p,q-p)); 
        p = q+1; 
    } 
    return v;
}
string trim(const string&s){
    size_t a = 0, b = s.size(); 
    while(a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n'))
        ++a;
    while(b > a && (s[b-1] == ' ' || s[b-1] == '\t' || s[b-1] == '\r' || s[b-1] == '\n'))
        --b;
    return s.substr(a,b-a);
}
