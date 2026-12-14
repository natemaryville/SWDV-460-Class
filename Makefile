CC = gcc
CFLAGS = -Wall $(shell xml2-config --cflags)
LDLIBS = $(shell xml2-config --libs)

titles: titles.c
	$(CC) $(CFLAGS) -o titles titles.c $(LDLIBS)

test: titles
	bash test.sh

clean:
	rm -f titles
