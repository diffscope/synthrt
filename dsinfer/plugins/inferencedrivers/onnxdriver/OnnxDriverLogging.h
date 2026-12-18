#ifndef DSINFER_INFERENCEDRIVERS_ONNXDRIVER_ONNXDRIVERLOGGING_H
#define DSINFER_INFERENCEDRIVERS_ONNXDRIVER_ONNXDRIVERLOGGING_H

#include <string_view>

#include <onnxruntime_c_api.h>

#include <synthrt/Support/Logging.h>

namespace ds::onnxdriver {

    extern srt::LogCategory g_log;

    /// Returns whether \a message is ONNX Runtime's status for a requested termination.
    ///
    /// ONNX Runtime reports a terminate flag as an ordinary node failure in some execution
    /// paths. Such a message describes an expected cancellation and must not be logged as a
    /// critical error.
    inline bool isTerminationStatus(std::string_view message) noexcept {
        return message.find("Exiting due to terminate flag being set to true") !=
               std::string_view::npos;
    }

    /// Logs an ONNX Runtime message at the matching driver log level.
    ///
    /// ONNX Runtime reports a requested termination as an ordinary node failure in some
    /// execution paths. Forward that status as a warning so an expected cancellation does not
    /// appear as a critical error.
    inline void logOrtMessage(OrtLoggingLevel severity, const char *codeLocation,
                              const char *message) noexcept {
        const char *text = message ? message : "";
        switch (severity) {
            case ORT_LOGGING_LEVEL_VERBOSE:
                g_log.srtDebug("[%1] %2", codeLocation, text);
                break;
            case ORT_LOGGING_LEVEL_WARNING:
                g_log.srtWarning("[%1] %2", codeLocation, text);
                break;
            case ORT_LOGGING_LEVEL_ERROR:
                if (isTerminationStatus(text)) {
                    g_log.srtWarning("[%1] %2", codeLocation, text);
                } else {
                    g_log.srtCritical("[%1] %2", codeLocation, text);
                }
                break;
            case ORT_LOGGING_LEVEL_FATAL:
                g_log.srtFatal("[%1] %2", codeLocation, text);
                break;
            default:
                g_log.srtInfo("[%1] %2", codeLocation, text);
                break;
        }
    }

}

#endif // DSINFER_INFERENCEDRIVERS_ONNXDRIVER_ONNXDRIVERLOGGING_H
