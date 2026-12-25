#include <_stdio.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include  <string.h>
#include <sys/wait.h>


/*
 * p2.c is only for running copies of the same program 
 * exec() is useful for for wanting to run a different program
 * what does exec() do?
 * 		OVERWRITES THE CURRENT PROCESS'S MEMORY WITH A NEW EXECUTABLE 
 * 		takes executable name (ex. wc) and arguements (ex. p3.c) and LOADS code and static data from that executable and overwrites current code segment and current static data
 * 		heap and stack beccome re-initialized 
 * 		OS simply RUNS that program, it does not create a NEW process
 * 			it transforms the current running program (p3) into a different program (wc)
 * 			after exec() in child, it's almost like p3.c was enver ran
 * 			a succesful call to exec() never returns
 *
 * why would we build an interface just for simply creating a new process?
 * 		seperation of fork() and exec() is essential in building a UNIX shell 
 * 			because it lets the shell run code AFTER the call to fork() but BEFORE the call to exec()
 * 				this code can alter environment of the program that is about to be run, which is useful for features that could be built in the future
 */

int main(int argc, char* argv[]) {
	printf("hello (pid:%d)\n", (int)getpid());
	int rc = fork();
	// fork fails 
	if (rc < 0) {
		fprintf(stderr, "fork failed\n");
		exit(1);
	}
	// child process 
	else if (rc == 0) {
		printf("child (pid:%d)\n", (int)getpid());
		char* myargs[3];
		myargs[0] = strdup("wc"); // "wc" program 
		myargs[1] = strdup("p3.c"); // input file 
		myargs[2] = NULL; // end of array 
		execvp(myargs[0], myargs); // word count 
		printf("this should not print out");
	}
	// parent goes down this path 
	else {
		int rc_wait = wait(NULL);
		printf("parent of %d (rc_wait:%d) (pid:%d)\n", rc, rc_wait, (int)getpid());
	} 
	return 0;
} 
