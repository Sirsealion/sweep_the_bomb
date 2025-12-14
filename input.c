#ifndef INPUT_C
#define INPUT_C
#include"input.h"
#include"ui.h"
// 读取玩家输入
int read_input(int* x, int* y) {
    char cmd[10];
    printf("操作: ");

    // 先读取命令，不要先清空缓冲区
    if (scanf("%9s", cmd) != 1) {
        // 如果读取失败，再清空缓冲区
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return -1;
    }

    if (cmd[0] == 'f' || cmd[0] == 'F') {
        if (scanf("%d %d", x, y) != 2) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            return -1;
        }
        (*x)--; (*y)--;
        return 1;  // 标记操作
    }
    else if (cmd[0] == 't' || cmd[0] == 'T') {
        if (scanf("%d %d", x, y) != 2) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            return -1;
        }
        (*x)--; (*y)--;
        return 2;  // 提示操作
    }
    else {
        // 处理数字开头的坐标输入
        *x = atoi(cmd) - 1;
        if (scanf("%d", y) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            return -1;
        }
        (*y)--;
        return 0;  // 开采操作
    }
}
// 让玩家选择棋盘大小
void choose_board_size() {
    clear_screen();
    printf("=== 选择棋盘大小 ===\n");
    printf("1. 初级 9×9 (提示次数: 3次)\n");
    printf("2. 中级 12×12 (提示次数: 4次)\n");
    printf("3. 高级 16×16 (提示次数: 5次)\n");
    printf("4. 专家 20×20 (提示次数: 6次)\n");
    printf("5. 特大 30×30 (提示次数: 7次)\n");
    printf("6. 自定义 (最大%d×%d)\n", MAX_SIZE, MAX_SIZE);
    printf("请选择: ");

    int choice;
    scanf("%d", &choice);

    switch (choice) {
    case 1: 
        M = 9; N = 9; 
        break;
    case 2: 
        M = 12; N = 12; 
        break;
    case 3: 
        M = 16; N = 16; 
        break;
    case 4: 
        M = 20; N = 20; 
        break;
    case 5: 
        M = 30; N = 30; 
        break;
    case 6:
        printf("请输入行数 (最大%d): ", MAX_SIZE);
        scanf("%d", &M);
        printf("请输入列数 (最大%d): ", MAX_SIZE);
        scanf("%d", &N);
        if (M < 5) M = 5;
        if (M > MAX_SIZE) M = MAX_SIZE;
        if (N < 5) N = 5;
        if (N > MAX_SIZE) N = MAX_SIZE;
        break;
    default: 
        M = 9; N = 9; 
        break;
    }
}
#endif