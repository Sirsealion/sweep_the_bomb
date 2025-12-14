#ifndef CONFIG_C
#define CONFIG_C
#include"config.h"
    int M = 9;
    int N = 9;
    int neighbors[MAX_SIZE][MAX_SIZE][8][2];    // 邻居坐标
    int neighbor_count[MAX_SIZE][MAX_SIZE];    // 实际邻居数量
#endif