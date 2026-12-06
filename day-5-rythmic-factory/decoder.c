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