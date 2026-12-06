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

    // pick a corner next to corner 0, not the opposite one
    int b = 1;
    for (int k = 2; k < 4; k++) {
        if (dist[0][corners[k]] < dist[0][corners[b]]) b = k;
    }
    int side = dist[0][corners[b]]; //length of one side of the grid

    // row and column of the four lights we care about
    int lights[4] = {1, 2, 3, wanted};
    int row[4];
    int col[4];
    for (int i = 0; i < 4; i++) {
        int da = dist[0][lights[i]];
        int db = dist[b][lights[i]];
        // corner 0 is at row 0, column 0 and corner b at row 0, last column
        row[i] = (da + db - side) / 2;
        col[i] = (da - db + side) / 2;
    }
    // measure everything from light 1
    for (int i = 1; i < 4; i++) {
        row[i] -= row[0];
        col[i] -= col[0];
    }

    // try all 8 ways to flip and rotate the grid
    int found = 0;
    for (int swap = 0; swap < 2; swap++) {
        for (int sx = -1; sx <= 1; sx += 2) {
            for (int sy = -1; sy <= 1; sy += 2) {
                int x[4];
                int y[4];
                for (int i = 1; i < 4; i++) {
                    if (swap) {
                        x[i] = x1 + sx * col[i];
                        y[i] = y1 + sy * row[i];
                    } else {
                        x[i] = x1 + sx * row[i];
                        y[i] = y1 + sy * col[i];
                    }
                }
                // lights 2 and 3 must land in the right place
                if (x[1] == x2 && y[1] == y2 && x[2] == x3 && y[2] == y3) {
                    printf("password: %d,%d\n", x[3], y[3]);
                    found = 1;
                }
            }
        }
    }
    if (!found) printf("this not good\n");

    return 0;
}