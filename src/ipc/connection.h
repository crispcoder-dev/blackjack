#pragma once

#include <string>

class Connection {
    public:
        Connection(std::string name, int sockfd){
            name_ = name;
            sockfd_ = sockfd;
        }

        std::string getName(){
            return name_;
        }

        int getSockfd(){
            return sockfd_;
        }

    private:
        std::string name_;
        int sockfd_;
};

