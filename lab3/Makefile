release: $(wildcard src/*.cpp)
	mkdir -p build
	g++ -std=c++17 -O3 $^ -o build/main

debug: $(wildcard src/*.cpp)
	mkdir -p build
	g++ -std=c++17 -Wall -Werror -g $^ -o build/main

profile: $(wildcard src/*.cpp)
	mkdir -p build
	g++ -std=c++17 -O3 -pg -fno-omit-frame-pointer $^ -o build/main

clean:
	rm -rf build/*
