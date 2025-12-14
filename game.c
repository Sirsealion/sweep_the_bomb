#ifndef TIME_C
#define TIME_C
#include"time.h"
#include"game.h"
// 预计算所有格子的邻居坐标
void init_neighbors() {
    int dirs[8][2] = { {-1,-1},{-1,0},{-1,1},{0,-1},{0,1},{1,-1},{1,0},{1,1} };

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            int count = 0;
            for (int k = 0; k < 8; k++) {
                int ni = i + dirs[k][0], nj = j + dirs[k][1];
                if (in_bounds(ni, nj)) {
                    neighbors[i][j][count][0] = ni;
                    neighbors[i][j][count][1] = nj;
                    count++;
                }
            }
            neighbor_count[i][j] = count;
        }
    }
}

// 计算格子周围的地雷数量
int count_mines(Game* game, int x, int y) {
    int count = 0;
    for (int i = 0; i < neighbor_count[x][y]; i++) {
        int nx = neighbors[x][y][i][0], ny = neighbors[x][y][i][1];
        if (game->area[nx][ny] == MINE) count++;
    }
    return count;
}

// 递归探索空白区域（实现连锁展开）
void explore(Game* game, int x, int y) {
    if (!in_bounds(x, y) || game->visible[x][y] != UNEXPLORED) return;

    int mines_near = count_mines(game, x, y);
    game->visible[x][y] = mines_near;
    game->cells_remaining--;

    // 如果是空白格子，递归探索所有邻居（连锁展开）
    if (mines_near == 0) {
        for (int i = 0; i < neighbor_count[x][y]; i++) {
            int nx = neighbors[x][y][i][0], ny = neighbors[x][y][i][1];
            explore(game, nx, ny);
        }
    }
}

// 初始化游戏（保证首次点击安全）
void init_game(Game* game, int start_x, int start_y) {
    game->mines_total = game->mines_flagged = 0;
    game->cells_remaining = M * N;
    game->game_status = 0;
    game->start_time = time(NULL);  // 立即开始计时
    game->elapsed_seconds = 0;

    // 初始化棋盘
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            game->area[i][j] = EMPTY;
            game->visible[i][j] = UNEXPLORED;
        }
    }
    
    // 根据难度设置提示次数
    if (M == 9 && N == 9) {
        game->tips_remaining = 3;   // 初级
    } else if (M == 12 && N == 12) {
        game->tips_remaining = 4;   // 中级
    } else if (M == 16 && N == 16) {
        game->tips_remaining = 5;   // 高级
    } else if (M == 20 && N == 20) {
        game->tips_remaining = 6;   // 专家
    } else if (M == 30 && N == 30) {
        game->tips_remaining = 7;   // 特大
    } else {
        // 自定义大小，根据格子数量设置提示次数
        int total_cells = M * N;
        if (total_cells <= 81) {        // 小于等于9x9
            game->tips_remaining = 3;
        } else if (total_cells <= 144) { // 小于等于12x12
            game->tips_remaining = 4;
        } else if (total_cells <= 256) { // 小于等于16x16
            game->tips_remaining = 5;
        } else if (total_cells <= 400) { // 小于等于20x20
            game->tips_remaining = 6;
        } else {                         // 大于20x20
            game->tips_remaining = 7;
        }
    }

    // 生成地雷（避开首次点击的3x3区域）
    int seed = (int)time(NULL);
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            if (abs(i - start_x) <= 1 && abs(j - start_y) <= 1) continue;

            seed = random_int(&seed);
            if ((double)seed / 2147483647 < MINE_DENSITY) {
                game->area[i][j] = MINE;
                game->mines_total++;
            }
        }
    }

    // 从首次点击位置开始探索（可能触发连锁展开）
    explore(game, start_x, start_y);
}
// 玩家点击格子
void click(Game* game, int x, int y) {
    if (!in_bounds(x, y) || game->game_status != 0 || game->visible[x][y] == FLAGGED)
        return;

    // 触雷判断
    if (game->area[x][y] == MINE) {
        game->game_status = -1;
        update_timer(game);  // 更新最后一次时间
        for (int i = 0; i < M; i++)
            for (int j = 0; j < N; j++)
                if (game->area[i][j] == MINE) game->visible[i][j] = MINE;
        return;
    }

    // 正常探索
    explore(game, x, y);

    // 胜利条件检查
    if (game->cells_remaining == game->mines_total) {
        game->game_status = 1;
        update_timer(game);  // 更新最后一次时间
        for (int i = 0; i < M; i++) {
            for (int j = 0; j < N; j++) {
                if (game->visible[i][j] == UNEXPLORED) {
                    game->visible[i][j] = FLAGGED;
                    game->mines_flagged++;
                }
            }
        }
    }
}

// 标记/取消标记地雷
// 智能标记函数 - 如果点击数字格子，自动标记周围的一个地雷
void flag(Game* game, int x, int y) {
    if (!in_bounds(x, y) || game->game_status != 0) return;

    // 情况1：如果是未探索的格子，正常标记/取消标记
    if (game->visible[x][y] == UNEXPLORED) {
        game->visible[x][y] = FLAGGED;
        game->mines_flagged++;
        printf("在(%d,%d)标记地雷\n", x+1, y+1);
        return;
    }
    else if (game->visible[x][y] == FLAGGED) {
        game->visible[x][y] = UNEXPLORED;
        game->mines_flagged--;
        printf("取消(%d,%d)的标记\n", x+1, y+1);
        return;
    }

    // 情况2：如果是已经探索的数字格子（1-8），智能标记周围的地雷
    if (game->visible[x][y] >= 1 && game->visible[x][y] <= 8) {
        int found_unflagged_mine = 0;
        int mine_x = -1, mine_y = -1;
        
        // 检查周围8个格子
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (dx == 0 && dy == 0) continue; // 跳过自己
                
                int nx = x + dx;
                int ny = y + dy;
                
                if (in_bounds(nx, ny) && 
                    game->area[nx][ny] == MINE && 
                    game->visible[nx][ny] == UNEXPLORED) {
                    // 找到未标记的地雷
                    found_unflagged_mine = 1;
                    mine_x = nx;
                    mine_y = ny;
                    break;
                }
            }
            if (found_unflagged_mine) break;
        }
        
        if (found_unflagged_mine) {
            // 标记找到的地雷
            game->visible[mine_x][mine_y] = FLAGGED;
            game->mines_flagged++;
            printf("智能标记：在(%d,%d)周围发现地雷并在(%d,%d)标记\n", 
                   x+1, y+1, mine_x+1, mine_y+1);
        } else {
            // 检查周围是否有已经正确标记的地雷
            int found_flagged_mine = 0;
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    if (dx == 0 && dy == 0) continue;
                    
                    int nx = x + dx;
                    int ny = y + dy;
                    
                    if (in_bounds(nx, ny) && 
                        game->area[nx][ny] == MINE && 
                        game->visible[nx][ny] == FLAGGED) {
                        found_flagged_mine++;
                    }
                }
            }
            
            if (found_flagged_mine > 0) {
                printf("该数字周围的地雷已经被正确标记了！\n");
            } else {
                printf("该数字周围没有发现未标记的地雷\n");
            }
        }
        return;
    }

    // 情况3：其他情况（空白格子0等）
    printf("该位置无法进行标记操作\n");
}
// 提示函数 - 检查九宫格内的地雷并标记一个
void tips(Game* game, int x, int y) {
    // 检查是否还有提示次数
    if (game->tips_remaining <= 0) {
        printf("提示次数已用完！\n");
        return;
    }
    
    // 检查坐标是否在棋盘范围内
    if (!in_bounds(x, y)) {
        printf("坐标超出棋盘范围！\n");
        return;
    }
    
    // 检查坐标是否已经标记（不能在被标记的格子上使用提示）
    if (game->visible[x][y] == FLAGGED) {
        printf("该位置已经标记了，请选择其他格子进行提示！\n");
        return;
    }
    
    // 情况1：如果点击的位置本身就是地雷（且未被标记）
    if (game->area[x][y] == MINE && game->visible[x][y] == UNEXPLORED) {
        // 直接标记这个地雷
        game->visible[x][y] = FLAGGED;
        game->mines_flagged++;
        game->tips_remaining--;
        printf("提示成功！在(%d,%d)发现地雷并标记。剩余提示次数：%d\n", 
               x+1, y+1, game->tips_remaining);
        return;
    }
    
    // 情况2：检查九宫格内是否有地雷（支持在数字格子上使用）
    int found_mine = 0;
    int mine_x = -1, mine_y = -1;
    
    // 检查以(x,y)为中心的3x3区域
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            int nx = x + dx;
            int ny = y + dy;
            
            if (in_bounds(nx, ny) && 
                game->area[nx][ny] == MINE && 
                game->visible[nx][ny] == UNEXPLORED) {
                // 找到未标记的地雷
                found_mine = 1;
                mine_x = nx;
                mine_y = ny;
                break;
            }
        }
        if (found_mine) break;
    }
    
    // 如果找到地雷，标记它
    if (found_mine) {
        game->visible[mine_x][mine_y] = FLAGGED;
        game->mines_flagged++;
        game->tips_remaining--;
        
        // 根据点击的格子类型显示不同的提示信息
        if (game->visible[x][y] >= 1 && game->visible[x][y] <= 8) {
            printf("提示成功！在数字%d格子(%d,%d)周围发现地雷并在(%d,%d)标记。剩余提示次数：%d\n", 
                   game->visible[x][y], x+1, y+1, mine_x+1, mine_y+1, game->tips_remaining);
        } else {
            printf("提示成功！在(%d,%d)附近发现地雷并在(%d,%d)标记。剩余提示次数：%d\n", 
                   x+1, y+1, mine_x+1, mine_y+1, game->tips_remaining);
        }
        return;
    }
    
    // 情况3：九宫格内没有地雷
    if (game->visible[x][y] >= 1 && game->visible[x][y] <= 8) {
        printf("数字%d格子(%d,%d)周围3x3区域安全，没有发现未标记的地雷。\n", 
               game->visible[x][y], x+1, y+1);
    } else {
        printf("该位置周围3x3区域安全，没有发现地雷。\n");
    }
    printf("提示次数未消耗，剩余：%d\n", game->tips_remaining);
}
#endif
