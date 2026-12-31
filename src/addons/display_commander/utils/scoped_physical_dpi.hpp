#pragma once

#include <windows.h>

// Switches this thread to per-monitor-v2 DPI awareness for its lifetime so sizes and positions are in physical
// pixels. No-op before Windows 10 1607 (no SetThreadDpiAwarenessContext).
class ScopedPhysicalDpi {
   public:
    ScopedPhysicalDpi() {
        const SetThreadDpiAwarenessContextFn set_fn = GetSetFn();
        if (set_fn != nullptr) {
            previous_ = set_fn(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        }
    }
    ~ScopedPhysicalDpi() {
        const SetThreadDpiAwarenessContextFn set_fn = GetSetFn();
        if (set_fn != nullptr && previous_ != nullptr) {
            set_fn(previous_);
        }
    }
    ScopedPhysicalDpi(const ScopedPhysicalDpi&) = delete;
    ScopedPhysicalDpi& operator=(const ScopedPhysicalDpi&) = delete;

   private:
    using SetThreadDpiAwarenessContextFn = DPI_AWARENESS_CONTEXT(WINAPI*)(DPI_AWARENESS_CONTEXT);
    static SetThreadDpiAwarenessContextFn GetSetFn() {
        static const SetThreadDpiAwarenessContextFn fn = [] {
            HMODULE user32 = GetModuleHandleW(L"user32.dll");
            return user32 == nullptr ? nullptr
                                     : reinterpret_cast<SetThreadDpiAwarenessContextFn>(
                                           GetProcAddress(user32, "SetThreadDpiAwarenessContext"));
        }();
        return fn;
    }
    DPI_AWARENESS_CONTEXT previous_ = nullptr;
};
