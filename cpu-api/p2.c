#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>


/* 
 * the child is not an EXACT copy because it has its own address space, registers, PC (program counter), etc.
 * therefore, the value that to the caller of fork() is different 
 * wait() / waitpid() system call makes the parent wait for child process to finish
 * deterministic - given the same exact initial state and inputs in which the processor always executes the same insturctions and produces thes same exact output.
 * adding wait() makes the program deterministic because wait() forces a strict executuation order and prevents CPU scheduler from running processes in a random sequence 
 */

int main(int argc, char* argv[]) {
	printf("hello (pid:%d)\n", (int)getpid());

	int rc = fork();

	// failure 
	if (rc < 0) {
		fprintf(stderr, "fork failed\n");
		exit(1);
	}
	// child process
	else if (rc == 0) {
		printf("chidl (pid:%d)\n", (int)getpid());
	}
	// parent goes down the path 
	else {
		int rc_wait = wait(NULL);
		printf("parent of %d (rc_wait: %d) (pid: %d)\n", rc, rc_wait, (int)getpid());
	} 
	return 0;
} 
