#pragma once

#include "cli/handlers/cash_in_response.h"
#include "cli/handlers/change_wager_response.h"
#include "cli/handlers/display_balance.h"
#include "cli/handlers/display_hand_result.h"
#include "cli/handlers/display_insurance_result.h"
#include "cli/handlers/display_table.h"
#include "cli/handlers/insufficient_funds.h"
#include "cli/handlers/play_response.h"
#include "cli/handlers/quit.h"
#include "cli/handlers/request_choice.h"
#include "cli/handlers/request_insurance.h"
#include "cli/handlers/restart.h"
#include "cli/handlers/round_completed.h"
#include "cli/handlers/set_interface_phase.h"
#include "cli/state/states/play.h"
#include "cli/state/states/start.h"
#include "cli/state/states/wait.h"
#include "engine/console/input.h"
#include "engine/console/input_router.h"
#include "engine/message/messages/restart.h"
#include "engine/message/receiver.h"
#include "engine/message/sender.h"
#include "engine/state/state.h"
#include "engine/state/states/quit.h"
#include "engine/state_machine.h"
#include "engine/subsystem.h"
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
    std::shared_ptr<State> play_state = std::make_shared<CLIPlayState>(message_sender);
    std::shared_ptr<State> quit_state = std::make_shared<QuitState>();

    state_machine->registerState(start_state);
    state_machine->registerState(wait_state);
    state_machine->registerState(play_state);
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
    dispatcher->registerHandler(engine_msg::Restart, restart_handler);
    dispatcher->registerHandler(engine_msg::Quit, quit_handler);
    dispatcher->registerHandler(engine_msg::SetInterfacePhase, set_interface_state_handler);
    dispatcher->registerHandler(cli_msg::DisplayTable, display_table_handler);
    dispatcher->registerHandler(cli_msg::DisplayHandResult, display_hand_result_handler);
    dispatcher->registerHandler(cli_msg::DisplayInsuranceResult, display_insurance_result_handler);
    dispatcher->registerHandler(cli_msg::DisplayBalance, display_balance_handler);
    dispatcher->registerHandler(cli_msg::PlayResponse, play_response_handler);
    dispatcher->registerHandler(cli_msg::CashInResponse, cash_in_response_handler);
    dispatcher->registerHandler(cli_msg::ChangeWagerResponse, change_wager_response_handler);
    dispatcher->registerHandler(cli_msg::RequestChoice, request_choice_handler);
    dispatcher->registerHandler(cli_msg::InsufficientFunds, insufficient_funds_handler);
    dispatcher->registerHandler(cli_msg::RequestInsurance, request_insurance_handler);
    dispatcher->registerHandler(cli_msg::RoundCompleted, round_completed_handler);
    setDispatcher(dispatcher);
  }

  void pollInput() override {
    std::string line;
    if (console_input_.pollStdinLine(line)) {
      router_->submitLine(line);
    }
  }

  void onReconnected() override {
    receiveMessage(std::make_shared<RestartMessage>("Interface", ""));
  }

  const std::string getName() const override {
    return "CLI";
  }

  bool isQuitState() override {
    return state_machine_->getCurrentState()->kind() == engine_state::Quit;
  }

private:
  std::shared_ptr<ConsoleInputRouter> router_;
  ConsoleInput console_input_;
};
