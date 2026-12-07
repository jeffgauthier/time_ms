all: time_ms

time_ms:
	gcc -o time_ms src/time_ms.c
	chmod u+x time_ms

clean:
	rm time_ms
