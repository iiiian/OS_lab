main: $(wildcard src/*.cpp)
	mkdir -p build
	clang++ -std=c++20 -Wall -Werror -O2 $^ -o build/main

debug: $(wildcard src/*.cpp)
	mkdir -p build
	clang++ -std=c++20 -Wall -Werror -g $^ -o build/main

clean:
	rm -rf build/*
