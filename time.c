#ifndef TIME_C
#define TIME_C
#include"time.h"
#include"game.h"
// 获取当前游戏已用时间
void update_timer(Game* game) {
    if (game->start_time != 0) {
        time_t now = time(NULL);
        game->elapsed_seconds = (int)difftime(now, game->start_time);
    }
}

// 格式化时间
void format_time(int seconds) {
    int hours = seconds / 3600;
    int minutes = (seconds % 3600) / 60;
    int secs = seconds % 60;

}
// 随机数生成
int random_int(int* seed) {
    *seed = (16807 * (*seed % 127773) - 2836 * (*seed / 127773)) & 0x7FFFFFFF;
    return *seed;
}
#endif