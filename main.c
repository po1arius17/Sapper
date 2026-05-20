#include "field.h"
#include "mines.h"

//очистка
void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// проверка победы
int check_win() {
    int opened = 0;
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (visible[i][j] != '#' && field[i][j] == 0)
                opened++;
    return (opened == SIZE * SIZE - MINES);
}

// показать все мины при проигрыше
void show_all_mines() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (field[i][j] == 1 && visible[i][j] == '#')
                visible[i][j] = 'X';
            else if (field[i][j] == 0 && visible[i][j] == '#')
                visible[i][j] = '.';
        }
    }
}

int main() {
    while (1) {
        init_field();
        generate_mines();

        int game_over = 0, win = 0;

        while (!game_over) {
            clear_screen();
            print_field();

            int x, y;
            printf("Введите X Y (0..%d): ", SIZE - 1);
            if (scanf("%d %d", &x, &y) != 2) {
                while (getchar() != '\n');
                printf("Ошибка ввода! Нужны два целых числа.\n");
                continue;
            }

            if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
                printf("Координаты вне поля!\n");
                continue;
            }

            if (visible[x][y] != '#') {
                printf("Эта клетка уже открыта.\n");
                continue;
            }

            // делаем ход
            if (open_cell(x, y)) {
                game_over = 1;
                win = 0;
                show_all_mines();
                clear_screen();
                print_field();
                printf("Бро, ты умер и тд, но всё гуд\n");
            } else if (check_win()) {
                game_over = 1;
                win = 1;
                clear_screen();
                print_field();
                printf("ГОЙДА, С ПОБЕДОООЙ\n");
            }
        }

        // завершение партии: поздравление и ожидание Enter
        printf("\n=================================\n");
        printf("Игра завершена. %s\n", win ? "Вы выиграли!" : "Вы типа выиграли!");
        printf("Нажмите ENTER для перезапуска...\n");
        printf("=================================\n");
        // чистим буфер и ждём Enter
        while (getchar() != '\n');
        getchar(); //на всякий
    }
    return 0;
}