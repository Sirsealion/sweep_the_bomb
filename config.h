#ifndef CONFIG_H
#define CONFIG_H
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// 棋盘大小设为全局变量
extern int M;              // 棋盘行数
extern int N;          // 棋盘列数
#define MAX_SIZE 50           // 最大支持50x50
#define MINE_DENSITY 0.15      // 地雷密度15%

// 格子状态
#define EMPTY 0
#define MINE 9                 // 地雷设为9，与数字1-8区分
#define UNEXPLORED 10
#define FLAGGED 11
#define TIPS 5
extern int neighbors[MAX_SIZE][MAX_SIZE][8][2];    // 邻居坐标
extern int neighbor_count[MAX_SIZE][MAX_SIZE];    // 实际邻居数量
// 工具函数
typedef struct {
    short area[MAX_SIZE][MAX_SIZE];        // 真实棋盘（地雷分布）5
    short visible[MAX_SIZE][MAX_SIZE];     // 玩家可见棋盘
    int mines_total;           // 总雷数
    int mines_flagged;         // 已标记雷数
    int cells_remaining;       // 剩余未探索格子
    int game_status;           // 0=进行中,1=胜利,-1=失败
    time_t start_time;         // 游戏开始时间
    int elapsed_seconds;       // 已用时间（秒）
     int tips_remaining;
} Game;
static inline int in_bounds(int x, int y) { return x >= 0 && x < M && y >= 0 && y < N; }
#endif