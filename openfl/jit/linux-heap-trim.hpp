#pragma once
#ifndef _WIN32
#include <dlfcn.h>
#include <cstddef>

namespace OpenPVZHeap {
inline bool trimUnusedPages() noexcept {
    void* libc = dlopen("libc.so.6", RTLD_LAZY | RTLD_LOCAL);
    if (!libc) return false;
    using Trim = int (*)(std::size_t);
    auto trim = reinterpret_cast<Trim>(dlsym(libc, "malloc_trim"));
    const bool released = trim && trim(0) != 0;
    dlclose(libc);
    return released;
}
}
#endif
