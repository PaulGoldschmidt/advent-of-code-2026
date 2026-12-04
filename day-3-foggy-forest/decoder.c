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

    printf("password: %d\n");
    return 0;
}