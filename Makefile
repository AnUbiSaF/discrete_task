CXX = c++
CXXFLAGS = -std=c++11 -Wall -Wextra -Wpedantic -O2

permutations: main.cpp realisation.cpp realisation.h
	$(CXX) $(CXXFLAGS) main.cpp realisation.cpp -o $@

clean:
	rm -f permutations

.PHONY: clean
