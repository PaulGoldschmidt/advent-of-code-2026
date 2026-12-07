// By Paul G, written on BT251 ft. Starlink / 2026-12-07

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char names[100000][32]; // finally using global variables again, brings back memories of when global was the only thing I knew how to use
int count = 0; // global!

// number of a location, adds it if it is new
int find(char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(names[i], name) == 0) return i;
    }
    strcpy(names[count], name);
    count++;
    return count - 1;
}

int main() {
    FILE *file = fopen("input.txt", "r");
    static int kind[100000]; //1 = from, 2 = between
    static int first[100000];
    static int second[100000];
    static int dx[100000];
    static int dy[100000];
    static int known[100000];
    static double x[100000];
    static double y[100000];
    char line[256];
    char name[32];
    char a[32];
    char b[32];
    int n1;
    int n2;
    while (fgets(line, sizeof(line), file)) {
        if (sscanf(line, "%31s is at %d,%d", name, &n1, &n2) == 3) {
            int i = find(name);
            x[i] = n1;
            y[i] = n2;
            known[i] = 1;
        } else if (sscanf(line, "%31s is %d,%d from %31s", name, &n1, &n2, a) == 4) {
            int i = find(name);
            kind[i] = 1;
            dx[i] = n1;
            dy[i] = n2;
            first[i] = find(a);
        } else if (sscanf(line, "%31s is between %31s and %31s", name, a, b) == 3) {
            int i = find(name);
            kind[i] = 2;
            first[i] = find(a);
            second[i] = find(b);
        }
    }
    fclose(file);

    int shovel = find("SHOVEL");
    int changed = 1;
    while (!known[shovel] && changed) {
        changed = 0;
        for (int i = 0; i < count; i++) {
            if (known[i]) continue;
            if (kind[i] == 1 && known[first[i]]) {
                x[i] = x[first[i]] + dx[i];
                y[i] = y[first[i]] + dy[i];
                known[i] = 1;
                changed = 1;
            }
            if (kind[i] == 2 && known[first[i]] && known[second[i]]) {
                x[i] = (x[first[i]] + x[second[i]]) / 2;
                y[i] = (y[first[i]] + y[second[i]]) / 2;
                known[i] = 1;
                changed = 1;
            }
        }
    }

    if (!known[shovel]) printf("shovel not found\n");
    printf("password: %.10g,%.10g\n", x[shovel], y[shovel]);
    return 0;
}