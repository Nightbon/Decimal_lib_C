CC = gcc
CFLAGS = -std=c11 -Wall -Werror -Wextra -pedantic

TEST_CFLAGS = --coverage
TEST_LIBS = -lcheck -lsubunit -lrt -lm -lpthread

SRC = s21_decimal.c s21_helpers.c
OBJ = $(SRC:.c=.o)
TEST_SRC = $(shell find tests -name '*.c')


LIB_NAME = s21_decimal.a
TEST_TARGET = test_runner


all: $(LIB_NAME)

$(LIB_NAME): $(OBJ)
	@ar rcs $(LIB_NAME) $(OBJ)

test: $(TEST_TARGET)
	@echo "Running tests..."
	./$(TEST_TARGET)

$(TEST_TARGET): $(SRC) $(TEST_SRC)
	@echo "Building test runner..."
	$(CC) $(CFLAGS) $(TEST_CFLAGS) $(SRC) $(TEST_SRC) -o $(TEST_TARGET) $(TEST_LIBS)

gcov_report: test
	@echo "Generating GCOV report..."
	@lcov --no-external --capture --directory . --output-file coverage.info
	# Удаляем данные о покрытии для папки с тестами
	@lcov --remove coverage.info 'tests/*' --output-file coverage.info
	@genhtml coverage.info --output-directory report
	@echo "Report generated in 'report' directory."
	@open report/index.html || xdg-open report/index.html


%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o *.a *.gcda *.gcno *.info $(TEST_TARGET)
	rm -rf report

.PHONY: all test gcov_report clean

