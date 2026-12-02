#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "../lib/dstr.c"

int main() {
    char* line = NULL;
    size_t len = 0;
    ssize_t nread;

    dstr_t* input = dstr_new(0);

    while ((nread = getline(&line, &len, stdin)) != -1) {
        dstr_append(input, line);
    }

    int freq_count[1005];
    memset(freq_count, 0, 1005 * sizeof(int));

    const char* str = dstr_get_string(input);

    char buffer[5];
    size_t buffer_len = 0;

    size_t i = 0;
    while(i < strlen(str)) {
        char c = str[i++];
        if (c == '\n') {
            buffer[buffer_len] = '\0';

            int v = atoi(buffer);
            freq_count[v] ++;

            buffer_len = 0;
        } else {
            buffer[buffer_len++] = c;
        }
    }

    int result = 1;
    for (int _=0; _<3; _++) {
        int min = INT_MAX; 
        int min_i = 0;
        for (int i=0; i<1005; i++) {
            if (freq_count[i] > 0 && freq_count[i] < min) {
                min = freq_count[i];
                min_i = i;
            }
        }
        result *= (min ? min_i : 1);
        freq_count[min_i] = 0;
    }

    printf("%d\n", result);

    return 0;
}
