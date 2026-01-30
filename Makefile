all:
	gcc shell.c jobs.c -o myshell

clean:
	rm -f myshell
