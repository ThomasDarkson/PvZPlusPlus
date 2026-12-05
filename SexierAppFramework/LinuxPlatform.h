#pragma once
#ifndef _WIN32
#include <cstdint>
#include <chrono>
#include <thread>
#include <atomic>
using BYTE = std::uint8_t;
using WORD = std::uint16_t;
using DWORD = std::uint32_t;
using UINT = unsigned int;
inline DWORD GetCurrentThreadId() noexcept {
    static std::atomic<DWORD> next{1};
    thread_local const DWORD id = next.fetch_add(1, std::memory_order_relaxed);
    return id;
}
inline DWORD GetTickCount() noexcept {
    return static_cast<DWORD>(std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count());
}
inline DWORD timeGetTime() noexcept { return GetTickCount(); }
inline void Sleep(DWORD milliseconds) {
    if (milliseconds == 0) std::this_thread::yield();
    else std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}
#endif
