#pragma once 

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

static int fgetline(char *s, FILE *file, int limit) {
    int c;
    while (limit-- > 1 && (c = fgetc(file)) != EOF && c != '\n') *s++ = c;

    if (limit <= 1) {
        printf("error: line too long\n");
        exit(1);
    }
    if (c == EOF) return 0;

    *s = '\0';

    return 1;
}

int isemptyline(char *l) {
    while (*l != '\0' && isspace(*l)) l++;

    return *l == '\0';
}

static int getnlines(FILE *file) {
    int c, nlines = 0;
    while ((c = fgetc(file)) != EOF) {
        if (c == '\n') nlines++;
    }

    rewind(file);
    return nlines;
}

int findchar(char *s, char c) {
    int i = 0;

    while (*s != '\0' && *s != c){
        s++;
        i++;
    }

    return *s == '\0' ? -1 : i;
}
