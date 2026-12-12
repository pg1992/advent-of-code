CXX = g++
CFLAGS += -ggdb3 -Wall -std=c++23 -lm

solution.elf : solution.cpp
	$(CXX) $(CFLAGS) $^ -o $@

.PHONY: all clean
clean:
	@rm -rf *.elf
