#ifndef UI_H
#define UI_H
#include"config.h"
#include"conv.h"
void clear_screen();
void print_initial_board();
void print_board(Game* game);
void print_final_board(Game* game);
#endif