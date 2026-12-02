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

    const int MAX_SIZE = 1005; 
    int freq_count[MAX_SIZE];
    memset(freq_count, 0, MAX_SIZE * sizeof(int));

    char* token = strtok(input->value, "\n");
    while (token != NULL) {
        int v = atoi(token);
        freq_count[v]++;
        token = strtok(NULL, "\n");
    }

    int result = 1;
    for (int _=0; _<3; _++) {
        int min = INT_MAX; 
        int min_i = 0;
        for (int i=0; i<MAX_SIZE; i++) {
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
