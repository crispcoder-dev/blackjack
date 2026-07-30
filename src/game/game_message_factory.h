#pragma once

#include "bjlogger.h"
#include "player/messages/to_game/double_down_message.h"
#include "player/messages/to_game/hit_message.h"
#include "player/messages/to_game/insurance_response_message.h"
#include "player/messages/to_game/split_message.h"
#include "player/messages/to_game/stand_message.h"
#include "player/messages/to_game/surrender_message.h"
#include "player/messages/to_game/wager_message.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_factory.h"
#include "subsystem/message/message_kind.h"
#include "subsystem/message/quit_message.h"
#include "subsystem/message/restart_message.h"
#include <memory>
#include <stdexcept>

class GameMessageFactory : public MessageFactory {
public:
  GameMessageFactory() {}
  ~GameMessageFactory() override {}
  std::shared_ptr<Message> create(
      MessageKind kind,
      const std::string &recipient,
      const std::string &body) override {
    switch (kind) {
      case MessageKind::Quit: return std::make_shared<QuitMessage>(recipient, body);
      case MessageKind::Restart: return std::make_shared<RestartMessage>(recipient, body);
      case MessageKind::DoubleDown: return std::make_shared<DoubleDownMessage>(recipient, body);
      case MessageKind::Hit: return std::make_shared<HitMessage>(recipient, body);
      case MessageKind::InsuranceResponse: return std::make_shared<InsuranceResponseMessage>(recipient, body);
      case MessageKind::Split: return std::make_shared<SplitMessage>(recipient, body);
      case MessageKind::Stand: return std::make_shared<StandMessage>(recipient, body);
      case MessageKind::PlayerSurrender: return std::make_shared<PlayerSurrenderMessage>(recipient, body);
      case MessageKind::Wager: return std::make_shared<WagerMessage>(recipient, body);
      default:
        logger.LOG(bjlogger::ERROR, "GameMessageFactory: unknown message kind");
        throw std::runtime_error("GameMessageFactory: unknown message kind");
    }
  }
};
