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
    static int target[100000];
    static int first[100000];
    static int second[100000];
    static int dx[100000];
    static int dy[100000];
    static int known[100000];
    static double x[100000];
    static double y[100000];
    int lines = 0;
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
            kind[lines] = 1;
            target[lines] = find(name);
            first[lines] = find(a);
            dx[lines] = n1;
            dy[lines] = n2;
            lines++;
        } else if (sscanf(line, "%31s is between %31s and %31s", name, a, b) == 3) {
            kind[lines] = 2;
            target[lines] = find(name);
            first[lines] = find(a);
            second[lines] = find(b);
            lines++;
        }
    }
    fclose(file);

    int wanted = find("X");
    int changed = 1;
    while (!known[wanted] && changed) {
        changed = 0;
        for (int i = 0; i < lines; i++) {
            int t = target[i];
            int f = first[i];
            int s = second[i];
            if (kind[i] == 1) {
                if (known[f] && !known[t]) {
                    x[t] = x[f] + dx[i];
                    y[t] = y[f] + dy[i];
                    known[t] = 1;
                    changed = 1;
                } else if (known[t] && !known[f]) {
                    // backwards
                    x[f] = x[t] - dx[i];
                    y[f] = y[t] - dy[i];
                    known[f] = 1;
                    changed = 1;
                }
            }
            if (kind[i] == 2) {
                if (known[f] && known[s] && !known[t]) {
                    x[t] = (x[f] + x[s]) / 2;
                    y[t] = (y[f] + y[s]) / 2;
                    known[t] = 1;
                    changed = 1;
                } else if (known[t] && known[f] && !known[s]) {
                    // backwards
                    x[s] = 2 * x[t] - x[f];
                    y[s] = 2 * y[t] - y[f];
                    known[s] = 1;
                    changed = 1;
                } else if (known[t] && known[s] && !known[f]) {
                    // backwards
                    x[f] = 2 * x[t] - x[s];
                    y[f] = 2 * y[t] - y[s];
                    known[f] = 1;
                    changed = 1;
                }
            }
        }
    }

    if (!known[wanted]) printf("X not found\n");
    printf("password: %.10g,%.10g\n", x[wanted], y[wanted]);
    return 0;
}