#include <stdio.h>

int main() {
    FILE *file = fopen("input.txt", "r");
    char colors[] = "roygbv"; // repeating pattern
    int position = 0; // start at red
    int total = 0; // distance traveled
    char line[256]; // buffer

    fclose(file);
    printf("password: %d\n", total);
    return 0;
}