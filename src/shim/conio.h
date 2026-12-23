#ifndef SV_CONIO_H
#define SV_CONIO_H
/* Browser shim for the Windows-only <conio.h> */
#include <stdlib.h>
__attribute__((import_module("env"), import_name("sv_getch"))) int getch(void);
int sv_system(const char *cmd);
#define system(cmd) sv_system(cmd)
#endif
