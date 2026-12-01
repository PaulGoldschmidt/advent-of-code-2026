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
        // look for the id in the list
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

    long long product = 1; //can get too big for int (LLONG_MAX can go upto 9,223,372,036,854,775,807, lol)
    for (int k = 0; k < 3; k++) {
        // find the most common id
        int best = 0;
        for (int i = 1; i < n; i++) {
            if (counts[i] > counts[best]) best = i;
        }
        product *= ids[best];
        // don't pick it again plss
        counts[best] = -1;
    }

    printf("password: %lld\n", product);
    return 0;
}