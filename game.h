#ifndef GAME_H
#define GAME_H
#include"config.h"
// 游戏状态结构
/*typedef struct {
    short area[MAX_SIZE][MAX_SIZE];        // 真实棋盘（地雷分布）5
    short visible[MAX_SIZE][MAX_SIZE];     // 玩家可见棋盘
    int mines_total;           // 总雷数
    int mines_flagged;         // 已标记雷数
    int cells_remaining;       // 剩余未探索格子
    int game_status;           // 0=进行中,1=胜利,-1=失败
    time_t start_time;         // 游戏开始时间
    int elapsed_seconds;       // 已用时间（秒）
     int tips_remaining;
} Game;*/
void init_neighbors();
int count_mines(Game* game, int x, int y);
void explore(Game* game, int x, int y);
void init_game(Game* game, int start_x, int start_y);
void click(Game* game, int x, int y);
void flag(Game* game, int x, int y);
void tips(Game* game, int x, int y);
#endif