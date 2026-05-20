#ifndef FIELD_H
#define FIELD_H

#include "common.h"

void init_field();  // заполняет visible символами '#'
void print_field(); // рисует поле
int open_cell(int x, int y);    // открыть клетку, 1 если мина

#endif