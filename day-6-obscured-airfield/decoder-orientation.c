// By Paul G, written in Riga / 2026-12-06

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int x1 = 47, y1 = 30;
    int x2 = 29, y2 = 59;
    int x3 = 56, y3 = 35;
    int wanted = 2026;

    FILE *file = fopen("input.txt", "r");
    static int neighbors[1000000][4]; //the lights each light is connected to
    static int degree[1000000]; //how many wires each light has
    int max_id = 0; //biggest light id
    char line[256]; //buffer
    while (fgets(line, sizeof(line), file)) {
        char *dash = strchr(line, '-');
        if (dash == NULL) continue; //skip empty lines
        int id = atoi(line);
        // the other lights come after the dash, split at the commas
        char *token = strtok(dash + 1, ",\r\n");
        while (token != NULL) {
            int other = atoi(token);
            // check that this wire is not already known...
            int known = 0;
            for (int k = 0; k < degree[id]; k++) {
                if (neighbors[id][k] == other) known = 1;
            }
            if (!known) {
                // wires go both ways
                neighbors[id][degree[id]] = other;
                degree[id]++;
                neighbors[other][degree[other]] = id;
                degree[other]++;
            }
            if (id > max_id) max_id = id;
            if (other > max_id) max_id = other;
            token = strtok(NULL, ",\r\n");
        }
    }
    fclose(file);

    int corners[4]; // the corners are the lights with exactly two wires
    int corner_count = 0;
    for (int i = 0; i <= max_id; i++) {
        if (degree[i] == 2 && corner_count < 4) {
            corners[corner_count] = i;
            corner_count++;
        }
    }

    static int dist[8][1000000]; //distance from each corner to each light
    static int queue[1000000]; //lights that still need to be visited
    for (int k = 0; k < 4; k++) {
        for (int i = 0; i <= max_id; i++) {  // -1 means not visited yet here
            dist[k][i] = -1;
        }
        int queue_count = 1; //start at the corner
        queue[0] = corners[k];
        dist[k][corners[k]] = 0;
        for (int q = 0; q < queue_count; q++) {
            int light = queue[q];
            for (int j = 0; j < degree[light]; j++) {
                int next = neighbors[light][j];
                if (dist[k][next] != -1) continue; //already visited
                dist[k][next] = dist[k][light] + 1;
                queue[queue_count] = next;
                queue_count++;
            }
        }
    }

    int middle = 0;     // the middle is equally far from all four corners
    for (int i = 0; i <= max_id; i++) {
        if (degree[i] == 0) continue; //no light with this id
        if (dist[0][i] == dist[1][i] &&
            dist[1][i] == dist[2][i] &&
            dist[2][i] == dist[3][i]) {
            middle = i;
        }
    }

    printf("password: %d\n", middle);
    return 0;
}