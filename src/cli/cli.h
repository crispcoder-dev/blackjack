#pragma once

#include "cli/handlers/cash_in_response_handler.h"
#include "cli/handlers/change_wager_response_handler.h"
#include "cli/handlers/display_balance_handler.h"
#include "cli/handlers/display_hand_result_handler.h"
#include "cli/handlers/display_insurance_result_handler.h"
#include "cli/handlers/display_table_handler.h"
#include "cli/handlers/insufficient_funds_handler.h"
#include "cli/handlers/play_response_handler.h"
#include "cli/handlers/quit_handler.h"
#include "cli/handlers/request_choice_handler.h"
#include "cli/handlers/request_insurance_handler.h"
#include "cli/handlers/restart_handler.h"
#include "cli/handlers/round_completed_handler.h"
#include "cli/handlers/set_interface_phase_handler.h"
#include "cli/states/play_state.h"
#include "cli/states/start_state.h"
#include "cli/states/wait_state.h"
#include "subsystem/console_input.h"
#include "subsystem/console_input_router.h"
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

    // Input router
    router_ = std::make_shared<ConsoleInputRouter>();

    // State Machine
    std::shared_ptr<StateMachine> state_machine = std::make_shared<StateMachine>();
    state_machine->setName("CLI State Machine");
    std::shared_ptr<State> start_state = std::make_shared<CLIStartState>(message_sender, state_machine, router_);
    std::shared_ptr<State> wait_state = std::make_shared<CLIWaitState>();
    std::shared_ptr<State> playing_hand_state = std::make_shared<CLIPlayState>(message_sender);
    std::shared_ptr<State> quit_state = std::make_shared<QuitState>();

    state_machine->registerState(start_state);
    state_machine->registerState(wait_state);
    state_machine->registerState(playing_hand_state);
    state_machine->registerState(quit_state);
    state_machine->setCurrentState(start_state);

    setStateMachine(state_machine);

    // Handlers
    std::shared_ptr<MessageHandler> restart_handler =
        std::make_shared<RestartHandler>(state_machine_);

    std::shared_ptr<MessageHandler> quit_handler =
        std::make_shared<QuitHandler>(state_machine_);

    std::shared_ptr<MessageHandler> cash_in_response_handler =
        std::make_shared<CashInResponseHandler>();

    std::shared_ptr<MessageHandler> change_wager_response_handler =
        std::make_shared<ChangeWagerResponseHandler>();

    std::shared_ptr<MessageHandler> display_table_handler =
        std::make_shared<DisplayTableHandler>();

    std::shared_ptr<MessageHandler> display_hand_result_handler =
        std::make_shared<DisplayHandResultHandler>();

    std::shared_ptr<MessageHandler> display_insurance_result_handler =
        std::make_shared<DisplayInsuranceResultHandler>();

    std::shared_ptr<MessageHandler> display_balance_handler =
        std::make_shared<DisplayBalanceHandler>();

    std::shared_ptr<MessageHandler> insufficient_funds_handler =
        std::make_shared<InsufficientFundsHandler>();

    std::shared_ptr<MessageHandler> play_response_handler =
        std::make_shared<PlayResponseHandler>();

    std::shared_ptr<MessageHandler> request_choice_handler =
        std::make_shared<RequestChoiceHandler>(message_sender, router_);

    std::shared_ptr<MessageHandler> request_insurance_handler =
        std::make_shared<RequestInsuranceHandler>(message_sender, router_);

    std::shared_ptr<MessageHandler> round_completed_handler =
        std::make_shared<CLIRoundCompletedHandler>();

    std::shared_ptr<MessageHandler> set_interface_state_handler =
        std::make_shared<SetInterfacePhaseHandler>(state_machine_);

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
    dispatcher->registerHandler(MessageKind::RequestChoice, request_choice_handler);
    dispatcher->registerHandler(MessageKind::InsufficientFunds, insufficient_funds_handler);
    dispatcher->registerHandler(MessageKind::RequestInsurance, request_insurance_handler);
    dispatcher->registerHandler(MessageKind::PlayerRoundCompleted, round_completed_handler);
    dispatcher->registerHandler(MessageKind::SetInterfacePhase, set_interface_state_handler);
    setDispatcher(dispatcher);
  }

  void consolePump() {
    std::string line;
    if (console_input_.pollStdinLine(line)) {
      router_->submitLine(line);
    }
  }

  const std::string getName() const override {
    return "CLI";
  }

  bool isQuitState() override {
    return state_machine_->getCurrentState()->kind() == StateKind::Quit;
  }

private:
  std::shared_ptr<ConsoleInputRouter> router_;
  ConsoleInput console_input_;
};
