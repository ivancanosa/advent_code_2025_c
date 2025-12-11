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
    struct ilist joltage_req;
};

struct queue_node {
    struct lights lights;
    int npresses;
};

struct queue {
    int size, capacity;
    int first, last;
    struct queue_node *nodes;
};

void lights_init  (struct lights* l);
void lights_set   (struct lights* l, int pos);
void lights_clear (struct lights* l, int pos);
void lights_toggle(struct lights* l, int pos);
int  lights_get   (struct lights* l, int pos);

void ilist_init     (struct ilist *l);
void ilist_clear    (struct ilist *l);
void ilist_free     (struct ilist *l);
void ilist_add      (struct ilist *l, int v);
int ilist_contains  (struct ilist *l, int v);
int  ilist_get      (struct ilist *l, int pos);

void              queue_init(struct queue *queue);
void              queue_free(struct queue *queue);
void              queue_push(struct queue *queue, struct queue_node node);
struct queue_node queue_pop (struct queue *queue);


#endif // _DATA_STRUCTURES_H_

