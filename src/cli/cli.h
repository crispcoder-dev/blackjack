#pragma once

#include "cli/handlers/cash_in_response_handler.h"
#include "cli/handlers/change_wager_response_handler.h"
#include "cli/handlers/cli_round_completed_handler.h"
#include "cli/handlers/display_balance_handler.h"
#include "cli/handlers/display_hand_result_handler.h"
#include "cli/handlers/display_insurance_result_handler.h"
#include "cli/handlers/display_table_handler.h"
#include "cli/handlers/insufficient_funds_handler.h"
#include "cli/handlers/play_response_handler.h"
#include "cli/handlers/quit_handler.h"
#include "cli/handlers/request_input_handler.h"
#include "cli/handlers/request_insurance_handler.h"
#include "cli/handlers/restart_handler.h"
#include "cli/states/cli_start_state.h"
#include "cli/states/playing_hand_state.h"
#include "cli/states/wait_state.h"
#include "subsystem/message/message_receiver.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state/quit_state.h"
#include "subsystem/state/state.h"
#include "subsystem/state/state_kind.h"
#include "subsystem/state_machine.h"
#include "subsystem/subsystem.h"
#include <memory>

class CLI : public Subsystem {
public:
  CLI(const std::shared_ptr<MessageSender> &message_sender,
      const std::shared_ptr<MessageReceiver> &message_receiver) {
    setMessageSender(message_sender);
    setMessageReceiver(message_receiver);

    // State Machine
    std::shared_ptr<StateMachine> state_machine = std::make_shared<StateMachine>();
    state_machine->setName("CLI State Machine");
    std::shared_ptr<State> start_state = std::make_shared<CLIStartState>(message_sender, state_machine);
    std::shared_ptr<State> playing_hand_state = std::make_shared<PlayingHandState>(message_sender, state_machine);
    std::shared_ptr<State> wait_state = std::make_shared<WaitState>();
    std::shared_ptr<State> quit_state = std::make_shared<QuitState>();

    state_machine->registerState(start_state);
    state_machine->registerState(playing_hand_state);
    state_machine->registerState(wait_state);
    state_machine->registerState(quit_state);
    state_machine->setCurrentState(start_state);
    setStateMachine(state_machine);

    // Handlers
    std::shared_ptr<MessageHandler> restart_handler =
        std::make_shared<RestartHandler>(message_sender, state_machine_);

    std::shared_ptr<MessageHandler> quit_handler =
        std::make_shared<QuitHandler>(message_sender, state_machine_);

    std::shared_ptr<MessageHandler> display_table_handler =
        std::make_shared<DisplayTableHandler>(message_sender, state_machine_);

    std::shared_ptr<MessageHandler> display_hand_result_handler =
        std::make_shared<DisplayHandResultHandler>(message_sender,
                                                   state_machine_);

    std::shared_ptr<MessageHandler> display_insurance_result_handler =
        std::make_shared<DisplayInsuranceResultHandler>(message_sender,
                                                        state_machine_);

    std::shared_ptr<MessageHandler> display_balance_handler =
        std::make_shared<DisplayBalanceHandler>(message_sender, state_machine_);

    std::shared_ptr<MessageHandler> play_response_handler =
        std::make_shared<PlayResponseHandler>(message_sender, state_machine_);

    std::shared_ptr<MessageHandler> cash_in_response_handler =
        std::make_shared<CashInResponseHandler>(message_sender, state_machine_);

    std::shared_ptr<MessageHandler> change_wager_response_handler =
        std::make_shared<ChangeWagerResponseHandler>(message_sender,
                                                     state_machine_);

    std::shared_ptr<MessageHandler> request_input_handler =
        std::make_shared<RequestInputHandler>(message_sender, state_machine_);

    std::shared_ptr<MessageHandler> insufficient_funds_handler =
        std::make_shared<InsufficientFundsHandler>(message_sender,
                                                   state_machine_);

    std::shared_ptr<MessageHandler> request_insurance_handler =
        std::make_shared<RequestInsuranceHandler>(message_sender,
                                                  state_machine_);

    std::shared_ptr<MessageHandler> cli_round_completed_handler =
        std::make_shared<CLIRoundCompletedHandler>(message_sender,
                                                   state_machine_);

    // Dispatcher
    std::shared_ptr<Dispatcher> dispatcher = std::make_shared<Dispatcher>(state_machine);
    dispatcher->registerHandler(MessageKind::Restart, restart_handler);
    dispatcher->registerHandler(MessageKind::Quit, quit_handler);
    dispatcher->registerHandler(MessageKind::DisplayTable, display_table_handler);
    dispatcher->registerHandler(MessageKind::DisplayHandResult, display_hand_result_handler);
    dispatcher->registerHandler(MessageKind::DisplayInsuranceResult, display_insurance_result_handler);
    dispatcher->registerHandler(MessageKind::DisplayBalance, display_balance_handler);
    dispatcher->registerHandler(MessageKind::PlayResponse, play_response_handler);
    dispatcher->registerHandler(MessageKind::CashInResponse, cash_in_response_handler);
    dispatcher->registerHandler(MessageKind::ChangeWagerResponse, change_wager_response_handler);
    dispatcher->registerHandler(MessageKind::RequestInput, request_input_handler);
    dispatcher->registerHandler(MessageKind::InsufficientFunds, insufficient_funds_handler);
    dispatcher->registerHandler(MessageKind::RequestInsurance, request_insurance_handler);
    dispatcher->registerHandler(MessageKind::CLIRoundCompleted, cli_round_completed_handler);
    setDispatcher(dispatcher);
  }

  const std::string getName() const override {
    return "CLI";
  }

  bool isQuitState() override {
    return state_machine_->getCurrentState()->kind() == StateKind::Quit;
  }
};
