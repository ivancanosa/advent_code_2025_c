#pragma once
#ifndef _DATA_STRUCTURES_H_
#define _DATA_STRUCTURES_H_

#include "stdint.h"

struct ilist {
    int capacity, size, *buffer;
};

struct lights {
    uint16_t state;
    int nlights;
};

struct button_wiring{
    struct ilist *buttons;
    int nbuttons;
};

struct machine {
    struct lights lights;
    struct button_wiring wiring;
    struct ilist joltage;
};

struct queue_node {
    int cost;
    float heuristic;

    struct ilist joltage;
};

struct priority_queue {
    int size, capacity;
    struct queue_node *nodes;
};

void lights_init  (struct lights* l);
void lights_set   (struct lights* l, int pos);
void lights_clear (struct lights* l, int pos);
void lights_toggle(struct lights* l, int pos);
int  lights_get   (struct lights* l, int pos);

void ilist_init      (struct ilist *l);
void ilist_clear     (struct ilist *l);
void ilist_free      (struct ilist *l);
void ilist_fit       (struct ilist *l);
void ilist_add       (struct ilist *l, int v);
void ilist_set       (struct ilist *l, int pos, int v);
int  ilist_contains  (struct ilist *l, int v);
int  ilist_get       (struct ilist *l, int pos);
int  ilist_eq        (struct ilist *lhs, struct ilist *rhs);
struct ilist ilist_dup (struct ilist *l);

void priority_queue_init(struct priority_queue *queue);
void priority_queue_free(struct priority_queue *queue);
void priority_queue_push(struct priority_queue *queue, struct queue_node node);
struct queue_node priority_queue_pop (struct priority_queue *queue);


#endif // _DATA_STRUCTURES_H_

