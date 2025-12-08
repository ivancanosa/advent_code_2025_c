#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <math.h>
#include <inttypes.h>

#define SWAP(a,b) do { __typeof__(a) _a = (a); (a) = (b); (b) = _a; } while(0);

typedef uint64_t u64;
typedef int64_t  i64;

int fgetline(char *s, FILE *file, int limit) {
    int c;
    while (limit-- > 1 && (c = fgetc(file)) != EOF && c != '\n') *s++ = c;

    if (limit <= 1) {
        printf("error: line too long\n");
        exit(1);
    }
    if (c == EOF) return 0;

    *s = '\0';

    return 1;
}

int getnlines(FILE *file) {
    int c, nlines = 0;
    while ((c = fgetc(file)) != EOF) {
        if (c == '\n') nlines++;
    }

    rewind(file);
    return nlines;
}

typedef struct {
    int x, y ,z;
} vec3;

float distance(vec3 p0, vec3 p1) {
    float dx = (float)p1.x - p0.x;
    float dy = (float)p1.y - p0.y;
    float dz = (float)p1.z - p0.z;
    return sqrt(dx*dx + dy*dy + dz*dz);
}

typedef struct {
    int p0, p1;
    float dist;
} distance_node;

typedef struct {
    int size, capacity;
    int *p;
} list;

list *list_create(list *l, int max_capacity) {
    l->size = 0;
    l->capacity = max_capacity;
    l->p = (int *)malloc(max_capacity * sizeof(int));

    return l;
}

void list_free(list *l) {
    l->size = 0;
    l->capacity = 0;
    free(l->p);
}

void list_clear(list *l) {
    l->size = 0;
}

int list_contains(list *l, int v) {
    for (int i = 0; i < l->size; i++) {
        if (l->p[i] == v) return 1;
    }
    return 0;
}

void list_add(list *l, int v) {
    assert(l->size + 1 <= l->capacity);
    l->p[l->size++] = v;
}

void list_set_add(list *l, int v) {
    if (!list_contains(l, v))
        list_add(l, v);
}

void list_merge(list *dst, list *src) {
    for (int i = 0; i < src->size; i++) {
        list_set_add(dst, src->p[i]);
    }
}

int insert(distance_node *distances, distance_node n, int size, int maxdistances) {
    assert(size <= maxdistances);
    distances[size] = n;
    return size + 1;
}

int dist_cmp(const void *lhs, const void *rhs) {
    const distance_node *n_lhs = (distance_node *) lhs;
    const distance_node *n_rhs = (distance_node *) rhs;

    return n_lhs->dist - n_rhs->dist;
}

int add_connection(list *circuits, distance_node dist, int circuit_count, int maxc) {
    int p0 = dist.p0, p1 = dist.p1;
    int c0, c1;
    c0 = c1 = circuit_count;

    for (int i = 0; i < circuit_count; i++) {
        if (list_contains(&circuits[i], p0)) c0 = i;
        if (list_contains(&circuits[i], p1)) c1 = i;
    }

    if (c0 == c1 && c1 != circuit_count) {
        return circuit_count;
    }

    if (c0 == c1 && c1 == circuit_count) {
        list *l = list_create(&circuits[circuit_count], maxc);
        list_set_add(l, p0);
        list_set_add(l, p1);
        return circuit_count + 1;
    }
    
    if (c0 != c1 && c0 != circuit_count && c1 != circuit_count) {
        list_merge(&circuits[c0], &circuits[c1]);
        list_free(&circuits[c1]);
        circuits[c1] = circuits[circuit_count - 1];
        return circuit_count - 1;
    }

    if (c0 != circuit_count) {
        list_set_add(&circuits[c0], p1);
    } else {
        list_set_add(&circuits[c1], p0);
    }

    return circuit_count;
}

#define TOPC 3
u64 compute_largest_circuits(list *circuits, int circuit_cout) {
    u64 result = 1;
    u64 max[TOPC] = {0};
    for (int i = 0; i < circuit_cout; i++) {
        u64 s = circuits[i].size;
        for (int j = 0; j < TOPC; j++) {
            if (max[j] < s) {
                SWAP(max[j], s);
            }
        }
    }

    for (int j = 0; j < TOPC; j++) result *= max[j];
    return result;
}

int main() {
    FILE *file = fopen("input", "r");

    int nlines = getnlines(file);
    vec3 *points = (vec3 *)malloc(nlines * sizeof(vec3));

    // each point is its own circuit
    list *circuits = (list *)malloc(nlines * sizeof(list));
    int circuit_count = nlines;

    int maxdistances = nlines * nlines;
    distance_node *distances = (distance_node *)malloc(maxdistances * sizeof(distance_node));
    int distances_count = 0;

    // Parse data
    int x, y, z;
    for (int i = 0; fscanf(file, "%d,%d,%d", &x, &y, &z) == 3; i++) {
        points[i] = (vec3){.x = x, .y = y, .z = z};
        list_create(&circuits[i], nlines);
        list_add(&circuits[i], i);
    }

    // Compute distances
    for (int i = 0; i < nlines; i++) {
        for (int j = i + 1; j < nlines; j++) {
            distance_node dist = (distance_node) {
                .p0 = i, .p1 = j, .dist = distance(points[i], points[j])
            };
            distances_count = insert(distances, dist, distances_count, maxdistances);
        }
    }
    qsort(distances, distances_count, sizeof(distance_node), dist_cmp);

    // Compute exercise 1
    for (int i = 0; i < nlines; i++) {
        circuit_count = add_connection(circuits, distances[i], circuit_count, nlines);
    }
    u64 result = compute_largest_circuits(circuits, circuit_count);
    printf("ex1: %lu\n", result);

    // Compute exercise 2
    int i = nlines;
    distance_node last_dist;
    while (circuit_count > 1) {
        last_dist = distances[i];
        circuit_count = add_connection(circuits, distances[i], circuit_count, nlines);
        i++;
    }
    vec3 p0 = points[last_dist.p0];
    vec3 p1 = points[last_dist.p1];
    i64 d = (i64)p0.x * p1.x;
    printf("ex2: %" PRId64 "\n", d);

    // free
    for (int i = 0; i < circuit_count; i++) {
        list_free(&circuits[i]);
    }
    free(distances);
    free(circuits);
    free(points);
    fclose(file);
    return 0;
}
