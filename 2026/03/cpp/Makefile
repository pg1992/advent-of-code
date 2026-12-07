CXX = g++
CFLAGS += -Wall -std=c++23 -lm

solution.elf : solution.cpp
	$(CXX) $(CFLAGS) $^ -o $@

.PHONY: all clean
clean:
	@rm -rf *.elf
