release: $(wildcard src/*.cpp)
	mkdir -p build
	g++ -std=c++17 -O2 $^ -o build/main

debug: $(wildcard src/*.cpp)
	mkdir -p build
	g++ -std=c++17 -Wall -Werror -g $^ -o build/main

clean:
	rm -rf build/*
