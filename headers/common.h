#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define MINES 40

extern int field[SIZE][SIZE];   // где мины
extern char visible[SIZE][SIZE];    // что видит игрок

#endif