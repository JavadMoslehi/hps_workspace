#include <mustbeorganized/Exception.h>

void exception_sendExceptionMessage(FILE* fileStream, char* message) {																			\
	/*fprintf(fileStream, "Error description: %s\n", strerror(errno));*/
	perror(message);
    exit(EXIT_FAILURE);
}

