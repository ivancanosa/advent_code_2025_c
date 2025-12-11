#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <inttypes.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#include "minitest.h"
#include "data_structures.h"
#include "common.h"

#define MAXLINE 1024

int count_repeated(const char *s, char char_seek) {
    int i = 0;
    char c;
    while ((c = *s++) != '\0')
        if (c == char_seek) i++;

    return i;
}

struct machine parse_machine(char *line) {

    struct lights lights;
    lights_init(&lights);

    struct machine machine;

    while (isspace(*line)) line++;
    if (*line == '[') line++;
    
    // Parse lights
    int c = 0, i = 0;
    while ((c = *line++) != ']') {
        assert(c == '.' || c == '#');
        if (c == '.') {
            lights_clear(&lights, i);
        } else {
            lights_set(&lights, i);
        }
        i++;
    }
    machine.lights = lights;

    // Parse buttons
    i = 0;
    int v = 0;
    int nbuttons = count_repeated(line, '(');
    machine.wiring.nbuttons = nbuttons;
    machine.wiring.buttons = malloc(nbuttons * sizeof(struct ilist));
    struct ilist button;
    while ((c = *line++) != '{') {
        if (c == '(') {
            ilist_init(&button);
        }
        if (c == ',' || c == ')') {
            ilist_add(&button, v);
            v = 0;
        }
        if (c == ')') {
            ilist_fit(&button);
            machine.wiring.buttons[i++] = button;
        }
        if (isdigit(c)) {
            v = 10 * v + (c - '0');
        }
    }

    // Parse jolting
    struct ilist joltage;
    ilist_init(&joltage);
    v = 0;
    while ((c = *line++) != '\0') {
        if (c == ',' || c == '}') {
            ilist_add(&joltage, v);
            v = 0;
        }
        if (c == '}') {
            ilist_fit(&joltage);
            machine.joltage = joltage;
        }
        if (isdigit(c)) {
            v = 10 * v + (c - '0');
        }
    }
    
    return machine;
}


struct ilist apply_button(struct ilist *joltage, struct ilist* button) {
    struct ilist new_joltage = ilist_dup(joltage);

    for (int i = 0; i < button->size; i++) {
        int jolt_pos = ilist_get(button, i);
        ilist_set(&new_joltage, jolt_pos, ilist_get(&new_joltage, jolt_pos) + 1);
    }

    return new_joltage;
}

int visited_contains(struct ilist *visited, int nvisited, struct ilist v) {
    for (int i = 0; i < nvisited; i++) {
        if (ilist_eq(&visited[i], &v)) return 1;
    }

    return 0;
}

int get_heuristic(struct ilist *goal, struct ilist *current) {
    int h = 0;
    for (int i = 0; i < goal->size; i++) {
        int diff = ilist_get(goal, i) - ilist_get(current, i);
        if (diff > h) h = diff;
    }
    return h;
}

// TODO: This isn't working, too slow. Use a linear solver or implement
// gaussian elimination?
// A*
int minimize_buttons(struct machine *machine) {
    int cvisited = 20;
    struct ilist *visited = malloc(cvisited * sizeof(struct ilist));
    int nvisited = 0;

    struct ilist start;
    ilist_init(&start);
    for (int i = 0; i < machine->joltage.size; i++) {
        ilist_add(&start, 0);
    }
    visited[0] = start;
    nvisited++;

    struct ilist *goal = &machine->joltage;

    struct priority_queue queue;
    priority_queue_init(&queue);
    priority_queue_push(&queue, (struct queue_node){0, 0, start});

    while (1) {
        struct queue_node base_node = priority_queue_pop(&queue);
        struct ilist base_joltage = base_node.joltage;
        struct ilist new_joltage;
        int cost = base_node.cost;

        for (int i = 0; i < machine->wiring.nbuttons; i++) {
            struct ilist *button = &machine->wiring.buttons[i];

            new_joltage = apply_button(&base_joltage, button);    

            if (ilist_eq(goal, &new_joltage)) {
                return base_node.cost + 1;
            }

            if (visited_contains(visited, nvisited, new_joltage)) {
                ilist_free(&new_joltage);
                continue;
            }

            visited[nvisited++ - 1] = new_joltage;
            if (nvisited >= cvisited) {
                cvisited *= 2;
                visited = realloc(visited, cvisited * sizeof(struct ilist));
                assert(visited);
            }

            priority_queue_push(&queue, (struct queue_node)
                    {.cost = cost + 1, 
                    .heuristic = get_heuristic(goal, &new_joltage), 
                    .joltage = new_joltage});
        }
    }

    for (int i = 0; i < nvisited; i++) {
        ilist_free(&visited[i]);
    }
    free(visited);
    priority_queue_free(&queue);
}

void machine_print(struct machine *machines, int nmachines) {
    for (int i = 0; i < nmachines; i++) {
        struct machine *m = &machines[i];
        struct lights *lights = &m->lights;
        struct button_wiring *button_wiring = &m->wiring;
        struct ilist *joltage = &m->joltage;

        putchar('[');
        for (int j = 0; j < m->lights.nlights; j++) {
            putchar(lights_get(lights, j) ? '#' : '.');
        }
        printf("] ");

        for (int j = 0; j < button_wiring->nbuttons; j++) {
            struct ilist *button = &button_wiring->buttons[j];
            putchar('(');
            for (int k = 0; k < button->size; k++) {
                printf("%d", ilist_get(button, k));
                printf(k == button->size-1 ? ") " : ",");
            }
        }

        putchar('{');
        for (int j = 0; j < joltage->size; j++) {
            printf("%d", ilist_get(joltage, j));
            printf(j == joltage->size - 1 ? "}\n" : ",");
        }
        putchar('\n');
    }
}

#ifndef TEST_BUILD
int main() {
    FILE *file = fopen("input", "r");
    char line[MAXLINE];

    int nmachines = getnlines(file);
    struct machine *machines = malloc(nmachines * sizeof(struct machine));

    for (int i = 0; fgetline(line, file, MAXLINE); i++) {
        machines[i] = parse_machine(line);
    }

    int result2 = 0;
    for (int i = 0; i < nmachines; i++) {
        int r = minimize_buttons(&machines[i]);
        printf("%d/%d\n", i, nmachines);
        result2 += r;
    }

    printf("Part 2: %d\n", result2);
//    machine_print(machines, nmachines);

    fclose(file);
    return 0;
}
#endif
