#pragma once

#include "game/deck.h"
#include "game/double_deck.h"
// #include "game/single_deck.h"

#include "engine/dispatcher.h"
#include "engine/message/receiver.h"
#include "engine/message/sender.h"
#include "engine/state/states/quit.h"
#include "engine/state_machine.h"
#include "engine/subsystem.h"
#include "game/handlers/double_down.h"
#include "game/handlers/hit.h"
#include "game/handlers/insurance_response.h"
#include "game/handlers/quit.h"
#include "game/handlers/restart.h"
#include "game/handlers/split.h"
#include "game/handlers/stand.h"
#include "game/handlers/surrender.h"
#include "game/handlers/wager.h"
#include "game/state/states/deal.h"
#include "game/state/states/dealer_turn.h"
#include "game/state/states/insurance.h"
#include "game/state/states/player_turn.h"
#include "game/state/states/showdown.h"
#include "game/state/states/start.h"
#include "game/state/states/wager.h"
#include "game/table.h"

class Game : public Subsystem {
public:
  Game(const std::shared_ptr<MessageSender> &message_sender,
       const std::shared_ptr<MessageReceiver> &message_receiver) {
    setMessageSender(message_sender);
    setMessageReceiver(message_receiver);

    // Game objects
    std::shared_ptr<Table> table = std::make_shared<Table>();
    std::shared_ptr<Deck> deck = std::make_shared<DoubleDeck>();
    deck->shuffleFisherYatesCSPRNG();
    table->setDeck(deck);
    setTable(table);

    // State machine
    std::shared_ptr<StateMachine> state_machine = std::make_shared<StateMachine>();
    state_machine->setName("GameStateMachine");
    std::shared_ptr<State> quit_state = std::make_shared<QuitState>();
    std::shared_ptr<State> game_start_state = std::make_shared<GameStartState>(message_sender, state_machine, table);
    std::shared_ptr<State> insurance_state = std::make_shared<InsuranceState>(message_sender, state_machine, table);
    std::shared_ptr<State> wager_state = std::make_shared<WagerState>(message_sender, state_machine, table);
    std::shared_ptr<State> deal_state = std::make_shared<DealState>(message_sender, state_machine, table);
    std::shared_ptr<State> player_turn_state = std::make_shared<PlayerTurnState>(message_sender, state_machine, table);
    std::shared_ptr<State> dealer_turn_state = std::make_shared<DealerTurnState>(message_sender, state_machine, table);
    std::shared_ptr<State> showdown_state = std::make_shared<ShowdownState>(message_sender, state_machine, table);
    state_machine->registerState(quit_state);
    state_machine->registerState(game_start_state);
    state_machine->registerState(insurance_state);
    state_machine->registerState(wager_state);
    state_machine->registerState(deal_state);
    state_machine->registerState(player_turn_state);
    state_machine->registerState(dealer_turn_state);
    state_machine->registerState(showdown_state);
    state_machine->setCurrentState(game_start_state);
    setStateMachine(state_machine);

    // Handlers
    std::shared_ptr<MessageHandler> wager_handler = std::make_shared<WagerHandler>(message_sender, state_machine, table);
    std::shared_ptr<MessageHandler> hit_handler = std::make_shared<HitHandler>(message_sender, state_machine, table);
    std::shared_ptr<MessageHandler> double_down_handler = std::make_shared<DoubleDownHandler>(message_sender, state_machine, table);
    std::shared_ptr<MessageHandler> stand_handler = std::make_shared<StandHandler>(message_sender, state_machine, table);
    std::shared_ptr<MessageHandler> split_handler = std::make_shared<SplitHandler>(message_sender, state_machine, table);
    std::shared_ptr<MessageHandler> surrender_handler = std::make_shared<GameSurrenderHandler>(message_sender, state_machine, table);
    std::shared_ptr<MessageHandler> restart_handler = std::make_shared<GameRestartHandler>(message_sender, state_machine, table);
    std::shared_ptr<MessageHandler> quit_handler = std::make_shared<GameQuitHandler>(message_sender, state_machine, table);
    std::shared_ptr<MessageHandler> insurance_resp_handler = std::make_shared<InsuranceResponseHandler>(message_sender, state_machine, table);

    // Dispatcher
    std::shared_ptr<Dispatcher> dispatcher = std::make_shared<Dispatcher>(state_machine);
    dispatcher->registerHandler(engine_msg::Quit, quit_handler);
    dispatcher->registerHandler(engine_msg::Restart, restart_handler);
    dispatcher->registerHandler(gp_msg::Wager, wager_handler);
    dispatcher->registerHandler(gp_msg::Hit, hit_handler);
    dispatcher->registerHandler(gp_msg::DoubleDown, double_down_handler);
    dispatcher->registerHandler(gp_msg::Stand, stand_handler);
    dispatcher->registerHandler(gp_msg::Split, split_handler);
    dispatcher->registerHandler(gp_msg::PlayerSurrender, surrender_handler);
    dispatcher->registerHandler(gp_msg::InsuranceResponse, insurance_resp_handler);
    setDispatcher(dispatcher);
  }

  const std::string getName() const override {
    return "Game";
  }

  void setTable(const std::shared_ptr<Table> &table) {
    table_ = table;
  }

  const std::shared_ptr<Table> &getTable() const {
    return table_;
  }

private:
  std::shared_ptr<Table> table_;
};
