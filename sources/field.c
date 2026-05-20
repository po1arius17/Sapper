#include "field.h"
#include "mines.h"

// спавн видимого поля - клетки закрыты
void init_field() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            visible[i][j] = '#';
}

// вывод поля в консоль
void print_field() {
    printf("\n   ");
    for (int i = 0; i < SIZE; i++) printf("%2d ", i);
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%2d ", i);
        for (int j = 0; j < SIZE; j++)
            printf(" %c ", visible[i][j]);
        printf("\n");
    }
    printf("\n");
}

// открыть клетку; если мина - вернёт 1 и покажет '*'
int open_cell(int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) return 0;
    if (visible[x][y] != '#') return 0; // уже открыта

    if (field[x][y] == 1) {
        visible[x][y] = 'X';
        return 1;
    }

    int cnt = around(x, y);
    visible[x][y] = '0' + cnt;

    // если нет - открываем соседей
    if (cnt == 0) {
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (dx == 0 && dy == 0) continue;
                int nx = x + dx, ny = y + dy;
                if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && visible[nx][ny] == '#') {
                    if (field[nx][ny] == 0) {
                        int cnt2 = around(nx, ny);
                        visible[nx][ny] = '0' + cnt2;
                    }
                }
            }
        }
    }
    return 0;
}