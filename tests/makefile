# ---- Test build ----
TEST_DIR   = test
TEST_SRCS  = $(shell find $(TEST_DIR)/unit $(TEST_DIR)/integration -name '*.c')
TEST_OBJS  = $(patsubst %.c,$(OBJ_DIR)/%.o,$(TEST_SRCS))

# Production objects EXCLUDING main.o (so the test binary has its own main)
PROD_OBJS = $(filter-out $(MAIN_OBJ), $(ALL_OBJS))

# Test binary
TEST_TARGET = run_tests
TEST_INCLUDES = -Itest -Itest/unity -Itest/mocks -Iinclude
TEST_LIBS   = -lunity -lcmocka $(LIBS)

.PHONY: all clean test

test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(TEST_OBJS) $(PROD_OBJS)
	$(CC) $(CFLAGS) $(TEST_INCLUDES) $^ $(LDFLAGS) $(TEST_LIBS) -o $@