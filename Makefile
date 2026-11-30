CC = gcc
WARN = -Wall -Wextra -Werror
CFLAGS = -std=c11 -O2 $(WARN)

ALG_SRCS = src/basicos/bubble.c src/basicos/selection.c src/basicos/insertion.c src/avancados/merge.c src/avancados/quick.c src/avancados/heap.c
SRCS = src/main.c $(ALG_SRCS)
OBJS = $(SRCS:.c=.o)
TARGET = sort_main

TEST_SRCS = tests/test_basic.c $(ALG_SRCS)
TEST_OBJS = $(TEST_SRCS:.c=.o)
TEST_TARGET = test_basic

BENCH_SRCS = src/bench.c $(ALG_SRCS)
BENCH_TARGET = sort_bench

COV_FLAGS = -std=c11 -O0 -g --coverage $(WARN)
PROF_FLAGS = -std=c11 -O0 -g -pg $(WARN)
PROF_TARGET = sort_profile

N ?= 30000
ALG ?=

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

test: $(TEST_SRCS)
	$(CC) $(CFLAGS) -o $(TEST_TARGET) $(TEST_SRCS)
	./$(TEST_TARGET)

bench: $(BENCH_SRCS)
	mkdir -p docs
	$(CC) $(CFLAGS) -o $(BENCH_TARGET) $(BENCH_SRCS)
	./$(BENCH_TARGET)

coverage: clean
	mkdir -p docs/gcov
	rm -f docs/gcov/*
	$(CC) $(COV_FLAGS) -c tests/test_basic.c -o tests/test_basic.o
	$(CC) $(COV_FLAGS) -c src/basicos/bubble.c -o src/basicos/bubble.o
	$(CC) $(COV_FLAGS) -c src/basicos/selection.c -o src/basicos/selection.o
	$(CC) $(COV_FLAGS) -c src/basicos/insertion.c -o src/basicos/insertion.o
	$(CC) $(COV_FLAGS) -c src/avancados/merge.c -o src/avancados/merge.o
	$(CC) $(COV_FLAGS) -c src/avancados/quick.c -o src/avancados/quick.o
	$(CC) $(COV_FLAGS) -c src/avancados/heap.c -o src/avancados/heap.o
	$(CC) $(COV_FLAGS) -o $(TEST_TARGET) $(TEST_OBJS)
	./$(TEST_TARGET)
	gcov -o src/basicos src/basicos/*.c > docs/gcov/resumo.txt
	gcov -o src/avancados src/avancados/*.c >> docs/gcov/resumo.txt
	mv -f *.gcov docs/gcov/
	rm -f $(TEST_OBJS) $(TEST_TARGET) *.gcda *.gcno src/basicos/*.gcda src/basicos/*.gcno src/avancados/*.gcda src/avancados/*.gcno tests/*.gcda tests/*.gcno
	cat docs/gcov/resumo.txt

profile: $(SRCS)
	mkdir -p docs
	$(CC) $(PROF_FLAGS) -o $(PROF_TARGET) $(SRCS)
	./$(PROF_TARGET) $(N) $(ALG)
	gprof $(PROF_TARGET) gmon.out > docs/perfil_bruto.txt
	rm -f $(PROF_TARGET) gmon.out
	head -n 35 docs/perfil_bruto.txt

cppcheck:
	mkdir -p docs
	cppcheck --enable=warning,style,performance,portability --std=c11 --inline-suppr --suppress=missingIncludeSystem src tests 2> docs/cppcheck_bruto.txt
	cat docs/cppcheck_bruto.txt

clean:
	rm -f $(OBJS) $(TEST_OBJS) $(TARGET) $(TEST_TARGET) $(BENCH_TARGET) $(PROF_TARGET) gmon.out *.gcda *.gcno *.gcov src/basicos/*.gcda src/basicos/*.gcno src/avancados/*.gcda src/avancados/*.gcno tests/*.gcda tests/*.gcno	