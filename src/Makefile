.SILENT:
.PHONY:

style = {BasedOnStyle: Google}
OS = $(shell uname)

ifeq ($(OS), Darwin)
	CHECK_FLAGS += $(shell pkg-config --cflags --libs check)
else ifeq ($(OS), Linux)
	CHECK_FLAGS += -lcheck -lsubunit -lm -lrt -lpthread
endif

target = s21_decimal.a
CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
GCOV_FLAGS = -fprofile-arcs -ftest-coverage -O0 -g -fno-eliminate-unused-debug-types -fno-inline

src_files  = $(wildcard ./decimal/*/*.c) $(wildcard ./decimal/*/*/*.c) $(wildcard ./decimal/*.c)
test_files = $(wildcard tests/*.c) $(wildcard tests/func_tests/*.c)
obj_files  = $(patsubst ./decimal/%.c,obj/%.o,$(src_files))
obj_dirs   = $(sort $(dir $(obj_files)))

TEST_BIN_DIR    = tests/binaries
TEST_BINARY     = $(TEST_BIN_DIR)/s21_decimal_tests
GCOV_INFO       = tests/s21_test.info
GCOV_REPORT_DIR = tests/report

all: $(target)

$(target): $(obj_files)
	ar rcs $@ $^
	ranlib $@

obj/%.o: ./decimal/%.c prepare_dirs
	$(CC) $(CFLAGS) -c $< -o $@

prepare_dirs:
	mkdir -p $(obj_dirs)

$(TEST_BIN_DIR):
	mkdir -p $(TEST_BIN_DIR)

test: CFLAGS += $(GCOV_FLAGS)
test: clean $(target) $(TEST_BIN_DIR)
	$(CC) $(GCOV_FLAGS) $(test_files) -o $(TEST_BINARY) $(CHECK_FLAGS) $(target)
	./$(TEST_BINARY)

gcov_report: test
	lcov -t "$(TEST_BINARY)" \
	     -o $(GCOV_INFO) \
	     -c -d . \
	     --rc branch_coverage=all \
	     --exclude "tests/*" \
	     --exclude "decimal/utils/*" \
		 --exclude "/Library/*"
	genhtml -o $(GCOV_REPORT_DIR) \
	        $(GCOV_INFO) \
	        --branch-coverage

checks: clang_n s21lint cppcheck

clang_i:
	clang-format -i --style="$(style)" $(src_files) $(wildcard ./decimal/*/*.h) $(test_files)

clang_n:
	clang-format -n --style="$(style)" $(src_files) $(wildcard ./decimal/*/*.h) $(test_files)

s21lint:
	@if ! command -v s21lint >/dev/null 2>&1; then \
		echo "s21lint not found. to install: npm install --global @s21toolkit/lint"; \
	else \
		s21lint $(src_files) $(wildcard ./decimal/*/*.h); \
	fi

cppcheck:
	cppcheck --enable=all --suppress=missingIncludeSystem $(src_files) $(wildcard ./decimal/*/*.h)

valgrind: test
	export CK_FORK=no; \
	valgrind \
		--leak-check=full \
		--show-leak-kinds=all \
		--track-origins=yes \
		--log-file="valgrind.log" \
		--suppressions=macos.supp \
		./$(TEST_BINARY)

clean:
	rm -rf obj
	rm -rf $(target)
	rm -rf *.gcno *.gcda
	rm -rf tests/report
	rm -rf tests/binaries
	rm -rf tests/logs
	rm -rf valgrind.log
	rm -f $(GCOV_INFO)

re: clean all