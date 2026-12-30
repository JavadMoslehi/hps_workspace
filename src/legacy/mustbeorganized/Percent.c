#include <mustbeorganized/Percent.h>

unsigned char percent_convertPercentToUnsignedCharValue(double inputPercent) {
	if ((double)0 <= inputPercent && inputPercent <= (double)100) {
		unsigned char value = ((inputPercent / 100) * 255) + 1;
		return value;
	}
	return 0;
}
unsigned short percent_convertPercentToUnsignedShortValue(double inputPercent) {
	if ((double)0 <= inputPercent && inputPercent <= (double)100) {
		unsigned short value = ((inputPercent / 100) * 65535)+1;
		return value;
	}
	return 0;
}
unsigned int percent_convertPercentToUnsignedIntValue(double inputPercent) {
	if ((double)0 <= inputPercent && inputPercent <= (double)100) {
		unsigned int value;
		switch (sizeof(unsigned int)) {
		case 2:
			value = ((inputPercent / 100) * 65535) + 1;
			break;
		case 4:
			value = ((inputPercent / 100) * 4294967295) + 1;
			break;
		}
		return value;
	}
	return 0;
}
unsigned long percent_convertPercentToUnsignedLongValue(double inputPercent) {
	if ((double)0 <= inputPercent && inputPercent <= (double)100) {
		unsigned long value;
		switch (sizeof(unsigned long)) {
		case 4:
			value = ((inputPercent / 100) * 4294967295) + 1;
			break;
		case 8:
			value = ((inputPercent / 100) * 18446744073709551615) + 1;
			break;
		}
		return value;
	}
	return 0;
}
unsigned long long percent_convertPercentToUnsignedLongLongValue(double inputPercent) {
	if (0 <= inputPercent && inputPercent <= 100) {
		unsigned long long value;
		switch (sizeof(unsigned long long)) {
		case 4:
			value = ((inputPercent / 100) * 4294967295) + 1;
			break;
		case 8:
			value = ((unsigned long long)(inputPercent / 100) * 18446744073709551615) + 1;
			break;
		}
		return value;
	}
	return 0;
}
