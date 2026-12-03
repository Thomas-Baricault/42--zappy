ENV = $(shell pwd)/.env

define github_install
	set -e; \
	cd .tmp; \
	git clone https://github.com/$(1)/$(2).git; \
	cd $(2); \
	cmake -S . -B build -DCMAKE_INSTALL_PREFIX="$(ENV)"; \
	cmake --build build --parallel; \
	cmake --install build; \
	cd ../..
endef

all: server client gfx

me: client clean
	clear
	cd bin/ && $$SHELL

server:
	make -C server all ENV=../.env

client:
	make -C client all ENV=../.env

gfx:
	make -C gfx all ENV=../.env

clean:
	@make -C server clean
	@make -C client clean
	@make -C gfx clean

fclean: clean
	@rm -dfr bin

re: fclean all

$(ENV):
	mkdir -p "$(ENV)"

install: $(ENV)
	mkdir -p .tmp
	$(call github_install,nemtrif,utfcpp)
	$(call github_install,Thomas-Baricault,str)
	$(call github_install,Thomas-Baricault,uniconvert)
	$(call github_install,Thomas-Baricault,cli)
	$(call github_install,Thomas-Baricault,sockets)
	$(call github_install,Thomas-Baricault,math)
	rm -dfr .tmp

format:
	@python3 tools/format_cpp.py format

format-check:
	@python3 tools/format_cpp.py check

.PHONY: all server client gfx clean fclean re install format format-check
