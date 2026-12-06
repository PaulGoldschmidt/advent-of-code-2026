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

    int reached[10000] = {0};
    int queue[10000];
    int queue_count = 1;
    queue[0] = 0;
    reached[0] = 1;
    for (int q = 0; q < queue_count; q++) {
        for (int b = 0; b < button_count; b++) {
            long long value = press(queue[q], buttons[b]);
            if (value > 9999) continue; //more than four digits, button does nothing
            if (reached[value]) continue; //already known
            reached[value] = 1;
            queue[queue_count] = value;
            queue_count++;
        }
    }

    int sum = 0;
    for (int i = 0; i < 10000; i++) {
        if (reached[i]) sum += i;
    }

    printf("password: %lld\n", sum);
    return 0;
}