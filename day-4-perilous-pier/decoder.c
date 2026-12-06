// By Paul G, written on LH07 HAM -> FRA / 2026-12-05

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    FILE *file = fopen("input.txt", "r");
    int total = 0; // instructions needed for all barcodes
    char line[4096]; // buffer (larger then previously)
    char pattern[4096]; // instructions for the printer
    while (fgets(line, sizeof(line), file)) {
        int length = 0;
        while (line[length] != '\0' && line[length] != '\n' && line[length] != '\r') {
            length++;
        }
        if (length == 0) continue;
        for (int size = 1; size <= length; size++) {
            for (int i = 0; i < size; i++) {
                pattern[i] = '?';
            }
            int fits = 1;
            for (int i = 0; i < length; i++) {
                if (line[i] == '?') continue;
                int p = i % size;
                if (pattern[p] == '?') {
                    pattern[p] = line[i];
                } else if (pattern[p] != line[i]) {
                    fits = 0;
                    break;
                }
            }
            if (fits) {
                total += size;
                break;
            }
        }
    }
 
    fclose(file);

    printf("password: %d\n", total);
    return 0;
}