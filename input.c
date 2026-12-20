#include "employee.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void trim_newline(char *str) {
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[--len] = '\0';
    }
}

void sanitize_delimiter(char *str) {
    for (size_t i = 0; str[i] != '\0'; ++i) {
        if (str[i] == '|') {
            str[i] = '/';
        }
    }
}

int read_line(const char *prompt, char *buffer, size_t size) {
    if (prompt != NULL) {
        printf("%s", prompt);
        fflush(stdout);
    }
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }
    if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
    trim_newline(buffer);
    return 1;
}

int read_int(const char *prompt, int *out) {
    char buf[64];
    char *end = NULL;
    if (!read_line(prompt, buf, sizeof(buf))) {
        return 0;
    }
    if (buf[0] == '\0') {
        return -1;
    }
    long val = strtol(buf, &end, 10);
    if (*end != '\0' || val < 0 || val > 1000000000L) {
        return -1;
    }
    *out = (int)val;
    return 1;
}

int read_double(const char *prompt, double *out) {
    char buf[64];
    char *end = NULL;
    if (!read_line(prompt, buf, sizeof(buf))) {
        return 0;
    }
    if (buf[0] == '\0') {
        return -1;
    }
    double val = strtod(buf, &end);
    if (*end != '\0' || val < 0.0) {
        return -1;
    }
    *out = val;
    return 1;
}
