all: server client gfx

server:
	@make -C server all

client:
	@make -C client all

gfx:
	@make -C gfx all

clean:
	@make -C server clean
	@make -C client clean
	@make -C gfx clean

fclean: clean
	@rm -dfr bin

re: fclean all

format:
	@python3 tools/format_cpp.py format

format-check:
	@python3 tools/format_cpp.py check

.PHONY: all server client gfx clean fclean re format format-check
