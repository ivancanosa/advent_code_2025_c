#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <inttypes.h>
#include "data_structures.h"

#include "minitest.h"

#define QUEUE_CAPACITY 1024
#define MAXLIST 10
#define MAX(a,b) ((a) > (b) ? (a) : (b))
#define SWAP(a,b) do{__typeof__(a) _a = (a); (a) = (b); (b) = _a;}while(0)

void lights_init(struct lights* l) {
    l->state = 0;
    l->nlights = 0;
}

void lights_set(struct lights* l, int pos) {
    l->state |= 0b1 << pos;
    l->nlights = MAX(l->nlights, pos + 1);
}

void lights_clear(struct lights* l, int pos) {
    l->state &= ~(0b1 << pos);
    l->nlights = MAX(l->nlights, pos + 1);
}

void ilist_fit (struct ilist *l) {
    l->capacity = l->size;
    l->buffer = realloc(l->buffer, l->capacity * sizeof(int));
    assert(l->buffer);
}

void lights_toggle(struct lights* l, int pos) {
    l->state ^= (0b1 << pos);
    l->nlights = MAX(l->nlights, pos + 1);
}

int lights_get(struct lights* l, int pos) {
    assert(pos < l->nlights);

    return l->state & (0b1 << pos);
}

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

void ilist_add(struct ilist *l, int v) {
    if (l->size + 1 >= l->capacity) {
        l->capacity *= 2;
        l->buffer = realloc(l->buffer, l->capacity * sizeof(int));
    }

    l->buffer[l->size++] = v;
}

void ilist_set(struct ilist *l, int pos, int v) {
    assert(pos < l->size);

    l->buffer[pos] = v;
}

int ilist_contains(struct ilist *l, int v) {
    for (int i = 0; i < l->size; i++) {
        if (l->buffer[i] == v) return 1;
    }

    return 0;
}

int ilist_eq (struct ilist *lhs, struct ilist *rhs) {
    if (lhs->size != rhs->size) return 0;

    int i = 0;
    while (i < lhs->size && lhs->buffer[i] == rhs->buffer[i]) i++;

    return i == lhs->size;
}

struct ilist ilist_dup (struct ilist *l) {
    struct ilist newl = *l;

    newl.buffer = malloc(newl.size * sizeof(int));
    assert(newl.buffer);
    memcpy(newl.buffer, l->buffer, newl.size * sizeof(int));

    return newl;
}

int ilist_get(struct ilist *l, int pos) {
    assert(pos < l->size);

    return l->buffer[pos];
}

void priority_queue_init(struct priority_queue *queue) {
    queue->capacity = QUEUE_CAPACITY;
    queue->size = 0;
    queue->nodes = malloc(queue->capacity * sizeof(struct queue_node));
}

void priority_queue_free(struct priority_queue *queue) {
    queue->capacity = queue->size = 0;
    free(queue->nodes);
    queue->nodes = NULL;
}

void priority_queue_push(struct priority_queue *queue, struct queue_node node) {
    if (queue->size + 1 >= queue->capacity) {
        queue->capacity *= 2;
        queue->nodes = realloc(queue->nodes, queue->capacity * sizeof(struct queue_node));
        assert(queue->nodes);
    }

    float cost = (float)node.cost + node.heuristic;
    int i = 0;

    while (i < queue->size && (float)queue->nodes[i].cost + queue->nodes[i].heuristic > cost)
        i++;

    queue->size++;

    while (i < queue->size) {
        SWAP(node, queue->nodes[i]);
        i++;
    }
}

struct queue_node priority_queue_pop(struct priority_queue *queue) {
    assert(queue->size > 0);

    return queue->nodes[queue->size-- - 1];
}


// ==========================================================
// =================== TESTS  ===============================
// ==========================================================


/*
static int lights_eq(const struct lights *a, const struct lights *b) {
    return a->nlights == b->nlights &&
           a->state   == b->state;
}

static int queue_node_eq(const struct queue_node *a,
                          const struct queue_node *b)
{
    return ilist_eq(*a->joltage, b->joltage);
}*/

TEST(lights) {
    struct lights l;

    lights_init(&l);
    ASSERT(l.nlights == 0);
    ASSERT(l.state == 0);

    lights_set(&l, 5);
    ASSERT(lights_get(&l, 5));
    ASSERT(l.nlights == 6);

    lights_clear(&l, 5);
    ASSERT(! lights_get(&l, 5));
}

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

/*
TEST(queue) {
    struct priority_queue q;
    priority_queue_init(&q);

    ASSERT(q.size == 0);
    ASSERT(q.nodes != NULL);

    // test nodes
    struct queue_node a = {.cost = 3, .heuristic = 0, .npresses = 1, .lights = {0} };
    struct queue_node b = {.cost = 4, .heuristic = 0, .npresses = 2, .lights = {0} };
    struct queue_node c = {.cost = 5, .heuristic = 0, .npresses = 3, .lights = {0} };

    // basic push/pop 
    priority_queue_push(&q, a);
    ASSERT(q.size == 1);

    priority_queue_push(&q, b);
    ASSERT(q.size == 2);

    struct queue_node out;

    out = priority_queue_pop(&q);
    ASSERT(queue_node_eq(&out, &a));
    ASSERT(q.size == 1);

    priority_queue_push(&q, c);
    ASSERT(q.size == 2);

    out = priority_queue_pop(&q);
    ASSERT(queue_node_eq(&out, &b));

    out = priority_queue_pop(&q);
    ASSERT(queue_node_eq(&out, &c));
    ASSERT(q.size == 0);

    // cleanup
    priority_queue_free(&q);
    ASSERT(q.size == 0);
}*/


TEST_BEGIN
    TEST_ADD(lights);
    TEST_ADD(ilist);
//    TEST_ADD(queue);
TEST_END
