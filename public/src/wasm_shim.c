#include <stdio.h>
#include <string.h>
#undef system
static char sv_async_buf[1 << 20];
__attribute__((export_name("sv_async_ptr"))) void *sv_async_ptr(void) { return sv_async_buf; }
__attribute__((export_name("sv_async_size"))) int sv_async_size(void) { return (int)sizeof(sv_async_buf); }
__attribute__((constructor)) static void sv_init(void) { setvbuf(stdout, NULL, _IONBF, 0); }
int sv_system(const char *cmd)
{
    if (cmd && strcmp(cmd, "cls") == 0) { fputs("\x1b[2J\x1b[H", stdout); return 0; }
    return 0;
}
