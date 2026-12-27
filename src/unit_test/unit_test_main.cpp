#include <memory>

// Game test interfaces
#include "unit_test/game/test.h"

// Scripted game tests
#include "unit_test/game/tests/blackjack_push.h"
#include "unit_test/game/tests/blackjack_win.h"
#include "unit_test/game/tests/bust.h"
#include "unit_test/game/tests/double_down.h"
#include "unit_test/game/tests/empty_wager.h"
#include "unit_test/game/tests/hit.h"
#include "unit_test/game/tests/insurance.h"
#include "unit_test/game/tests/lose.h"
#include "unit_test/game/tests/max_wager.h"
#include "unit_test/game/tests/min_wager.h"
#include "unit_test/game/tests/nan_wager.h"
#include "unit_test/game/tests/negative_wager.h"
#include "unit_test/game/tests/push.h"
#include "unit_test/game/tests/split.h"
#include "unit_test/game/tests/stand.h"
#include "unit_test/game/tests/surrender.h"
#include "unit_test/game/tests/surrender_dealer_ace.h"
#include "unit_test/game/tests/surrender_dealer_ace_insurance.h"
#include "unit_test/game/tests/dealer_stands_soft_17.h"
#include "unit_test/game/tests/dealer_draws_to_soft_17.h"
#include "unit_test/game/tests/win.h"
#include "unit_test/game/tests/zero_wager.h"

// Reactive game tests
#include "unit_test/game/tests/reshuffle_deck.h"

// Deck tests
#include "unit_test/game/tests/chi_squared_shuffle.h"
#include "unit_test/game/tests/distribution_shuffle.h"
#include "unit_test/game/tests/lossless_shuffle.h"

// Secure random tests
#include "unit_test/game/tests/secure_random_bytes_fills_buffer.h"
#include "unit_test/game/tests/secure_random_bytes_calls_differ.h"
#include "unit_test/game/tests/secure_random_uniform_index_bounds.h"
#include "unit_test/game/tests/secure_random_retries_on_eintr.h"
#include "unit_test/game/tests/secure_random_throws_on_failure.h"
#include "unit_test/game/tests/secure_random_handles_short_reads.h"
#include "unit_test/game/tests/secure_random_logs_failure.h"

// Scripted CLI tests
#include "unit_test/cli/tests/cash_in.h"
#include "unit_test/cli/tests/cash_in_rejected.h"
#include "unit_test/cli/tests/change_wager.h"
#include "unit_test/cli/tests/change_wager_bad_amount.h"
#include "unit_test/cli/tests/change_wager_missing_amount.h"
#include "unit_test/cli/tests/change_wager_range.h"
#include "unit_test/cli/tests/check_balance.h"
#include "unit_test/cli/tests/choice_not_offered.h"
#include "unit_test/cli/tests/choice_selection.h"
#include "unit_test/cli/tests/help.h"
#include "unit_test/cli/tests/input_dropped_while_waiting.h"
#include "unit_test/cli/tests/insurance_selection.h"
#include "unit_test/cli/tests/menu_invalid_selection.h"
#include "unit_test/cli/tests/menu_letter.h"
#include "unit_test/cli/tests/menu_number.h"
#include "unit_test/cli/tests/play.h"
#include "unit_test/cli/tests/quit.h"
#include "unit_test/cli/tests/set_interface_phase.h"

// Logging tests
#include "unit_test/logging/tests/log_level_error.h"
#include "unit_test/logging/tests/log_level_warn.h"
#include "unit_test/logging/tests/log_level_info.h"
#include "unit_test/logging/tests/log_level_debug.h"
#include "unit_test/logging/tests/parse_log_level.h"
#include "unit_test/logging/tests/log_default_mask.h"
#include "unit_test/logging/tests/log_without_file_stderr.h"

// Launcher config tests
#include "unit_test/config/tests/malformed_json.h"
#include "unit_test/config/tests/missing_key.h"
#include "unit_test/config/tests/missing_section.h"
#include "unit_test/config/tests/non_string_value.h"

// Scripted player tests
#include "unit_test/player/tests/blackjack.h"
#include "unit_test/player/tests/bust.h"
#include "unit_test/player/tests/cash_in_accepted.h"
#include "unit_test/player/tests/cash_in_bad_integer.h"
#include "unit_test/player/tests/cash_in_zero_amount.h"
#include "unit_test/player/tests/change_wager_accepted.h"
#include "unit_test/player/tests/change_wager_bad_integer.h"
#include "unit_test/player/tests/change_wager_insufficient_funds.h"
#include "unit_test/player/tests/check_balance.h"
#include "unit_test/player/tests/insurance_accepted.h"
#include "unit_test/player/tests/insurance_balance.h"
#include "unit_test/player/tests/insurance_declined_low_balance.h"
#include "unit_test/player/tests/insurance_insufficient_funds.h"
#include "unit_test/player/tests/insurance_offer.h"
#include "unit_test/player/tests/insurance_rejected.h"
#include "unit_test/player/tests/insurance_result_lose.h"
#include "unit_test/player/tests/insurance_result_not_accepted.h"
#include "unit_test/player/tests/insurance_stale_bet.h"
#include "unit_test/player/tests/insurance_result_win.h"
#include "unit_test/player/tests/lose.h"
#include "unit_test/player/tests/play_accepted.h"
#include "unit_test/player/tests/play_insufficient_funds.h"
#include "unit_test/player/tests/play_while_in_progress.h"
#include "unit_test/player/tests/push.h"
#include "unit_test/player/tests/surrender_outcome.h"
#include "unit_test/player/tests/win.h"

#include "bjlogger.h"
bjlogger::Logger logger("logs/unit_test.log", bjlogger::INFO);

int main(int argc, char **argv) {

  std::vector<std::shared_ptr<Test>> all_tests{
    // Scripted game tests
    std::make_shared<ZeroWagerTest>(),
    std::make_shared<EmptyWagerTest>(),
    std::make_shared<NegativeWagerTest>(),
    std::make_shared<NaNWagerTest>(),
    std::make_shared<MaxWagerTest>(),
    std::make_shared<MinWagerTest>(),
    std::make_shared<StandTest>(),
    std::make_shared<HitTest>(),
    std::make_shared<DoubleDownTest>(),
    std::make_shared<SplitTest>(),
    std::make_shared<InsuranceTest>(),
    std::make_shared<SurrenderTest>(),
    std::make_shared<SurrenderDealerAceTest>(),
    std::make_shared<SurrenderDealerAceInsuranceTest>(),
    std::make_shared<DealerStandsOnSoft17Test>(),
    std::make_shared<DealerDrawsToSoft17Test>(),
    std::make_shared<WinTest>(),
    std::make_shared<LoseTest>(),
    std::make_shared<PushTest>(),
    std::make_shared<BustTest>(),
    std::make_shared<BlackjackWinTest>(),
    std::make_shared<BlackjackPushTest>(),

    // Reactive game tests
    std::make_shared<ReshuffleDeckTest>(),

    // Deck tests
    std::make_shared<DistributionShuffleTest>(),
    std::make_shared<ChiSquaredPosition0Test>(),
    std::make_shared<LosslessShuffleTest>(),

    // Secure random tests
    std::make_shared<SecureRandomBytesFillsBufferTest>(),
    std::make_shared<SecureRandomBytesCallsDifferTest>(),
    std::make_shared<SecureRandomUniformIndexBoundsTest>(),
    std::make_shared<SecureRandomRetriesOnEintrTest>(),
    std::make_shared<SecureRandomThrowsOnFailureTest>(),
    std::make_shared<SecureRandomHandlesShortReadsTest>(),
    std::make_shared<SecureRandomLogsFailureTest>(),

    // Scripted CLI tests
    std::make_shared<CLICashInTest>(),
    std::make_shared<CLICashInRejectedTest>(),
    std::make_shared<CLICashInUpperBoundTest>(),
    std::make_shared<CLIChangeWagerTest>(),
    std::make_shared<CLIChangeWagerMissingAmountTest>(),
    std::make_shared<CLIChangeWagerBadAmountTest>(),
    std::make_shared<CLIChangeWagerBelowRangeTest>(),
    std::make_shared<CLIChangeWagerAboveRangeTest>(),
    std::make_shared<CLICheckBalanceTest>(),
    std::make_shared<CLIHelpTest>(),
    std::make_shared<CLIInputDroppedWhileWaitingTest>(),
    std::make_shared<CLIChoiceSelectionTest>(),
    std::make_shared<CLIChoicePartialPromptTest>(),
    std::make_shared<CLIChoiceNotOfferedTest>(),
    std::make_shared<CLIInsuranceSelectionTest>(),
    std::make_shared<CLIMenuNumberTest>(),
    std::make_shared<CLIMenuNumberQuitTest>(),
    std::make_shared<CLIMenuLetterTest>(),
    std::make_shared<CLIMenuLetterQuitTest>(),
    std::make_shared<CLIMenuInvalidSelectionTest>(),
    std::make_shared<CLIPlayTest>(),
    std::make_shared<CLIQuitTest>(),
    std::make_shared<CLISetInterfacePhaseTest>(),

    // Scripted player tests
    std::make_shared<PlayerCashInAcceptedTest>(),
    std::make_shared<PlayerCashInZeroAmountTest>(),
    std::make_shared<PlayerCashInBadIntegerTest>(),
    std::make_shared<PlayerChangeWagerAcceptedTest>(),
    std::make_shared<PlayerChangeWagerBadIntegerTest>(),
    std::make_shared<PlayerChangeWagerInsufficientFundsTest>(),
    std::make_shared<PlayerCheckBalanceTest>(),
    std::make_shared<PlayerPlayAcceptedTest>(),
    std::make_shared<PlayerPlayWhileInProgressTest>(),
    std::make_shared<PlayerPlayInsufficientFundsTest>(),
    std::make_shared<PlayerWinTest>(),
    std::make_shared<PlayerLoseTest>(),
    std::make_shared<PlayerBustTest>(),
    std::make_shared<PlayerPushTest>(),
    std::make_shared<PlayerBlackjackTest>(),
    std::make_shared<PlayerSurrenderOutcomeTest>(),
    std::make_shared<PlayerInsuranceOfferTest>(),
    std::make_shared<PlayerInsuranceAcceptedTest>(),
    std::make_shared<PlayerInsuranceRejectedTest>(),
    std::make_shared<PlayerInsuranceDeclinedLowBalanceTest>(),
    std::make_shared<PlayerInsuranceInsufficientFundsTest>(),
    std::make_shared<PlayerInsuranceResultWinTest>(),
    std::make_shared<PlayerInsuranceResultLoseTest>(),
    std::make_shared<PlayerInsuranceResultNotAcceptedTest>(),
    std::make_shared<PlayerInsuranceStaleBetTest>(),
    std::make_shared<PlayerInsuranceWinOddWagerBalanceTest>(),
    std::make_shared<PlayerInsuranceLoseOddWagerBalanceTest>(),
    std::make_shared<PlayerInsuranceWinEvenWagerBalanceTest>(),

    // Logging tests
    std::make_shared<LogLevelErrorWritesOnlyErrorTest>(),
    std::make_shared<LogLevelWarnWritesErrorAndWarnTest>(),
    std::make_shared<LogLevelInfoWritesErrorWarnInfoTest>(),
    std::make_shared<LogLevelDebugWritesAllTest>(),
    std::make_shared<ParseLogLevelTest>(),
    std::make_shared<LogDefaultMaskIsErrorTest>(),
    std::make_shared<LogWithoutFileWritesErrorsToStderrOnlyTest>(),

    // Launcher config tests
    std::make_shared<LauncherConfigMalformedJsonTest>(),
    std::make_shared<LauncherConfigMissingKeyTest>(),
    std::make_shared<LauncherConfigMissingSectionTest>(),
    std::make_shared<LauncherConfigNonStringValueTest>(),
  };

  logger.LOG(bjlogger::INFO, "-------Unit Tests-------");
  bool any_failed = false;
  for (const auto &test : all_tests) {
    logger.LOG(bjlogger::INFO, "running test " + test->getName());
    if (!test->run()) {
      std::cout << test->getName() << " failed\n";
      any_failed = true;
    }
  }

  return any_failed;
}
