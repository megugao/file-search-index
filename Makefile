build: search_index

search_index: search_index.c
	gcc -Wall -Wextra search_index.c -o search_index

clean:
	rm -f search_index
