ENV ?=


all: web build

web:
	@npm --prefix web run build

install:
	@npm --prefix web install

configure:
	@cmake -S . -B build

build: configure
	@cmake --build build --parallel

clean:
	@rm -dfr build

re: clean build


.PHONY: all web install configure build clean re
