//
// Created by gregorgegic on 12/2/26.
//
#define N 1000
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int char_to_int(char c) {
    switch (c) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default:  return -1; // Ignore newlines/whitespace
    }
}


int main(void) {
    FILE *f;
    char line[N];
    f = fopen("../input2.txt", "r");
    char track[] = "roygbv";

    int steps = 0;

    if (f == NULL)
        return 1;
    int count[6] = {0};
    int curr = 0;
    while (fgets(line, N, f) != NULL) {
        for (int i = 0; i < strlen(line); i++) {
            if (line[i] == '\n') break;

            int dist = (char_to_int(line[i]) - curr + 6) % 6;
            count[char_to_int(line[i])]++;

            curr = (dist + curr) % 6;
            if (dist == 0) steps += 6;
            else steps += dist;
        }
    }
    int order[] = {0, 5, 4, 3, 2, 1};
    printf("steps: %d\n", steps);
    fclose(f);
    steps = 0;
    curr = 0;
    for (int i = 0; i < 6; i++) {
        int target = order[i];
        if (count[target] == 0) continue;

        int dist = (target - curr + 6) % 6;
        if (dist == 0) dist = 6;

        steps += dist;

        steps += 6 * (count[target] - 1);
        curr = target;


    }
    printf("steps: %d\n", steps);



}
