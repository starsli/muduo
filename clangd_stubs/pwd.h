/* Linux <pwd.h> 桩，仅供 clangd 在 Windows 上解析/跳转使用。 */
#ifndef CLANGD_STUB_PWD_H
#define CLANGD_STUB_PWD_H

#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

struct passwd
{
  char* pw_name;
  char* pw_passwd;
  uid_t pw_uid;
  gid_t pw_gid;
  char* pw_gecos;
  char* pw_dir;
  char* pw_shell;
};

struct passwd* getpwuid(uid_t uid);
struct passwd* getpwnam(const char* name);
int getpwuid_r(uid_t uid, struct passwd* pwd, char* buf, size_t buflen,
               struct passwd** result);

#ifdef __cplusplus
}
#endif

#endif /* CLANGD_STUB_PWD_H */
