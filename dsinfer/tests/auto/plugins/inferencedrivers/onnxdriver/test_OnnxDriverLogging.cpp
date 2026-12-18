#include <string>
#include <string_view>
#include <vector>

#include <stdcorelib/support/logging.h>

#include <onnxdriver/OnnxDriverLogging.h>

#define BOOST_TEST_MAIN
#include <boost/test/unit_test.hpp>

namespace {

    struct Record {
        int level;
        std::string message;
    };

    std::vector<Record> records;

    void collect(int level, const stdc::LogContext &, const std::string_view &message) {
        records.push_back({level, std::string(message)});
    }

    struct Sink {
        Sink() {
            records.clear();
            stdc::Logger::setLogCallback(&collect);
        }
        ~Sink() {
            stdc::Logger::setLogCallback(nullptr);
        }
    };

}

BOOST_AUTO_TEST_CASE(termination_status_is_logged_as_warning) {
    Sink sink;

    ds::onnxdriver::logOrtMessage(
        ORT_LOGGING_LEVEL_ERROR, "test",
        "Non-zero status code returned while running Loop node. Name:'loop' Status Message: "
        "Exiting due to terminate flag being set to true.");

    BOOST_REQUIRE_EQUAL(records.size(), 1u);
    BOOST_CHECK(records[0].level == stdc::Logger::Warning);
    BOOST_CHECK(records[0].message.find("terminate flag") != std::string::npos);
}

BOOST_AUTO_TEST_CASE(ordinary_error_is_logged_as_critical) {
    Sink sink;

    ds::onnxdriver::logOrtMessage(
        ORT_LOGGING_LEVEL_ERROR, "test",
        "Non-zero status code returned while running Add node. Status Message: invalid shape");

    BOOST_REQUIRE_EQUAL(records.size(), 1u);
    BOOST_CHECK(records[0].level == stdc::Logger::Critical);
    BOOST_CHECK(records[0].message.find("invalid shape") != std::string::npos);
}
