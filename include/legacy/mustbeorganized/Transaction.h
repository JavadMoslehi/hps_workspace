#ifndef _TRANSACTION_H
#define _TRANSACTION_H

#include <mustbeorganized/Debug.h>
#include "ElderDateTime.h"
#include "MagneticCard.h"
#include "security/DES.h"
#include "security/Security.h"
#include "utils/strutils.h"


typedef enum {
    TRANSACTION_TYPE_BEGIN,  ///< start sentinel
	TRANSACTION_TYPE_INQUIERY_BALANCE,
    TRANSACTION_TYPE_FINANCIAL_PURCHASE,
    TRANSACTION_TYPE_INQUIERY_BILL,
    TRANSACTION_TYPE_FINANCIAL_BILL,
    TRANSACTION_TYPE_FINANCIAL_CHARGE_PIN,
    TRANSACTION_TYPE_VERIFY,
    TRANSACTION_TYPE_REVERSEAL,
    TRANSACTION_TYPE_REVERSEAL_CHARGE,
    TRANSACTION_TYPE_MANAGEMENT,
    TRANSACTION_TYPE_VERIFY_CHARGE,
    TRANSACTION_TYPE_FINANCIAL_CHARGE_DIRECT,
	TRANSACTION_TYPE_GET_TERMINAL_INFORMATION,
    TRANSACTION_TYPE_END,  ///< end sentinel
} TransactionType;

typedef struct {
	//==============================================================================================
	char cIsoMsgType;//transactionType
	int messageTypeId;
	int processCode;
	//==============================================================================================	
	char merchantId[15 + 1];
	char terminalId[8 + 1];
	//==============================================================================================
	char amount[12 + 1];
	char balance[12 + 1];
	//==============================================================================================
	unsigned long creditBalance;
	unsigned long creditCeilSale;
	//==============================================================================================
	int traceNumber;	
	char referenceNumber[12 + 1];
	//==============================================================================================
	DateTime gregorianDateTime;
	DateTime solarDateTime;
	//==============================================================================================	
	struct {
		uint8_t _4LastDigitsOfCardNumber[4 + 1];
		uint8_t randomNumber[8 + 1];
		uint8_t applicationLable[16 + 1];
		uint8_t applicationId[30 + 1];
		uint8_t applicationCryptogram[30 + 1];
		bool pinRequirement;
	} kahroba;
	//==============================================================================================
	char track2[40 +1];
	char encryptedPin1[16 + 1];
	//==============================================================================================
	int actionCode;
	int communicationError;
	//==============================================================================================
	// Operator OperatorType;
	// ServiceType ServiceType;
	// PrintType nPrintType;


	//CharityType charityType;
	bool bSecondaryPrint;
	char szPeymentCount[3];
	//==============================================================================================

	//==============================================================================================
	char chargeCode[16 + 1];
	char serialCode[19 + 1];
	//==============================================================================================
	char saleId[19 + 1];
	//==============================================================================================
	char billId[18 + 1];
	char payId[18 + 1];
	//==============================================================================================
	char szAutIdRes[6 + 1];
	bool bIsReversal;
	//================================================================================================
	char FactorNo[7 + 1];
	char CustomerId[8 + 1];
	char UserId[8 + 1];
	char reserved[14 + 1];
	short nShift;
	//================================================================================================
	// MultiMerchant
	char field46[128];
	//================================================================================================
	char field07[20];
	char field48[1024];
	 char field55[1024];
	char field56[255 + 1];
	char field63[1024];
	//================================================================================================
	bool testStatus;
	int piccStatus;
	char posId[12 + 1];
 } Transaction;

Transaction* transaction_getSample(Transaction* thisTransaction);
Transaction*const transaction_getTerminalInformation(Transaction*const thisTransaction);







#endif
