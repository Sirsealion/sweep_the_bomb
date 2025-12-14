# 扫雷游戏 Makefile
# 使用方法：
#   make        # 编译
#   make run    # 编译并运行
#   make clean  # 清理

# 编译器
CC = gcc

# 编译选项
CFLAGS = -Wall -Wextra -std=c99

# 最终程序名
PROGRAM = minesweeper.exe  # Windows用.exe
# PROGRAM = minesweeper    # Linux/Mac用这个

# 源文件列表
SRC_FILES = main.c game.c time.c ui.c input.c config.c

# 头文件列表（帮助make判断是否需要重新编译）
HEADER_FILES = game.h time.h ui.h config.h conv.h input.h

# 默认目标
all: $(PROGRAM)

# 链接生成可执行文件
$(PROGRAM): $(SRC_FILES) $(HEADER_FILES)
	$(CC) $(CFLAGS) -o $(PROGRAM) $(SRC_FILES)

# 运行程序
run: $(PROGRAM)
	./$(PROGRAM)

# 清理
clean:
	rm -f $(PROGRAM) *.o

# 快速测试
test: $(PROGRAM)
	@echo "=== 运行扫雷游戏 ==="
	./$(PROGRAM)

# 编译信息
info:
	@echo "源文件: $(SRC_FILES)"
	@echo "头文件: $(HEADER_FILES)"
	@echo "目标文件: $(PROGRAM)"

# 帮助信息
help:
	@echo "可用命令:"
	@echo "  make       - 编译程序"
	@echo "  make run   - 编译并运行"
	@echo "  make clean - 清理生成的文件"
	@echo "  make test  - 快速测试"
	@echo "  make info  - 显示文件信息"
	@echo "  make help  - 显示此帮助"

.PHONY: all run clean test info help