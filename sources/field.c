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

// открыть клетку
int open_cell(int x, int y) {
    int res = 0;  //1 - мина

    if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && visible[x][y] == '#') {
        if (field[x][y] == 1) {
            visible[x][y] = 'X';
            res = 1;
        } else {
            int c = around(x, y);
            visible[x][y] = '0' + c;
            if (c == 0) {
                for (int dx = -1; dx <= 1; dx++) {
                    for (int dy = -1; dy <= 1; dy++) {
                        if (dx == 0 && dy == 0) continue;
                        int nx = x + dx;
                        int ny = y + dy;
                        if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE) {
                            if (visible[nx][ny] == '#' && field[nx][ny] == 0) {
                                visible[nx][ny] = '0' + around(nx, ny);
                            }
                        }
                    }
                }
            }
        }
    }
    return res;
}