#pragma once
#ifndef _WIN32
#include <dlfcn.h>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <algorithm>
#include <cctype>

namespace OpenPVZGL {
struct Context {
    void* eglDisplay = nullptr;
    void* eglContext = nullptr;
    void* eglDraw = nullptr;
    void* eglRead = nullptr;
    unsigned eglAPI = 0;
    void* glxDisplay = nullptr;
    void* glxContext = nullptr;
    unsigned long glxDraw = 0, glxRead = 0;
};
struct API {
    void* egl = dlopen("libEGL.so.1", RTLD_LAZY | RTLD_LOCAL);
    void* glx = dlopen("libGLX.so.0", RTLD_LAZY | RTLD_LOCAL);
    template<class T> static T sym(void* lib, const char* name) {
        return lib ? reinterpret_cast<T>(dlsym(lib, name)) : nullptr;
    }
    using Get = void* (*)();
    Get ed = sym<Get>(egl,"eglGetCurrentDisplay");
    Get ec = sym<Get>(egl,"eglGetCurrentContext");
    void* (*es)(int) = sym<decltype(es)>(egl,"eglGetCurrentSurface");
    unsigned (*eq)() = sym<decltype(eq)>(egl,"eglQueryAPI");
    unsigned (*eb)(unsigned) = sym<decltype(eb)>(egl,"eglBindAPI");
    unsigned (*em)(void*,void*,void*,void*) = sym<decltype(em)>(egl,"eglMakeCurrent");
    Get xd = sym<Get>(glx,"glXGetCurrentDisplay");
    Get xc = sym<Get>(glx,"glXGetCurrentContext");
    unsigned long (*xdraw)() = sym<decltype(xdraw)>(glx,"glXGetCurrentDrawable");
    unsigned long (*xread)() = sym<decltype(xread)>(glx,"glXGetCurrentReadDrawable");
    int (*xm)(void*,unsigned long,unsigned long,void*) = sym<decltype(xm)>(glx,"glXMakeContextCurrent");
    const char* rendererName() const {
        using GetProc = void* (*)(const char*);
        auto getProc = sym<GetProc>(egl, "eglGetProcAddress");
        using GetString = const unsigned char* (*)(unsigned);
        auto getString = getProc ? reinterpret_cast<GetString>(getProc("glGetString")) : nullptr;
        const auto* name = getString ? getString(0x1F01) : nullptr;
        return name ? reinterpret_cast<const char*>(name) : "unknown";
    }
    bool eglReady() const { return ed && ec && es && eq && eb && em; }
    bool glxReady() const { return xd && xc && xdraw && xread && xm; }
    Context capture() const {
        Context c;
        if (eglReady()) { c.eglDisplay=ed(); c.eglContext=ec(); c.eglDraw=es(0x3059); c.eglRead=es(0x305A); c.eglAPI=eq(); }
        if (glxReady()) { c.glxDisplay=xd(); c.glxContext=xc(); c.glxDraw=xdraw(); c.glxRead=xread(); }
        return c;
    }
    bool switchTo(const Context& c) const {
        const auto current = capture();
        if (current.glxContext && !xm(current.glxDisplay,0,0,nullptr)) { std::fputs("GLX unbind failed\n",stderr); return false; }
        if (current.eglContext && !em(current.eglDisplay,nullptr,nullptr,nullptr)) { std::fputs("EGL unbind failed\n",stderr); return false; }
        if (c.eglAPI && eglReady() && !eb(c.eglAPI)) { std::fprintf(stderr,"EGL bind API failed: %x\n",c.eglAPI); return false; }
        if (c.eglContext && !em(c.eglDisplay,c.eglDraw,c.eglRead,c.eglContext)) { std::fputs("EGL bind context failed\n",stderr); return false; }
        if (c.glxContext && !xm(c.glxDisplay,c.glxDraw,c.glxRead,c.glxContext)) { std::fputs("GLX bind context failed\n",stderr); return false; }
        return true;
    }
};
inline bool usableRenderer(const char* name) {
    std::string lower = name ? name : "";
    std::transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char c){return std::tolower(c);});
    if (lower.empty() || lower == "unknown") return false;
    for (const char* token : {"llvmpipe", "softpipe", "swrast", "software", "swiftshader", "lavapipe", "swr rasterizer"})
        if (lower.find(token) != std::string::npos) return false;
    return true;
}
static API& api() { static API instance; return instance; }
static Context nativeContext;
static bool enabled = false;
static bool restoreFailed = false;
class Scope {
    bool active = false;
    Context host;
public:
    explicit Scope(bool initialization=false) {
        if (!enabled) return;
        auto& a=api();
        if (!a.eglReady()) throw std::runtime_error("Offscreen GPU requires EGL context functions");
        host=a.capture();
        active=true;
        Context next=initialization ? Context{} : nativeContext;
        if (!a.switchTo(next)) {
            a.switchTo(host);
            active=false;
            throw std::runtime_error("Cannot activate isolated native graphics context");
        }
    }
    Scope(const Scope&)=delete;
    Scope& operator=(const Scope&)=delete;
    ~Scope() {
        if (active && !api().switchTo(host)) {
            restoreFailed=true;
            std::fputs("PVZ: failed to restore host graphics context\n",stderr);
        }
    }
};
}
#endif
