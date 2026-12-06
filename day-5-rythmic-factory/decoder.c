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
    int total = 0; // instructions needed for all barcodes
    char line[4096]; // buffer (larger then previously)
    char pattern[4096]; // instructions for the printer
    
    fclose(file);

    printf("password: %d\n", total);
    return 0;
}