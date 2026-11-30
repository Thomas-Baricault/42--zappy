ENV	?=	


all: build

configure:
	@cmake -S . -B build -DENV="$(ENV)"

build: configure
	@cmake --build build --parallel

clean:
	@rm -dfr build

re: clean build


.PHONY: all configure build clean re
