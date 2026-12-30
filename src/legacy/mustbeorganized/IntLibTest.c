#include <mustbeorganized/IntLibTest.h>



void demo_unsignedInt_toString() {
	{
		char string[50] = { 0 };
		unsigned int number = 12345;
		unsignedInt_toString(string, number);
		fprintf(stdout, "string: %s\n", string);
	}
}

void demo_signedInt_toString() {
	{
		char string[50] = { 0 };
		signed int number = -45689;
		signedInt_toString(string, number);
		fprintf(stdout, "string: %s\n", string);
	}
}



