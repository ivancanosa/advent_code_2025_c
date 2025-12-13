#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <inttypes.h>
#include "data_structures.h"

#include "minitest.h"

#define QUEUE_CAPACITY 900000
#define MAXLIST 50
#define MAX(a,b) ((a) > (b) ? (a) : (b))

void ilist_init(struct ilist *l) {
    l->capacity = MAXLIST;
    l->size     = 0;
    l->buffer   = malloc(MAXLIST * sizeof(int));
}

void ilist_clear(struct ilist *l) {
    l->size = 0;
}

void ilist_free(struct ilist *l) {
    l->capacity = 0;
    l->size = 0;
    free(l->buffer);
    l->buffer = NULL;
}

void ilist_fit (struct ilist *l) {
    l->capacity = l->size;
    l->buffer = realloc(l->buffer, l->capacity * sizeof(int));
    assert(l->buffer);
}

void ilist_add(struct ilist *l, int v) {
    if (l->size + 1 >= l->capacity) {
        l->capacity *= 2;
        l->buffer = realloc(l->buffer, l->capacity * sizeof(int));
    }

    l->buffer[l->size++] = v;
}

int ilist_contains (struct ilist *l, int v) {
    for (int i = 0; i < l->size; i++) {
        if (l->buffer[i] == v) return 1;
    }

    return 0;
}

int ilist_get(struct ilist *l, int pos) {
    assert(pos < l->size);

    return l->buffer[pos];
}

int ilist_pop (struct ilist *l) {
    assert(l->size > 0);
    return l->buffer[l->size-- - 1];
}

struct ilist ilist_dup (struct ilist *l) {
    struct ilist newl = *l;

    newl.buffer = malloc(newl.size * sizeof(int));
    assert(newl.buffer);
    memcpy(newl.buffer, l->buffer, newl.size * sizeof(int));

    return newl;
}

void queue_init (struct queue *queue) {
    queue->capacity = QUEUE_CAPACITY;
    queue->size = 0;
    queue->first = queue->last = 0;
    queue->nodes = malloc(queue->capacity * sizeof(struct queue_node));
}

void queue_free (struct queue *queue) {
    queue->capacity = queue->size = 0;
    queue->first = queue->last = 0;
    free(queue->nodes);
    queue->nodes = NULL;
}

void queue_push (struct queue *queue, struct queue_node node) {
    assert(queue->size + 1 <= queue->capacity);

    queue->nodes[queue->last] = node;
    queue->last = (queue->last + 1) % queue->capacity;
    queue->size++;
}

struct queue_node queue_pop (struct queue *queue, int as_stack) {
    assert(queue->size > 0);

    if (!as_stack) {
        struct queue_node n = queue->nodes[queue->first];
        queue->first = (queue->first + 1) % queue->capacity;
        queue->size--;
        return n;
    } else {
        queue->last = (queue->last + queue->capacity - 1) % queue->capacity;
        struct queue_node n = queue->nodes[queue->last];
        queue->size--;
        return n;
    }
}

// ==========================================================
// =================== TESTS  ===============================
// ==========================================================

TEST(ilist) {
    struct ilist l;
    const int insert_size = 5;

    ilist_init(&l);
    ASSERT(l.size == 0);

    for (int i = 0; i < insert_size; i++)
        ilist_add(&l, i);

    ASSERT(l.size == insert_size);
    ASSERT(ilist_get(&l, 3) == 3);
    for (int i = 0; i < insert_size; i++)
        ASSERT(ilist_contains(&l, i));
    ASSERT(!ilist_contains(&l, insert_size));

    ilist_free(&l);
    ASSERT(l.size == 0);
}

TEST_BEGIN
    TEST_ADD(ilist);
TEST_END
