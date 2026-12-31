.PHONY: build run test clean controller worker farm

SCENE ?= scenes/set-1/set.json
PORT ?= 24600
CONTROLLER ?= localhost:24600
GROUP ?=
LOGIN ?=

build:
	cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
	cmake --build build

run: build
	./build/raytracer

test: build
	cd build && ctest --output-on-failure

controller: build
	./build/raytracer controller --scene "$(SCENE)" --port $(PORT)

worker: build
	./build/raytracer worker --controller "$(CONTROLLER)" --group "$(GROUP)" --login "$(LOGIN)"

# A controller and four workers, in one program.
farm: build
	./build/raytracer demo --scene "$(SCENE)" --workers 4

clean:
	rm -rf build
