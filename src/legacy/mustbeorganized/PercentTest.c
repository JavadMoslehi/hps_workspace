#include <mustbeorganized/PercentTest.h>
#include <stdio.h>

void demo_percent_toValue() {
	double percent;
	fprintf(stdout, "----------------------\n");
	percent = 90;
	fprintf(stdout, "percent: %lf%% of unsigned char value is %hhu\n", percent, percent_convertPercentToUnsignedCharValue(percent));
	fprintf(stdout, "percent: %lf%% of unsigned short value is %hu\n", percent, percent_convertPercentToUnsignedShortValue(percent));
	fprintf(stdout, "percent: %lf%% of unsigned int value is %u\n", percent, percent_convertPercentToUnsignedIntValue(percent));
	fprintf(stdout, "percent: %lf%% of unsigned long value is %lu\n", percent, percent_convertPercentToUnsignedLongValue(percent));
	fprintf(stdout, "percent: %lf%% of unsigned long long value is %llu\n", percent, percent_convertPercentToUnsignedLongLongValue(percent));
	fprintf(stdout, "----------------------\n");
	percent = 10;
	fprintf(stdout, "percent: %lf%% of unsigned char value is %hhu\n", percent, percent_convertPercentToUnsignedCharValue(percent));
	fprintf(stdout, "percent: %lf%% of unsigned short value is %hu\n", percent, percent_convertPercentToUnsignedShortValue(percent));
	fprintf(stdout, "percent: %lf%% of unsigned int value is %u\n", percent, percent_convertPercentToUnsignedIntValue(percent));
	fprintf(stdout, "percent: %lf%% of unsigned long value is %lu\n", percent, percent_convertPercentToUnsignedLongValue(percent));
	fprintf(stdout, "----------------------\n");
	percent = 0.000005;
	fprintf(stdout, "percent: %lf%% of unsigned char value is %hhu\n", percent, percent_convertPercentToUnsignedCharValue(percent));
	fprintf(stdout, "percent: %lf%% of unsigned short value is %hu\n", percent, percent_convertPercentToUnsignedShortValue(percent));
	fprintf(stdout, "percent: %lf%% of unsigned int value is %u\n", percent, percent_convertPercentToUnsignedIntValue(percent));
	fprintf(stdout, "percent: %lf%% of unsigned long value is %lu\n", percent, percent_convertPercentToUnsignedLongValue(percent));
	fprintf(stdout, "percent: %lf%% of unsigned long long value is %llu\n", percent, percent_convertPercentToUnsignedLongLongValue(percent));
	fprintf(stdout, "----------------------\n");
	percent = 0.000001;
	fprintf(stdout, "percent: %lf%% of unsigned char value is %hhu\n", percent, percent_convertPercentToUnsignedCharValue(percent));
	fprintf(stdout, "percent: %lf%% of unsigned short value is %hu\n", percent, percent_convertPercentToUnsignedShortValue(percent));
	fprintf(stdout, "percent: %lf%% of unsigned int value is %u\n", percent, percent_convertPercentToUnsignedIntValue(percent));
	fprintf(stdout, "percent: %lf%% of unsigned long value is %lu\n", percent, percent_convertPercentToUnsignedLongValue(percent));
	fprintf(stdout, "percent: %lf%% of unsigned long long value is %llu\n", percent, percent_convertPercentToUnsignedLongLongValue(percent));
}
void demo_percent_convertPercentToUnsignedCharValue() {
	double percent;
	for (percent = 0.1; percent <= 100; percent = percent + 0.1) {
		fprintf(stdout, "percent: %lf%% of unsigned char value is %hhu\n", percent, percent_convertPercentToUnsignedCharValue(percent));
	}
}
void demo_percent_convertPercentToUnsignedShortValue() {
	double percent;
	for (percent = 0.0001; percent <= 100; percent = percent + 0.0001) {
		fprintf(stdout, "percent: %lf%% of unsigned short value is %hu\n", percent, percent_convertPercentToUnsignedShortValue(percent));
	}
}
void demo_percent_convertPercentToUnsignedIntValue() {
	double percent;
	for (percent = 0.000001; percent <= 100; percent = percent + 0.000001) {
		fprintf(stdout, "percent: %lf%% of unsigned int value is %u\n", percent, percent_convertPercentToUnsignedIntValue(percent));
	}
}
void demo_percent_convertPercentToUnsignedLongValue() {
	double percent;
	for (percent = 0.000001; percent <= 100; percent = percent + 0.000001) {
		fprintf(stdout, "percent: %lf%% of unsigned long value is %lu\n", percent, percent_convertPercentToUnsignedLongValue(percent));
	}
}
void demo_percent_convertPercentToUnsignedLongLongValue() {
	double percent;
	for (percent = 0.000001; percent <= 100; percent = percent + 0.000001) {
		fprintf(stdout, "percent: %lf%% of unsigned long long value is %llu\n", percent, percent_convertPercentToUnsignedLongLongValue(percent));
		//4294967295
		//3411211198
	}
}
