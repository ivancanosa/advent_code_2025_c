#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <inttypes.h>
#include "data_structures.h"

#include "minitest.h"

#define QUEUE_CAPACITY 1024
#define MAXLIST 50
#define MAX(a,b) ((a) > (b) ? (a) : (b))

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

struct queue_node queue_pop (struct queue *queue) {
    assert(queue->size > 0);

    struct queue_node n = queue->nodes[queue->first];
    queue->first = (queue->first + 1) % queue->capacity;
    queue->size--;

    return n;
}


// ==========================================================
// =================== TESTS  ===============================
// ==========================================================


static int lights_eq(const struct lights *a, const struct lights *b) {
    return a->nlights == b->nlights &&
           a->state   == b->state;
}

static int queue_node_eq(const struct queue_node *a,
                          const struct queue_node *b)
{
    return a->npresses == b->npresses &&
           lights_eq(&a->lights, &b->lights);
}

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

TEST(queue) {
    struct queue q;
    queue_init(&q);

    ASSERT(q.size == 0);
    ASSERT(q.nodes != NULL);

    // test nodes
    struct queue_node a = { .npresses = 1, .lights = {0} };
    struct queue_node b = { .npresses = 2, .lights = {0} };
    struct queue_node c = { .npresses = 3, .lights = {0} };

    // basic push/pop 
    queue_push(&q, a);
    ASSERT(q.size == 1);

    queue_push(&q, b);
    ASSERT(q.size == 2);

    struct queue_node out;

    out = queue_pop(&q);
    ASSERT(queue_node_eq(&out, &a));
    ASSERT(q.size == 1);

    queue_push(&q, c);
    ASSERT(q.size == 2);

    out = queue_pop(&q);
    ASSERT(queue_node_eq(&out, &b));

    out = queue_pop(&q);
    ASSERT(queue_node_eq(&out, &c));
    ASSERT(q.size == 0);

    //  wrap around test 
    int wrap_n = q.capacity;
    for (int i = 0; i < wrap_n; i++) {
        struct queue_node n = { .npresses = i, .lights = {0} };
        queue_push(&q, n);
    }
    ASSERT(q.size == wrap_n);

    for (int i = 0; i < wrap_n; i++) {
        struct queue_node expected = { .npresses = i, .lights = {0} };
        struct queue_node got = queue_pop(&q);
        ASSERT(queue_node_eq(&got, &expected));
    }
    ASSERT(q.size == 0);

    // cleanup
    queue_free(&q);
    ASSERT(q.size == 0);
}


TEST_BEGIN
    TEST_ADD(lights);
    TEST_ADD(ilist);
    TEST_ADD(queue);
TEST_END
