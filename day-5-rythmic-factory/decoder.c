// By Paul G, written in Riga / 2026-12-06

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long long press(long long value, char *button) {
    char text[64]; //the displayed value as text
    if (strcmp(button, "oct") == 0) {
        // print as octal, read back as decimal
        sprintf(text, "%llo", value);
        return atoll(text);
    }
    if (strcmp(button, "bksp") == 0) {
        return value / 10;
    }
    if (button[0] == '*') {
        return value * atoll(button + 1);
    }
    if (button[0] == '/') {
        return value / atoll(button + 1);
    }
    char *arrow = strstr(button, "->");
    if (arrow != NULL) {
        char a[32]; // what to look for
        char b[32]; // what to put there instead
        char result[512]; // the value after replacing
        int a_length = arrow - button;
        strncpy(a, button, a_length);
        a[a_length] = '\0';
        strcpy(b, arrow + 2);
        sprintf(text, "%lld", value);
        result[0] = '\0';
        int i = 0;
        while (text[i] != '\0') {
            if (strncmp(text + i, a, a_length) == 0) {
                // found a, write b
                strcat(result, b);
                i += a_length;
            } else {
                // keep this digit
                strncat(result, text + i, 1);
                i++;
            }
        }
        return atoll(result);
    }
    if (value == 0) return atoll(button); // plain number, append it
    sprintf(text, "%lld%s", value, button);
    return atoll(text);
}


int main() {
    FILE *file = fopen("input.txt", "r");
    char buttons[100][32]; // text inside the [ ] of each button
    int button_count = 0; // number of buttons
    char line[4096]; // fifth buffer already this december
    while (fgets(line, sizeof(line), file)) {
        int i = 0;
        while (line[i] != '\0') {
            if (line[i] == '[') {
                int length = 0;
                i++;
                while (line[i] != ']' && line[i] != '\0') {
                    buttons[button_count][length] = line[i];
                    length++;
                    i++;
                }
                buttons[button_count][length] = '\0';
                button_count++;
            } else {
                i++;
            }
        }
    }
    fclose(file);

    static long long seen[1000000]; // different numbers reached so far
    int seen_count = 1; //the screen starts at 0
    seen[0] = 0;
    int start = 0; / /first number found in the last round
    for (int round = 0; round < 3; round++) {
        int end = seen_count;
        for (int s = start; s < end; s++) {
            for (int b = 0; b < button_count; b++) {
                long long value = press(seen[s], buttons[b]);
                int i = 0;
                while (i < seen_count && seen[i] != value) {
                    i++;
                }
                if (i == seen_count) {
                    // new number
                    seen[seen_count] = value;
                    seen_count++;
                }
            }
        }
        start = end;
    }

    long long sum = 0; // could get too big for int
    for (int i = 0; i < seen_count; i++) {
        sum += seen[i];
    }

    printf("password: %lld\n", sum);
    return 0;
}