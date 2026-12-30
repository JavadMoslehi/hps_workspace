#ifndef PERCENT_H
#define PERCENT_H


#include <limits.h>
#include <float.h>

unsigned char percent_convertPercentToUnsignedCharValue(double inputPercent);
unsigned short percent_convertPercentToUnsignedShortValue(double inputPercent);
unsigned int percent_convertPercentToUnsignedIntValue(double inputPercent);
unsigned long percent_convertPercentToUnsignedLongValue(double inputPercent);
unsigned long long percent_convertPercentToUnsignedLongLongValue(double inputPercent);

#endif
