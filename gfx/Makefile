ENV ?=


all: web build

web:
	@npm --prefix web run build

configure:
	@cmake -S . -B build -DENV="$(ENV)"

build: configure
	@cmake --build build --parallel

clean:
	@rm -dfr build

re: clean build


.PHONY: all web configure build clean re
