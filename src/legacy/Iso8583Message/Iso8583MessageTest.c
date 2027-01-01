#include <Iso8583Message/Iso8583MessageTest.h>
#include <mustbeorganized/libIntArray.h>
void iso8583Message_pack_test1() {
	Transaction transaction = { 0 };
	transaction_getSample(&transaction);

	uint8_t sendingBuffer[ISO_8583_MAXIMUM_BUFFER_LENGTH] = { 0 };

	Iso8583Message iso8583Message = { 0 };
	iso8583Message_iso8583Message(&iso8583Message, sendingBuffer + 2, sizeof(sendingBuffer) - 2);

	int ret1 = iso8583Message_pack(&iso8583Message, &transaction);
	debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__),
	__LINE__, NULL, (int8_t *)("ret1 is %s"), (ret1 >= 0) ? "correct" : "not correct");
	sendingBuffer[0] = ((uint8_t*) &iso8583Message.__byte__array__length__)[1];
	sendingBuffer[1] = ((uint8_t*) &iso8583Message.__byte__array__length__)[0];
	int len1 = iso8583Message.__byte__array__length__ + 2;
	debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__),
	__LINE__, NULL, (int8_t *)("len1 is %d"), len1);
	debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__),
	__LINE__, NULL, (int8_t *)("len1 is %d"), ret1);
	debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__),
	__LINE__, NULL, (int8_t *)("iso8583Message.__byte__array__length__ is %d"), iso8583Message.__byte__array__length__);
	debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__),
	__LINE__, NULL, (int8_t *)("iso8583Message.__byte__array__length__ is %d"), iso8583Message.__byte__array__length__);
	// for (size_t i = 0; i < len; i++)        {
	//     fprintf(stdout, "%02x", *(sendingBuffer + i));
	// }
	// fprintf(stdout, "\n");
}

void iso8583Message_packTransactionToUint8Array_test() {
	Transaction transaction;
	transaction_getTerminalInformation(&transaction);
	uint8_t sendingBuffer[ISO_8583_MAXIMUM_BUFFER_LENGTH] = { 0 };
	uint16_t sendingBufferLength = iso8583Message_packTransactionToUint8Array(&transaction, sendingBuffer, ARRAY_LENGTH(sendingBuffer));
//	////unsignedCharArray_writeAsHexadecimal(stdout, sendingBuffer, sendingBufferLength);
}
void iso8583Message_unpackUint8ArrayToTransaction_test() {
	Transaction transaction;
	uint8_t inputRecievingByteArray[] = { 0x00, 0x87, 0x60, 0x01, 0x29, 0x01, 0x29, 0x08, 0x10, 0x20, 0x38, 0x05, 0x80, 0x0A, 0x01, 0x00, 0x04, 0x99, 0x00, 0x00, 0x00, 0x00, 0x01, 0x17, 0x36, 0x22, 0x02, 0x03, 0x00, 0x21, 0x01, 0x29, 0x00, 0x32, 0x30, 0x35, 0x38, 0x38, 0x36, 0x32, 0x33, 0x30, 0x34, 0x39, 0x34, 0x33, 0x30, 0x00, 0x69, 0x34, 0x30, 0x30, 0x32, 0x30, 0x32, 0x30, 0x31, 0x30, 0x32, 0x30, 0x30, 0x34, 0x33, 0x30, 0x39, 0x54, 0x50, 0x35, 0x30, 0x31, 0x2E, 0x30, 0x2E, 0x30, 0x36, 0x44, 0x30, 0x31, 0x30, 0x33, 0x35, 0x30, 0x45, 0x31, 0x39, 0x32, 0x2E, 0x31, 0x36, 0x38, 0x2E, 0x34, 0x33, 0x2E, 0x31, 0x35, 0x37, 0x34, 0x34, 0x30, 0x43, 0x54, 0x50, 0x35, 0x30, 0x20, 0x54, 0x49, 0x59, 0x41, 0x4E, 0x59, 0x55, 0x36, 0x43, 0x30, 0x31, 0x30, 0x00, 0x17, 0x31, 0x34, 0x39, 0x39, 0x35, 0x30, 0x4E, 0x35, 0x30, 0x30, 0x30, 0x37, 0x41, 0x35, 0x32, 0x37, 0x31, };
//	////unsignedCharArray_writeAsHexadecimal(stdout, inputRecievingByteArray, ARRAY_LENGTH(inputRecievingByteArray));
	int32_t result = iso8583Message_unpackUint8ArrayToTransaction(inputRecievingByteArray, ARRAY_LENGTH(inputRecievingByteArray), &transaction);
	fprintf(stdout, "result: %d\n", result);
}
void iso8583Message_packAndUnpack_test1() {
	Transaction transaction = { 0 };
	transaction_getSample(&transaction);

	uint8_t sendingBuffer[ISO_8583_MAXIMUM_BUFFER_LENGTH] = { 0 };
	uint16_t sendingBufferLength;

	Iso8583Message iso8583Message = { 0 };
	iso8583Message_iso8583Message(&iso8583Message, sendingBuffer + 2, sizeof(sendingBuffer) - 2);
	int ret1 = iso8583Message_pack(&iso8583Message, &transaction);
	debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__),
	__LINE__, NULL, (int8_t *)("ret1 is %s"), (ret1 >= 0) ? "correct" : "not correct");
	iso8583Message_packLengthIntoSendingBuffer(&iso8583Message, sendingBuffer, sizeof(sendingBuffer));
	// sendingBuffer[0] = ((uint8_t*)&iso8583Message.__byte__array__length__)[1];
	// sendingBuffer[1] = ((uint8_t*)&iso8583Message.__byte__array__length__)[0];
	sendingBufferLength = iso8583Message.__byte__array__length__ + 2;
	debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__),
	__LINE__, NULL, (int8_t *)("sendingBufferLength is %d"), sendingBufferLength);
	debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__),
	__LINE__, NULL, (int8_t *)("ret1 is %d"), ret1);
	debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__),
	__LINE__, NULL, (int8_t *)("iso8583Message.__byte__array__length__ is %d"), iso8583Message.__byte__array__length__);
	debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__),
	__LINE__, NULL, (int8_t *)("iso8583Message.__byte__array__total__length__ is %d"), iso8583Message.__byte__array__total__length__);

	uint8_t recievingBuffer[ISO_8583_MAXIMUM_BUFFER_LENGTH] = { 0x00, 0x89, 0x60, 0x00, 0x01, 0x01, 0x0C, 0x02, 0x10, 0x30, 0x38, 0x01, 0x00, 0x0E, 0x80, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x43, 0x17, 0x19, 0x17, 0x12, 0x31, 0x01, 0x00, 0x32, 0x37, 0x35, 0x34, 0x38, 0x33, 0x36, 0x34, 0x31, 0x38, 0x38, 0x32, 0x30, 0x30, 0x30, 0x30, 0x34, 0x33, 0x30, 0x30, 0x30, 0x33, 0x34, 0x32, 0x37, 0x35, 0x34, 0x38, 0x00, 0x73, 0x00, 0x71, 0x39, 0x39, 0x00, 0x21, 0x4B, 0x48, 0x31, 0x34, 0x32, 0x30, 0x32, 0x33, 0x31, 0x32, 0x33, 0x31, 0x2C, 0x31, 0x37, 0x3A, 0x31, 0x39, 0x3A, 0x31, 0x37, 0x00, 0x44, 0x4B, 0x48, 0x32, 0x36, 0x30, 0x30, 0x30, 0x31, 0x33, 0x36, 0x34, 0x43, 0x30, 0x30, 0x30, 0x30, 0x30, 0x35, 0x39, 0x34, 0x39, 0x39, 0x34, 0x39, 0x30, 0x30, 0x30, 0x32, 0x33, 0x36, 0x34, 0x43, 0x30, 0x30, 0x30, 0x30, 0x30, 0x35, 0x39, 0x34, 0x39, 0x39, 0x34, 0x39 };
	uint16_t recievingBufferLength;

	// ((uint8_t*)&recievingBufferLength)[1] = recievingBuffer[0];
	// ((uint8_t*)&recievingBufferLength)[0] = recievingBuffer[1];
	debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__),
	__LINE__, NULL, (int8_t *)("recievingBufferLength: %04X"), recievingBufferLength);
	// ((uint8_t*)&iso8583Message.__byte__array__length__)[1] = recievingBuffer[0];
	// ((uint8_t*)&iso8583Message.__byte__array__length__)[0] = recievingBuffer[1];

	iso8583Message_unpackLengthFromRecievingBuffer(&iso8583Message, recievingBuffer, sizeof(recievingBuffer));
	int len2 = iso8583Message.__byte__array__length__ + 2;
	debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__),
	__LINE__, NULL, (int8_t *)("iso8583Message.__byte__array__length__: %04X"), iso8583Message.__byte__array__length__);
	debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__),
	__LINE__, NULL, (int8_t *)("iso8583Message.__byte__array__total__length__: %04X"), iso8583Message.__byte__array__total__length__);

	memcpy(iso8583Message.__byte__array__, (recievingBuffer + 2), iso8583Message.__byte__array__length__);
	int ret2 = iso8583Message_unpack(iso8583Message.__byte__array__, iso8583Message.__byte__array__length__, &transaction);
	debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__),
	__LINE__, NULL, (int8_t *)("ret2 is %s"), (ret2 >= 0) ? "correct" : "not correct");
}

void iso8583Message_packTransactionToUint8Array_and_unpackUint8ArrayToTransaction_test() {
	Transaction transaction;
	transaction_getTerminalInformation(&transaction);
	{
		uint8_t outputSendingByteArray[ISO_8583_MAXIMUM_BUFFER_LENGTH] = { 0 };
		uint16_t outputSendingByteArrayLength = iso8583Message_packTransactionToUint8Array(&transaction, outputSendingByteArray, ARRAY_LENGTH(outputSendingByteArray));
		////unsignedCharArray_writeAsHexadecimal(stdout, outputSendingByteArray, outputSendingByteArrayLength);
	}
	{
		uint8_t inputRecievingByteArray[] = { 0x00, 0x87, 0x60, 0x01, 0x29, 0x01, 0x29, 0x08, 0x10, 0x20, 0x38, 0x05, 0x80, 0x0A, 0x01, 0x00, 0x04, 0x99, 0x00, 0x00, 0x00, 0x00, 0x01, 0x17, 0x36, 0x22, 0x02, 0x03, 0x00, 0x21, 0x01, 0x29, 0x00, 0x32, 0x30, 0x35, 0x38, 0x38, 0x36, 0x32, 0x33, 0x30, 0x34, 0x39, 0x34, 0x33, 0x30, 0x00, 0x69, 0x34, 0x30, 0x30, 0x32, 0x30, 0x32, 0x30, 0x31, 0x30, 0x32, 0x30, 0x30, 0x34, 0x33, 0x30, 0x39, 0x54, 0x50, 0x35, 0x30, 0x31, 0x2E, 0x30, 0x2E, 0x30, 0x36, 0x44, 0x30, 0x31, 0x30, 0x33, 0x35, 0x30, 0x45, 0x31, 0x39, 0x32, 0x2E, 0x31, 0x36, 0x38, 0x2E, 0x34, 0x33, 0x2E, 0x31, 0x35, 0x37, 0x34, 0x34, 0x30, 0x43, 0x54, 0x50, 0x35, 0x30, 0x20, 0x54, 0x49, 0x59, 0x41, 0x4E, 0x59, 0x55, 0x36, 0x43, 0x30, 0x31, 0x30, 0x00, 0x17, 0x31, 0x34, 0x39, 0x39, 0x35, 0x30, 0x4E, 0x35, 0x30, 0x30, 0x30, 0x37, 0x41, 0x35, 0x32, 0x37, 0x31, };
		////unsignedCharArray_writeAsHexadecimal(stdout, inputRecievingByteArray, ARRAY_LENGTH(inputRecievingByteArray));

		int32_t result = iso8583Message_unpackUint8ArrayToTransaction(inputRecievingByteArray, ARRAY_LENGTH(inputRecievingByteArray), &transaction);
		fprintf(stdout, "result: %d\n", result);
	}
	fprintf(stdout, "resCode: %d\n", transaction.actionCode);

}
void iso8583Message_calculateMac_demo() {
	fprintf(stdout, "================================================\n");
	{
		uint8_t *macKeyHexString = (uint8_t *)"1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C";
		uint8_t macKeyByteArray[16] = { 0 };
		size_t macKeyByteArrayLength = string_convert_hexstring_to_uint8array(macKeyByteArray, ARRAY_LENGTH(macKeyByteArray), macKeyHexString);
//		uint8Array_writeAsHexadecimal(stdout,(uint8_t *) "macKeyByteArray: ",macKeyByteArray, macKeyByteArrayLength);

		uint8_t* iso8583MessageHexString = (uint8_t*)"0300302004800000801199999000000000000000002300210033363400924141415C312E31312E323537395C4E353030573430313139395C31313131313131315C3131313131313131313131313131315C616E64726F69645C393365613735616235613365323239355C39336561373561623561336532323935";
		uint8_t iso8583MessageByteArray[1024*20] = { 0 };
		size_t iso8583MessageByteArrayLength = string_convert_hexstring_to_uint8array(iso8583MessageByteArray, ARRAY_LENGTH(iso8583MessageByteArray), iso8583MessageHexString);
//		uint8Array_writeAsHexadecimal(stdout,(uint8_t *) "iso8583MessageByteArray: ",iso8583MessageByteArray, iso8583MessageByteArrayLength);

		uint8_t macDataByteArray[8] = {0};
		calcualteMacData(macDataByteArray, iso8583MessageByteArray,iso8583MessageByteArrayLength,macKeyByteArray);
//		uint8Array_writeAsHexadecimal(stdout,(uint8_t *) "macDataByteArray: ",macDataByteArray, ARRAY_LENGTH(macDataByteArray));
	}
	fprintf(stdout, "================================================\n");
	{
		uint8_t *macKeyHexString = (uint8_t *)"1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C";
		uint8_t macKeyByteArray[16] = { 0 };
		size_t macKeyByteArrayLength = string_convert_hexstring_to_uint8array(macKeyByteArray, ARRAY_LENGTH(macKeyByteArray), macKeyHexString);
//		uint8Array_writeAsHexadecimal(stdout,(uint8_t *) "macKeyByteArray: ",macKeyByteArray, macKeyByteArrayLength);

		uint8_t* iso8583MessageHexString = (uint8_t*)"01006038008020C01009165894631565189974310000000004120653071424375894631565189974D04075061537738600030032303030303030313230303031373337393030303030312FF07FB23DF60431001350323630333030303030303636";
		uint8_t iso8583MessageByteArray[1024*20] = { 0 };
		size_t iso8583MessageByteArrayLength = string_convert_hexstring_to_uint8array(iso8583MessageByteArray, ARRAY_LENGTH(iso8583MessageByteArray), iso8583MessageHexString);
//		uint8Array_writeAsHexadecimal(stdout,(uint8_t *) "iso8583MessageByteArray: ",iso8583MessageByteArray, iso8583MessageByteArrayLength);

		uint8_t macDataByteArray[8] = {0};
		calcualteMacData(macDataByteArray, iso8583MessageByteArray,iso8583MessageByteArrayLength,macKeyByteArray);
//		uint8Array_writeAsHexadecimal(stdout,(uint8_t *) "macDataByteArray: ",macDataByteArray, ARRAY_LENGTH(macDataByteArray));
	}
	fprintf(stdout, "================================================\n");
	{
		uint8_t *macKeyHexString = (uint8_t *)"1E1E1E1E1E1E1E1E2D2D2D2D2D2D2D2D";
		uint8_t macKeyByteArray[16] = { 0 };
		size_t macKeyByteArrayLength = string_convert_hexstring_to_uint8array(macKeyByteArray, ARRAY_LENGTH(macKeyByteArray), macKeyHexString);
//		uint8Array_writeAsHexadecimal(stdout,(uint8_t *) "macKeyByteArray: ",macKeyByteArray, macKeyByteArrayLength);

		uint8_t* iso8583MessageHexString = (uint8_t*)"01006038008020C01009165894631565189974310000000004120653071424375894631565189974D04075061537738600030032303030303030313230303031373337393030303030312FF07FB23DF60431001350323630333030303030303636";
		uint8_t iso8583MessageByteArray[1024*20] = { 0 };
		size_t iso8583MessageByteArrayLength = string_convert_hexstring_to_uint8array(iso8583MessageByteArray, ARRAY_LENGTH(iso8583MessageByteArray), iso8583MessageHexString);
//		uint8Array_writeAsHexadecimal(stdout,(uint8_t *) "iso8583MessageByteArray: ",iso8583MessageByteArray, iso8583MessageByteArrayLength);

		uint8_t macDataByteArray[8] = {0};
		calcualteMacData(macDataByteArray, iso8583MessageByteArray,iso8583MessageByteArrayLength,macKeyByteArray);
//		uint8Array_writeAsHexadecimal(stdout,(uint8_t *) "macDataByteArray: ",macDataByteArray, ARRAY_LENGTH(macDataByteArray));
	}
	fprintf(stdout, "================================================\n");
	{
		uint8_t *macKeyHexString = (uint8_t *)"1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C";
		uint8_t macKeyByteArray[16] = { 0 };
		size_t macKeyByteArrayLength = string_convert_hexstring_to_uint8array(macKeyByteArray, ARRAY_LENGTH(macKeyByteArray), macKeyHexString);
//		uint8Array_writeAsHexadecimal(stdout,(uint8_t *) "macKeyByteArray: ",macKeyByteArray, macKeyByteArrayLength);

		uint8_t* iso8583MessageHexString = (uint8_t*)"0300302004800000801199999000000000000000002600210033363400924141415C312E31312E323538365C4E353030573430313139395C31313131313131315C3131313131313131313131313131315C616E64726F69645C393365613735616235613365323239355C39336561373561623561336532323935";
		uint8_t iso8583MessageByteArray[1024*20] = { 0 };
		size_t iso8583MessageByteArrayLength = string_convert_hexstring_to_uint8array(iso8583MessageByteArray, ARRAY_LENGTH(iso8583MessageByteArray), iso8583MessageHexString);
//		uint8Array_writeAsHexadecimal(stdout,(uint8_t *) "iso8583MessageByteArray: ",iso8583MessageByteArray, iso8583MessageByteArrayLength);

		uint8_t macDataByteArray[8] = {0};
		calcualteMacData(macDataByteArray, iso8583MessageByteArray,iso8583MessageByteArrayLength,macKeyByteArray);
//		uint8Array_writeAsHexadecimal(stdout,(uint8_t *) "macDataByteArray: ",macDataByteArray, ARRAY_LENGTH(macDataByteArray));
	}
	fprintf(stdout, "================================================\n");
}

