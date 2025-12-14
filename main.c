#include"conv.h"
#include"config.h"
#include"game.h"
#include"time.h"
#include"ui.h"
#include"input.h"
// 游戏主循环
void game_loop() {
    Game game;
    int first_click = 1, action, x, y;
    char choice;

    // 让玩家选择棋盘大小
    choose_board_size();

    // 初始化邻居信息
    init_neighbors();

    while (1) {
        if (first_click) {
            print_initial_board();
            printf("开局位置 (行 列，如 5 5): ");
            while (scanf("%d %d", &x, &y) != 2) {
                while (getchar() != '\n');
                printf("无效输入，请重新输入: ");
            }
            x--; y--;
            
            if (!in_bounds(x, y)) {
                x = M / 2;
                y = N / 2;
            }
            
            init_game(&game, x, y);
            first_click = 0;
        }
        
        print_board(&game);
        
        if (game.game_status != 0) {
            print_final_board(&game);
            
            printf("重新开始？(y=是/n=退出/c=重选棋盘): ");
            while (getchar() != '\n');
            choice = getchar();
            
            if (choice == 'y' || choice == 'Y') {
                first_click = 1;
            } else if (choice == 'c' || choice == 'C') {
                choose_board_size();
                init_neighbors();
                first_click = 1;
            } else {
                break;
            }
            continue;
        }
        
action = read_input(&x, &y);
if (!in_bounds(x, y) || action == -1) {
    printf("无效输入！\n");
    continue;
}

switch (action) {
    case 0: 
        click(&game, x, y); 
        break;
    case 1: 
        flag(&game, x, y); 
        break;
    case 2: 
        tips(&game, x, y);  // 直接调用，不需要检查返回值
        break;
}
    }
}

int main() {
    game_loop();
    printf("游戏结束，谢谢游玩！\n");
    return 0;
}