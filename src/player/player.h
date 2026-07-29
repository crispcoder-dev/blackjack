#pragma once

#include "player/bank.h"
#include "player/handlers/cash_in_handler.h"
#include "player/handlers/change_wager_handler.h"
#include "player/handlers/check_balance_handler.h"
#include "player/handlers/input_message_handler.h"
#include "player/handlers/insurance_handler.h"
#include "player/handlers/insurance_offer_handler.h"
#include "player/handlers/insurance_result_handler.h"
#include "player/handlers/play_handler.h"
#include "player/handlers/player_blackjack_handler.h"
#include "player/handlers/player_bust_handler.h"
#include "player/handlers/player_choice_handler.h"
#include "player/handlers/player_lose_handler.h"
#include "player/handlers/player_push_handler.h"
#include "player/handlers/player_quit_handler.h"
#include "player/handlers/player_restart_handler.h"
#include "player/handlers/player_surrendered_handler.h"
#include "player/handlers/player_win_handler.h"
#include "player/handlers/round_completed_handler.h"
#include "player/handlers/table_data_handler.h"
#include "player/handlers/wager_response_handler.h"
#include "player/states/play_state.h"
#include "player/states/player_start_state.h"
#include "player/wager_control.h"
#include "subsystem/dispatcher.h"
#include "subsystem/message/message_receiver.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state/quit_state.h"
#include "subsystem/state/state.h"
#include "subsystem/state_machine.h"
#include "subsystem/subsystem.h"
#include <memory>

class Player : public Subsystem {
public:
  Player(const std::shared_ptr<MessageSender> &message_sender,
         const std::shared_ptr<MessageReceiver> &message_receiver) {
    setMessageSender(message_sender);
    setMessageReceiver(message_receiver);
    bank_ = std::make_shared<Bank>();
    wager_control_ = std::make_shared<WagerControl>();

    // Set inital bank balance
    bank_->add(1000);
    wager_control_->setWager(25);

    // State Machine
    std::shared_ptr<StateMachine> state_machine = std::make_shared<StateMachine>();
    state_machine->setName("Player State Machine");
    std::shared_ptr<State> quit_state = std::make_shared<QuitState>();
    std::shared_ptr<State> player_start_state = std::make_shared<PlayerStartState>();
    std::shared_ptr<State> play_state = std::make_shared<PlayState>();
    state_machine->registerState(quit_state);
    state_machine->registerState(player_start_state);
    state_machine->registerState(play_state);
    state_machine->setCurrentState(player_start_state);
    setStateMachine(state_machine);

    // Handlers
    std::shared_ptr<MessageHandler> player_quit_handler =
        std::make_shared<PlayerQuitHandler>(message_sender, state_machine);

    std::shared_ptr<MessageHandler> player_restart_handler =
        std::make_shared<PlayerRestartHandler>(message_sender, state_machine);

    std::shared_ptr<MessageHandler> cash_in_handler =
        std::make_shared<CashInHandler>(message_sender, state_machine, bank_);

    std::shared_ptr<MessageHandler> change_wager_handler =
        std::make_shared<ChangeWagerHandler>(message_sender, state_machine,
                                             bank_, wager_control_);

    std::shared_ptr<MessageHandler> check_balance_handler =
        std::make_shared<CheckBalanceHandler>(message_sender, state_machine,
                                              bank_);

    std::shared_ptr<MessageHandler> play_handler =
        std::make_shared<PlayHandler>(message_sender, state_machine, bank_,
                                      wager_control_);

    std::shared_ptr<MessageHandler> player_choice_handler =
        std::make_shared<PlayerChoiceHandler>(message_sender, state_machine);

    std::shared_ptr<MessageHandler> input_message_handler =
        std::make_shared<InputMessageHandler>(message_sender, state_machine,
                                              bank_, wager_control_);

    std::shared_ptr<MessageHandler> table_data_handler =
        std::make_shared<TableDataHandler>(message_sender, state_machine);

    std::shared_ptr<MessageHandler> insurance_offer_handler =
        std::make_shared<InsuranceOfferHandler>(message_sender, state_machine,
                                                bank_);

    std::shared_ptr<MessageHandler> insurance_handler =
        std::make_shared<InsuranceHandler>(message_sender, state_machine, bank_,
                                           wager_control_);

    std::shared_ptr<MessageHandler> insurance_result_handler =
        std::make_shared<InsuranceResultHandler>(message_sender, state_machine,
                                                 bank_, wager_control_);

    std::shared_ptr<MessageHandler> player_win_handler =
        std::make_shared<PlayerWinHandler>(message_sender, state_machine,
                                           bank_);

    std::shared_ptr<MessageHandler> player_lose_handler =
        std::make_shared<PlayerLoseHandler>(message_sender, state_machine,
                                            bank_);

    std::shared_ptr<MessageHandler> player_bust_handler =
        std::make_shared<PlayerBustHandler>(message_sender, state_machine,
                                            bank_);

    std::shared_ptr<MessageHandler> player_push_handler =
        std::make_shared<PlayerPushHandler>(message_sender, state_machine,
                                            bank_);

    std::shared_ptr<MessageHandler> player_surrendered_handler =
        std::make_shared<PlayerSurrenderedHandler>(message_sender,
                                                   state_machine, bank_);

    std::shared_ptr<MessageHandler> player_blackjack_handler =
        std::make_shared<PlayerBlackjackHandler>(message_sender, state_machine,
                                                 bank_);

    std::shared_ptr<MessageHandler> round_completed_handler =
        std::make_shared<RoundCompletedHandler>(message_sender, state_machine);

    std::shared_ptr<MessageHandler> wager_response_handler =
        std::make_shared<WagerResponseHandler>(message_sender, state_machine);

    // Dispatcher
    std::shared_ptr<Dispatcher> dispatcher =
        std::make_shared<Dispatcher>(state_machine);
    dispatcher->registerHandler(MessageKind::Quit, player_quit_handler);
    dispatcher->registerHandler(MessageKind::Restart, player_restart_handler);
    dispatcher->registerHandler(MessageKind::CashIn, cash_in_handler);
    dispatcher->registerHandler(MessageKind::ChangeWager, change_wager_handler);
    dispatcher->registerHandler(MessageKind::CheckBalance, check_balance_handler);
    dispatcher->registerHandler(MessageKind::PlayHand, play_handler);
    dispatcher->registerHandler(MessageKind::TableData, table_data_handler);
    dispatcher->registerHandler(MessageKind::PlayerChoice, player_choice_handler);
    dispatcher->registerHandler(MessageKind::Input, input_message_handler);
    dispatcher->registerHandler(MessageKind::PlayerWin, player_win_handler);
    dispatcher->registerHandler(MessageKind::PlayerLose, player_lose_handler);
    dispatcher->registerHandler(MessageKind::PlayerBust, player_bust_handler);
    dispatcher->registerHandler(MessageKind::PlayerPush, player_push_handler);
    dispatcher->registerHandler(MessageKind::PlayerSurrender, player_surrendered_handler);
    dispatcher->registerHandler(MessageKind::PlayerBlackjack, player_blackjack_handler);
    dispatcher->registerHandler(MessageKind::InsuranceOffer, insurance_offer_handler);
    dispatcher->registerHandler(MessageKind::Insurance, insurance_handler);
    dispatcher->registerHandler(MessageKind::InsuranceResult, insurance_result_handler);
    dispatcher->registerHandler(MessageKind::RoundCompleted, round_completed_handler);
    dispatcher->registerHandler(MessageKind::WagerResponse, wager_response_handler);
    setDispatcher(dispatcher);
  }

  const std::string getName() const override {
    return "Player";
  }

private:
  std::shared_ptr<WagerControl> wager_control_;
  std::shared_ptr<Bank> bank_;
};
