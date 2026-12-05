#pragma once

// MaixCDK 的 CVI 头和 C++ 运行库共用这个弱符号。
extern "C" __attribute__((weak)) void *__dso_handle;
