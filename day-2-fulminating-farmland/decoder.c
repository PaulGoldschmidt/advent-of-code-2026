// By Paul G, written in a lecutre on connected factory line technologies / 2026-12-02

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    FILE *file = fopen("input.txt", "r");
    char colors[] = "roygbv"; // repeating pattern
    int position = 0; // start at red
    int total = 0; // distance traveled
    char line[256]; // buffer
    while (fgets(line, sizeof(line), file)) {
        for (int i = 0; line[i] != '\0'; i++) {
            // find the color in the pattern
            int target = -1;
            for (int c = 0; c < 6; c++) {
                if (colors[c] == line[i]) target = c;
            }
            if (target == -1) continue; //skip newline
            int distance = (target - position) % 6;
            if (distance <= 0) distance += 6;
            total += distance;
            position = target;
        }
    }

    fclose(file);
    printf("password: %d\n", total);
    return 0;
}