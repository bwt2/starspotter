.PHONY: build

clean:
	rm -r ./build

build:
	cmake -S . -B build && cmake --build build

run:
	./build/hello

build-web:
	emcmake cmake -S . -B build && cd build && emmake make

run-web:
	python3 -m http.server 8000 -d ./build