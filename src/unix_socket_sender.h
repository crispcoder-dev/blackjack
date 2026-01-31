#pragma once

#include <string>
#include <map>
#include <memory>
#include "message.h"
#include "message_sender.h"
#include "bjlogger.h"

#include "sys/socket"
#include "sys/un.h"

class UNIXSocketSender : MessageSender {
    public:
        UNIXSocketSender(std::string address){
            address_ = address;
            // Unlink address if it is in use from a previous run.
            unlink(address);
            if((sockfd_ = socket(AF_UNIX, SOCK_STREAM, 0)) == -1){
                logger.LOG(bjlogger::ERROR, "failed to create unix socket");
                return;
            }

            // Define socket address struct
            struct sockaddr_un server_sockaddr;
            memset(&server_sockaddr, 0, sizeof(struct sockaddr_un));
            server_sockaddr.sun_family = AF_UNIX;
            strncpy(server_sockaddr.sun_path, address, sizeof(server_sockaddr.sun_path) -1);

            // Bind address to socket
            if(bind(sockfd_, (struct sockaddr*)&server_sockaddr, sizeof(struct sockaddr_un)) == -1){
                close(sockfd_);
                unlink(sockfd_);
                return;
            }

            // listen for connections
            if(listen(sockfd_, 5) == -1) {
                close(sockfd_);
                unlink(server_sockaddr.sun_path);
                return;
            }
        }

        ~UNIXSocketSender(){
            if(sockfd_ != -1){
                close(sockfd_);
                unlink(address_);
            }
        }

        std::string getAddress(){
            return address_;
        }

        int getSockfd(){
            return sockfd_;
        }

        // Register receivers when clients connect.
        void registerReceiver(std::shared_ptr<MessageReceiver> m){
            // Call accept and if a connection is made read the clients info and store it in the registry.
            // registry_[m->getName()] = m;
        }

        // Find receiver in registry and send message,
        void sendMessage(Message msg){
            logger.LOG(
                    bjlogger::INFO,
                    "MessageSender::Routing message " + msg.getName() + " to " + msg.getRecipient()
                    );
            logger.LOG(bjlogger::INFO, msg.getBody());

            if(write(registry_[msg.getRecipient()], msg, strlen(msg)) == -1){
                logger.LOG(
                        bjlogger::ERROR,
                        "MessageSender::Failed to write message " + msg.getName() + " to " + msg.getRecipient()
                        );
            }
        }

    private:
        std::string address_;
        int sockfd_;
        std::map<std::string, std::shared_ptr<int>> registry_;
};
