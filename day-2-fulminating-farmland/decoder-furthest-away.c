#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    FILE *file = fopen("input.txt", "r");
    char colors[] = "roygbv"; // repeating pattern
    int counts[6] = {0}; //how often each color is in the program
    int left = 0; //instructiones left to use
    int total = 0; // distance traveled
    int position = 0; //start at red
    char line[256]; // buffer
    while (fgets(line, sizeof(line), file)) {
        for (int i = 0; line[i] != '\0'; i++) {
            // find the color in the pattern
            for (int c = 0; c < 6; c++) {
                if (colors[c] == line[i]) {
                    counts[c]++;
                    left++;
                }
            }
        }
    }

    fclose(file);

    while (left > 0) {
        // try the furthest distance first
        for (int distance = 6; distance >= 1; distance--) {
            int target = (position + distance) % 6;
            if (counts[target] > 0) {
                // use this instruction
                counts[target]--;
                left--;
                total += distance;
                position = target;
                break;
            }
        }
    }
    printf("password: %d\n", total);
    return 0;
}