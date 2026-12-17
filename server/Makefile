all: build

configure:
	@cmake -S . -B build

build: configure
	@cmake --build build --parallel

clean:
	@rm -dfr build

re: clean build

test: build
	@python3 tests/test_server_integration.py


.PHONY: all configure build clean re test
