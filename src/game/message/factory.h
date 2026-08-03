#pragma once

#include "bjlogger.h"
#include "engine/message/factory.h"
#include "engine/message/kind.h"
#include "engine/message/messages/quit.h"
#include "engine/message/messages/restart.h"
#include "engine/message/messages/set_interface_phase.h"
#include "game/message/kinds.h"
#include "player/message/messages/to_game/double_down.h"
#include "player/message/messages/to_game/hit.h"
#include "player/message/messages/to_game/insurance_response.h"
#include "player/message/messages/to_game/split.h"
#include "player/message/messages/to_game/stand.h"
#include "player/message/messages/to_game/surrender.h"
#include "player/message/messages/to_game/wager.h"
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
    if (kind == engine_msg::Quit) {
      return std::make_shared<QuitMessage>(recipient, body);
    } else if (kind == engine_msg::Restart) {
      return std::make_shared<RestartMessage>(recipient, body);
    } else if (kind == engine_msg::SetInterfacePhase) {
      return std::make_shared<SetInterfacePhaseMessage>(recipient, body);
    } else if (kind == game_msg::DoubleDown) {
      return std::make_shared<DoubleDownMessage>(recipient, body);
    } else if (kind == game_msg::Hit) {
      return std::make_shared<HitMessage>(recipient, body);
    } else if (kind == game_msg::InsuranceResponse) {
      return std::make_shared<InsuranceResponseMessage>(recipient, body);
    } else if (kind == game_msg::Split) {
      return std::make_shared<SplitMessage>(recipient, body);
    } else if (kind == game_msg::Stand) {
      return std::make_shared<StandMessage>(recipient, body);
    } else if (kind == game_msg::PlayerSurrender) {
      return std::make_shared<PlayerSurrenderMessage>(recipient, body);
    } else if (kind == game_msg::Wager) {
      return std::make_shared<WagerMessage>(recipient, body);
    }

    logger.LOG(bjlogger::ERROR, "GameMessageFactory: unknown message kind");
    throw std::runtime_error("GameMessageFactory: unknown message kind");
  }
};
