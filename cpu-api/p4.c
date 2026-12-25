#include <_stdio.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/_types/_s_ifmt.h>
#include <sys/fcntl.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>

int main(int argc, char* argv[]) {
	int rc = fork();
	if (rc < 0) {
		fprintf(stderr, "fork failed\n"); 
		exit(1);
	} 
	else if (rc == 0) {
		// child: redirect stdout to a file 
		close(STDOUT_FILENO);
		open("./p4.output", O_CREAT|O_WRONLY|O_TRUNC,S_IRWXU);
		// exec "wc"
		char* myargs[3];
		myargs[0] = strdup("wc");
		myargs[1] = strdup("p4.c");
		myargs[2] = NULL;
		execvp(myargs[0], myargs);
	}
	else {
		int rc_wait = wait(NULL);
	}
	return 0;
}
