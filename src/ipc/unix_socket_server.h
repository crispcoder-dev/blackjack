#pragma once

#include <string>
#include <map>
#include <memory>
#include "message.h"
#include "message_sender.h"
#include "bjlogger.h"

#include "sys/socket"
#include "sys/un.h"

class UNIXSocketServer : MessageSender {
    public:
        UNIXSocketServer(std::string address){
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
            for(auto c : registry){
                close(c.getSockfd());
            }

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
            // Should we register acceptable client's for validation,
            // and then have a separate registry for connections to those clients?
        }

        void accept(){
            int clientSockfd = accept(sockfd_, NULL, NULL);
            if(clientSockfd == -1){
                logger.LOG(bjlogger::ERROR, "UNIXSocketSender::accept failed.");
                return;
            }

            // Read client identification
            char buffer[256];
            int n = read(clientSockfd, buffer, sizeof(buffer));

            // Validate client
            std::string name = std::string(&buffer, n);
            if(!(name == "Player" || name == "Game" || name == "CLI" || name == "GUI")){
                logger.LOG(bjlogger::Error, "Bad client name, connection rejected");
                close(clientSockfd);
                return;
            }

            // Add to registry.
            std::shared_ptr<MessageReceiver> conn = std::make_shared<Connection>(name, clientSockfd);
            registry_[conn.getName()] = conn;
        }

        // Find receiver in registry and send message,
        void sendMessage(Message msg){
            logger.LOG(
                    bjlogger::INFO,
                    "MessageSender::Routing message " + msg.getName() + " to " + msg.getRecipient()
                    );
            logger.LOG(bjlogger::INFO, msg.getBody());

            if(write(registry_[msg.getRecipient()].getSockfd(), msg, strlen(msg)) == -1){
                logger.LOG(bjlogger::ERROR, "MessageSender::Failed to write message " + msg.getName() + " to " + msg.getRecipient());
            }
        }

    private:
        std::string address_;
        int sockfd_;
        std::map<std::string, std::shared_ptr<Connection>> registry_;
};
