#pragma once
#ifndef _DATA_STRUCTURES_H_
#define _DATA_STRUCTURES_H_

#include "stdint.h"

struct ilist {
    int capacity, size, *buffer;
};

struct queue_node {
    int n;
};

struct queue {
    int size, capacity;
    int first, last;
    struct queue_node *nodes;
};


void ilist_init     (struct ilist *l);
void ilist_clear    (struct ilist *l);
void ilist_free     (struct ilist *l);
void ilist_fit      (struct ilist *l);
void ilist_add      (struct ilist *l, int v);
int  ilist_contains (struct ilist *l, int v);
int  ilist_get      (struct ilist *l, int pos);
int  ilist_pop      (struct ilist *l);
struct ilist ilist_dup (struct ilist *l);

void              queue_init(struct queue *queue);
void              queue_free(struct queue *queue);
void              queue_push(struct queue *queue, struct queue_node node);
struct queue_node queue_pop (struct queue *queue, int as_stack);

#endif // _DATA_STRUCTURES_H_

