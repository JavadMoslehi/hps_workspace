#ifndef _ISO8583MESSAGETEST_H
#define _ISO8583MESSAGETEST_H

#include <Iso8583Message/Iso8583Message.h>
#include<stdio.h>





void iso8583Message_packTransactionToUint8Array_test();
void iso8583Message_unpackUint8ArrayToTransaction_test();
void iso8583Message_packTransactionToUint8Array_and_unpackUint8ArrayToTransaction_test();
void iso8583Message_calculateMac_demo() ;


#endif
