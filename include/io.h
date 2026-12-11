#ifndef IO_H
#define IO_H

#include <stdio.h>
#include "control.h"

int open_source(const char *filename, FILE **out_fp, int *need_close);
void print_banner(void);
void print_menu(void);

#endif //IO_H
