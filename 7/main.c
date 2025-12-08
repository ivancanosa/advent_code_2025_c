#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define MAXLINE  1024  
#define EMPTY    '.'
#define SPLITTER '^'

typedef uint64_t u64;

int fgetline(char *s, FILE *file, int limit) {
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

int seek(char *s, char c) {
    int i = 0;
    for (; s[i] != c && s[i] != '\0'; i++);

    if (s[i] == '\0') {
        printf("char %c not found\n", c);
        exit(1);
    }

    return i;
}

void solve(FILE *file) {
    char line[MAXLINE];

    fgetline(line, file, MAXLINE);
    int len = strlen(line);

    u64 *arr = (u64 *)calloc(len, sizeof(u64));
    arr[seek(line, 'S')] = 1;

    u64 result1 = 0;
    u64 result2 = 0;
    while (fgetline(line, file, MAXLINE)) {
        for (int i = 0; i < len; i++) {
            if (line[i] == SPLITTER && arr[i]) {
                arr[i-1] += arr[i];
                arr[i+1] += arr[i];
                arr[i]    = 0;
                result1++;
            }
        }
    }

    for (int i=0; i < len; i++) {
        result2 += arr[i];
    }

    printf("ex1: %lu\n", result1);
    printf("ex2: %lu\n", result2);

    free(arr);
}

int main() {
    FILE *file = fopen("input", "r");

    solve(file);

    fclose(file);
    return 0;
}
