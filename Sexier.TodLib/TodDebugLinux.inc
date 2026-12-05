#include "TodDebug.h"
#include "../SexierAppFramework/Common.h"
#include <cstdio>
#include <cstdarg>
#include <cstdlib>
#include <mutex>
#include <chrono>
#include <stdexcept>

namespace {
std::mutex todLogMutex;
std::string todLogPath;
void todWrite(const char* message, bool log) {
    std::lock_guard<std::mutex> lock(todLogMutex);
    std::fprintf(stderr, "%s\n", message);
    if (log && !todLogPath.empty()) {
        if (FILE* f = std::fopen(todLogPath.c_str(), "a")) {
            std::fprintf(f, "%s\n", message);
            std::fclose(f);
        }
    }
}
void todFormat(bool log, const char* format, va_list args) {
    char buffer[4096];
    if (std::vsnprintf(buffer, sizeof(buffer), format, args) >= 0) todWrite(buffer, log);
}
}
void TodLog(const char* format, ...) { va_list a; va_start(a, format); todFormat(true, format, a); va_end(a); }
void TodTrace(const char* format, ...) { va_list a; va_start(a, format); todFormat(false, format, a); va_end(a); }
void TodTraceAndLog(const char* format, ...) { va_list a; va_start(a, format); todFormat(true, format, a); va_end(a); }
void TodLogString(const char* message) { todWrite(message, true); }
void TodTraceWithoutSpamming(const char* format, ...) {
    static std::mutex mutex;
    static auto last = std::chrono::steady_clock::time_point::min();
    std::lock_guard<std::mutex> lock(mutex);
    auto now = std::chrono::steady_clock::now();
    if (last != std::chrono::steady_clock::time_point::min() && now - last < std::chrono::seconds(1)) return;
    last = now;
    va_list a; va_start(a, format); todFormat(false, format, a); va_end(a);
}
void TodAssertFailed(const char* condition, const char* file, int line, const char* format, ...) {
    TodLog("Assertion failed: %s (%s:%d)", condition, file, line);
    va_list a; va_start(a, format); todFormat(true, format, a); va_end(a);
}
void TodErrorMessageBox(const char* message, const char* title) {
    std::string error = std::string(title ? title : "PVZ error") + ": " + (message ? message : "Unknown resource error");
    TodLogString(error.c_str());
    throw std::runtime_error(error);
}
void* TodMalloc(int size) { TOD_ASSERT(size > 0); return std::malloc(size); }
void TodFree(void* block) { std::free(block); }
void TodTraceMemory() {}
void TodHesitationTrace(...) {}
void (*gBetaSubmitFunc)() = nullptr;
void TodAssertInitForApp() {
    auto folder = Sexier::GetAppDataFolder() + "userdata/";
    Sexier::MkDir(folder);
    { std::lock_guard<std::mutex> lock(todLogMutex); todLogPath = folder + "log.txt"; }
    TodLog("Started");
}
