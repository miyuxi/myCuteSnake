CC      = gcc
TARGET  = main

# 递归查找源文件，去掉开头的 ./
SRC := $(patsubst ./%,%,$(shell find . -name '*.c' \
        -not -path './build/*' -not -path './.git/*'))
# 保留目录结构输出到 build/
OBJ := $(addprefix build/,$(SRC:.c=.o))
DEP := $(OBJ:.o=.d)

INCDIR  := $(sort $(dir $(shell find include -type d 2>/dev/null)))
CCFLAGS = -Wall -Wextra -pedantic -std=c23 \
          $(addprefix -I,$(INCDIR)) \
          -Iinclude -Isrc \
          -MMD -MP
LDFLAGS = -lncurses

$(TARGET): $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)

# 通用规则：源文件 -> build/ 下同名 .o，自动建目录
build/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CCFLAGS) -c $< -o $@

# 自动引入头文件依赖
-include $(DEP)

.PHONY: clean run
clean:
	rm -rf build $(TARGET) out.ppm

run: $(TARGET)
	./$(TARGET)
