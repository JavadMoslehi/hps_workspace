#ifndef _EXCEPTION_H
#define _EXCEPTION_H

#include <stdio.h>
#include <stdlib.h>

void exception_sendExceptionMessage(FILE* fileStream, char* message);


#define exception_throwException(fileStream, message) {																	\
	char temporary[1000] = {0};																							\
																														\
	memset(temporary, 0, sizeof(temporary));																			\
	sprintf(temporary, "Location: (File:%s)(Function: %s)(Line: %d)\n", __FILE__, __func__, __LINE__);					\
	if (fileStream == NULL)	{																							\
		fprintf(stderr, temporary);																						\
	} else {																											\
		fprintf(fileStream, temporary);																					\
	}																													\
																														\
	memset(temporary, 0, sizeof(temporary));																			\
	sprintf(temporary, "DateTime: (Date: %s)(Time: %s)\n", __DATE__, __TIME__);											\
	if (fileStream == NULL)	{																							\
		fprintf(stderr, temporary);																						\
	} else {																											\
		fprintf(fileStream, temporary);																					\
	}																													\
	if (fileStream == NULL)	{																							\
		exception_sendExceptionMessage(stderr, message);																\
	} else {																											\
		exception_sendExceptionMessage(fileStream, message);															\
	}																													\
}







#endif