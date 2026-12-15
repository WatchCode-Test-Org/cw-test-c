/* Deliberately vulnerable. Each flaw is marked with "@sast CWE"; "@safe" marks code that must not be reported. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static void greet(const char *name) {
    char buf[16];
    strcpy(buf, name); /* @sast CWE-121 Stack buffer overflow */
    printf(buf); /* @sast CWE-134 Format string */
}

static void safe_greet(const char *name) {
    char buf[16];
    snprintf(buf, sizeof buf, "%s", name); /* @safe CWE-121 Bounded copy */
    printf("%s\n", buf);
}

static void ping(const char *host) {
    char cmd[256];
    snprintf(cmd, sizeof cmd, "ping -c 1 %s", host);
    system(cmd); /* @sast CWE-78 OS command injection */
}

static int out_of_bounds(void) {
    int a[4] = {0, 1, 2, 3};
    return a[4]; /* @sast CWE-125 Out-of-bounds read */
}

static char use_after_free(void) {
    char *p = malloc(8);
    if (!p) return 0;
    p[0] = 'x';
    free(p);
    return p[0]; /* @sast CWE-416 Use after free */
}

static void double_free(void) {
    char *p = malloc(8);
    free(p);
    free(p); /* @sast CWE-415 Double free */
}

static int null_dereference(void) {
    int *p = NULL;
    return *p; /* @sast CWE-476 NULL pointer dereference */
}

static int uninitialized(void) {
    int x;
    return x + 1; /* @sast CWE-457 Uninitialized variable */
}

static int leak(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return -1;
    return fgetc(f); /* @sast CWE-775 File handle never closed */
}

static int reset_token(void) {
    srand((unsigned)time(NULL)); /* @sast CWE-337 Predictable random seed */
    return rand();
}

int main(int argc, char **argv) {
    if (argc < 3) return 1;
    switch (atoi(argv[1])) {
    case 0: greet(argv[2]); break;
    case 1: safe_greet(argv[2]); break;
    case 2: ping(argv[2]); break;
    case 3: return out_of_bounds();
    case 4: return use_after_free();
    case 5: double_free(); break;
    case 6: return null_dereference();
    case 7: return uninitialized();
    case 8: return leak(argv[2]);
    default: return reset_token();
    }
    return 0;
}
