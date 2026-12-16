/* 包装 MinGW <time.h>，补充其缺失的 POSIX 函数声明，仅供 clangd 跳转使用。
 * 搜索顺序上本 stub 目录(-I)先于 MinGW(-isystem)，故 #include <time.h> 先到此处，
 * 再用 #include_next 引入真正的 MinGW <time.h>。 */
#ifndef CLANGD_STUB_TIME_H_WRAPPER
#define CLANGD_STUB_TIME_H_WRAPPER

#include_next <time.h>

#ifdef __cplusplus
extern "C" {
#endif

/* POSIX 线程安全的时间转换函数，MinGW 未提供（只有 gmtime_s/localtime_s） */
struct tm* gmtime_r(const time_t* timep, struct tm* result);
struct tm* localtime_r(const time_t* timep, struct tm* result);
char* strptime(const char* s, const char* format, struct tm* tm);
time_t timegm(struct tm* tm);

#ifdef __cplusplus
}
#endif

#endif /* CLANGD_STUB_TIME_H_WRAPPER */
