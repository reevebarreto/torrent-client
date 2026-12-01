.PHONY: configure build test clean rebuild

configure:
	cmake -B build -G Ninja

build:
	cmake --build build

test: build
	cd build && ctest --output-on-failure

clean:
	rm -rf build

rebuild: clean configure build
