#include <stdbool.h>
#include <stdio.h>
#include <string.h>

const int SCALING_FACTOR 

typedef struct Dict {
    int cap;
    int len;

} dict_t;

int main() {
    char* line = NULL;
    size_t len = 0;

    int pos = 0;
    while (getline(&line, &len, stdin) != -1) {
        pos += strlen(line) - 1;
    }

    printf("%d\n", square_count);

    return 0;
}
