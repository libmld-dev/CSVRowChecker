all: csvrowchecker

csvrowchecker: main.cpp
	g++ -O3 -march=native -Wall -Wextra main.cpp -fopenmp -o csvrowchecker

clean:
	rm csvrowchecker

.PHONY: clean
