#pragma once

#include "message_sender.h"

class UNIXSocketClient : MessageSender {
    public:
        UNIXSocketClient(std::string address){

        }


    void registerReceiver(std::shared_ptr<MessageReceiver> m){

    }

    void sendMessage(Message msg){

    }

    private:
        int sockfd_;
};
