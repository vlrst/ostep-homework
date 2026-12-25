#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// fork() creates an exact copy of the calling process

int main(int argc, char* argv[]) {
	
	printf("hello (pid:%d)\n", (int)getpid());

	int rc = fork();

	// failure
	if (rc < 0) {
		fprintf(stderr, "fork failed\n");
		exit(1);
	} 
	// child (new process)
	else if (rc == 0) {
		printf("child (pid:%d)\n", (int)getpid());
	}
	// parent goes down main path 
	else {
		printf("parent of %d (pid:%d)\n", rc, (int)getpid());
	} 

	return 0;	

}
