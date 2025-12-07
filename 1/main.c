#include <stdio.h>
#include <stdlib.h>

#define MAXWORD    32  
#define DIAL_SIZE  100
#define DIAL_START 50

char fgetline(char* s, FILE *file, int limit) {
    char c;
    while (limit-- > 1 && (c = fgetc(file)) != EOF && c != '\n') *s++ = c;

    if (limit <= 1) return 0;
    if (c == EOF) return 0;

    *s = '\0';

    return 1;
}

void exercise_1(FILE *file) {
    char instruction[MAXWORD];
    int dial = DIAL_START, matches = 0;

    while (fgetline(instruction, file, MAXWORD)) {
        int move = atoi(&instruction[1]);
        switch(instruction[0]) {
            case 'L':
                dial = (dial + (DIAL_SIZE - (move % DIAL_SIZE))) % DIAL_SIZE;
                break;
            case 'R':
                dial = (dial + move) % DIAL_SIZE;
                break;
            default:
                printf("invalid instruction: %s\n", instruction);
                exit(1);
                break;
        }

        if (dial == 0) matches++;
    }

    printf("Matches exercise 1: %d\n", matches);
    rewind(file);
}

int transient_compute(int *dial, int move) {
    int step = move < 0 ? -1 : 1;
    int matches = 0;

    do {
        *dial += step;
        move -= step;

        if (*dial >= DIAL_SIZE) *dial = 0;
        if (*dial == 0) matches++;
        if (*dial < 0) *dial = DIAL_SIZE - 1;

        if (move == 0) break;
    } while(1);

    return matches;
}

void exercise_2(FILE *file) {
    char instruction[MAXWORD];
    int dial = DIAL_START, matches = 0;

    while (fgetline(instruction, file, MAXWORD)) {
        int move = atoi(&instruction[1]);

        switch(instruction[0]) {
            case 'L':
                matches += transient_compute(&dial, -move);
                break;
            case 'R':
                matches += transient_compute(&dial, move);
                break;
            default:
                printf("invalid instruction: %s\n", instruction);
                exit(1);
                break;
        }
    }

    printf("Matches exercise 2: %d\n", matches);
    rewind(file);
}

int main() {
    FILE* file = fopen("input", "r");

    exercise_1(file);
    exercise_2(file);

    fclose(file);
    return 0;
}
