#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <inttypes.h>
#include <string.h>
#include <ctype.h>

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
            machine.wiring.buttons[i++] = button;
        }
        if (isdigit(c)) {
            v = 10 * v + (c - '0');
        }
    }

    // TODO parse jolting
    
    return machine;
}


struct lights apply_button(struct lights lights, struct ilist* button) {
    for (int i = 0; i < button->size; i++) {
        lights_toggle(&lights, ilist_get(button, i));
    }

    return lights;
}

// Breadth-first search
int minimize_buttons(struct machine *machine) {
    struct ilist visited;
    ilist_init(&visited);

    struct lights light_off;
    light_off.state = 0;
    light_off.nlights = machine->lights.nlights;
    ilist_add(&visited, light_off.state);

    struct queue queue;
    queue_init(&queue);
    queue_push(&queue, (struct queue_node){light_off, 0});

    while (1) {
        struct queue_node node = queue_pop(&queue);
        int cost = node.npresses;
        struct lights base_lights = node.lights;
        struct lights new_lights;
        for (int i = 0; i < machine->wiring.nbuttons; i++) {
            struct ilist *button = &machine->wiring.buttons[i];
            new_lights = apply_button(base_lights, button);    
            if (new_lights.state == machine->lights.state) {
                return cost + 1;
            }
            if (ilist_contains(&visited, new_lights.state)) {
                continue;
            }

            ilist_add(&visited, new_lights.state);
            queue_push(&queue, (struct queue_node)
                    {.lights = new_lights, .npresses = cost + 1});
        }
    }

    ilist_free(&visited);
    queue_free(&queue);
}

void machine_print(struct machine *machines, int nmachines) {
    for (int i = 0; i < nmachines; i++) {
        struct machine *m = &machines[i];
        struct lights *lights = &m->lights;
        struct button_wiring *button_wiring = &m->wiring;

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

    int result1 = 0;
    for (int i = 0; i < nmachines; i++) {
        int r = minimize_buttons(&machines[i]);
 //       printf("machine %d: %d\n", i, r);
        result1 += r;
    }

    printf("Part 1: %d\n", result1);
//    machine_print(machines, nmachines);

    fclose(file);
    return 0;
}
#endif
