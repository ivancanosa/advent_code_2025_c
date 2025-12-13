#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

#include "common.h"
#include "minitest.h"
#include "data_structures.h"

#define MAXLINE 64

#define BETWEEN(a,b,x) ((a) <= (x) && (x) < (b))
#define SWAP(a,b) do{ __typeof__(a) _a = (a); (a) = (b); (b) = _a;}while(0);

typedef uint8_t u8;

struct matrix {
    int w, h;
    u8 *v;
};

typedef struct matrix gift;

struct problem {
    int w, h;
    int gifts_req[6];
};

void matrix_init(struct matrix *m, int w, int h) {
    assert(m && w > 0 && h > 0);
    m->w = w;
    m->h = h;
    m->v = calloc(w * h, sizeof(*m->v));
    assert(m->v);
}

void matrix_free(struct matrix *m) {
    assert(m && m->v);
    m->w = 0;
    m->h = 0;
    free(m->v), m->v = NULL;
}

void matrix_set(struct matrix *m, int x, int y, u8 v) {
    assert(m && m->v && BETWEEN(0, m->w, x) && BETWEEN(0, m->h, y));
    m->v[x + y*m->w] = v;
}

int matrix_count(struct matrix *m, u8 v) {
    assert(m && m->v);
    int n = 0;
    for (int i = 0; i < m->w * m->h; i++) {
        if (m->v[i] == v) n++;
    }

    return n;
}

u8 matrix_get(struct matrix *m, int x, int y) {
    assert(m && m->v && BETWEEN(0, m->w, x) && BETWEEN(0, m->h, y));
    return m->v[x + y*m->w];
}

void matrix_flip(struct matrix *m) {
    assert(m && m->v);
    for (int y = 0; y < m->h; y++) {
        for (int x = 0; x < m->w/2; x++) {
            SWAP(m->v[x + m->w*y], m->v[(m->w - (x + 1)) + m->w*y]);
        }
    }
}

void gift_rot(gift *g) {
    u8 aux0 = matrix_get(g, 1, 0);
    u8 aux1 = matrix_get(g, 2, 1);
    u8 aux2 = matrix_get(g, 1, 2);
    u8 aux3 = matrix_get(g, 0, 1);
    matrix_set(g, 1, 0, aux3);
    matrix_set(g, 2, 1, aux0);
    matrix_set(g, 1, 2, aux1);
    matrix_set(g, 0, 1, aux2);

    aux0 = matrix_get(g, 0, 0);
    aux1 = matrix_get(g, 2, 0);
    aux2 = matrix_get(g, 2, 2);
    aux3 = matrix_get(g, 0, 2);
    matrix_set(g, 0, 0, aux3);
    matrix_set(g, 2, 0, aux0);
    matrix_set(g, 2, 2, aux1);
    matrix_set(g, 0, 2, aux2);
}

void matrix_cpy(struct matrix *dst, struct matrix *src) {
    assert(dst && src && dst->v && src->v);
    assert((dst->w == src->w) && (dst->h == src->h));

    memcpy(dst->v, src->v, src->w * src->h * sizeof(*src->v));
}

// -1 is no fit
// 0 or more depending of how good is the fit
int matrix_can_fit(struct matrix *box, gift *g, int x, int y) {
    assert(box && g && box->v && g->v);
    assert(BETWEEN(0, box->w - 2, x));
    assert(BETWEEN(0, box->h - 2, y));

    int score = 0;

    // Check 3x3 fit and base score
    for (int yi = 0; yi < 3; yi++) {
        for (int xi = 0; xi < 3; xi++) {
            int v0 = matrix_get(g, xi, yi);
            int v1 = matrix_get(box, x + xi, y + yi);

            if (v0 && v1)
                return -1;

            if (v0 | v1)
                score += 1;
        }
    }

    // Bonus for free space to the right
    for (int xi = x + 3; xi < box->w; xi++) {
        int blocked = 0;
        for (int yi = y; yi < y + 3; yi++) {
            if (matrix_get(box, xi, yi)) {
                blocked = 1;
                break;
            }
        }
        if (blocked)
            break;
        score += 0;  // right-side bonus weight
    }

    // Bonus for free space to the bottom
    for (int yi = y + 3; yi < box->h; yi++) {
        int blocked = 0;
        for (int xi = x; xi < x + 3; xi++) {
            if (matrix_get(box, xi, yi)) {
                blocked = 1;
                break;
            }
        }
        if (blocked)
            break;
        score += 0;  // bottom bonus weight
    }

    return score;
}

void matrix_draw(struct matrix *canvas, struct matrix *pattern, int x, int y, int gn) {
    assert(canvas && pattern && canvas->v && pattern->v);
    assert((pattern->w + x <= canvas->w) && (pattern->h + y <= canvas->h));

    for (int yi = 0; yi < pattern->h; yi++) {
        for (int xi = 0; xi < pattern->w; xi++) {
            if (matrix_get(pattern, xi, yi) != 0) {
                matrix_set(canvas, xi + x, yi + y, gn);
            }
        }
    }
}

void matrix_clear(struct matrix *m) {
    assert(m && m->v);
    memset(m->v, 0, m->w * m->h * sizeof(*m->v));
}

void problem_print(struct problem *p) {
        printf("%dx%d: %d %d %d %d %d %d\n", p->w, p->h, p->gifts_req[0],
                    p->gifts_req[1], p->gifts_req[2],
                    p->gifts_req[3], p->gifts_req[4], p->gifts_req[5]);
}

void gifts_print(gift g[6]) {
    for (int i = 0; i < 6; i++) {
        printf("%d:\n", i);
        for (int y = 0; y < 3; y++) {
            putchar(matrix_get(&g[i], 0, y) ? '#' : '.');
            putchar(matrix_get(&g[i], 1, y) ? '#' : '.');
            putchar(matrix_get(&g[i], 2, y) ? '#' : '.');
            putchar('\n');
        }
        printf("\n");
    }
}

void matrix_print(struct matrix *m) {
    u8 n;
    for (int y = 0; y < m->h; y++) {
        for (int x = 0; x < m->w; x++) {
            if ((n = matrix_get(m, x, y))) {
                printf("%d", n);
            } else {
                putchar('.');
            }
            
        }
        printf("\n");
    }
    printf("\n");
}

int solve1(FILE *file, int (*can_fit)(struct problem *p, gift g[6])) {
    char line[MAXLINE];
    gift gifts[6];

    int igift   = 0;
    int giftcol = 0;
    gift current_gift;
    matrix_init(&current_gift, 3, 3);

    // Parse gift shapes
    while (fgetline(line, file, MAXLINE)) {
        int isempty = isemptyline(line);

        if (isempty && igift == 6) break;
        if (isempty) continue;
        if (isdigit(*line)) continue;

        for (int x = 0; x < 3; x++) {
            matrix_set(&current_gift, x, giftcol, 
                (line[x] == '#' ? 1 : 0));
        }
        giftcol++;

        if (giftcol == 3) {
            gifts[igift++] = current_gift;
            matrix_init(&current_gift, 3, 3);
            giftcol = 0;
        }
    }

    // gifts_print(gifts);

    // Parse problems
    struct problem p;
    int can_fit_count = 0;
    while (fgetline(line, file, MAXLINE)) {
        if (isemptyline(line)) continue;
        if (sscanf(line, "%dx%d: %d %d %d %d %d %d",
                    &p.w, &p.h, &p.gifts_req[0], &p.gifts_req[1], &p.gifts_req[2],
                    &p.gifts_req[3], &p.gifts_req[4], &p.gifts_req[5]) != 8) {
            break;
        }

        can_fit_count += can_fit(&p, gifts);
    }

    for (int i = 0; i < 6; i++) {
        matrix_free(&gifts[i]);
    }

    return can_fit_count;
}

//permutation 0 does nothing
//1, 2, 3 a rot
//4 a rot + flip
//5, 6, 7 a rot
void generate_next_gift(gift *g, int permutation) {
    if (permutation == 0) return;
    if (permutation >= 1 && permutation <= 7) {
        gift_rot(g);
    }
    if (permutation == 4) {
        gift_rot(g);
        matrix_flip(g);
    }
}

int empty_gifts(struct problem *p) {
    for (int i = 0; i < 6; i++) {
        if (p->gifts_req[i] != 0) return 0;
    }

    return 1;
}

// Returns 1 if the gifts fit, 0 otherwise
int greedy_fit(struct problem *p, gift g[6]) {

    // Trivial non fit
    int req_size = 0;
    for (int ig = 0; ig < 6; ig++) {
        req_size += p->gifts_req[ig] * matrix_count(&g[ig], 1);
    }
    if (req_size > p->h * p->w) return 0;

    // Gredy algorithm to finding a fit in every position
    gift gaux;
    matrix_init(&gaux, 3, 3);

    int score, best_score = 0;
    gift best_fit;
    int best_fit_i;
    matrix_init(&best_fit, 3, 3);

    struct matrix bin;
    matrix_init(&bin, p->w, p->h);

    int found_fit = 0;

    for (int y = 0; y < bin.h - 2 && !empty_gifts(p); y++) {
        for (int x = 0; x < bin.w - 2 && !empty_gifts(p); x++) {
            found_fit = 0;
            best_score = 0;
            for (int gi = 0; gi < 6; gi++) {
                if (p->gifts_req[gi] <= 0) continue;
                matrix_cpy(&gaux, &g[gi]);
                for (int gift_perm = 0; gift_perm < 8; gift_perm++) {
                    generate_next_gift(&gaux, gift_perm);
                    if ((score = matrix_can_fit(&bin, &gaux, x, y)) != -1 
                            && best_score < score) {
                        best_score = score;
                        best_fit_i = gi;
                        matrix_cpy(&best_fit, &gaux);
                        found_fit = 1;
                    }
                }
            }

            if (found_fit) {
                matrix_draw(&bin, &best_fit, x, y, 1);
                p->gifts_req[best_fit_i]--;
            }
        }
    }
    matrix_print(&bin);

    matrix_free(&gaux);
    matrix_free(&best_fit);
    matrix_free(&bin);

    printf("\n\n");

    return empty_gifts(p);
}

int main() {
    FILE *file = fopen("input", "r");

    int result1 = solve1(file, &greedy_fit);
    printf("part 1: %d\n", result1);

    fclose(file);
    return 0;
}
