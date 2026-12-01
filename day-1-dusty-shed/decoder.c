// By Paul G, written in a measurement and control engineering lecture / 2026-12-01
#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE *file = fopen("input.txt", "r");
    int ids[1000];    // different ids seen so far
    int counts[1000]; // how often each id was seen
    int n = 0;        // number of different ids
    char line[256];   // buffer
    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '\n') continue; //skip empty lines (not in there, I checked, but just in case)
        int id = atoi(line);
        int i = 0;
        while (i < n && ids[i] != id) {
            i++;
        }
        if (i == n) {
            // new id
            ids[n] = id;
            counts[n] = 0;
            n++;
        }
        counts[i]++;
    }
    fclose(file);

    printf("password: %lld\n", product);
    return 0;
}