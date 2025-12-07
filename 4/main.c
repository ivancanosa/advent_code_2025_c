#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <inttypes.h>
#include <assert.h>

#define MAXLINE    1024  

typedef uint8_t u8;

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

struct matrix {
    int width, height;
    u8 *buffer;
};

void matrix_init(struct matrix *m, int width, int height) {
    m->width = width;
    m->height = height;
    m->buffer = (u8*) malloc(sizeof(u8) * width * height);
}

void matrix_free(struct matrix *m) {
    free(m->buffer);
}

int matrix_inbounds(struct matrix *m, int x, int y) {
    return x < m->width && y < m->height && x >= 0 && y >= 0;
}

u8 matrix_get(struct matrix *m, int x, int y) {
    assert(matrix_inbounds(m, x, y));
    return m->buffer[x + m->width * y];
}

void matrix_set(struct matrix *m, int x, int y, u8 value) {
    assert(matrix_inbounds(m, x, y));
    m->buffer[x + m->width * y] = value;
}

int adj8_count(struct matrix *m, int x, int y) {
    int result = 0;

    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            int nx = x + dx;
            int ny = y + dy;
            if (!matrix_inbounds(m, nx, ny)) continue;
            if (nx == x && ny == y) continue;

            if (matrix_get(m, nx, ny)) result++;
        }
    }

    return result;
}

int try_pos_remove(struct matrix *m, int x, int y) {
    if (!matrix_get(m, x, y)) return 0;

    if (adj8_count(m, x, y) < 4) {
        matrix_set(m ,x, y, 0);
        return 1;
    }

    return 0;
}

int try_cycle_remove(struct matrix *m) {
    int result = 0;
    for (int y = 0; y < m->height; y++) {
        for (int x = 0; x < m->width; x++) {
            result += try_pos_remove(m, x, y);
        }
    }

    return result;
}

int remove_all(struct matrix *m) {
    int result = 0;
    int aux = 0;
    while ( (aux = try_cycle_remove(m)) > 0) {
        result += aux;
    }

    return result;
}

void matrix_print(struct matrix *m) {
    for (int y = 0; y < m->height; y++) {
        for (int x = 0; x < m->width; x++) {
            printf("%c", matrix_get(m, x, y) ? '@' : '.');
        }
        printf("\n");
    }
}

void exercise(FILE* file) {
    struct matrix m;
    char line[MAXLINE];
    int width = 0, height = 0;

    while (fgetline(line, file, MAXLINE)) {
        width = !width ? strlen(line) : width;
        height++;
    }
    rewind(file);

    matrix_init(&m, width, height);
    for (int y = 0; fgetline(line, file, MAXLINE); y++) {
        for (int x = 0; line[x] != '\0'; x++) {
            matrix_set(&m, x, y, line[x] == '@' ? 1 : 0);
        }
    }

    int result = 0;
    for (int y = 0; y < m.height; y++) {
        for (int x = 0; x < m.width; x++) {
            if (matrix_get(&m, x, y) == 0) continue;

            int adj = adj8_count(&m, x, y);
            if (adj < 4) result++;
        }
    }

    int removed = remove_all(&m);

    printf("ex 1: %d\n", result);
    printf("ex 2: %d\n", removed);

    matrix_free(&m);
}

int main() {
    FILE* file = fopen("input", "r");

    exercise(file);

    fclose(file);
    return 0;
}
