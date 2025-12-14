#ifndef UI_C
#define UI_C
#include"ui.h"
#include"game.h"
#include"time.h"
// 改进的清屏函数
void clear_screen() {
    #ifdef _WIN32
    system("cls");
    #else
    printf("\033[2J\033[H");  // ANSI转义序列清屏
    #endif
}
// 显示初始棋盘
void print_initial_board() {
    clear_screen();
    
    // 根据当前难度估算提示次数
    int estimated_tips;
    if (M == 9 && N == 9) estimated_tips = 3;
    else if (M == 12 && N == 12) estimated_tips = 4;
    else if (M == 16 && N == 16) estimated_tips = 5;
    else if (M == 20 && N == 20) estimated_tips = 6;
    else if (M == 30 && N == 30) estimated_tips = 7;
    else estimated_tips = 3; // 自定义默认值
    
    printf("扫雷游戏 | 棋盘: %d×%d | 雷数: 等待启动 | 提示: %d次\n", 
           M, N, estimated_tips);
    printf("操作: 坐标开采, f 坐标标记, t 坐标提示 (示例: 5 5 或 f 5 5 或 t 5 5)\n");
    printf("请输入开局位置 (行 列，如 5 5):\n\n  ");

    // 显示列号
    for (int j = 0; j < N; j++) printf("%2d ", j + 1);
    printf("\n");

    // 显示初始棋盘（全是未探索状态）
    for (int i = 0; i < M; i++) {
        printf("%2d ", i + 1);
        for (int j = 0; j < N; j++) {
            printf("■  ");
        }
        printf("\n");
    }
    printf("\n");
}
// 显示游戏界面
void print_board(Game* game) {
    clear_screen();

    // 更新时间
    update_timer(game);
    
    char time_str[20];
    format_time(game->elapsed_seconds);
    printf("扫雷游戏 | 棋盘: %d×%d | 雷数: %d/%d | 提示: %d次 \n",
        M, N, game->mines_flagged, game->mines_total, game->tips_remaining, time_str);
    printf("操作: 坐标开采, f 坐标标记, t 坐标提示 (示例: 5 5 或 f 5 5 或 t 5 5)\n\n  ");

    // 显示列号
    for (int j = 0; j < N; j++) printf("%2d ", j + 1);

    // 显示棋盘内容
    for (int i = 0; i < M; i++) {
        printf("\n%2d ", i + 1);
        for (int j = 0; j < N; j++) {
            switch (game->visible[i][j]) {
            case UNEXPLORED: printf("■  "); break;
            case FLAGGED:    printf("@  "); break;
            case MINE:       printf("B  "); break;
            case 0:          printf("   "); break;
            default:         printf("%-2d ", game->visible[i][j]); break;
            }
        }
    }
    printf("\n");
}

// 显示最终游戏状态
void print_final_board(Game* game) {
    clear_screen();
    
    char time_str[20];
    format_time(game->elapsed_seconds);
    
    printf("最终游戏状态 | 棋盘: %d×%d | 用时: %s s\n", M, N, time_str);
    printf("操作: 按任意键继续\n\n");
    
    // 显示列号
    printf("   ");
    for (int j = 0; j < N; j++) printf("%2d ", j + 1);
    
    // 显示最终棋盘
    for (int i = 0; i < M; i++) {
        printf("\n%2d ", i + 1);
        for (int j = 0; j < N; j++) {
            if (game->visible[i][j] == UNEXPLORED && game->area[i][j] == MINE) {
                printf("B  ");  // 未探索的地雷
            } else if (game->visible[i][j] == FLAGGED && game->area[i][j] != MINE) {
                printf("X  ");  // 错误标记
            } else {
                switch (game->visible[i][j]) {
                    case UNEXPLORED: printf("■  "); break;
                    case FLAGGED:    printf("@  "); break;
                    case MINE:       printf("B  "); break;
                    case 0:          printf("   "); break;
                    default:         printf("%-2d ", game->visible[i][j]); break;
                }
            }
        }
    }
    printf("\n\n");
    printf("游戏结果: %s\n", game->game_status == 1 ? "胜利" : "失败");
    printf("按任意键继续...");
    getchar();  // 等待用户按键
}
#endif