
#pragma  once

#include "test_framework.h"


#include "../include/dataserializationformat/binary/tlv/bertlv/Tlv.h"
#include "mustbeorganized/DataType.h"
#include "mustbeorganized/DataStructure.h"
#include "mustbeorganized/RgbColor.h"
#include "mustbeorganized/Exception.h"
#include "mustbeorganized/IntLibTest.h"
#include "mustbeorganized/PercentTest.h"


#include "mustbeorganized/DeviderTest.h"
#include "mustbeorganized/BitParserTest.h"
#include "../tests/tests.h"


#include "mustbeorganized/libTimeTest.h"


#include "dataserializationformat/binary/tlv/simpletlv/SimpleTlvTest.h"
#include "mustbeorganized/TagCurrencyTypeAmount.h"
#include "mustbeorganized/Encoding.h"
#include <complex.h>
#include <core/iso8583.h>
#include <mustbeorganized/Debug.h>
#include <Iso8583Message/Iso8583Message.h>
#include <Iso8583Message/Iso8583MessageTest.h>
#include <mustbeorganized/libBitwise.h>
#include <mustbeorganized/libBitwiseTest.h>
#include "dataserializationformat/text/json/jsonsimple/JsonSimpleTest.h"
#include "dataserializationformat/text/json/jsonadvanced/JsonAdvancedTest.h"




#include "apdu/CommandApdu.h"
#include "apdu/ResponseApdu.h"
#include "mustbeorganized/bigint_test.h"
#include "dataserializationformat/text/json/cjson/cJSON.h"
#include "dataserializationformat/text/json/cjson/cJSON_test.h"
#include "dataserializationformat/text/json/cjson/cJSON_Utils.h"
#include "security/Aes.h"
#include "security/DesTest.h"
#include "security/Security.h"
#include "security/TripleDes.h"
#include "security/TripleDesTest.h"
#include "c_core/types/bool.h"
#include "utils/byte.h"
#include "utils/closure.h"

#include "mustbeorganized/libIntArray.h"
#include "utils/mem.h"
#include "mustbeorganized/Operator.h"
#include "mustbeorganized/platform.h"
#include "utils/strutils.h"


#include "utils/bytearray.h"
#include "utils/uint8array.h"
#include "utils/uint8array.h"
#include "utils.h"
#include "test_framework.h"

#include "c_core/byte_buffer/byte_buffer.h"
#include "c_core/strlib/strlib.h"

int STRNCMP(const char* s1, const char* s2, size_t n);
int string_compareNCharacter(const char* s1, const char* s2, register unsigned long long n);
int strncmp2(const char* s1, const char* s2, register unsigned long long n);


const char* const bulkCommidity_getBarcodeByManualCode(const char* const inputManualCode);

