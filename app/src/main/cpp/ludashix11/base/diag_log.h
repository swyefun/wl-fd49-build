#pragma once

namespace ludashi::diag {
void Write(const char* priority, const char* fmt, ...) __attribute__((format(printf, 2, 3)));
}
