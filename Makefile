all: server client gfx

server:
	make -C server all ENV=../.env
	cp server/build/server .

client:
	make -C client all ENV=../.env
	cp client/build/client .

gfx:
	make -C gfx all ENV=../.env
	cp gfx/build/gfx .

clean:
	make -C server clean
	make -C client clean
	make -C gfx clean

fclean: clean
	rm -f server
	rm -f client
	rm -f gfx

re: fclean all


.PHONY: all server client gfx clean fclean re
