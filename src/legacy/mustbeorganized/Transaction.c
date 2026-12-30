#include <mustbeorganized/Transaction.h>

Transaction* transaction_getSample(Transaction* thisTransaction) {
    memset(thisTransaction, 0, sizeof(Transaction));

    strcpy(thisTransaction->track2, "5859831180581323=04125010000073210");
    strcpy(thisTransaction->merchantId, "030000000401719");
    strcpy(thisTransaction->terminalId, "03427548");
    thisTransaction->cIsoMsgType = 2;  // isoSale;
    memset(thisTransaction->encryptedPin1, 0, sizeof(thisTransaction->encryptedPin1));
    strcpy(thisTransaction->encryptedPin1, "0256");
    debug_sendToFileStream(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "thisTransaction->encryptedPin1: %s\n", thisTransaction->encryptedPin1);
    security_getPinBlock(thisTransaction->encryptedPin1, sizeof(thisTransaction->encryptedPin1), thisTransaction->track2, sizeof(thisTransaction->track2), '=', "0123456789ABCDEFFEDCBA9876543210");
    debug_sendToFileStream(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "thisTransaction->encryptedPin1: %s\n", thisTransaction->encryptedPin1);
    // D63C60DD8B5BED28
    strcpy(thisTransaction->amount, "000000002000");
    thisTransaction->traceNumber = 43;
    // transaction->solarDateTime: 1402/10/10-17:19:04
    // transaction->gregorianDateTime: 2023/12/31-17:19:04
    dateTime_dateTime(&thisTransaction->gregorianDateTime, 2023, 12, 31, 17, 19, 04, 3);
    dateTime_convertDateFromGregorianToPersian(&thisTransaction->solarDateTime, &thisTransaction->gregorianDateTime);
    return thisTransaction;
}

Transaction* const transaction_getTerminalInformation(Transaction* const thisTransaction) {
    //terminalConfig_security_key_setTestMaster
    memset(thisTransaction, 0, sizeof(Transaction));
    thisTransaction->cIsoMsgType = TRANSACTION_TYPE_GET_TERMINAL_INFORMATION;
    // thisTransaction->messageTypeId = 0x0800;
    // thisTransaction->processCode = 990000;
    thisTransaction->traceNumber = 1;
    dateTime_dateTime(&thisTransaction->gregorianDateTime, 2024, 02, 03, 10, 19, 04, 0);
    
    dateTime_convertDateFromGregorianToPersian(&thisTransaction->solarDateTime, &thisTransaction->gregorianDateTime);    
    uint8_t dateTimeString[14 + 1] = {0};    
    memset(dateTimeString, 0, sizeof(dateTimeString));
    dateTime_toStringInFormatYyyyMmDdHhMmSs(&thisTransaction->gregorianDateTime, dateTimeString, sizeof(dateTimeString));
    debug_sendToFileStream(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "dateTimeString: %s\n", dateTimeString);    
    memset(dateTimeString, 0, sizeof(dateTimeString));
    dateTime_toStringInFormatYyyyMmDdHhMmSs(&thisTransaction->solarDateTime, dateTimeString, sizeof(dateTimeString));
    debug_sendToFileStream(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "dateTimeString: %s\n", dateTimeString);
    return thisTransaction;
}