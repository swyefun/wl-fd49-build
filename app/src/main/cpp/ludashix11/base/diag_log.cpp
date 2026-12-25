#include "base/diag_log.h"

#include <cstdarg>
#include <cstdio>
#ifdef __ANDROID__
#include <android/log.h>
#endif

namespace ludashi::diag {

void Write(const char* priority, const char* fmt, ...) {
    char message[2048];
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(message, sizeof(message), fmt, args);
    va_end(args);
#ifdef __ANDROID__
    int prio = (priority && priority[0] == 'E') ? ANDROID_LOG_ERROR :
               (priority && priority[0] == 'W') ? ANDROID_LOG_WARN : ANDROID_LOG_INFO;
    __android_log_print(prio, "LudashiX11", "%s", message);
#endif
}

}
