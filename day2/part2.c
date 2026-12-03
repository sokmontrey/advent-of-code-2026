#include <stdio.h>
#include <string.h>

int color_to_index(char c) {
    switch (c) {
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
    }
    return -1;
}

int main() {
    char* line = NULL;
    size_t _len = 0;
    ssize_t nread;

    while ((nread = getline(&line, &_len, stdin)) != -1) {
    }

    int freq_count[6] = {0, 0, 0, 0, 0, 0};
    for (size_t i = 0; i < strlen(line) - 1; i++) {
        char c = line[i];
        freq_count[color_to_index(c)]++;
    }

    int shorten_program[5];
    int len = 0;
    for (int i = 6; i > 0; i--) {
        int I = i % 6;
        if (freq_count[I]) {
            shorten_program[len++] = I;
        }
    }

    int distance = 0;
    int prev_i = 0;

    for (size_t i = 0; i < (size_t)len; i++) {
        int next_i = shorten_program[i];
        if (next_i > prev_i) {
            distance += next_i - prev_i;
        } else {
            distance += 6 - (prev_i - next_i);
        }
        prev_i = next_i;
    }

    for (int i = 6; i > 0; i--) {
        int I = i % 6;
        if (freq_count[I] > 1) {
            distance += (freq_count[I] - 1) * 6;
        }
    }

    printf("%d\n", distance);

    return 0;
}
