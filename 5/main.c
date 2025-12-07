#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#define MAXLINE  1024  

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

int isemptyline(char *line) {
    char c = 0;
    while ((c = *line++) == ' ' || c == '\t' || c == '\n');
    return c == '\0';
}

int get_limits(char *line, u64 *lower, u64 *upper) {
    char *start = line;
    for (;*line != '-' && *line != '\0'; line++);
    if (*line == '\0') return 1;

    *line = '\0';
    *lower = atoll(start);
    *upper = atoll(line+1);

    return 0;
}

struct range {
    u64 lower, upper;
    struct range *next;
};

struct range *range_create(u64 lower, u64 upper) {
    struct range *r = (struct range *)malloc(sizeof(struct range));
    r->lower = lower;
    r->upper = upper;
    r->next = NULL;
    return r;
}

void range_free(struct range *r) {
    if (!r) return;

    struct range *aux;
    while (r) {
        aux = r->next;
        free(r);
        r = aux;
    }
}

void range_print(struct range *r) {
    for(; r != NULL; r = r->next) {
        printf("%lu-%lu\n", r->lower, r->upper);
    }
}

int range_size(struct range *r) {
    int i = 0;
    while ( (r = r->next) != NULL) i++;
    return i;
}

void range_add(struct range *r, u64 lower, u64 upper) {
    struct range *prev = NULL, *start = r;

    for (; r && (r->lower <= lower); prev = r, r = r->next) {
        if (lower >= r->lower && upper <= r->upper){
            return;
        } else if (r->lower <= lower &&
                lower <= r->upper &&
                r->upper <= upper) {
            r->upper = upper;
            return;
        }
    }

    if (prev && !r) {
        prev->next = range_create(lower, upper);
    } else if (!prev && !(r->next)) {
        r->next = range_create(lower, upper);
    } else if (r->lower > lower) {
        prev->next = range_create(lower, upper);
        prev->next->next = r;
    } else {
        r->next = range_create(lower, upper);
    }
}

int range_contains(struct range *r, u64 value) {
    if (r == NULL) return 0;

    for (; r; r = r->next) {
        if (r->lower <= value && value <= r->upper) return 1;
    }

    return 0;
}

void range_selfmerge(struct range *next) {
    struct range *prev = next;
    next = next->next;
    while (next) {
        if (prev->lower <= next->lower && next->upper <= prev->upper) {
            next = next->next;
            prev->next = next;
            continue;
        }
        if (prev->lower <= next->lower && next->lower <= prev->upper &&
                prev->upper <= next->upper) {
            prev->upper = next->upper;
            next = next->next;
            prev->next = next;
            continue;
        }

        prev = next;
        next = next->next;
    }
}

u64 range_computefresh(struct range *r) {
    u64 result = 0;
    for (; r; r = r->next) {
        result += r->upper - r->lower + 1;
    }

    return result;
}

enum State {LIMITS, ID};

int main() {
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    FILE *file = fopen("input", "r");

    char line[MAXLINE];
    enum State state = LIMITS;
    struct range *r = range_create(0, 0);
    u64 lower = 0, upper = 0;
    int result = 0;

    while (fgetline(line, file, MAXLINE)) {
        if(isemptyline(line)){
            state = ID;
            range_selfmerge(r);
            continue;
        }

        switch (state) {
            case LIMITS:
                get_limits(line, &lower, &upper); 
                range_add(r, lower, upper);
                break;
            case ID:
                result += range_contains(r, atoll(line));
                break;
        }
    }
    printf("ex1: %d\n", result);
    printf("ex2: %lu\n", range_computefresh(r->next));

    range_free(r);
    fclose(file);

    clock_gettime(CLOCK_MONOTONIC, &end);
    long seconds = end.tv_sec - start.tv_sec;
    long nanoseconds = end.tv_nsec - start.tv_nsec;
    double elapsed = seconds + nanoseconds*1e-9;
    printf("Elapsed time: %.9f seconds\n", elapsed);
    return 0;
}
