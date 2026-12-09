CXX = g++
CFLAGS += -Wall -std=c++23

solution.elf : solution.cpp
	$(CXX) $(CFLAGS) $^ -o $@

.PHONY: all clean
clean:
	@rm -rf *.elf
