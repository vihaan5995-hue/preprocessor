#ifndef HEADER_H
#define HEADER_H
#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

void strip_comment(FILE *in, FILE *out);
void process_includes(FILE *in, FILE *out);
void process_macros(FILE *in, FILE *out);

#endif