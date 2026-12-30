#include <mustbeorganized/IntLib.h>
char* const unsignedInt_toString(char* const outputString, unsigned int input) {
	if (input == 0) {
		*(outputString + 0) = '0';
		*(outputString + 1) = '\0';
	}
	else {
		unsigned int i = 0;
		while (input != 0) {
			*(outputString + i) = (input % 10) + '0';
			input /= 10;
			i++;
		}
		i++;
		*(outputString + i) = '\0';
		//----reverse string----------------
		unsigned long long forwardingIndex = 0;
		unsigned long long backwardingIndex = (i - 1) - sizeof((char)'\0');
		while (forwardingIndex < backwardingIndex) {
			//-----------swap character----------------
			char temp = *(outputString + backwardingIndex);
			*(outputString + backwardingIndex) = *(outputString + forwardingIndex);
			*(outputString + forwardingIndex) = temp;
			//-----------swap character----------------
			forwardingIndex++;
			backwardingIndex--;
		}
		//----reverse string----------------


	}
	return outputString;
}
char* const signedInt_toString(char* const outputString, signed int input) {
	if (input >= 0) {
		unsignedInt_toString(outputString, input);
	}
	else {
		signed int i = 0;

		unsigned char isNeg = input < 0;

		unsigned int n1 = isNeg ? -input : input;

		while (n1 != 0) {
			*(outputString + i) = (n1 % 10) + '0';
			n1 = n1 / 10;
			i++;
		}

		if (isNeg) {
			*(outputString + i) = '-';
			i++;
		}
		i++;
		*(outputString + i) = '\0';
		//----reverse string----------------
		signed int forwardingIndex = 0;
		signed int backwardingIndex = (i - 1) - sizeof((char)'\0');
		while (forwardingIndex < backwardingIndex) {
			//-----------swap character----------------
			char temp = *(outputString + backwardingIndex);
			*(outputString + backwardingIndex) = *(outputString + forwardingIndex);
			*(outputString + forwardingIndex) = temp;
			//-----------swap character----------------
			forwardingIndex++;
			backwardingIndex--;
		}
		//----reverse string----------------
	}
	return outputString;
}
