#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>

#define MAXWORD    1024  
#define MAXNUMBER  128

typedef uint64_t u64;

int fgetline(char *s, FILE *file, int limit) {
    char c;
    while (limit-- > 1 && (c = fgetc(file)) != EOF && c != '\n') *s++ = c;

    if (limit <= 1) return 0;
    if (c == EOF) return 0;

    *s = '\0';

    return 1;
}

void getlimits(char *range, u64 *lower, u64 *upper) {
    char *start = range;
    while (*range != '-') range++;
    *range = '\0';
    *lower = atoll(start);
    *upper = atoll(++range);
}

int is_invalid1(u64 id) {
    char astr[MAXNUMBER];
    snprintf(astr, sizeof(astr), "%" PRIu64, id);

    char *str = &astr[0];
    int n = strlen(str);

    if (n % 2 != 0) return 0;

    for (; *(str + n/2) != '\0'; str++) {
        if (*str != *(str + n/2)) return 0;
    }

    return 1;
}

int is_invalid2(u64 id) {
    char astr[MAXNUMBER];
    snprintf(astr, sizeof(astr), "%" PRIu64, id);

    char *str   = &astr[0];
    int   n     =  strlen(str);
    char *start =  str;
    char *end   =  start + n;

    for (int repetition_count = 2; repetition_count <= n; repetition_count++) {
        if (n % repetition_count != 0) continue;

        int invalid     = 1;
        int substr_size = n / repetition_count;

        for (int i = 0; i < substr_size; i++) {
            str = start + i;
            for (char c = *str; str < end; str += substr_size) {
                if (c != *str) invalid = 0;
            }
        }

        if (invalid) return 1;
    }

    return 0;
}

int main() {
    FILE* file = fopen("input", "r");
    char line[MAXWORD] = {NULL};
    char *range = NULL;

    fgetline(line, file, MAXWORD);
    u64 lower = 0, upper = 0, invalids1 = 0, invalids2 = 0;
    while ((range = strtok(range ? NULL : line, ","))) {
        getlimits(range, &lower, &upper);

        for(u64 i = lower; i <= upper; i++) {
            invalids1 += is_invalid1(i) ? i : 0 ;
            invalids2 += is_invalid2(i) ? i : 0 ;
        }
    }
    printf("Acc invalid tags 1: %" PRIu64 "\n", invalids1);
    printf("Acc invalid tags 2: %" PRIu64 "\n", invalids2);

    fclose(file);
    return 0;
}
