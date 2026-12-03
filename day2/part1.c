#include <stdio.h>
#include <string.h>

int color_to_index (char c) {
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
    size_t len = 0;
    ssize_t nread;

    while ((nread = getline(&line, &len, stdin)) != -1) { }

    // roygbv
    // 012345
    int distance = 0; 
    int prev_color_index = 0; 

    for (size_t i=0; i<strlen(line)-1; i++) {
        char c = line[i];
        int next_color_index = color_to_index(c);
        int additional_distance = 0;
        if (next_color_index > prev_color_index) {
            additional_distance += next_color_index - prev_color_index;
        } else {
            additional_distance += 6 - (prev_color_index - next_color_index);
        }
        // printf("%d %d %d\n", prev_color_index, next_color_index, additional_distance);
        distance += additional_distance;
        prev_color_index = next_color_index;
    }

    printf("%d\n", distance);

    return 0;
}
