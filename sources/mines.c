#include "mines.h"

int field[SIZE][SIZE];
char visible[SIZE][SIZE];

// cпанв мин
void generate_mines() {
    // сначала всё чисто
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            field[i][j] = 0;

    int placed = 0;
    srand(time(NULL));
    while (placed < MINES) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if (field[x][y] == 0) {
            field[x][y] = 1;
            placed++;
        }
    }
}

// чек мин вокруг
int around(int x, int y) {
    int cnt = 0;
    for (int dx = -1; dx <= 1; dx++)
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue;
            int nx = x + dx, ny = y + dy;
            if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && field[nx][ny] == 1)
                cnt++;
        }
    return cnt;
}