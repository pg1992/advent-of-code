CXX = g++


solution.elf : solution.cpp
	$(CXX) --std=c++23 $^ -o $@

.PHONY: all clean
clean:
	@rm -rf *.elf
