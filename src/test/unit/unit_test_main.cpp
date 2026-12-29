#include <memory>

// Test interfaces
#include "test/game_test.h"

// Deck tests
#include "test/unit/game/chi_squared_shuffle.h"
#include "test/unit/game/distribution_shuffle.h"
#include "test/unit/game/lossless_shuffle.h"

// Secure random tests
#include "test/unit/game/secure_random_bytes_fills_buffer.h"
#include "test/unit/game/secure_random_bytes_calls_differ.h"
#include "test/unit/game/secure_random_uniform_index_bounds.h"
#include "test/unit/game/secure_random_retries_on_eintr.h"
#include "test/unit/game/secure_random_throws_on_failure.h"
#include "test/unit/game/secure_random_handles_short_reads.h"
#include "test/unit/game/secure_random_logs_failure.h"

// Logging tests
#include "test/unit/logging/log_level_error.h"
#include "test/unit/logging/log_level_warn.h"
#include "test/unit/logging/log_level_info.h"
#include "test/unit/logging/log_level_debug.h"
#include "test/unit/logging/parse_log_level.h"
#include "test/unit/logging/log_default_mask.h"
#include "test/unit/logging/log_without_file_stderr.h"

// Launcher config tests
#include "test/unit/config/malformed_json.h"
#include "test/unit/config/missing_key.h"
#include "test/unit/config/missing_section.h"
#include "test/unit/config/non_string_value.h"

// IPC connection tests
#include "test/unit/ipc/connection_delivers_seeded_message.h"
#include "test/unit/ipc/connection_delivers_all_frames_in_order.h"
#include "test/unit/ipc/connection_holds_partial_frame.h"
#include "test/unit/ipc/connection_skips_bad_frame_and_delivers_next.h"
#include "test/unit/ipc/connection_pump_reads_socket_and_delivers.h"
#include "test/unit/ipc/connection_eof_delivers_buffered_data.h"
#include "test/unit/ipc/connection_registry_delivers_seeded_message.h"
#include "test/unit/ipc/connection_registry_mixed_connections.h"

#include "bjlogger.h"
bjlogger::Logger logger("logs/unit_test.log", bjlogger::INFO);

int main(int argc, char **argv) {

  std::vector<std::shared_ptr<Test>> all_tests{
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

    // IPC connection tests
    std::make_shared<ConnectionDeliversSeededMessageTest>(),
    std::make_shared<ConnectionDeliversAllFramesInOrderTest>(),
    std::make_shared<ConnectionHoldsPartialFrameTest>(),
    std::make_shared<ConnectionSkipsBadFrameAndDeliversNextTest>(),
    std::make_shared<ConnectionPumpDeliversBufferedThenReadsSocketTest>(),
    std::make_shared<ConnectionEofDeliversBufferedDataAndMarksCloseTest>(),
    std::make_shared<ConnectionRegistryDeliversSeededMessageWithoutNewBytesTest>(),
    std::make_shared<ConnectionRegistryMixedSeededAndLiveConnectionsTest>(),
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
