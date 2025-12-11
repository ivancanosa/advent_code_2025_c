#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

#include "common.h"
#include "minitest.h"
#include "data_structures.h"

typedef int node;

#define MAXLINE 1024

struct graph {
    int nnodes;
    char **nodes_names;
    struct ilist *edges;
};

void graph_free(struct graph* g) {
    for (int i = 0; i < g->nnodes; i++) {
        ilist_free(&(g->edges[i]));
        free(g->nodes_names[i]);
    }
    free(g->nodes_names);
    free(g->edges);
}


char *get_next_word(char *line, char *word) {
    while (isspace(*line) || *line == ':') line++;

    if (*line == '\0') return NULL;

    while (*line != '\0' && isalnum(*line)) *word++ = *line++;
    *word = '\0';

    return line;
}

struct graph parse(FILE *file) {
    struct graph g;
    g.nnodes      = getnlines(file) + 1;
    g.nodes_names = malloc(g.nnodes * sizeof(char*));
    g.edges       = malloc(g.nnodes * sizeof(struct ilist));

    char *sline, word[MAXLINE], line[MAXLINE];

    // Compute nodes
    int i = 0;
    while (fgetline(line, file, MAXLINE)) {
        get_next_word(line, word);
        g.nodes_names[i] = strdup(word);
        i++;
    }
    g.nodes_names[g.nnodes-1] = strdup("out");

    rewind(file);
    
    // Compute edges
    i = 0;
    int j = 0;
    while (fgetline(line, file, MAXLINE)) {
        sline = get_next_word(line, word);
        ilist_init(&g.edges[i]);

        while ((sline = get_next_word(sline, word))){

            for (j = 0; j < g.nnodes; j++) {
                if (strcmp(g.nodes_names[j], word) == 0) {
                    break;
                }
            }
            assert(j < g.nnodes);
            ilist_add(&g.edges[i], j);
        }

        i++;
    }

    // Optimize space
    for (i = 0; i < g.nnodes; i++) {
        ilist_fit(&g.edges[i]);
    }

    rewind(file);
    return g;
}

int get_node(struct graph *g, char *name) {
    for (int i = 0; i < g->nnodes; i++) {
        if (strcmp(name, g->nodes_names[i]) == 0) return i;
    }

    assert(0);
    return 0;
}

void graph_print(struct graph *g) {
    for (int i = 0; i < g->nnodes; i++) { 
        printf("%s: ", g->nodes_names[i]);
        for (int j = 0; j < g->edges[i].size; j++) {
            printf("%s ", g->nodes_names[ilist_get(&g->edges[i], j)]);
        }
        printf("\n");
    }
}

int compute_paths1(struct graph *g) {

    // Count incident arrows of each node
    uint8_t *inlinks = calloc(g->nnodes, sizeof(uint8_t));
    for (int i = 0; i < g->nnodes; i++) {
        for (int j = 0; j < g->edges[i].size; j++) {
            inlinks[ilist_get(&g->edges[i], j)]++;
        }
    }

    // Dynamic programming path count aggregation
    int *acc = calloc(g->nnodes, sizeof(int));
    acc[get_node(g, "you")] = 1;

    struct queue can_expand;
    queue_init(&can_expand);
    queue_push(&can_expand, (struct queue_node){get_node(g, "you")});

    while (can_expand.size > 0) {
        struct queue_node qnode = queue_pop(&can_expand, 0);
        int node = qnode.n;
        int current_acc = acc[node];

        for (int i = 0; i < g->edges[node].size; i++) {
            int new_node = ilist_get(&g->edges[node], i);

            inlinks[new_node]--;
            acc[new_node] += current_acc;
            if (inlinks[new_node] == 0) {
                queue_push(&can_expand, (struct queue_node){new_node});
            }
        }
    }

    int result = acc[g->nnodes - 1];

    free(acc);
    free(inlinks);
    queue_free(&can_expand);

    return result;
}

int64_t compute_paths2(struct graph *g) {
    int start = get_node(g, "svr");
    int goal  = g->nnodes - 1;
    int dac   = get_node(g, "dac");
    int fft   = get_node(g, "fft");

    // Count incident arrows of each node
    uint8_t *inlinks = calloc(g->nnodes, sizeof(uint8_t));
    for (int i = 0; i < g->nnodes; i++) {
        for (int j = 0; j < g->edges[i].size; j++) {
            inlinks[ilist_get(&g->edges[i], j)]++;
        }
    }

    // Dynamic programming path count aggregation
    int64_t *acc = calloc(g->nnodes, sizeof(int64_t));
    acc[start] = 1;

    uint8_t *masks = calloc(g->nnodes, sizeof(uint8_t));

    struct queue can_expand;
    queue_init(&can_expand);
    queue_push(&can_expand, (struct queue_node){.n = start});

    while (can_expand.size > 0) {
        struct queue_node qnode = queue_pop(&can_expand, 0);
        int node = qnode.n;
        int64_t current_acc = acc[node];
        uint64_t current_mask = masks[node];

        if (node == fft) {
            current_mask |= 1 << 0;
        } else if (node == dac) {
            current_mask |= 1 << 1;
        }

        for (int i = 0; i < g->edges[node].size; i++) {
            int new_node = ilist_get(&g->edges[node], i);

            inlinks[new_node]--;
            if (current_mask > masks[new_node]) {
                masks[new_node] = current_mask;
                acc[new_node] = current_acc;
            } else if (current_mask == masks[new_node]) {
                acc[new_node] += current_acc;
            }
            if (inlinks[new_node] == 0) {
                queue_push(&can_expand, (struct queue_node){new_node});
            }
        }
    }

    int64_t result = acc[g->nnodes - 1];

    free(acc);
    free(masks);
    free(inlinks);
    queue_free(&can_expand);

    return result;
}

void graph_prune_unreachable(struct graph *g, int start) {
    uint8_t *reachable = calloc(g->nnodes, sizeof(uint8_t));

    struct queue non_expanded;
    queue_init(&non_expanded);
    queue_push(&non_expanded, (struct queue_node){.n = start});

    while (non_expanded.size > 0) {
        struct queue_node qnode = queue_pop(&non_expanded, 0);
        int node = qnode.n;

        if (reachable[node]) continue;
        reachable[node] = 1;

        for (int i = 0; i < g->edges[node].size; i++) {
            int new_node = ilist_get(&g->edges[node], i);
            queue_push(&non_expanded, (struct queue_node){.n = new_node});
        }
    }

    for (int i = 0; i < g->nnodes; i++) {
        if (reachable[i]) continue;

        ilist_clear(&g->edges[i]);
    }

    free(reachable);
    queue_free(&non_expanded);
}


#ifndef TEST_BUILD
int main() {
    FILE *file = fopen("input", "r");

    {
        struct graph g = parse(file);
        graph_prune_unreachable(&g, get_node(&g, "you"));
        int result1 = compute_paths1(&g);
        printf("part 1: %d\n", result1);
        graph_free(&g);
    }
    {
        struct graph g = parse(file);
        graph_prune_unreachable(&g, get_node(&g, "svr"));
        int64_t result2 = compute_paths2(&g);
        printf("part 2: %lu\n", result2);
        graph_free(&g);
    }

    fclose(file);
    return 0;
}
#endif
