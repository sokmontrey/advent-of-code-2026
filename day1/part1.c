#include <stdio.h>
#include "../lib/dstr.h"

int main() {
    char *line = NULL;
    size_t len = 0;
    ssize_t nread;

    dstr_t* input = dstr_new(0);
    
    while ((nread = getline(&line, &len, stdin)) != -1) {
        dstr_append(input, line);
    }

    printf("INPUT: %s\n", dstr_get_string(input));

    return 0;
}
