#include <stdbool.h>
#include <stdio.h>
#include <string.h>

const size_t MAX_SIZE = 145;

int to_index(int size, int r, int c) {
    return r * size + c;
}

bool is_wall(char* grid, int size, int r, int c) {
    if (r < 0 || r >= size || c < 0 || c >= size) {
        return false;
    }

    return grid[to_index(size, r, c)] == '#';
}

int main() {
    char grid[MAX_SIZE * MAX_SIZE];

    char* line = NULL;
    size_t len = 0;

    int pos = 0;
    while (getline(&line, &len, stdin) != -1) {
        strcpy(grid + pos, line);
        pos += strlen(line) - 1;
    }

    int size = strlen(line) - 1;

    int square_count = 0;
    for (int r = 0; r < size; r++) {
        for (int c = 0; c < size; c++) {
            if (!is_wall(grid, size, r, c))
                continue;

            for (int next_c = c + 1; next_c < size; next_c++) {
                int side_len = next_c - c;
                if (is_wall(grid, size, r, next_c) &&
                    is_wall(grid, size, r + side_len, next_c) &&
                    is_wall(grid, size, r + side_len, c))
                    square_count++;
            }
        }
    }

    printf("%d\n", square_count);

    return 0;
}
