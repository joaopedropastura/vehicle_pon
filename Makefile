.PHONY: build run config

build:
	cmake --build --preset default

run: build
	./build/default/first_nop

config:
	cmake --preset default
