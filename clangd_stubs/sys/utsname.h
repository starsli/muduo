/* Linux <sys/utsname.h> 桩，仅供 clangd 在 Windows 上解析/跳转使用。 */
#ifndef CLANGD_STUB_SYS_UTSNAME_H
#define CLANGD_STUB_SYS_UTSNAME_H

#ifdef __cplusplus
extern "C" {
#endif

#define _UTSNAME_LENGTH 65

struct utsname
{
  char sysname[_UTSNAME_LENGTH];
  char nodename[_UTSNAME_LENGTH];
  char release[_UTSNAME_LENGTH];
  char version[_UTSNAME_LENGTH];
  char machine[_UTSNAME_LENGTH];
  char domainname[_UTSNAME_LENGTH];
};

int uname(struct utsname* name);

#ifdef __cplusplus
}
#endif

#endif /* CLANGD_STUB_SYS_UTSNAME_H */
