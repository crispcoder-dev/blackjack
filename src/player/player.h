#pragma once

#include "engine/dispatcher.h"
#include "engine/message/receiver.h"
#include "engine/message/sender.h"
#include "engine/state/state.h"
#include "engine/state/states/quit.h"
#include "engine/state_machine.h"
#include "engine/subsystem.h"
#include "player/bank.h"
#include "player/handlers/blackjack.h"
#include "player/handlers/bust.h"
#include "player/handlers/cash_in.h"
#include "player/handlers/change_wager.h"
#include "player/handlers/check_balance.h"
#include "player/handlers/choice.h"
#include "player/handlers/game_choice.h"
#include "player/handlers/insurance.h"
#include "player/handlers/insurance_offer.h"
#include "player/handlers/insurance_result.h"
#include "player/handlers/lose.h"
#include "player/handlers/play.h"
#include "player/handlers/push.h"
#include "player/handlers/quit.h"
#include "player/handlers/restart.h"
#include "player/handlers/round_completed.h"
#include "player/handlers/surrender.h"
#include "player/handlers/table_data.h"
#include "player/handlers/wager_response.h"
#include "player/handlers/win.h"
#include "player/message/kinds.h"
#include "player/state/states/play.h"
#include "player/state/states/start.h"
#include "player/wager_control.h"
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
    std::shared_ptr<State> start_state = std::make_shared<PlayerStartState>();
    std::shared_ptr<State> play_state = std::make_shared<PlayerPlayState>();
    state_machine->registerState(quit_state);
    state_machine->registerState(start_state);
    state_machine->registerState(play_state);
    state_machine->setCurrentState(start_state);
    setStateMachine(state_machine);

    // Handlers
    std::shared_ptr<MessageHandler> quit_handler =
        std::make_shared<PlayerQuitHandler>(message_sender, state_machine);

    std::shared_ptr<MessageHandler> restart_handler =
        std::make_shared<PlayerRestartHandler>(message_sender, state_machine);

    std::shared_ptr<MessageHandler> cash_in_handler =
        std::make_shared<CashInHandler>(message_sender, state_machine, bank_);

    std::shared_ptr<MessageHandler> change_wager_handler =
        std::make_shared<ChangeWagerHandler>(message_sender, state_machine,
                                             bank_, wager_control_);

    std::shared_ptr<MessageHandler> check_balance_handler =
        std::make_shared<CheckBalanceHandler>(message_sender, bank_);

    std::shared_ptr<MessageHandler> play_handler =
        std::make_shared<PlayHandler>(message_sender, state_machine, bank_,
                                      wager_control_);

    std::shared_ptr<MessageHandler> game_choice_handler =
        std::make_shared<GameChoiceHandler>(message_sender);

    std::shared_ptr<MessageHandler> choice_handler =
        std::make_shared<ChoiceHandler>(message_sender, state_machine,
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

    std::shared_ptr<MessageHandler> win_handler =
        std::make_shared<WinHandler>(message_sender, state_machine, bank_);

    std::shared_ptr<MessageHandler> lose_handler =
        std::make_shared<LoseHandler>(message_sender, state_machine, bank_);

    std::shared_ptr<MessageHandler> bust_handler =
        std::make_shared<BustHandler>(message_sender, state_machine, bank_);

    std::shared_ptr<MessageHandler> push_handler =
        std::make_shared<PushHandler>(message_sender, state_machine, bank_);

    std::shared_ptr<MessageHandler> surrender_handler =
        std::make_shared<PlayerSurrenderHandler>(message_sender, state_machine, bank_);

    std::shared_ptr<MessageHandler> blackjack_handler =
        std::make_shared<BlackjackHandler>(message_sender, state_machine, bank_);

    std::shared_ptr<MessageHandler> round_completed_handler =
        std::make_shared<RoundCompletedHandler>(message_sender, state_machine);

    std::shared_ptr<MessageHandler> wager_response_handler =
        std::make_shared<WagerResponseHandler>(message_sender, state_machine);

    // Dispatcher
    std::shared_ptr<Dispatcher> dispatcher =
        std::make_shared<Dispatcher>(state_machine);
    dispatcher->registerHandler(engine_msg::Quit, quit_handler);
    dispatcher->registerHandler(engine_msg::Restart, restart_handler);
    dispatcher->registerHandler(pi_msg::CashIn, cash_in_handler);
    dispatcher->registerHandler(pi_msg::ChangeWager, change_wager_handler);
    dispatcher->registerHandler(pi_msg::CheckBalance, check_balance_handler);
    dispatcher->registerHandler(pi_msg::Choice, choice_handler);
    dispatcher->registerHandler(pi_msg::Insurance, insurance_handler);
    dispatcher->registerHandler(pi_msg::Play, play_handler);
    dispatcher->registerHandler(gp_msg::TableData, table_data_handler);
    dispatcher->registerHandler(gp_msg::Choice, game_choice_handler);
    dispatcher->registerHandler(gp_msg::Win, win_handler);
    dispatcher->registerHandler(gp_msg::Lose, lose_handler);
    dispatcher->registerHandler(gp_msg::Bust, bust_handler);
    dispatcher->registerHandler(gp_msg::Push, push_handler);
    dispatcher->registerHandler(gp_msg::GameSurrender, surrender_handler);
    dispatcher->registerHandler(gp_msg::Blackjack, blackjack_handler);
    dispatcher->registerHandler(gp_msg::InsuranceOffer, insurance_offer_handler);
    dispatcher->registerHandler(gp_msg::InsuranceResult, insurance_result_handler);
    dispatcher->registerHandler(gp_msg::RoundCompleted, round_completed_handler);
    dispatcher->registerHandler(gp_msg::WagerResponse, wager_response_handler);
    setDispatcher(dispatcher);
  }

  const std::string getName() const override {
    return "Player";
  }

private:
  std::shared_ptr<WagerControl> wager_control_;
  std::shared_ptr<Bank> bank_;
};
