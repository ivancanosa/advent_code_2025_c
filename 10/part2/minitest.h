#pragma once
#ifndef _MINITEST_H_
#define _MINITEST_H_

#include <string.h>
#include <stdio.h>

#ifndef TEST_NAME_SIZE
#define TEST_NAME_SIZE 10
#endif

#define STR_HELPER(x) #x
#define STR(x) STR_HELPER(x)

static inline const char* test_basename(const char* file) {
    static char buf[256];
    const char *dot = strrchr(file, '.');
    size_t len = dot ? (size_t)(dot - file) : strlen(file);
    if (len >= sizeof(buf)) len = sizeof(buf) - 1;
    strncpy(buf, file, len);
    buf[len] = '\0';
    return buf;
}

#define FILE_NO_EXT(file) (strrchr(file, '.') ? ({ \
    static char buf[256]; \
    strncpy(buf, file, strrchr(file, '.') - file); \
    buf[strrchr(file, '.') - file] = '\0'; \
    buf; \
}) : file)

#define ASSERT(t) do { \
    if (!(t)) { \
        sprintf(err, "\"" #t "\", " __FILE__ ":%d", __LINE__); \
        return; \
    }} while(0)

#define TEST(name) void name(char *err)

#define TEST_ADD(name) do { \
    ntests++; \
    err[0] = '\0'; \
    printf("= Test %s.%-" STR(TEST_NAME_SIZE) "." STR(TEST_NAME_SIZE) "s\t:", test_basename(__FILE__), #name); \
    name(err); \
    if (err[0] != '\0') { \
        printf("Failed\n"); \
        fprintf(stderr, "\t%s\n", err); \
    } else {\
        npassed++; \
        printf("Passed\n"); \
    } \
} while(0)

#ifdef TEST_BUILD
#define TEST_MAIN int main
#else
#define TEST_MAIN static __attribute__((unused)) int main_unused
#endif

#define TEST_MAX_ERR_MESSAGE 1024

#define TEST_BEGIN TEST_MAIN() { \
    char err[TEST_MAX_ERR_MESSAGE]; \
    int npassed = 0, ntests = 0;

#define TEST_END printf("\n===== Passed %d/%d tests\n", npassed, ntests); \
    return 0; \
}

#endif // _MINITEST_H_
