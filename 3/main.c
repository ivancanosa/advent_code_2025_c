#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <inttypes.h>

#define MAXLINE    1024  

typedef uint64_t u64;

int fgetline(char *s, FILE *file, int limit) {
    char c;
    while (limit-- > 1 && (c = fgetc(file)) != EOF && c != '\n') *s++ = c;

    if (limit <= 1) {
        printf("error: line too long\n");
        exit(1);
    }
    if (c == EOF) return 0;

    *s = '\0';

    return 1;
}

void optimize_digits(char *digits, int digits_count, char new_digit) {
    u64 max_value          = atoll(digits);
    char *digits_dup       = strdup(digits);
    char *optimized_digits = strdup(digits);

    for (int i = 0; i < digits_count; i++) {
        strcpy(digits_dup, digits);
        char *aux = digits_dup + i;
        while (*(aux+1) != '\0') {
            *aux = *(aux+1);
            aux++;
        }
        digits_dup[digits_count - 1] = new_digit;
        u64 new_value = atoll(digits_dup);
        if (new_value > max_value) {
            max_value = new_value;
            strcpy(optimized_digits, digits_dup);
        }
    }

    strcpy(digits, optimized_digits);
    free(digits_dup);
    free(optimized_digits);
}

u64 max_line_joltage(char *line, int digits_count) {
    char *digits = (char*) malloc(sizeof(char)*(digits_count+1));
    strncpy(digits, line, digits_count);
    digits[digits_count] = '\0';
    line += digits_count;

    for (; *line != '\0'; line++) {
        optimize_digits(digits, digits_count, *line);
    }

    u64 result = atoll(digits);
    free(digits);

    return result;
}

void exercise1(FILE *file) {
    char line[MAXLINE];
    u64 joltage = 0;

    while (fgetline(line, file, MAXLINE)) {
        joltage += max_line_joltage(line, 2);
    }
    printf("Joltage ex 1: %lu\n", joltage);

    rewind(file);
}

void exercise2(FILE *file) {
    char line[MAXLINE];
    u64 joltage = 0;

    while (fgetline(line, file, MAXLINE)) {
        joltage += max_line_joltage(line, 12);
    }
    printf("Joltage ex 2: %lu\n", joltage);

    rewind(file);
}

int main() {
    FILE* file = fopen("input", "r");

    exercise1(file);
    exercise2(file);

    fclose(file);
    return 0;
}
