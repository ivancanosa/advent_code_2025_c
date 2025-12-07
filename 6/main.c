#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define MAXLINE 4096  
#define MAXWORD 32

typedef uint64_t u64;

int countlines(FILE *file) {
    int c = 0, lines = 0;
    while ( (c = fgetc(file)) != EOF) {
        if (c == '\n') lines++;
    }

    rewind(file);

    return lines;
}

int isemptyline(char *line) {
    char c = 0;
    while ((c = *line++) == ' ' || c == '\t' || c == '\n');
    return c == '\0';
}

char *getnextword(char *s, char *line) {
    for (; *line == ' '; line++);
    if (*line == '\0') return NULL;

    for (; (*s = *line) != ' ' && *s != '\0'; line++, s++);
    if (*s == ' ') *s = '\0';

    return line;
}

int fgetline(char **o, FILE *file, int limit) {
    char *s = (char*) malloc(sizeof(char) * MAXLINE);
    char *start = s;
    int c;
    while (limit-- > 1 && (c = fgetc(file)) != EOF && c != '\n') *s++ = c;

    if (limit <= 1) {
        printf("error: line too long\n");
        exit(1);
    }
    if (c == EOF) return 0;

    *s = '\0';

    *o = start;
    return 1;
}

void exercise1(char **lines_arg, int nlines) {
    char **lines = (char **) calloc(nlines + 1, sizeof(char*));
    memcpy(lines, lines_arg, sizeof(char*) * nlines);

    char **ops   = (char **) calloc(nlines + 1, sizeof(char*));
    for (int i = 0; i < nlines; i++) {
        ops[i] = (char *)malloc(MAXWORD * sizeof(char *));
    }

    u64 result = 0;
    while (1) {
        for (int i = 0; i < nlines; i++) {
            lines[i] = getnextword(ops[i], lines[i]);
        }
        if (!lines[0]) break;

        u64 result_aux = 0;
        switch (ops[nlines-1][0]) {
            case '+':
                result_aux = 0;
                for (int i = 0; i < nlines-1; i++) 
                    result_aux += atoll(ops[i]);
                break;
            case '*':
                result_aux = 1;
                for (int i = 0; i < nlines-1; i++) 
                    result_aux *= atoll(ops[i]);
                break;
        }

        result += result_aux;
    }

    printf("ex1: %lu\n", result);

    free(lines);
    for (int i = 0; i < nlines; i++) {
        free(ops[i]);
    }
    free(ops);
}

char **transpose(char **lines, int nlines) {
    int ow = strlen(lines[0]);
    int oh = nlines;

    char **tr = (char**) calloc(ow + 1, sizeof(char*));
    for (int i = 0; i < ow; i++) 
        tr[i] = (char *) calloc(oh + 1, sizeof(char));

    for (int x = 0; x < ow; x++) {
        for (int y = 0; y < oh; y++) {
            tr[x][y] = lines[y][x];
        }
        tr[x][oh] = '\0';
    }

    return tr;
}

void exercise2(char **lines_arg, int nlines_arg) {
    char **_lines = transpose(lines_arg, nlines_arg);

    int first_op   = 1;
    char op        = 0;
    u64 result_acc = 0;
    u64 result     = 0;
    for (char **lines = _lines; *lines; lines++) {
        if (isemptyline(*lines)) {
            first_op = 1;
            continue;
        }

        if (first_op) {
            result += result_acc;
            op = (*lines)[strlen(*lines) - 1];
            result_acc = op == '+' ? 0 : 1;
        }

        switch (op) {
            case '+':
                result_acc += atoll(*lines);
                break;
            case '*':
                result_acc *= atoll(*lines);
        }

        first_op = 0;
    }
    
    result += result_acc;
    printf("ex2: %lu\n", result);

    for (char **p = _lines; *p; p++) free(*p);
    free(_lines);
}

int main() {
    FILE *file = fopen("input", "r");
    int nlines = countlines(file);
    char **lines = (char **) calloc(nlines + 1, sizeof(char *));

    for (int i = 0; fgetline(&lines[i], file, MAXLINE); i++);

    exercise1(lines, nlines);
    exercise2(lines, nlines);

    for (char **p = lines ; *p; p++) free(*p);
    free(lines);
    fclose(file);
    return 0;
}
