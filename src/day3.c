//
// Created by gregorgegic on 12/3/26.
//

#include <stdio.h>
#define N 145

int solve(char map[N][N], int x, int y) {

    int count = 0;
    int xp = x + 1;
    int yp = y + 1;
    while (xp < N && yp < N) {
        if (map[y][x] == '#' && map[yp][xp] == '#' && map[yp][x] == '#' && map[y][xp] == '#'){
            count++;
        }
        xp++;
        yp++;
    }

    return count;
}


int main(void) {
    FILE *f;
    f = fopen("../input3.txt", "r");

    char map[N][N] = {0};
    if (f == NULL)
        return 1;
    int y = 0;
    int x = 0;
    int c;
    while ((c =fgetc(f)) != EOF) {
        if (c == '\n') {
            y++;
            x = 0;
            continue;
        }
        if (c == '.' || c == '#')
            map[y][x++] = (char) c;

    }

    int count = 0;
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j++) {
            count += solve(map, j, i);
        }
    }

    printf("%d\n", count);
    fclose(f);




}