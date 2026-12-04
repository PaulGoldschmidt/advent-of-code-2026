// By Paul G, written somewhat tired after a long day at home / 2026-12-04

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    FILE *file = fopen("input.txt", "r");
    char grid[500][512]; // the map itself
    int rows = 0; // number of rows in the map
    char line[512]; // buffer
    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '\n') continue; // skip empty lines (learned this the hard way on the 2nd day here)
        strcpy(grid[rows], line);
        rows++;
    }
    fclose(file);

    // width of the map
    int cols = 0;
    while (grid[0][cols] == '#' || grid[0][cols] == '.') {
        cols++;
    }

    int square_count = 0; // how many squeres were found
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (grid[r][c] != '#') continue; // top left corner must be a tree.
            // try every size that still fits
            for (int size = 1; r + size < rows && c + size < cols; size++) {
                if (grid[r][c + size] == '#' &&
                    grid[r + size][c] == '#' &&
                    grid[r + size][c + size] == '#') {
                    square_count++;
                }
            }
        }
    }


    printf("password: %d\n", square_count);
    return 0;
}