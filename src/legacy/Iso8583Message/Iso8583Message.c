#include <Iso8583Message/Iso8583Message.h>

#define _LEN_TPDU 5
#define _LEN_MSG_TYPE 2
#define _LEN_MSG_BMP 8
#define _LEN_PAN 19
#define _LEN_PRCCDE 3
#define _LEN_AMT 12
#define _LEN_SEQ_NUM 3
#define _LEN_DATETIME 14
#define _LEN_EXP_DATE 4
#define _LEN_ENT_MODE 2
#define _LEN_NII 4
#define _LEN_CONDITION_CODE 1
#define _LEN_TRACK2 37
#define _LEN_RRN 12
#define _LEN_AUTHID_RES 6
#define _LEN_RESCDE 2
#define _LEN_TERMINALID 8
#define _LEN_MERCHANTID 15
#define _LEN_PINBLK 8
#define _LEN_LLLVAR 3
#define _LEN_LLVAR 2
#define _LEN_LVAR 1
#define _LEN_INVNUM 6
#define _LEN_CHARGE 18
#define _LEN_SALEID 30
#define _LEN_BILLID 20
#define _LEN_PMTID 20
#define _LEN_TRN_NAME 11
#define _LEN_KEY 8
#define _LEN_MAC 8
#define _LEN_MACBLK 16
#define _LEN_FIELD7 10
#define _LEN_FIELD56 29
#define _LEN_FIELD44 2
#define _LEN_ans_999 999
//==================================================================================================

// TransactionUniqueData thisSendingTransactionUniqueData;
// TransactionUniqueData thisRecievingTransactionUniqueData;

//==================================================================================================

#ifndef VERIFY
#define VERIFY(CND) ((void)(CND))
#endif

#ifndef CHECK
#define CHECK(CND, LBL) \
    if (!(CND)) goto LBL;
#endif

typedef struct sPmfRecord {
    unsigned char _isoTraTyp;
    char* _isoTrnNme;
    char* _isoPrcCde;
    char* _isoReqMsgId;
    char* _isoResMsgId;
    char* _isoReqFid;
    char* _isoResFid;
} tPmfRecord;

// New Iso
// Iso without RRN
static tPmfRecord dftPmf[] = {
    {isoBalanceInquiry, "\x92\x91\xa8\x9f\x20\xfd\xa2\xf8\x9b\xf8\xf5", "310000", "0100", "0110", "3,11,22,24,25,35,41,42,52", "3,4,11,12,13,24,37,38,39,41"},
    //=================================================================================================================================================================================================================================
    {isoSale, "\xa2\xfe\xa4\xa1", "000000", "0200", "0210", "3,4,11,22,24,25,35,41,42,52,62,63", "3,4,11,12,13,22,24,25,37,38,39,41"},
    //=================================================================================================================================================================================================================================
    {isoBillPaymentInq, "\xad\x93\xec\x20\x96\xa1\x90\xa2\xa4\x95", "190000", "0100", "0110", "3,11,22,24,25,35,41,42,63", "3,4,11,12,13,24,37,38,39,41,63"},
    {isoBillPayment, "\xad\x93\xec\x20\x96\xa1\x90\xa2\xa4\x95", "170000", "0200", "0210", "3,4,11,12,13,22,24,25,35,37,41,42,52,54,62,63", "3,4,11,12,13,22,24,25,37,38,39,41,54"},
    //=================================================================================================================================================================================================================================
    {isoNormalCharge, "\xa6\xa4\x91\xaa", "150000", "0200", "0210", "3,4,11,12,13,22,24,25,35,41,42,48,52,62,63", "3,4,11,12,13,24,37,38,39,41,42,60"},
    //=================================================================================================================================================================================================================================
    {isoVerify, "\xf9\xfe\xa2\xfe\xfe\x91\x97", "000000", "0220", "0230", "3,4,11,12,13,22,24,25,35,37,38,41,42,52,62,63", "3,4,11,12,13,22,24,25,37,38,39,41"},
    //=================================================================================================================================================================================================================================
    {isoReversal, "Reversal", "000000", "0400", "0410", "3,4,11,22,24,25,35,41,42,52,62,63", "3,11,12,13,24,39,41"},
    //=================================================================================================================================================================================================================================
    {isoReversalCharge, "\xa6\xa4\x91\xaa", "150000", "0400", "0410", "3,4,11,12,13,22,24,25,35,41,42,48,52,62,63", "3,4,11,12,13,24,37,38,39,41"},
    //=================================================================================================================================================================================================================================
    {isoManagement, "\x96\xfe\xa4\xfe\xa2\xf5", "999999", "0300", "0310", "3,11,22,24,25,35,41,42,52,60", "3,12,13,61"},
    //=================================================================================================================================================================================================================================
    {isoVerifyCharge, "\xf9\xfe\xa2\xfe\xfe\x91\x97", "000000", "0220", "0230", "3,4,11,12,13,22,24,25,35,37,38,41,42,48,52,62,63", "3,4,11,12,13,22,24,25,37,38,39,41"},
    //=================================================================================================================================================================================================================================
    {isoDirectCharge, "\xf4\xfe\xec\x97\xa8\xf5\x20\xa6\xa4\x91\xaa\x20\xa2\xfe\xa4\xa1", "930000", "0200", "0210", "3,4,11,12,13,22,24,25,35,41,42,48,52,61,62,63", "3,4,11,12,13,24,37,38,39,41,42,60"},
    //=================================================================================================================================================================================================================================
    {isoGetTerminalInformation, "\xf4\xfe\xec\x97\xa8\xf5\x20\xa6\xa4\x91\xaa\x20\xa2\xfe\xa4\xa1", "990000", "0800", "0810", "3,11,12,13,22,24,25,48,62,64", "3,11,12,13,22,24,25,37,39,41,42,48,62"},
};

int m_trn;
char _F63[ISO_8583_MAXIMUM_BUFFER_LENGTH];

//=========================================================================================================================================================================================
static uint8_t* iso8583Message_getAcceptableTransactionType(void* object, size_t objectSize) {
    typedef union {
        Transaction transaction;
    } AcceptableDataType;
    AcceptableDataType acceptableDataType;
    if (objectSize == sizeof(acceptableDataType.transaction)) {
        return (uint8_t *)("Transaction");
    }
    return (uint8_t *)("");
}
//=========================================================================================================================================================================================
/** Fill the reserved memory space by zeroes and reset the current position.
 * \param buf (M) pointer to buffer descriptor
 * \pre
 *    - buf!=0
 * \return N/A
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
 **/
void iso8583Message_reset(Iso8583Message* thisIso8583Message) {
    if (!thisIso8583Message) return;

    memset(thisIso8583Message->__byte__array__, 0, thisIso8583Message->__byte__array__total__length__);
    thisIso8583Message->__byte__array__length__ = 0;
}

/** Initialise the buffer buf of size dim; the memory space pointed to by ptr should be reserved before calling this function.
 * This method should be called before using a buffer.
 * \param buf (O) pointer to buffer descriptor to be initialized
 * \param ptr (I) pointer to a piece of memory reserved for buffer operations
 * \param dim (I) the size of the memory space pointed to by the pointer ptr (buffer dimension)
 * \pre
 *    - buf!=0
 *    - ptr!=0
 *    - dim!=0
 * \return N/A
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
 */

Iso8583Message* iso8583Message_iso8583Message(Iso8583Message* thisIso8583Message, uint8_t inputArray[], uint16_t inputArrayLength) {
    if (!thisIso8583Message) return NULL;
    if (!inputArray) return thisIso8583Message;
    if (inputArrayLength <= 0) return thisIso8583Message;

    thisIso8583Message->__byte__array__ = inputArray;
    thisIso8583Message->__byte__array__length__ = 0;
    thisIso8583Message->__byte__array__total__length__ = inputArrayLength;
    iso8583Message_reset(thisIso8583Message);
    return thisIso8583Message;
}

/** Return buffer dimension,i.e. the maximum number of bytes reserved in buffer memory space.
 * This value is defined during buffer initialisation.
 * \param buf (I) pointer to buffer descriptor
 * \pre
 *    - buf!=0
 * \return buffer dimension
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
 */
uint16_t iso8583Message_getByteArrayTotalLength(const Iso8583Message* thisIso8583Message) {
    VERIFY(thisIso8583Message);
    VERIFY(thisIso8583Message->__byte__array__total__length__);
    return thisIso8583Message->__byte__array__total__length__;
}

/** Return buffer pointer,i.e. the pointer to the reserved space defined during buffer initialisation.
 * \param buf (I) pointer to buffer descriptor
 * \pre
 *    - buf!=0
 * \return pointer to the buffer data
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
 */
const unsigned char* iso8583Message_getData(const Iso8583Message* thisIso8583Message) {
    VERIFY(thisIso8583Message);
    VERIFY(thisIso8583Message->__byte__array__);
    return thisIso8583Message->__byte__array__;
}

/** Return the number of bytes already filled.
 * The buffer length is updated by bufSet, bufIns, bufApp, bufCpy functions and can be set to zero by bufReset function.
 * \param buf (I) pointer to buffer descriptor
 * \pre
 *    - buf!=0
 * \return current buffer position
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
 **/
uint16_t iso8583Message_getByteArrayLength(const Iso8583Message* thisIso8583Message) {
    VERIFY(thisIso8583Message);
    return thisIso8583Message->__byte__array__length__;
}

/** Set num bytes of the reserved memory space to the value val starting from the current position.
 * The current position is moved by num bytes.
 * \param buf (M) pointer to buffer descriptor
 * \param val (I) the value that is assigned to the next num bytes in the buffer
 * \param num (I) number of bytes to be set
 * \pre
 *    - buf!=0
 * \return current buffer position if OK; negative if overflow
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
 **/
int bufSet(Iso8583Message* thisIso8583Message, unsigned char val, unsigned short num) {
    if ((!thisIso8583Message) || (thisIso8583Message->__byte__array__length__ + num > thisIso8583Message->__byte__array__total__length__)) return -1;
    memset(thisIso8583Message->__byte__array__ + thisIso8583Message->__byte__array__length__, val, num);
    thisIso8583Message->__byte__array__length__ += num;
    return thisIso8583Message->__byte__array__length__;
}

/** Insert len bytes before the position ofs and copy the content of dat into it.
 * The current position is moved by len bytes.
 * \param buf (M) pointer to buffer descriptor
 * \param ofs (I) the offset within the buffer where to insert the data
 * \param dat (I) pointer to the data to be inserted
 * \param len (I) number of bytes to be inserted
 * \pre
 *    - buf!=0
 * \return current buffer position if OK; negative if overflow
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
 */

// int bufIns(Iso8583Message *thisIso8583Message, unsigned short insertionOffset, const unsigned char *dataToBeInserted, int numberOfBytesToBeInserted) {
int iso8583Message_insertData(Iso8583Message* thisIso8583Message, unsigned short insertionOffset, const unsigned char* dataToBeInserted, int numberOfBytesToBeInserted) {
    VERIFY(thisIso8583Message);
    VERIFY(thisIso8583Message->__byte__array__);
    VERIFY(thisIso8583Message->__byte__array__total__length__);
    VERIFY(insertionOffset <= thisIso8583Message->__byte__array__length__);

    // fprintf(stdout, "dataToBeInserted: ");
    // for (size_t i = 0; i < numberOfBytesToBeInserted; i++) {
    //     fprintf(stdout, "%X, ", *(dataToBeInserted + i));
    // }
    // fprintf(stdout, "\n");

    unsigned short number = (unsigned short)numberOfBytesToBeInserted;  //	number of bytes from dat to operate
    if (numberOfBytesToBeInserted <= 0) {                               //	calculate it if a special case
        VERIFY(numberOfBytesToBeInserted >= -1);
        number = (unsigned short)strlen((char*)dataToBeInserted);
    }

    CHECK(thisIso8583Message->__byte__array__length__ + number <= thisIso8583Message->__byte__array__total__length__, lblKO);  // is there enough space?
    if (!numberOfBytesToBeInserted) {                                                                                          // special case: add zero at the end
        VERIFY(insertionOffset == thisIso8583Message->__byte__array__length__);                                                // adding ending zero is valid only in case of append
        CHECK(thisIso8583Message->__byte__array__length__ + number < thisIso8583Message->__byte__array__total__length__, lblKO);
    }

    if (insertionOffset != thisIso8583Message->__byte__array__length__) {  // if not at the end, the data will be inserted
        memmove(thisIso8583Message->__byte__array__ + insertionOffset + number, thisIso8583Message->__byte__array__ + insertionOffset, thisIso8583Message->__byte__array__length__ - insertionOffset);
    }

    memcpy(thisIso8583Message->__byte__array__ + insertionOffset, dataToBeInserted, number);  // now perform the copy operation
    thisIso8583Message->__byte__array__length__ += number;                                    // and move current position
    if (!numberOfBytesToBeInserted) {                                                         // for the special case append zero
        VERIFY(thisIso8583Message->__byte__array__length__ < thisIso8583Message->__byte__array__total__length__);
        thisIso8583Message->__byte__array__[thisIso8583Message->__byte__array__length__] = 0;
    }
    return thisIso8583Message->__byte__array__length__;
lblKO:
    // fprintf(stdout, "numberOfBytesToBeInserted: %d\n", numberOfBytesToBeInserted);
    // fprintf(stdout, "number: %hu\n", number);
    // fprintf(stdout, "thisIso8583Message->__byte__array__length__ + number: %d\n", thisIso8583Message->__byte__array__length__ + number);
    // fprintf(stdout, "thisIso8583Message->__byte__array__total__length__: %d\n", thisIso8583Message->__byte__array__total__length__);
    return -1;
}

/** Write len bytes at the position ofs, overwriting any existing data
 * The current position is updated when written bytes
 * go beyond the original position
 * \param buf (M) pointer to buffer descriptor
 * \param ofs (I) the offset within the buffer where to write the data
 * \param dat (I) pointer to the data to be written
 * \param len (I) number of bytes to be written
 * \pre
 *    - buf!=0
 * \return current buffer position if OK; -1 if overflow
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
 */
int bufOwr(Iso8583Message* buf, word ofs, const unsigned char* dat, int len) {
    int ret;
    word oldPos;

    VERIFY(buf);

    oldPos = buf->__byte__array__length__;
    buf->__byte__array__length__ = ofs;

    ret = iso8583Message_insertData(buf, ofs, dat, len);
    CHECK(ret != -1, lblKO);

    if (oldPos > buf->__byte__array__length__) {
        buf->__byte__array__length__ = oldPos;
    }

    return buf->__byte__array__length__;

lblKO:
    // bufIns failed : restore the original position
    buf->__byte__array__length__ = oldPos;
    return -1;
}

/** Delete len bytes from the position ofs.
 * The current position is moved by len bytes.
 * \param buf (M) pointer to buffer descriptor
 * \param ofs (I) the starting offset of data to be deleted
 * \param len (I) number of bytes to be deleted, if zero then delete all
 * \pre
 *    - buf!=0
 * \return current buffer position
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcgs0021.c
 */
int bufDel(Iso8583Message* buf, word ofs, int len) {
    VERIFY(buf);
    VERIFY(buf->__byte__array__);
    VERIFY(buf->__byte__array__total__length__);
    VERIFY(ofs <= buf->__byte__array__length__);
    VERIFY(len >= 0);

    if (len == 0 || (ofs + len > buf->__byte__array__length__)) {  //"erase" all after ofs
        buf->__byte__array__length__ = ofs;
        return buf->__byte__array__length__;
    }

    memmove(buf->__byte__array__ + ofs, buf->__byte__array__ + ofs + len, buf->__byte__array__length__ - ofs - len);
    buf->__byte__array__length__ -= len;
    return buf->__byte__array__length__;
}

/** Append len bytes to the end of the buffer and copy the content of dat into it.
 * The current position is moved by len bytes.
 * \param buf (M) pointer to buffer descriptor
 * \param dat (I) pointer to the data to be appended
 * \param len (I) number of bytes to be appended
 * \pre
 *    - buf!=0
 * \return current buffer position if OK; negative if overflow
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
 */

int iso8583Message_append(Iso8583Message* thisIso8583Message, const unsigned char* data, int lengthOfData) {
    return iso8583Message_insertData(thisIso8583Message, thisIso8583Message->__byte__array__length__, data, lengthOfData);
}

/** Append the content of src buffer to dst buffer.
 * The current dst position is moved by the length of src buffer.
 * \param dst (M) pointer to destination buffer descriptor
 * \param src (I) pointer to the source buffer to be appended
 * \pre
 *    - dst!=0
 * \return current buffer position if OK; negative if overflow
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
 */
int bufCat(Iso8583Message* dst, Iso8583Message* src) {
    return iso8583Message_insertData(dst, dst->__byte__array__length__, iso8583Message_getData(src), iso8583Message_getByteArrayLength(src));
}

/** Just call bufReset and bufApp functions.
 * \param buf (M) pointer to buffer descriptor
 * \param dat (I) pointer to the data to be appended
 * \param len (I) number of bytes to be appended
 * \pre
 *    - buf!=0
 * \return current buffer position if OK; negative if overflow
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
 */
int bufCpy(Iso8583Message* buf, const unsigned char* dat, int len) {
    iso8583Message_reset(buf);
    return iso8583Message_append(buf, dat, len);
}

int bufGet(Iso8583Message* buf, unsigned char* dat) {
    VERIFY(buf);
    VERIFY(dat);
    VERIFY(buf->__byte__array__);
    memcpy(dat, buf->__byte__array__, buf->__byte__array__length__);
    return buf->__byte__array__length__;
}

// get number of digits in the numeric value based on base
static unsigned char getNumLen(card num, unsigned char base) {
    unsigned char ret;

    ret = 0;
    while (num) {
        ret++;
        num /= base;
    }
    return ret;
}

/** Convert a numeric value num into a decimal string dec of length len.
 * The zero value of len means that the length is to be calculated as the number of decimal digits in num.
 * If the argument len is too small, zero is returned; otherwise the number of characters converted is returned.
 * \param dec (O) Destination zero-ended string to be filled by (len+1) characters.
 * \param num (I) Numeric value to be converted.
 * \param len (I) Number of characters in the destination.
 * \pre dec!=0
 * \remark len is too small, i.e. the number of decimal digits in num is more than len
 * \return
 *    - strlen(dec) if OK.
 *    - 0 otherwise.
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0004.c
 */
unsigned char num2dec(char* dec, card num, unsigned char len) {
    unsigned char ret;  // to be returned: number of characters processed
    unsigned char idx;  // current index

    VERIFY(dec);

    // normally len is the length of the acceptor
    // if len is large, destination is zero padded from left
    if (!len) {  // calculate len to be equal to the number of decimal digits in num
        len = getNumLen(num, 10);
        if (!len) {
            len = 1;  // zero should be converted to "0"
        }
    }

    ret = len;  // number of bytes processed is returned
    idx = len;
    dec[idx] = 0;
    while (idx--) {  // fill dec from right to left
        dec[idx] = (char)((num % 10) + '0');
        num /= 10;
    }
    CHECK(!num, lblKO);  // error: len too small
    return ret;
lblKO:
    return 0;
}

/** Pad the string str to length abs(len) by the character chr.
 * It is right padded if len>0 and left padded otherwise.
 * The function returns the length of the resulted padded string, strlen(str).
 * \param str (I/O) The original input string; the padded output string replaces it
 * \param len (I) Number of characters in the padded string.
 *        The negative value indicates left padding, the positive value provides
 *        right padding.
 *        It is the absolute value abs(len) that is the real length of resulting string
 * \param chr (I) Pad character
 * \pre
 *    - str!=0
 *    - len!=0
 * \return
 *    - the length of the result string strlen(str)
 * \sa Header: pri\\pri.h
 * \sa Source: pri\\fmt.c
 * \test tcab0024.c
 */
int fmtPad(char* str, int len, char chr) {
    int dim;    // the initial string length
    char* ptr;  // points to the start of padding
    char dir;   // pad direction (left or right)

    VERIFY(str);
    VERIFY(len != 0);

    dir = 'r';
    if (len < 0) {  // left pad?
        dir = 'l';
        len = -len;
    }
    str[len] = 0;

    dim = strlen(str);
    if (dim >= len)
        return dim;  // string is long enough - nothing to pad

    ptr = str;  // ptr will pont to the start of padding
    if (dir == 'l')
        memmove(str + len - dim, str, dim);  // left padding: move characters to the right
    else
        ptr += dim;  // right padding: move the padding pointer to the end of the string

    memset(ptr, chr, len - dim);  // now pad dim characters chr starting from ptr

    return strlen(str);
}

static unsigned char chr2nib(char chr) {  // convert hexadecimal character to nibble
    switch (chr) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            return (unsigned char)(chr - '0');
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
            return (unsigned char)(chr - 'A' + 10);
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
            return (unsigned char)(chr - 'a' + 10);
        default:
            break;
    }
    return 0x10;  // KO
}

static char nib2chr(unsigned char nib) {  // convert nibble to hexadecimal character
    VERIFY(nib <= 0x0F);
    if (nib < 10)
        return (char)('0' + nib);
    return (char)('A' + (nib - 10));
}

/** Convert a binary buffer bin of length len  into a hexadecimal string hex.
 * The return value is always len*2.
 * \param hex (O) Destination zero-ended string to be filled by (2*len+1) characters.
 * \param bin (I) Pointer to the binary buffer to be converted.
 * \param len (O) Number of bytes to convert.
 * \pre
 *    - hex!=0
 *    - bin!=0
 *    - len!=0
 * \remark no
 * \return
 *    - strlen(hex). There is no possibility of errors: any input data are acceptable.
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0004.c
 */

int bin2hex(char* hex, const unsigned char* bin, int len) {
    int ret;  // to be returned: number of characters processed
    unsigned char tmp;

    VERIFY(hex);
    VERIFY(bin);
    VERIFY(len);
    // normally len is the number of characters to get from source string
    // if(!len) len= strlen((char *)bin); //is not allowed
    ret = len + len;  // each byte is converted into 2 characters

    while (len--) {
        tmp = *bin++;                                 // get a byte
        *hex++ = nib2chr((unsigned char)(tmp / 16));  // convert first nibble
        *hex++ = nib2chr((unsigned char)(tmp % 16));  // convert second nibble
    }
    *hex = 0;
    return ret;
}

/** Convert a hexadecimal string hex into a binary buffer bin of length len.
 * The zero value of len means that the length is to be calculated as the strlen(hex).
 * The spaces and tabs at the beginning of hex are not allowed.
 * If operation is performed successfully, the number of bytes converted is returned.
 * In case of invalid input (invalid character) zero value is returned.
 * \param bin (O) Pointer to the buffer to be filled.
 * \param hex (I) Source string containing hexadecimal digits only.
 * \param len (I) Number of characters in the destination.
 * \pre
 *    - bin!=0
 *    - hex!=0
 * \remark
 *        - The length of hex is not even in case of len==0.
 *        - hex contains an invalid character (non-hexadecimal digit).
 * \return
 *    - number of bytes written into bin if OK.
 *    - 0 otherwise.
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0004.c
 */
int hex2bin(unsigned char* bin, const char* hex, int len) {
    int ret;  // to be returned: number of characters processed
        unsigned char tmp;

    VERIFY(bin);
    VERIFY(hex);

    // if non-zero, len is the length of acceptor buffer bin
    if (!len) {  // calcualte length if missing
        len = strlen(hex);
        // CHECK(len % 2 == 0, lblKO); //there should be 2 source characters for each output byte
        // len /= 2;
    }
    ret = 0;
    while (len--) {
        tmp = chr2nib(*hex++);  // get first nibble
        if (tmp >= 0x10)
            break;
        *bin = (unsigned char)(tmp << 4);

        tmp = chr2nib(*hex++);  // get second nibble
        CHECK(tmp < 0x10, lblKO);
        *bin |= tmp;

        bin++;
        ret++;
    }
    return ret;
lblKO:
    return 0;
}

/** Convert a decimal string dec of length len into a numeric value num.
 * The zero value of len means that the length is to be calculated as the strlen(dec).
 * The spaces and tabs at the beginning of dec are ignored.
 * If operation is performed successfully, the number of characters converted is returned.
 * In case of invalid input (empty string, too long string, invalid character) zero value is returned.
 * \param       dec (I) Source string containing decimal digits only.
 * \param num (O) Pointer to the result numeric value.
 * \param len (I) Number of characters in the destination.
 * \pre
 *    - num!=0
 *    - dec!=0
 * \remarks
 *    - dec contains blank characters only.
 *        - dec contains an invalid character (non-decimal digit).
 *        - dec is too long (i.e. it is not in the card range 00000000..FFFFFFFF).
 * \return
 *    - number of characters processed from dec if OK.
 *    - 0 otherwise.
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0004.c
 */
unsigned char dec2num(card* num, const char* dec, unsigned char len) {
    unsigned char ret;  // to be returned: number of characters processed
    unsigned char tmp;

    VERIFY(num);
    VERIFY(dec);

    // normally len is the number of characters to get from source string
    if (!len)
        len = (unsigned char)strlen(dec);  // calcualte length if missing

    ret = 0;
    *num = 0;
    while ((*dec == ' ') || (*dec == '\t')) {  // skip blank characters
        dec++;
        ret++;
        CHECK(len, lblKO);  // the input is empty
        len--;
    }

    while (*dec) {  // main loop: perform the conversion
        if (*dec < '0')
            break;
        if (*dec > '9')
            break;
        tmp = chr2nib(*dec++);  // convert one more character
        VERIFY(tmp <= 10);
        CHECK(tmp < 10, lblKO);                                    // validity check
        CHECK(*num <= 0xFFFFFFFFL / 10, lblKO);                    // dec exceeds 0xFFFFFFFFL
        CHECK(!((*num == 0xFFFFFFFFL / 10) && (tmp > 5)), lblKO);  // dec exceeds 0xFFFFFFFFL
        *num *= 10;                                                // OK, we can shift it left
        *num += tmp;                                               // OK, let us do it
        ret++;                                                     // one more digit processed
        len--;
        if (!len)
            break;
    }

    return ret;
lblKO:
    return 0;
}

/** Convert a numeric value num into a hexadecimal string hex of length len.
 * The zero value of len means that the length is to be calculated as the number of hexadecimal digits in num.
 * If the argument len is too small, zero is returned; otherwise the number of characters converted is returned.
 * \param hex (O) Destination zero-ended string to be filled by (len+1) characters.
 * \param num (I) Numeric value to be converted.
 * \param       len (I) Number of characters in the destination.
 * \pre hex!=0
 * \remark len too small, i.e. the number of hexadecimal digits in num is more than len.
 * \return
 *    - strlen(hex) if OK.
 *    - 0 otherwise.
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0004.c
 */
unsigned char num2hex(char* hex, card num, unsigned char len) {
    unsigned char ret;  // to be returned: number of characters processed
    unsigned char idx;  // current index

    VERIFY(hex);

    // normally len is the length of the acceptor
    // if len is large, destination is zero padded from left
    if (!len) {  // calculate len to be equal to the number of hexadecimal digits in num
        len = getNumLen(num, 16);
        if (!len)
            len = 1;  // zero should be convertod to "0"
    }

    ret = len;
    idx = len;
    hex[idx] = 0;
    while (idx--) {  // fill hex from right to left
        hex[idx] = (unsigned char)(num % 16);
        if (hex[idx] < 10)
            hex[idx] += (char)'0';
        else
            hex[idx] += (char)('A' - 10);
        num /= 16;
    }
    CHECK(!num, lblKO);  // error: len is too small
    return ret;
lblKO:
    return 0;
}

/** Tests the bit number idx in buf. Bits are numbered from left to right starting from 1.
 * \param buf (I) Binary buffer containing a bitmap.
 * \param       idx (I) Related bit number.
 * \return
 *    - zero if the related bit is off.
 *    - non-zero otherwise.
 * \header sys\\sys.h
 * \source sys\\tbx.c
 */
unsigned char bitTest(const unsigned char* buf, unsigned char idx) {
    VERIFY(buf);
    VERIFY(idx);
    idx--;
    while (idx >= 8) {
        buf++;
        idx -= 8;
    }
    return ((*buf) >> (7 - idx)) & 0x01;
}

/** Switch on the bit number idx in buf. Bits are numbered from left to right starting from 1.
 * \param buf (I) Binary buffer containing a bitmap.
 * \param idx (I) Related bit number.
 * \return N/A
 * \header sys\\sys.h
 * \source sys\\tbx.c
 */
void bitOn(unsigned char* buf, unsigned char idx) {
    VERIFY(buf);
    VERIFY(idx);
    idx--;
    while (idx >= 8) {
        buf++;
        idx -= 8;
    }
    *buf |= (0x01 << (7 - idx));
}

static void justdes2(unsigned char* dst, const unsigned char* src, const unsigned char* key, int ctl) {
    unsigned long x;
    unsigned long c;
    unsigned long d;
    unsigned long r;
    unsigned long l;

    int i;

    static const unsigned long s[64] = {/* S-tables and permutation E combined */
                                        0xD8D8DBBC, 0xD737D1C1, 0x8B047441, 0x35A9E2FE,
                                        0x146E9560, 0x8A420CFB, 0xF8FBAF1F, 0xC7B4DD10,
                                        0x7A97A497, 0x4CFCFA1C, 0x456ADA86, 0xFAC710E9,
                                        0xE52149EF, 0x338D2004, 0x1E5580F1, 0xE04A2F3D,
                                        0x870A4E20, 0x28BE9C1F, 0x74D5E339, 0x8240BD00,
                                        0x6AA1ABC3, 0x3F55E2A8, 0xAF1F56BC, 0x51BB11CF,
                                        0xB7FC035E, 0xE00307B0, 0x08A3B44B, 0x3F786D67,
                                        0x09967CBC, 0x45EB7B47, 0xF3683962, 0x9C14C6D2,
                                        0x16452B42, 0xADDACEBA, 0x58F91ABC, 0x8B68B547,
                                        0xFAA36659, 0x47BF8901, 0x671AEBA9, 0x30C452AB,
                                        0x493893E1, 0x72C16866, 0xB7C78574, 0xCD1E6B9A,
                                        0xB6DCD49C, 0x9822B7FB, 0x89B07E43, 0x77B78644,
                                        0xA566F5DF, 0xD22D6AC3, 0xAF9A0423, 0x77B71BBC,
                                        0x81DC043E, 0xC8837314, 0x78659153, 0xAF782C7D,
                                        0x8C0F78A0, 0x0D3095EF, 0x7A506B8E, 0x8445D610,
                                        0x5223AB47, 0x724C0C34, 0x45AF54BC, 0x38DBF9CB};

    /* initial permutations IP and PC1 */
    l = r = c = d = 0;
    i = 7;
    do {
        x = src[i];
        l = l << 1 | (x & 1 << 0) | (x & 1 << 2) << 6 | (x & 1 << 4) << 12 | (x & 1 << 6) << 18;
        r = r << 1 | (x & 1 << 1) >> 1 | (x & 1 << 3) << 5 | (x & 1 << 5) << 11 | (x & 1 << 7) << 17;
        x = key[i];
        c = c << 1 | (x & 1 << 7) << 17 | (x & 1 << 6) << 10 | (x & 1 << 5) << 3 | (x & 1 << 4) >> 4;
        d = d << 1 | (x & 1 << 1) << 19 | (x & 1 << 2) << 10 | (x & 1 << 3) << 1;
    } while (--i >= 0);
    d |= c & 0x0F;
    c >>= 4;
    i = 24;
    /* first round is special: one left shift on encipher, no shift en decipher */
    if (ctl != 0)
        goto startround;
leftby1:
    c = c << 1 | ((c >> 27) & 1);
    d = d << 1 | ((d >> 27) & 1);
startround:
    /* a round - apply PC2, the S-boxes and permutation E */
    x = (s[((r >> 26 & 62) | (r & 1)) ^
           ((c >> 6 & 32) | (c >> 13 & 16) | (c >> 1 & 8) | (c >> 25 & 4) |
            (c >> 22 & 2) | (c >> 14 & 1))] &
         0x00808202) ^
        l;
    x ^= s[(r >> 23 & 63) ^
           ((c >> 20 & 32) | (c << 4 & 16) | (c >> 10 & 8) | (c >> 20 & 4) |
            (c >> 6 & 2) | (c >> 18 & 1))] &
         0x40084010;
    x ^= s[(r >> 19 & 63) ^
           ((c & 32) | (c >> 5 & 16) | (c >> 13 & 8) | (c >> 22 & 4) |
            (c >> 1 & 2) | (c >> 20 & 1))] &
         0x04010104;
    x ^= s[(r >> 15 & 63) ^
           ((c >> 7 & 32) | (c >> 17 & 16) | (c << 2 & 8) | (c >> 6 & 4) |
            (c >> 14 & 2) | (c >> 26 & 1))] &
         0x80401040;
    x ^= s[(r >> 11 & 63) ^
           ((d >> 10 & 32) | (d & 16) | (d >> 22 & 8) | (d >> 17 & 4) |
            (d >> 8 & 2) | (d >> 1 & 1))] &
         0x21040080;
    x ^= s[(r >> 7 & 63) ^
           ((d >> 21 & 32) | (d >> 12 & 16) | (d >> 2 & 8) | (d >> 9 & 4) |
            (d >> 22 & 2) | (d >> 8 & 1))] &
         0x10202008;
    x ^= s[(r >> 3 & 63) ^
           ((d >> 7 & 32) | (d >> 3 & 16) | (d >> 14 & 8) | (d << 2 & 4) |
            (d >> 21 & 2) | (d >> 3 & 1))] &
         0x02100401;
    x ^= s[((r & 31) | (r >> 26 & 32)) ^
           ((d >> 19 & 32) | (d >> 6 & 16) | (d >> 11 & 8) | (d >> 4 & 4) |
            (d >> 19 & 2) | (d >> 27 & 1))] &
         0x08020820;
    l = r;
    r = x;
    /* decide/perform key shifts */
    if ((i & 7) == 0) {
        i -= 2;
        if (ctl == 0)
            goto leftby1;
        c = c >> 1 | (c & 1) << 27;
        d = d >> 1 | (d & 1) << 27;
        goto startround;
    }
    if (i != 6) {
        --i;
        if (ctl == 0) {
            c = c << 2 | (c >> 26 & 3);
            d = d << 2 | (d >> 26 & 3);
            goto startround;
        } else {
            c = c >> 2 | (c & 3) << 26;
            d = d >> 2 | (d & 3) << 26;
            goto startround;
        }
    }
    /* final swap and permutations IP` */
    i = 7;
    do {
        *dst++ =
            (unsigned char)((r & 1 << 0) | (r >> 6 & 1 << 2) | (r >> 12 & 1 << 4) |
                            (r >> 18 & 1 << 6) | (l << 1 & 1 << 1) | (l >> 5 & 1 << 3) |
                            (l >> 11 & 1 << 5) | (l >> 17 & 1 << 7));
        l >>= 1;
        r >>= 1;
    } while (--i >= 0);
}

/** Decrypt the binary array src using the key key and put the result into the buffer dst.
 * The standard DES algorithm is used for encryption.
 * \param dst (O) Destination binary buffer.
 * \param       src (I) Binary buffer to be encrypted.
 * \param       key (I) DES decryption key.
 * \pre
 *    - dst!=0
 *    - src!=0
 *    - key!=0
 * \remark all the buffer are 8 bytes long.
 * \return no
 * \sa Header: sys\\sys.h
 * \sa Source: sys\\std.c
 * \test tcab0057.c
 */
void stdSED(unsigned char* dst, unsigned char* src, unsigned char* key) {
    justdes2(dst, src, key, 1);
}

#define INIT_LEN 1024
//

// #define _Debug_PRT_
// #define _Debug_PRT_RES_ //test

#define MOVE    \
    res += ret; \
    pos += ret; \
    len -= ret;

#define FORWARD(res, pos, len, ret) \
    res += ret;                     \
    pos += ret;                     \
    len -= ret;

/* Get Terminal Serial Number.
 * \param ser (O) Buffer to accept terminal serial number retrieved.
 * \remark
 *    - 16bit: not implemented.
 *    - 32bit: retrieve terminal serial number from an internal OS table.
 * \return non-negative value if OK; negative otherwise
 *
 * The length of serial number is 12 characters; 12+1 sharacters should be reserved in the ser buffer
 * \header sys\\sys.h
 * \source sys\\i32.c
 * \test tcab0050.c
 */
int getTrmSerNo(char* ser) {
    unsigned char serial[32] = "5C342043";

    VERIFY(ser);

    memset(serial, 0, sizeof(serial));

    strcpy(ser, (char*)serial);

    return 0;
}
static int getTok(char* tok, const char* buf, char sep) {  // parse a token from the buffer separated by sep
    int idx = 0;

    while (*buf) {
        if (*buf == sep)
            break;
        *tok++ = *buf++;
        idx++;
        VERIFY(idx <= INIT_LEN);
    }
    *tok = 0;
    return idx;
}
int num2bcd(unsigned char* bin, card num, int len) {
    int ret;
    char dec[ISO_8583_MAXIMUM_BUFFER_LENGTH];
    //=============================================================================================================================
    VERIFY(bin);
    //=============================================================================================================================
    memset(dec, 0, ((len * 2) + 1));
    //=============================================================================================================================
    ret = num2dec(dec, num, (len * 2));
    CHECK(ret > 0, lblKO);
    //=============================================================================================================================
    fmtPad(dec, -(len * 2), '0');

    //=============================================================================================================================
    ret = hex2bin(bin, dec, len);
    CHECK(ret > 0, lblKO);

    //=============================================================================================================================
    return ret;
    //=============================================================================================================================
lblKO:
    return -1;
    //=============================================================================================================================
}
static int bcd2num(unsigned char* bin, card* num, int len) {
    int ret;
    char hex[ISO_8583_MAXIMUM_BUFFER_LENGTH];

    VERIFY(bin);

    ret = bin2hex(hex, bin, len);
    CHECK(ret > 0, lblKO);
    ret = dec2num(num, hex, ret);
    CHECK(ret > 0, lblKO);

    return 0;
lblKO:
    return -1;
}
void iso8583_debug(Iso8583Message* iso8583Message) {
#ifdef DEBUG_LEVEL_ON_ISO_8583_MESSAGE_OPERATIONS
    int i;
    for (i = 0; i < iso8583Message->__byte__array__length__; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("iso8583Message->data[", i, "]: ", iso8583Message->data[i], ",");
    }
    communicationPort_usb_int_sendAsDecimal("iso8583Message->totalCapacity: ", iso8583Message->totalCapacity, ", ");
    communicationPort_usb_int_sendAsDecimal("iso8583Message->__byte__array__length__: ", iso8583Message->__byte__array__length__, ", ");
#endif
}
//=======================================================================================================================================================================================
void iso8583Message_packLengthIntoSendingBuffer(Iso8583Message* thisIso8583Message, uint8_t outputSendingBuffer[], uint16_t outputSendingBufferLength) {
    if (!thisIso8583Message || !outputSendingBuffer || outputSendingBufferLength <= 0) return;
    outputSendingBuffer[0] = ((uint8_t*)&thisIso8583Message->__byte__array__length__)[1];
    outputSendingBuffer[1] = ((uint8_t*)&thisIso8583Message->__byte__array__length__)[0];
}
void iso8583Message_unpackLengthFromRecievingBuffer(Iso8583Message* thisIso8583Message, uint8_t inputRecievingBuffer[], uint16_t inputRecievingBufferLength) {
    if (!thisIso8583Message || !inputRecievingBuffer || inputRecievingBufferLength <= 0) return;
    ((uint8_t*)&thisIso8583Message->__byte__array__length__)[1] = inputRecievingBuffer[0];
    ((uint8_t*)&thisIso8583Message->__byte__array__length__)[0] = inputRecievingBuffer[1];
}
//=======================================================================================================================================================================================
unsigned char defaultTpdu[] = {0x60, 0x01, 0x29, 0x01, 0x29};  //{0x60, 0x01, 0x0C, 0x23, 0x10};  //"\x60\x01\x0C\x23\x10";

static int reqTpdu(Iso8583Message* thisIso8583Message) {
    if (!thisIso8583Message) return -1;

    unsigned char tpdu[_LEN_TPDU + 1];
    memset(tpdu, 0, sizeof(tpdu));

    /*
     * tpdu is consisted of 3 section;
     * byte 0; is always 0x60
     * byte 1,2; destination nii
     * byte 3,4; source nii
     */
    switch (m_trn) {
        case isoManagement:
        case isoSale:
        case isoBalanceInquiry:
        case isoBillPaymentInq:
        case isoBillPayment:
        case isoNormalCharge:
        case isoVerify:
        case isoReversal:
        case isoReversalCharge:
        case isoVerifyCharge:
        case isoDirectCharge:
            memcpy(tpdu, defaultTpdu, sizeof(defaultTpdu));
            break;
        case isoGetTerminalInformation:
            memcpy(tpdu, (uint8_t[]){0x60, 0x01, 0x29, 0x01, 0x29}, 5);
            break;
        default:
            break;
    }

    int ret = iso8583Message_append(thisIso8583Message, tpdu, _LEN_TPDU);

    return (ret >= 0) ? 0 : -1;
}
static int reqMsgTypId(Iso8583Message* thisIso8583Message) {
    if (!thisIso8583Message) return -1;
    int ret;
    unsigned char msgTypId[_LEN_MSG_TYPE + 1];

    memset(msgTypId, 0, _LEN_MSG_TYPE + 1);
    // BUGGY
    ret = hex2bin(msgTypId, dftPmf[m_trn - 1]._isoReqMsgId, _LEN_MSG_TYPE);
    if (ret < 0) return -1;

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    communicationPort_usb_string_send("Request msgTypId: ", dftPmf[m_trn - 1]._isoReqMsgId, ",");
#endif

    ret = iso8583Message_append(thisIso8583Message, msgTypId, _LEN_MSG_TYPE);

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < _LEN_MSG_TYPE; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request MessageTypeId[", i, "]: ", msgTypId[i], ", ");
    }
#endif

    return (ret >= 0) ? 0 : -1;
}
static int reqBmp(Iso8583Message* thisIso8583Message, unsigned char* bmp, char* szF46) {
    if (!thisIso8583Message) return -1;
    unsigned char buf[128 + 1] = {0};

    memset(buf, 0, sizeof(buf));
    memset(bmp, 0, _LEN_MSG_BMP);

    strcpy((char*)buf, dftPmf[m_trn - 1]._isoReqFid);
    char* data = (char*)buf;
    char tok[2 + 1];
    int ret;
    while (*data) {
        unsigned char idx;
        ret = getTok(tok, data, ',');
        if (ret < 0) return -1;
        data += ret + 1;
        bitOn(bmp, idx = (unsigned char)atoi(tok));
    }
    ret = iso8583Message_append(thisIso8583Message, bmp, _LEN_MSG_BMP);
    return (ret >= 0) ? 0 : -1;
}
char* iso8583Message_getCardNumber(const Transaction* const thisTransaction, char* outputCardNumber) {
    char deleimnatorCharacter;
    switch (thisTransaction->cIsoMsgType) {
        // case isoEmvFinancial:
        // case isoEmvVerify:
        // case isoEmvReversal:
        // 	deleimnatorCharacter = 'D';
        // 	break;
        default:
            deleimnatorCharacter = '=';
            break;
    }
    int nEqIndex;
    const char* lpEq = strchr(thisTransaction->track2, deleimnatorCharacter);
    if (lpEq) {
        nEqIndex = lpEq - thisTransaction->track2;
    } else {
        nEqIndex = 19;
    }
    strncpy(outputCardNumber, thisTransaction->track2, nEqIndex);
    *(outputCardNumber + nEqIndex) = '\0';
    return outputCardNumber;
}
static int reqPan(Iso8583Message* thisIso8583Message, const Transaction* transaction) {
    if (!thisIso8583Message) return -1;
    uint8_t pan[16 + 1] = {0};
    iso8583Message_getCardNumber(transaction, (char *)(pan));
    uint8_t len;
    int ret = num2bcd(&len, strlen((char*)pan), 1);
    if (ret < 0) return -1;

    ret = iso8583Message_append(thisIso8583Message, &len, 1);
    if (ret < 0) return -1;

    char szBuffer[16 + 1] = {0};
    ret = hex2bin((unsigned char *)(szBuffer), (const char *)(pan), 8);
    if (ret < 0) return -1;

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    communicationPort_usb_string_send("Request Pan: ", szBuffer, ", ");
#endif
    ret = iso8583Message_append(thisIso8583Message, (const unsigned char *)(szBuffer), 8);
    return (ret >= 0) ? (0) : (-1);
}
static int reqPrcCde(Iso8583Message* thisIso8583Message, Transaction* transaction) {
    if (!thisIso8583Message) return -1;
    int ret;
    uint8_t prcCde[_LEN_PRCCDE + 1] = {0};
    ret = hex2bin(prcCde, dftPmf[m_trn - 1]._isoPrcCde, _LEN_PRCCDE);
    if (ret < 0) return -1;
#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < 3; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request ProcessCode[", i, "]: ", prcCde[i], ", ");
    }
#endif

    transaction->processCode = atoi(dftPmf[m_trn - 1]._isoPrcCde);
    ret = iso8583Message_append(thisIso8583Message, prcCde, _LEN_PRCCDE);
    return (ret >= 0) ? 0 : -1;
}
static int reqAmount(Iso8583Message* thisIso8583Message, uint8_t* inputAmount) {
    if (!thisIso8583Message) return -1;
    if (string_is_empty(inputAmount)) return -2;

    uint8_t temporaryAmount[_LEN_AMT + 1];
    memset(temporaryAmount, 0, _LEN_AMT + 1);
    sprintf((char *)(temporaryAmount), "%s", inputAmount);

    uint8_t outputAmount[(_LEN_AMT / 2) + 1];
    memset(outputAmount, 0, sizeof(outputAmount));

    hex2bin((uint8_t*)outputAmount, (const char *)(temporaryAmount), (_LEN_AMT / 2));

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    communicationPort_usb_string_send("Rquest Amount: ", temporaryAmount, ", ");
#endif

    int ret = iso8583Message_append(thisIso8583Message, (unsigned char*)outputAmount, _LEN_AMT / 2);
    return (ret >= 0) ? 0 : -1;
}
static int reqCurrentDateTime(Iso8583Message* thisIso8583Message, const Transaction* const transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -2;
    enum {
        size =
            1  // one byte for month
            +
            1  // one byte for day
            +
            1  // one byte for hour
            +
            1  // one byte for minute
            +
            1  // one byte for second

    };

    uint8_t dateTime[_LEN_FIELD7 + 1] = {0};
    switch (transaction->cIsoMsgType) {
        default:
            sprintf((char *)(dateTime),
                    "%02d%02d%02d%02d%02d",
                    transaction->gregorianDateTime.month,
                    transaction->gregorianDateTime.day,
                    transaction->gregorianDateTime.hour,
                    transaction->gregorianDateTime.minute,
                    transaction->gregorianDateTime.second);
            break;
    }

    unsigned char date[size + 1] = {0};
    int ret = hex2bin(date, (const char *)(dateTime), size);
    if (ret < 0) return -1;

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < _LEN_DATETIME; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request DateTime[", i, "]: ", date[i], ", ");
    }
#endif
    ret = iso8583Message_append(thisIso8583Message, date, size);
    return (ret >= 0) ? 0 : -1;
}
static int reqSequenceNumber(Iso8583Message* thisIso8583Message, unsigned long traceNumber) {
    if (!thisIso8583Message) return -1;

    unsigned long stan = traceNumber;
    unsigned char seqNum[_LEN_SEQ_NUM + 1];
    memset(seqNum, 0, sizeof(seqNum));

    int ret = num2bcd(seqNum, stan, _LEN_SEQ_NUM);
    if (ret < 0) return -1;

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < 3; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request TraceNumber[", i, "]: ", seqNum[i], ", ");
    }
#endif

    ret = iso8583Message_append(thisIso8583Message, seqNum, _LEN_SEQ_NUM);
    return (ret >= 0) ? 0 : -1;
}
static int reqCurrentTime(Iso8583Message* thisIso8583Message, const Transaction* transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -2;

    DateTime dt;
    memset(&dt, 0, sizeof(dt));
    memcpy(&dt, &transaction->gregorianDateTime, sizeof(dt));
    uint8_t dateTime[_LEN_DATETIME + 1] = {0};
    memset(dateTime, 0, sizeof(dateTime));
    sprintf((char *)(dateTime), "%02d%02d%02d%02d%02d", (int)dt.month, (int)dt.day, (int)dt.hour, (int)dt.minute, (int)dt.second);

    enum { size =
               1  // one byte for hour
               +
               1  // one byte for minute
               +
               1  // one byte for second
    };
    uint8_t time[size + 1] = {0};
    memset(time, 0, sizeof(time));
    int ret = hex2bin(time, (const char *)(dateTime + 4), size);
    if (ret < 0) return -1;
    ret = iso8583Message_append(thisIso8583Message, time, size);
    if (ret < 0) return -1;

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < _LEN_DATETIME; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Time[", i, "]: ", time[i], ", ");
    }
#endif

    return (ret >= 0) ? 0 : -1;
}
static int reqCurrentDate(Iso8583Message* thisIso8583Message, const Transaction* const transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -2;

    DateTime dt;
    memset(&dt, 0, sizeof(dt));
    memcpy(&dt, &transaction->gregorianDateTime, sizeof(dt));
    char dateTime[_LEN_DATETIME + 1] = {0};
    memset(dateTime, 0, sizeof(dateTime));
    sprintf(dateTime, "%02d%02d%02d%02d%02d", (int)dt.month, (int)dt.day, (int)dt.hour, (int)dt.minute, (int)dt.second);

    enum { size =
               1  // one byte for month
               +
               1  // one byte for day
    };
    uint8_t date[size + 1] = {0};
    int ret = hex2bin(date, dateTime, size);
    if (ret < 0) return -1;
    ret = iso8583Message_append(thisIso8583Message, date, size);
    if (ret < 0) return -1;

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < _LEN_DATETIME; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Date[", i, "]: ", date[i], ", ");
    }
#endif

    return (ret >= 0) ? 0 : -1;
}
static int reqExpiryDate(Iso8583Message* thisIso8583Message, const Transaction* const transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -2;

    uint8_t expireDate[(_LEN_EXP_DATE / 2) + 1] = {0};
    memset(expireDate, 0, sizeof(expireDate));
    size_t expireDatePosition = 16;
    int ret = hex2bin(expireDate, transaction->track2 + expireDatePosition + 1, (_LEN_EXP_DATE / 2));
    if (ret < 0) return -1;

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < _LEN_EXP_DATE / 2; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Expire Date[", i, "]: ", expDat[i], ", ");
    }
#endif

    ret = iso8583Message_append(thisIso8583Message, (uint8_t*)expireDate, (_LEN_EXP_DATE / 2));
    return (ret >= 0) ? 0 : -1;
}
static int reqEntryMode(Iso8583Message* thisIso8583Message, const Transaction* transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -2;
    // char entMod;
    //// BUGGY
    // entMod = 'M';
    ///*
    // * pos entry mode;
    // * pos 0; always 0
    // * pos 1; always 0
    // * pos 2; ICC 5, manual pan entry 1, mag-stripe 2
    // * pos 3; unspesified 0, pin entry 1, no pin entry 2
    // * reference; hypercom message spec
    // */
    // posEntMod[0] = 0x00;
    // switch (entMod) {
    // case 'c': case 'C': //icc + pin entry
    //	posEntMod[1] = 0x51;//or 0x71
    //	break;
    // case 'M': case 'm'://mag + pin entry
    //	posEntMod[1] = 0x21;
    //	break;
    // default://unspecified
    //	posEntMod[1] = 0x00;
    //	break;
    //}
    //
    /*
     * pos entry mode;
     * pos 0; always 0
     * pos 1; always 0
     * pos 2; ICC 5, manual pan entry 1, mag-stripe 2
     * pos 3; unspesified 0, pin entry 1, no pin entry 2
     * reference; hypercom message spec
     */
    unsigned char posEntMod[_LEN_ENT_MODE + 1];
    posEntMod[0] = 0x00;
    switch (transaction->cIsoMsgType) {
        // case isoEmvFinancial:
        // case isoEmvVerify:
        // case isoEmvReversal:
        // 	//posEntMod[1] = 0x71;
        // 	switch (transaction->kahroba.pinRequirement) {
        // 	case true:
        // 		posEntMod[1] = 0x71;
        // 		break;
        // 	case false:
        // 		posEntMod[1] = 0x72;
        // 		break;
        // 	}
        // 	break;
        default:
            posEntMod[1] = 0x21;
            break;
    }

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < _LEN_ENT_MODE / 2; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Pos Entry Mode[", i, "]: ", posEntMod[i], ", ");
    }
#endif

    int ret = iso8583Message_append(thisIso8583Message, posEntMod, _LEN_ENT_MODE);
    return (ret >= 0) ? 0 : -1;
}
//@TODO
static int reqNii(Iso8583Message* thisIso8583Message) {
    if (!thisIso8583Message) return -1;

    unsigned char nii[(_LEN_NII / 2) + 1] = {0};

    // nii[0] = 0x00;
    // nii[1] = 0x00;
    nii[0] = defaultTpdu[1];
    nii[1] = defaultTpdu[2];

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < _LEN_NII / 2; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Nni[", i, "]: ", nii[i], ", ");
    }
#endif

    int ret = iso8583Message_append(thisIso8583Message, nii, (_LEN_NII / 2));
    return (ret >= 0) ? 0 : -1;
}
static int reqConditionCode(Iso8583Message* thisIso8583Message, Transaction* transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -2;

    byte cndCode[_LEN_CONDITION_CODE + 1] = {0};

    // cndCode[0] = 0x00;// pos condition code is always 0
    switch (transaction->cIsoMsgType) {
        // case isoEmvVerify:
        // 	cndCode[0] = 0x06;
        // 	break;
        default:
            cndCode[0] = 0x00;  // pos condition code is always 0
            break;
    }

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < 1; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request ConditionCode[", i, "]: ", cndCode[i], ", ");
    }
#endif

    int ret = iso8583Message_append(thisIso8583Message, cndCode, _LEN_CONDITION_CODE);
    return (ret >= 0) ? 0 : -1;
}
static int reqTrack2(Iso8583Message* thisIso8583Message, const Transaction* const transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -1;
    uint8_t track2Ascii[(_LEN_TRACK2 + 1) + 1] = {0};
    strcpy((char *)(track2Ascii), transaction->track2);
    int track2AsciiLength = strlen((const char *)(track2Ascii));
    fmtPad((char *)(track2Ascii), track2AsciiLength + track2AsciiLength % 2, '0');

    uint8_t* ptr = NULL;
    switch (transaction->cIsoMsgType) {
        // case isoEmvFinancial:
        // case isoEmvVerify:
        // case isoEmvReversal:
        // 	//ptr = strchr(trk2, 'D');
        // 	break;
        default:
            ptr = (uint8_t *)(strchr((const char *)(track2Ascii), '='));
            *ptr = 'D';
            break;
    }

    uint8_t track2Binary[_LEN_TRACK2] = {0};
    memset(track2Binary, 0, _LEN_TRACK2);
    int track2BinaryLength = hex2bin(track2Binary, (const char *)(track2Ascii), track2AsciiLength / 2 + track2AsciiLength % 2);
    if (track2BinaryLength < 0) return -1;
#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < _LEN_TRACK2; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Track2[", i, "]: ", track2Binary[i], ", ");
    }
#endif

    uint8_t len;
    int ret = num2bcd(&len, track2AsciiLength, 1);
    if (ret < 0) return -1;
    ret = iso8583Message_append(thisIso8583Message, &len, 1);
    if (ret < 0) return -1;
    ret = iso8583Message_append(thisIso8583Message, track2Binary, track2BinaryLength);
    return (ret >= 0) ? 0 : -1;
}
static int reqRetRefNum(Iso8583Message* thisIso8583Message, const Transaction* const transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -1;

    char rrn[_LEN_RRN + 1];
    memset(rrn, 0, sizeof(rrn));
    strcpy(rrn, transaction->referenceNumber);

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < _LEN_RRN; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request rrn[", i, "]: ", rrn[i], ", ");
    }
#endif

    int ret = iso8583Message_append(thisIso8583Message, (uint8_t*)rrn, _LEN_RRN);
    return (ret >= 0) ? 0 : -1;
}
static int reqAutIdRes(Iso8583Message* thisIso8583Message, const Transaction* const transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -1;
    char authorizationIdentificationResponse[_LEN_AUTHID_RES + 1] = {0};
    strcpy(authorizationIdentificationResponse, transaction->szAutIdRes);

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < _LEN_AUTHID_RES; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request authIdRes[", i, "]: ", autIdRes[i], ", ");
    }
#endif

    int ret = iso8583Message_append(thisIso8583Message, (uint8_t*)authorizationIdentificationResponse, _LEN_AUTHID_RES);
    return (ret >= 0) ? 0 : -1;
}
static int reqResCde(Iso8583Message* thisIso8583Message) {
    if (!thisIso8583Message) return -1;
    uint8_t responseCode[_LEN_RESCDE + 1];
    // BUGGY: responseCode defaulted to 00
    memset(responseCode, 0, sizeof(responseCode));
#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < _LEN_RESCDE; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request authIdRes[", i, "]: ", responseCode[i], ", ");
    }
#endif
    int ret = iso8583Message_append(thisIso8583Message, responseCode, _LEN_RESCDE);
    return (ret >= 0) ? 0 : -1;
}
static int reqTerminalID(Iso8583Message* thisIso8583Message, const Transaction* const transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -2;

    char terminalId[_LEN_TERMINALID + 1] = {0};
    memset(terminalId, 0, sizeof(terminalId));

    strcpy(terminalId, transaction->terminalId);
    fmtPad(terminalId, _LEN_TERMINALID, ' ');

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < _LEN_TERMINALID; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request TerminalId[", i, "]: ", terminalID[i], ", ");
    }
#endif
    int ret = iso8583Message_append(thisIso8583Message, (unsigned char*)terminalId, _LEN_TERMINALID);
    return (ret >= 0) ? 0 : -1;
}
static int reqMerchantID(Iso8583Message* thisIso8583Message, const Transaction* const transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -2;
    char merchantId[_LEN_MERCHANTID + 1] = {0};
    memset(merchantId, 0, sizeof(merchantId));
    strcpy(merchantId, transaction->merchantId);
    fmtPad(merchantId, _LEN_MERCHANTID, ' ');
#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < _LEN_MERCHANTID; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request merchantId[", i, "]: ", merchantId[i], ", ");
    }
#endif
    int ret = iso8583Message_append(thisIso8583Message, (unsigned char*)merchantId, _LEN_MERCHANTID);
    return (ret >= 0) ? 0 : -1;
}
static int reqField44(Iso8583Message* thisIso8583Message, const Transaction* const transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -2;

    char field44[_LEN_FIELD44 + 1] = {0};
    memset(field44, 0, sizeof(field44));
    memcpy(field44, "\x30\x30", strlen("\x30\x30"));
    // char temp[2 + 1] = { 0 };
    // strcpy(temp, "00");
    // bin2hex(field44, temp, 2);

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    communicationPort_usb_string_send("Rquest reqField44: ", reqField44, ", ");
#endif

    uint8_t len;
    int ret = num2bcd(&len, _LEN_FIELD44, 1);
    if (ret < 0) return -1;

    ret = iso8583Message_append(thisIso8583Message, &len, 1);
    if (ret < 0) return -1;
    ret = iso8583Message_append(thisIso8583Message, (unsigned char*)field44, _LEN_FIELD44);
    return (ret >= 0) ? 0 : -1;
}
static int reqPinBlk(Iso8583Message* thisIso8583Message, const Transaction* transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -2;

    uint8_t pinBlock[_LEN_PINBLK + 1];
    memset(pinBlock, 0, sizeof(pinBlock));
    int ret = hex2bin(pinBlock, transaction->encryptedPin1, _LEN_PINBLK);
    if (ret < 0) return -1;

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < _LEN_PINBLK; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request PinBlock[", i, "]: ", pinBlock[i], ", ");
    }
#endif
    ret = iso8583Message_append(thisIso8583Message, pinBlock, _LEN_PINBLK);
    return (ret >= 0) ? 0 : -1;
}
static int reqInvoiceNumber(Iso8583Message* thisIso8583Message, const Transaction* const transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -2;

    uint8_t invoiceNumber[_LEN_INVNUM + 1];
    memset(invoiceNumber, 0, sizeof(invoiceNumber));

    switch (transaction->cIsoMsgType) {
        // case isoEmvFinancial:
        // {
        // 	sprintf(invoiceNumber, "%d", transaction->traceNumber);
        // 	fmtPad((char*)invoiceNumber, -_LEN_INVNUM, 0x30);
        // }
        // break;
        default: {
            // BUGGY: invoiceNumber defaulted to 1234
            strcpy((char*)invoiceNumber, "1234");
            fmtPad((char*)invoiceNumber, -_LEN_INVNUM, 0x30);
        } break;
    }

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < _LEN_LLLVAR; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Length[", i, "]: ", len[i], ", ");
    }
    for (i = 0; i < _LEN_INVNUM; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Invoice Number[", i, "]: ", invNum[i], ", ");
    }
#endif

    uint8_t len[_LEN_LLLVAR + 1];
    memset(len, 0, sizeof(len));
    int ret = num2bcd(len, _LEN_INVNUM, _LEN_LLLVAR);
    if (ret < 0) return -1;
    ret = iso8583Message_append(thisIso8583Message, len + 1, _LEN_LLLVAR - 1);
    if (ret < 0) return -1;
    ret = iso8583Message_append(thisIso8583Message, invoiceNumber, _LEN_INVNUM);
    return (ret >= 0) ? 0 : -1;
}
static int reqPriData46(Iso8583Message* thisIso8583Message, const Transaction* const transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -2;

    uint8_t field46[999 + 1] = {0};
    memset(field46, 0, sizeof(field46));
    strcpy((char *)(field46), transaction->field46);

    uint8_t len[_LEN_LLLVAR + 1] = {0};
    uint8_t field46LLLVAR[_LEN_LLLVAR + 1] = {0};
    int ret = num2bcd(field46LLLVAR, strlen((const char *)(field46)), _LEN_LLLVAR);
    if (ret < 0) return -1;

    ret = iso8583Message_append(thisIso8583Message, field46LLLVAR + 1, _LEN_LLLVAR - 1);
    if (ret < 0) return -1;

    ret = iso8583Message_append(thisIso8583Message, (uint8_t*)field46, strlen((const char *)(field46)));
    return (ret >= 0) ? 0 : -1;
}
static int setDefaultField48(char* outputString, const Transaction* const transaction) {
    if (!outputString)
        return -1;
    if (!transaction)
        return -2;
    char dateTimeInFormatMMDDHHMMSS[_LEN_DATETIME + 1] = {0};
    sprintf(dateTimeInFormatMMDDHHMMSS,
            "%02d%02d%02d%02d%02d",
            (int)transaction->gregorianDateTime.month,
            (int)transaction->gregorianDateTime.day,
            (int)transaction->gregorianDateTime.hour,
            (int)transaction->gregorianDateTime.minute,
            (int)transaction->gregorianDateTime.second);

    char serial[32 + 1] = {0};
    // getTrmSerNo(serial);
    sprintf(outputString, "%s%s|%s|%s|1",
            transaction->terminalId,
            dateTimeInFormatMMDDHHMMSS,
            serial,
            /*_Version*/ "1.0.0");

    return strlen(outputString);
}
static int reqPriData54(Iso8583Message* thisIso8583Message) {
    if (!thisIso8583Message) return -1;
    char tmp[12 + 1] = {0};
    strcpy(tmp, "FFFFFFFFFFFF");
#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < _LEN_LLLVAR; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Length[", i, "]: ", len[i], ", ");
    }
    for (i = 0; i < 12; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Field54[", i, "]: ", tmp[i], ", ");
    }
#endif
    uint8_t len[_LEN_LLLVAR + 1];
    int ret = num2bcd(len, strlen(tmp), _LEN_LLLVAR);
    if (ret < 0) return -1;

    ret = iso8583Message_append(thisIso8583Message, len + 1, _LEN_LLLVAR - 1);
    if (ret < 0) return -1;

    ret = iso8583Message_append(thisIso8583Message, (unsigned char*)tmp, strlen(tmp));
    return (ret >= 0) ? 0 : -1;
}
static int reqPriData48(Iso8583Message* thisIso8583Message, const Transaction* const transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -2;
    int ret;
    uint8_t field48[_LEN_ans_999 + 1] = {0};
    //=========================================================================================================
    switch (transaction->cIsoMsgType) {
        case isoGetTerminalInformation: {
            SimpleTlv ecdTlvArray[10];
            size_t ecdTlvArrayLength = 0;
            {
                simpleTlvArray_setTagLengthValueAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, 0x40, string_length((const uint8_t *)("02")), (uint8_t *)("02"));
                ecdTlvArrayLength++;
            }
            {
                simpleTlvArray_setTagLengthValueAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, 0x01, string_length((const uint8_t *)("00")), (uint8_t *)("00"));
                ecdTlvArrayLength++;
            }
            {
                uint8_t applicationInformation[100] = {0};
                {
                    uint8_t* applicationName = (uint8_t *)("TP50");
                    uint8_t* applicationVersion = (uint8_t *)("1.0.0");
                    strcpy((char *)(applicationInformation + string_length(applicationInformation)), (const char *)(applicationName));
                    strcpy((char *)(applicationInformation + string_length(applicationInformation)), (const char *)(applicationVersion));
                }
                simpleTlvArray_setTagLengthValueAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, 0x43, string_length(applicationInformation), applicationInformation);
                ecdTlvArrayLength++;
            }
            {
                simpleTlvArray_setTagLengthValueAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, 0x6d, string_length((const uint8_t *)("0")), (uint8_t *)("0"));
                ecdTlvArrayLength++;
            }
            {
                uint8_t terrminalIp[15 + 1] = {0};
                strcpy((char *)(terrminalIp), "192.168.43.157");
                simpleTlvArray_setTagLengthValueAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, 0x35, string_length(terrminalIp), terrminalIp);
                ecdTlvArrayLength++;
            }
            {
                uint8_t deviceInformation[100 + 1] = {0};
                strcpy((char *)(deviceInformation), "TP50 TIYANYU");
                simpleTlvArray_setTagLengthValueAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, 0x44, string_length(deviceInformation), deviceInformation);
                ecdTlvArrayLength++;
            }
            {
                simpleTlvArray_setTagLengthValueAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, 0x6c, string_length((const uint8_t *)("0")), (uint8_t *)("0"));
                ecdTlvArrayLength++;
            }
            simpleTlvArray_toString(ecdTlvArray, ecdTlvArrayLength, field48, sizeof field48);
        } break;

        default:
            break;
    }
    //=========================================================================================================
    uint8_t field48LLLVAR[_LEN_LLLVAR + 1];
    memset(field48LLLVAR, 0, sizeof(field48LLLVAR));
    ret = num2bcd(field48LLLVAR, string_length(field48), _LEN_LLLVAR);
    if (ret < 0) return -1;

    ret = iso8583Message_append(thisIso8583Message, field48LLLVAR + 1, _LEN_LLLVAR - 1);
    if (ret < 0) return -1;

    // ret = iso8583Message_append(thisIso8583Message, field48, iso8583Message_getByteArrayLength(&temporaryIso8583Message));
    ret = iso8583Message_append(thisIso8583Message, field48, string_length(field48));
    return (ret >= 0) ? 0 : -1;
}
static int reqPriData55(Iso8583Message* thisIso8583Message, Transaction* transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -2;
    char field55[999 + 1] = {0};
    int field55Length = string_convert_hexstring_to_uint8array((uint8_t *)(field55), ARRAY_LENGTH(field55), (uint8_t *)(transaction->field55));

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < _LEN_LLLVAR; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Length[", i, "]: ", len[i], ", ");
    }
    for (i = 0; i < temporaryArrayLength; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Field55[", i, "]: ", field55[i], ", ");
    }
#endif
    uint8_t field55LengthLLLVAR[_LEN_LLLVAR + 1] = {0};
    int ret = num2bcd(field55LengthLLLVAR, field55Length, _LEN_LLLVAR);
    if (ret < 0) return -1;
    ret = iso8583Message_append(thisIso8583Message, field55LengthLLLVAR + 1, _LEN_LLLVAR - 1);
    if (ret < 0) return -1;
    ret = iso8583Message_append(thisIso8583Message, (unsigned char*)field55, field55Length);
    return (ret >= 0) ? 0 : -1;
}
static int reqPriData56(Iso8583Message* thisIso8583Message, const Transaction* const transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -2;
    // char field56Temp[_LEN_FIELD56 + 1] = { 0 };
    // memset(field56Temp, 0, sizeof(field56Temp));
    // memset(field56Temp, ' ', sizeof(field56Temp) - 1);
    // debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__, __LINE__, NULL, "field56Temp: %s", field56Temp);
    // debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__, __LINE__, NULL, "field56Temp length: %d", strlen(field56Temp));

    // char field56[_LEN_FIELD56] = { 0 };
    // memset(field56, 0, sizeof(field56));
    // bin2hex((unsigned char*)field56, field56Temp, _LEN_FIELD56);
    // debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__, __LINE__, NULL, "filed56: %s", field56);
    // debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__, __LINE__, NULL, "filed56 length: %d", strlen(field56));
    // ret = iso8583Message_append(req, (unsigned char*)field56, strlen(field56));

    uint8_t field56[999 + 1] = {0};
    strcpy((char *)(field56), "                             ");
#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    communicationPort_usb_string_send("Rquest filed56: ", filed56, ", ");
#endif

    int ret = iso8583Message_append(thisIso8583Message, (unsigned char*)field56, strlen((const char *)(field56)));
    return (ret >= 0) ? 0 : -1;
}
static int reqPriData60(Iso8583Message* thisIso8583Message, const Transaction* const transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -2;
    uint8_t field60[999 + 1] = {0};
    uint8_t len[_LEN_LLLVAR + 1] = {0};
    if (m_trn == isoManagement) {
        uint8_t sn[32] = "5C342043";
        strcpy((char *)(field60), "TP50");
        strcat((char *)(field60), "\\");
        strcat((char *)(field60), /*_Version*/ "1.0.0");
        strcat((char *)(field60), "\\");
        strcat((char *)(field60), (const char *)(sn));
    } else {
        sprintf((char *)(field60), "%s", "00000");
    }
#ifdef DEBUG_LEVEL_ON_ISO_8583_MESSAGE_OPERATIONS
    int i;
    for (i = 0; i < _LEN_LLLVAR; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Length[", i, "]: ", len[i], ", ");
    }
    for (i = 0; i < 127; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Field60[", i, "]: ", field60[i], ", ");
    }
#endif

    int ret = num2bcd(len, strlen((const char *)(field60)), _LEN_LLLVAR);
    if (ret < 0) return -1;

    ret = iso8583Message_append(thisIso8583Message, len + 1, _LEN_LLLVAR - 1);
    if (ret < 0) return -1;

    ret = iso8583Message_append(thisIso8583Message, (uint8_t*)field60, strlen((const char *)(field60)));
    return (ret >= 0) ? 0 : -1;
}
static int reqPriData61(Iso8583Message* thisIso8583Message, const Transaction* const transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -2;

    uint8_t field61[999 + 1] = {0};

    switch (transaction->cIsoMsgType) {
        case isoDirectCharge: {
            char szSerial[32] = "5C342043";
            char szMob[32] = "09129123656";
            memcpy(szMob, transaction->saleId, 11);
            sprintf((char *)(field61), "POS|PAX|%s|%s|%s", szSerial, szMob, "01234567");
        } break;
            //=============================================================================================================================

            // 	case isoEmvFinancial:
            // 	case isoEmvVerify:
            // 	{
            // 		char field61[8] = { 0 };
            // 		ret = num2bcd(len, 8, _LEN_LLVAR);
            // 		CHECK(ret > 0, lblKO);
            //
            // 		ret = iso8583Message_append(thisIso8583Message, len, _LEN_LLVAR);
            // 		CHECK(ret >= 0, lblKO);
            //
            // 		ret = iso8583Message_append(thisIso8583Message, (unsigned char*)field61, ARRAY_LENGTH(field61));
            // 		CHECK(ret >= 0, lblKO);
            //
            // #ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
            // 		int i;
            // 		for (i = 0; i < _LEN_LLVAR; i++) {
            // 			communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Length[", i, "]: ", len[i], ", ");
            // 		}
            // #endif
            // 	return 0;
            // 	}
            // 	break;
            //=============================================================================================================================
        default: {
            char serial[64] = "5C342043";
            sprintf((char *)(field61), "mpos|D200|%s|%s|0|0|0", serial, transaction->field46);
        } break;
    }

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < _LEN_LLVAR; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Length[", i, "]: ", len[i], ", ");
    }
#endif
    uint8_t field61LengthLLVAR[_LEN_LLVAR + 1];

    int ret = num2bcd(field61LengthLLVAR, strlen((const char *)(field61)), _LEN_LLVAR);
    if (ret < 0) return -1;

    ret = iso8583Message_append(thisIso8583Message, field61LengthLLVAR, _LEN_LLVAR);
    if (ret < 0) return -1;

    ret = iso8583Message_append(thisIso8583Message, (unsigned char*)field61, strlen((const char *)(field61)));
    return (ret >= 0) ? 0 : -1;
}
static int reqPriData62(Iso8583Message* thisIso8583Message, const Transaction* const transaction) {
    if (!thisIso8583Message) return -1;
    if (!transaction) return -2;

    uint8_t field62[_LEN_ans_999 + 1];
    memset(field62, 0, sizeof(field62));

    switch (transaction->cIsoMsgType) {
        case isoGetTerminalInformation: {
            uint8_t posCode[2 + 1] = "14";
            strcpy((char *)(field62 + string_length(field62)), (const char *)(posCode));
            uint8_t functionCode[3 + 1] = "995";
            strcpy((char *)(field62 + string_length(field62)), (const char *)(functionCode));
            uint8_t serialNumber[12 + 1] = {0};
            strcpy((char *)(serialNumber), "010959425498");
            fmtPad((char*)serialNumber, -(int)(sizeof(serialNumber) - 1), '0' /*0x30*/);
            strcpy((char *)(field62 + string_length(field62)), (const char *)(serialNumber));
        } break;
        // case isoEmvFinancial:
        // {
        // 	sprintf(invoiceNumber, "%d", transaction->traceNumber);
        // 	fmtPad((char*)invoiceNumber, -_LEN_INVNUM, 0x30);
        // }
        // break;
        default: {
            strcpy((char*)field62, "1234");
            fmtPad((char*)field62, -_LEN_INVNUM, '0' /*0x30*/);
        } break;
    }

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < _LEN_LLLVAR; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Length[", i, "]: ", len[i], ", ");
    }
    for (i = 0; i < string_length(field62); i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Invoice Number[", i, "]: ", invNum[i], ", ");
    }
#endif

    uint8_t len[_LEN_LLLVAR + 1];
    memset(len, 0, sizeof(len));
    int ret = num2bcd(len, string_length(field62), _LEN_LLLVAR);
    if (ret < 0) return -1;
    ret = iso8583Message_append(thisIso8583Message, len + 1, _LEN_LLLVAR - 1);
    if (ret < 0) return -1;
    ret = iso8583Message_append(thisIso8583Message, field62, string_length(field62));
    return (ret >= 0) ? 0 : -1;
}
static int reqPriData63(Iso8583Message* thisIso8583Message, Transaction* pti) {
    int ret;
    uint8_t field63LengthLLLVAR[_LEN_LLLVAR + 1];
    uint8_t dAd[999 + 1];
    Iso8583Message iso8583MessageTemporory;
    uint8_t tmp[999 + 1];

    memset(tmp, 0, sizeof(tmp));
    iso8583Message_iso8583Message(&iso8583MessageTemporory, dAd, sizeof(tmp));

    // if (m_trn != isoOilInq && m_trn != isoOilBalance && m_trn != isoOilSale && m_trn != isoGasSale && m_trn != isoGasMenu) {
    //	iso8583Message_append(&iso8583MessageTemporory, "99", strlen("99"));
    // }
    switch (m_trn) {
        default:
            iso8583Message_append(&iso8583MessageTemporory, (const unsigned char *)("99"), strlen("99"));
            break;
    }
    //--------------------------------------------------------------------------------

    switch (m_trn) {
        case isoSale:
        case isoNormalCharge:
        case isoReversalCharge:
        case isoReversal:
        case isoDirectCharge: {
            strcpy((char *)(tmp), "KH060000");
            getTrmSerNo((char *)(tmp + strlen((const char *)(tmp))));

            ret = num2bcd(field63LengthLLLVAR, strlen((const char *)(tmp)), _LEN_LLLVAR);
            if (ret < 0) return -1;
            ret = iso8583Message_append(&iso8583MessageTemporory, field63LengthLLLVAR + 1, _LEN_LLLVAR - 1);
            if (ret < 0) return -1;
            ret = iso8583Message_append(&iso8583MessageTemporory, (unsigned char*)tmp, strlen((const char *)(tmp)));
            if (ret < 0) return -1;

            strcpy((char *)(tmp), "KH10037");
            ret = num2bcd(field63LengthLLLVAR, strlen((const char *)(tmp)), _LEN_LLLVAR);
            if (ret < 0) return -1;
            ret = iso8583Message_append(&iso8583MessageTemporory, field63LengthLLLVAR + 1, _LEN_LLLVAR - 1);
            if (ret < 0) return -1;
            ret = iso8583Message_append(&iso8583MessageTemporory, (unsigned char*)tmp, strlen((const char *)(tmp)));
            if (ret < 0) return -1;
            //========================================================================================================================
        } break;
    }

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int i;
    for (i = 0; i < _LEN_LLLVAR; i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Length[", i, "]: ", field63LengthLLLVAR[i], ", ");
    }
    for (i = 0; i < sizeof(dAd); i++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Field63[", i, "]: ", dAd[i], ", ");
    }
#endif
    ret = num2bcd(field63LengthLLLVAR, iso8583Message_getByteArrayLength(&iso8583MessageTemporory), _LEN_LLLVAR);
    if (ret < 0) return -1;

    ret = iso8583Message_insertData(&iso8583MessageTemporory, 0, field63LengthLLLVAR + 1, _LEN_LLLVAR - 1);
    if (ret < 0) return -1;

    ret = num2bcd(field63LengthLLLVAR, iso8583Message_getByteArrayLength(&iso8583MessageTemporory), _LEN_LLLVAR);
    if (ret < 0) return -1;

    ret = iso8583Message_append(thisIso8583Message, field63LengthLLLVAR + 1, _LEN_LLLVAR - 1);
    if (ret < 0) return -1;

    ret = iso8583Message_append(thisIso8583Message, dAd, iso8583Message_getByteArrayLength(&iso8583MessageTemporory));
    return (ret >= 0) ? 0 : -1;
}
//=========================================================================================================================
int Asc2Hex(char* Dest, char* Src, int SrcLen) {
    int i = 0;
    int temp = 0;
    char szTemp[10] = {0};

    for (i = 0; i < SrcLen / 2; i++) {
        memset(szTemp, 0, sizeof(szTemp));
        memcpy(szTemp, Src + i * 2, 2);
        /*sscanf(Src + i * 2,"%02X", &temp);*/
        sscanf(szTemp, "%02X", &temp);
        Dest[i] = temp;
    }
    return true;
}
int Hex2Asc(char* Dest, char* Src, int SrcLen) {
    int i = 0;
    for (i = 0; i < SrcLen; i++) {
        sprintf(Dest + i * 2, "%02X", (unsigned char)Src[i]);
    }
    Dest[i * 2] = 0;
    return true;
}
void calcualteMacData(unsigned char* _ResultMac, unsigned char* _Data, int _DataLen, unsigned char* _Key) {
    int i = 0;
    int j = 0;
    char _DataBlock[8] = {0};
    char _Result[8] = {0};

    char _LeftMacKey[8] = {0};
    char _RightMacKey[8] = {0};

    int _Remain = _DataLen % 8;
    int _LoopCount = _DataLen / 8;

    memcpy(_LeftMacKey, _Key + 0, 8);
    memcpy(_RightMacKey, _Key + 8, 8);

    if (_Remain == 0) {
        _LoopCount--;
        _Remain = 8;
    }

    memcpy(_Result, _Data, 8);

    {
        char result[16 + 1] = {0};
        char leftKey[16 + 1] = {0};
        Hex2Asc(result, _Result, sizeof(_Result));
        Hex2Asc(leftKey, _LeftMacKey, sizeof(_LeftMacKey));
        des_Encrypte((unsigned char *)(result), (unsigned char *)(leftKey));
        memset(_Result, 0, sizeof(_Result));
        Asc2Hex(_Result, result, strlen(result));
    }

    for (i = 1; i < _LoopCount; i++) {
        memset(_DataBlock, 0, sizeof(_DataBlock));
        memcpy(_DataBlock, _Data + i * 8, 8);

        for (j = 0; j < 8; j++) {
            _DataBlock[j] ^= _Result[j];
        }

        memset(_Result, 0, sizeof(_Result));
        memcpy(_Result, _DataBlock, 8);

        {
            char result[16 + 1] = {0};
            char leftKey[16 + 1] = {0};
            Hex2Asc(result, _Result, sizeof(_Result));
            Hex2Asc(leftKey, _LeftMacKey, sizeof(_LeftMacKey));
            des_Encrypte((unsigned char *)(result), (unsigned char *)(leftKey));
            memset(_Result, 0, sizeof(_Result));
            Asc2Hex(_Result, result, strlen(result));
        }
    }

    memset(_DataBlock, 0, sizeof(_DataBlock));
    memcpy(_DataBlock, _Data + _DataLen - _Remain, _Remain);

    for (j = 0; j < 8; j++) {
        _DataBlock[j] ^= _Result[j];
    }

    memset(_Result, 0, sizeof(_Result));
    memcpy(_Result, _DataBlock, 8);

    {
        char result[16 + 1] = {0};
        char leftKey[16 + 1] = {0};
        Hex2Asc(result, _Result, sizeof(_Result));
        Hex2Asc(leftKey, _LeftMacKey, sizeof(_LeftMacKey));
        des_Encrypte((unsigned char *)(result), (unsigned char *)(leftKey));
        // memset(_Result, 0, sizeof(_Result));
        Asc2Hex(_Result, result, strlen(result));
    }
    {
        char result[16 + 1] = {0};
        char rightKey[16 + 1] = {0};
        Hex2Asc(result, _Result, sizeof(_Result));
        Hex2Asc(rightKey, _RightMacKey, sizeof(_RightMacKey));
        des_Decrypte((unsigned char *)(result), (unsigned char *)(rightKey));
        // memset(_Result, 0, sizeof(_Result));
        Asc2Hex(_Result, result, strlen(result));
    }
    {
        char result[16 + 1] = {0};
        char leftKey[16 + 1] = {0};
        Hex2Asc(result, _Result, sizeof(_Result));
        Hex2Asc(leftKey, _LeftMacKey, sizeof(_LeftMacKey));
        des_Encrypte((unsigned char *)(result), (unsigned char *)(leftKey));
        // memset(_Result, 0, sizeof(_Result));
        Asc2Hex(_Result, result, strlen(result));
    }
    memset(_ResultMac, 0, sizeof(_Result));
    memcpy(_ResultMac, _Result, 8);
}
//=========================================================================================================================
static int reqMac(Iso8583Message* thisIso8583Message) {
    unsigned char macKey[16] = {
        0xDB, 0x4D, 0xA9, 0xAC, 0x3D, 0xBD, 0xA9, 0x48,
        0x08, 0xD8, 0x69, 0xC8, 0x03, 0xDB, 0x59, 0xC2};
    // char macKey1[] = "DB4DA9AC3DBDA94808D869C803DB59C2";

    //=====================================================================================================================
    char macData[8] = {0};
    calcualteMacData((unsigned char *)(macData), thisIso8583Message->__byte__array__ + 5, thisIso8583Message->__byte__array__length__ - 5, macKey);
#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
    int j;
    for (j = 0; j < sizeof(macData); j++) {
        communicationPort_usb_characterArray_sendElementAsHexaDecimal("macData[", j, "]: ", macData[j], ",");
    }
#endif
    //=====================================================================================================================

    int ret = iso8583Message_append(thisIso8583Message, (const unsigned char *)(macData), _LEN_MAC);
    return (ret >= 0) ? 0 : -1;
}
int findRightDFT(const Transaction* pti) {
    int i;

    for (i = isoBeg; i < isoEnd; i++) {
        int iMTI = atoi(dftPmf[i]._isoReqMsgId);
        int iPrc = atoi(dftPmf[i]._isoPrcCde);

        if (iMTI == pti->messageTypeId && iMTI == 220) {
            return dftPmf[i]._isoTraTyp;
        }
        if (iMTI == pti->messageTypeId && iPrc == pti->processCode) {
            return dftPmf[i]._isoTraTyp;
        }
    }
    return -1;
}
// #define _Debug_PRT_
void prtS(const char* s) {
    // DEBUG(s);
}
uint8_t* iso8583Message_toHexString(Iso8583Message* thisIso8583Message, uint8_t* outputHexString, size_t outputHexStringTotalCapacity) {
    if (!thisIso8583Message || !outputHexString || ((int16_t)outputHexStringTotalCapacity) < (2 * (2 + thisIso8583Message->__byte__array__length__))) {
        return outputHexString ? outputHexString : NULL;
    }
    uint8_t length[2] = {0};
    length[0] = ((char*)&thisIso8583Message->__byte__array__length__)[1];
    length[1] = ((char*)&thisIso8583Message->__byte__array__length__)[0];
    if (outputHexStringTotalCapacity >= 4)
        bin2hex((char *)(outputHexString + string_length(outputHexString)), (uint8_t*)length, 2);
    bin2hex((char *)(outputHexString + string_length(outputHexString)), thisIso8583Message->__byte__array__, thisIso8583Message->__byte__array__length__);
    return outputHexString;
}
int iso8583Message_pack(Iso8583Message* iso8583Message, Transaction* transaction) {
    if (!iso8583Message || !transaction) return -1;
    int ret = 0;
    {
        if (isoEnd <= transaction->cIsoMsgType || transaction->cIsoMsgType <= isoBeg) {
            return -1;
        }
        transaction->messageTypeId = atoi(dftPmf[transaction->cIsoMsgType - 1]._isoReqMsgId);
        if (transaction->cIsoMsgType != isoManagement) {
            transaction->processCode = atoi(dftPmf[transaction->cIsoMsgType - 1]._isoPrcCde);
        }
        m_trn = transaction->cIsoMsgType;
    }
    //  m_trn = findRightDFT(transaction);
    //  CHECK(m_trn > 0, lblKO);

    char trnName[_LEN_TRN_NAME + 1];
    strcpy(trnName, dftPmf[m_trn - 1]._isoTrnNme);
    //-----------------------------------------------------------------------------------------------------------------------------
    // tpdu header
    ret = reqTpdu(iso8583Message);
    if (ret < 0) {
        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set tpdu"), NULL);
        return -1;
    }
    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set tpdu"), NULL);
    //-----------------------------------------------------------------------------------------------------------------------------
    // message type id
    ret = reqMsgTypId(iso8583Message);
    if (ret < 0) {
        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set mti"), NULL);
        return -1;
    }
    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set mti"), NULL);
    //-----------------------------------------------------------------------------------------------------------------------------
    // bitmap
    unsigned char bmp[_LEN_MSG_BMP];
    ret = reqBmp(iso8583Message, bmp, transaction->field46);
    if (ret < 0) {
        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set bitmap"), NULL);
        return -1;
    }
    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set bitmap"), NULL);
    //-----------------------------------------------------------------------------------------------------------------------------
    // insert fileds
    unsigned char bitNumber = 1;
    while (++bitNumber <= 64) {
        //  for(bitNumber = 2; bitNumber <= _LEN_MSG_BMP*8; bitNumber++) {
        if (bitTest(bmp, bitNumber)) {
            debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("bitNumber: %d"), bitNumber);
            switch (bitNumber) {
                case 1:
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("secondary bitmap exist"), NULL);
                    break;
                case 2:  //<! Primary Acct Num.
                    ret = reqPan(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set pan"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set Pan"), NULL);
                    break;

                case 3:  //<! Processing Code
                    ret = reqPrcCde(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set processingCode"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set processing code"), NULL);
                    break;

                case 4:  //<! Amount, Trans.
                    ret = reqAmount(iso8583Message, (uint8_t *)(transaction->amount));
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set amount"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set amount"), NULL);
                    break;

                case 7:
                    ret = reqCurrentDateTime(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set field 7"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set field 7"), NULL);
                    break;

                case 11:  //<! Systems Trace No
                    ret = reqSequenceNumber(iso8583Message, transaction->traceNumber);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set stan"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set stan"), NULL);
                    break;

                case 12:  //<! Time, Local Trans.
                    ret = reqCurrentTime(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set time local"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set time local"), NULL);
                    break;

                case 13:  //<! Date, Local Trans.
                    ret = reqCurrentDate(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set date local code"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set date local code"), NULL);
                    break;

                case 14:  //<! Date, Expiration
                    ret = reqExpiryDate(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set expiration date"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set expiration date"), NULL);
                    break;

                case 22:  //<! POS Entry Mode
                    ret = reqEntryMode(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set pos entry mode"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set pos entry mode"), NULL);
                    break;

                case 24:  //<! NII
                    ret = reqNii(iso8583Message);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set nii"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set nii"), NULL);
                    break;

                case 25:  //<! POS Condition Code
                    ret = reqConditionCode(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set condition code"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set condition code"), NULL);
                    break;

                case 35:  //<! Track 2 Data
                    ret = reqTrack2(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set track 2"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set track 2"), NULL);
                    break;

                case 37:  //<! Retrieval Ref. No.
                    strcpy(transaction->referenceNumber, "999999999999");
                    ret = reqRetRefNum(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set reference number"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set reference number"), NULL);
                    break;

                case 38:  //<! Auth. Id. Response
                    ret = reqAutIdRes(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set authorization id"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set authorization id"), NULL);
                    break;

                case 39:  //<! Response Code
                    ret = reqResCde(iso8583Message);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set response code"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set response code"), NULL);
                    break;

                case 41:  //<! Terminal Id
                    ret = reqTerminalID(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set terminal id"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set terminal id"), NULL);
                    break;

                case 42:  //<! Card Acq. Id
                    ret = reqMerchantID(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set acquire"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set card acquire"), NULL);
                    break;

                case 44:  //<! Card Acq. Id
                    ret = reqField44(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set 44"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set field 44"), NULL);
                    break;

                case 46:
                    ret = reqPriData46(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set 46"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set field 46"), NULL);
                    break;

                case 48:
                    ret = reqPriData48(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set 48"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set field 48"), NULL);
                    break;

                case 52:  //<! PIN Data
                    ret = reqPinBlk(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set pin block"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set pin1 block"), NULL);
                    break;

                case 54:
                    ret = reqPriData54(iso8583Message);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set 54"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set field 54"), NULL);
                    break;

                case 55:
                    ret = reqPriData55(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set 55"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set field 55"), NULL);
                    break;

                case 56:
                    ret = reqPriData56(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set 56"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set field 56"), NULL);
                    break;

                case 60:  //<! Private Use
                    ret = reqPriData60(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set 60"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set field 60"), NULL);
                    break;

                case 61:  //<! Private Use
                    ret = reqPriData61(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set 61"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set field 61"), NULL);
                    break;

                case 62:  //<! Private Use
                    ret = reqPriData62(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set 62"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set field 62"), NULL);
                    break;

                case 63:  //<! Private Use
                    ret = reqPriData63(iso8583Message, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set 63"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set field 63"), NULL);
                    break;

                case 64:  //<! Message Auth. Code
                    ret = reqMac(iso8583Message);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("not set 64"), NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("set field 64"), NULL);
                    break;

                default:  //<! No function assigned ,error
                          // goto lblKO;

                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("No function assigned ,error"), NULL);
                    return -1;
            }
        }
    }

#ifdef DEBUG_LEVEL_ON_ISO8583
    {
        // iso8583_debug(iso8583Message);
        uint8_t hexString[1024 + 1] = {0};
        iso8583Message_toHexString(iso8583Message, hexString, ARRAY_LENGTH(hexString));
        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("hexString: %s"), hexString);
        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("------------->>>>>>>>>>>>>>>>>>>>>>>>"));
    }
#endif
    return 0;
}
uint16_t iso8583Message_packTransactionToUint8Array(Transaction* thisTransaction, uint8_t outputByteArray[], uint16_t outputByteArrayTotalLength) {
    if (!thisTransaction || !outputByteArray || ((int64_t)outputByteArrayTotalLength) <= 0) {
        return 0;
    }
    Iso8583Message iso8583Message = {0};
    iso8583Message_iso8583Message(&iso8583Message, outputByteArray + 2, outputByteArrayTotalLength - 2);
    int ret = iso8583Message_pack(&iso8583Message, thisTransaction);
    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("ret: %s"), string_boolalpha((ret >= 0)));
    if (ret < 0) return 0;
    iso8583Message_packLengthIntoSendingBuffer(&iso8583Message, outputByteArray, 2);
    uint16_t outputByteArrayRealLength = iso8583Message.__byte__array__length__ + 2;
    return outputByteArrayRealLength;
}
//==================================================================================================
static int resTpdu(const uint8_t* res, uint8_t outputTpdu[], size_t outputTpduTotalCapacity) {
    if (!res || !outputTpdu || outputTpduTotalCapacity < _LEN_TPDU) return -1;
    uint8_t recievedTpdu[_LEN_TPDU + 1] = {0};

    /*
     * tpdu is consisted of 3 section;
     * byte 0; is always 0x60
     * byte 1,2; destination nii
     * byte 3,4; source nii
     */

    // tpduCalc[0] = 0x60;
    // // BUGGY: tpdu is set to
    // recievedTpdu[1] = 0x12;
    // recievedTpdu[2] = 0x75;
    // recievedTpdu[3] = 0x33;
    // recievedTpdu[4] = 0x00;

    memset(outputTpdu, 0, outputTpduTotalCapacity);
    memcpy(outputTpdu, res, _LEN_TPDU);

    // memcpy(recievedTpdu, res, _LEN_TPDU);
    // return (memcmp(recievedTpdu, res, _LEN_TPDU) == 0) ? _LEN_TPDU : -1;
    return (memcmp(outputTpdu, res, _LEN_TPDU) == 0) ? _LEN_TPDU : -1;
}
static int resMsgTypId(const uint8_t* res, uint8_t messageTypeIndicator[], size_t messageTypeIndicatorTotalCapacity) {
    if (!res || !messageTypeIndicator || messageTypeIndicatorTotalCapacity < _LEN_MSG_TYPE) return -1;
    char msgType[(2 * _LEN_MSG_TYPE) + 1] = {0};
    memset(msgType, 0, sizeof(msgType));
    int ret = bin2hex(msgType, res, _LEN_MSG_TYPE);
    if (ret < 0) return -1;
    if (strcmp(msgType, dftPmf[m_trn - 1]._isoResMsgId) != 0) {
        return -1;
    }
    memset(messageTypeIndicator, 0, messageTypeIndicatorTotalCapacity);
    memcpy(messageTypeIndicator, res, _LEN_MSG_TYPE);

    return _LEN_MSG_TYPE;
}
static int resBmp(const uint8_t* res, uint8_t bmp[], size_t bmpTotalLength) {
    if (!res || !bmp || bmpTotalLength < _LEN_MSG_BMP) return -1;
    memset(bmp, 0, bmpTotalLength);
    memcpy(bmp, res, _LEN_MSG_BMP);
    return _LEN_MSG_BMP;
}
static int resPan(const uint8_t* res, Transaction* inputTransaction) {
    if (!res || !inputTransaction) return -1;

    uint8_t inputPan[_LEN_PAN + 1] = {0};
    magneticCard_getCardNumberByTrack2(inputPan,ARRAY_LENGTH(inputPan),(uint8_t *)(inputTransaction->track2));

    uint8_t panString[_LEN_PAN + 1] = {0};
    int ret = bin2hex((char *)(panString), res, _LEN_PAN / 2);
    if (ret < 0) return -1;

    if (memcmp(panString + 2, inputPan, _LEN_PAN / 2) != 0)
        return -1;
    return _LEN_PAN / 2;
}
static int resPrcCde(const uint8_t* res, Transaction* transaction) {
    if (!res || !transaction) return -1;
    uint8_t processCodeString[(_LEN_PRCCDE * 2) + 1] = {0};
    sprintf((char *)(processCodeString), "%06d", transaction->processCode);

    uint8_t prcCde[_LEN_PRCCDE + 1] = {0};
    hex2bin(prcCde, (const char *)(processCodeString), _LEN_PRCCDE);
    return (memcmp(prcCde, res, _LEN_PRCCDE) == 0) ? _LEN_PRCCDE : -1;
}
static int resAmount(const uint8_t* res, char* pAmt) {
    if (!res) return -1;
    if (!pAmt) return -1;

    char amt[_LEN_AMT + 1];
    memset(amt, 0, sizeof(amt));

    int ret = bin2hex(amt, res, _LEN_AMT / 2);
    if (ret < 0) return -1;

    // we need this amount
    strcpy(pAmt, amt);

    return _LEN_AMT / 2;
}
static int resField7(const uint8_t* res, char* pData) {
    if (!res) return -1;
    if (!pData) return -1;
    char data[_LEN_FIELD7 + 1];
    memset(data, 0, sizeof(data));
    int ret = bin2hex(data, res, _LEN_FIELD7 / 2);
    if (ret < 0) return -1;
    strcpy(pData, data);
    return _LEN_FIELD7 / 2;
}
static int resSequenceNumber(const uint8_t* res, unsigned long traceNumber) {
    if (!res) return -1;
    unsigned long stan = traceNumber;
    uint8_t seqNum[_LEN_SEQ_NUM + 1] = {0};
    int ret = num2bcd(seqNum, stan, _LEN_SEQ_NUM);
    if (ret < 0) return -1;
    if (memcmp(seqNum, res, _LEN_SEQ_NUM) != 0) {
        return -1;
    }
    return _LEN_SEQ_NUM;
}
static int resCurrentTime(const uint8_t* res, Transaction* pti) {
    if (!res) return -1;
    if (!pti) return -1;
    enum { size = 3 };
    switch (m_trn) {
        case isoManagement:
        case isoVerify:
        case isoReversal:
        case isoReversalCharge:
            return size;
    }
    // terminal_getDateTime(&dt);
    DateTime dt;
    memcpy(&dt, &pti->gregorianDateTime, sizeof(dt));

    char time[(size * 2) + 1] = {0};
    int ret = bin2hex(time, res, size);
    if (ret <= 0)
        return -1;

    char timeHou[3];
    strncpy(timeHou, time + 0, 2);
    timeHou[2] = '\0';

    char timeMin[3];
    strncpy(timeMin, time + 2, 2);
    timeMin[2] = '\0';

    char timeSec[3];
    strncpy(timeSec, time + 4, 2);
    timeSec[2] = '\0';

    dt.hour = atoi(timeHou);
    dt.minute = atoi(timeMin);
    dt.second = atoi(timeSec);

    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Setting Time"), NULL);
    // terminal_setDateTime(&dt);
    memcpy(&pti->gregorianDateTime, &dt, sizeof(dt));
    return size;
}
static int resCurrentDate(const uint8_t* res, Transaction* pti) {
    if (!res) return -1;
    if (!pti) return -1;

    enum { size = 2 };
    switch (m_trn) {
        case isoManagement:
        case isoVerify:
        case isoReversal:
        case isoReversalCharge:
            return size;
    }

    uint8_t date[(size * 2) + 1] = {0};
    int ret = bin2hex((char *)(date), res, size);
    if (ret < 0) return -1;

    DateTime dt;
    // memcpy(datTim + 4, date, size * 2);
    //  terminal_getDateTime(&dt);
    memcpy(&dt, &pti->gregorianDateTime, sizeof(dt));

    uint8_t dateMon[3] = {0};
    strncpy((char *)(dateMon), (const char *)(date), 2);
    dateMon[2] = '\0';

    uint8_t dateDay[3] = {0};
    strncpy((char *)(dateDay), (const char *)(date + 2), 2);
    dateDay[2] = '\0';

    dt.month = atoi((const char *)(dateMon));
    dt.day = atoi((const char *)(dateDay));

    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Setting Date"), NULL);
    // terminal_setDateTime(&dt);
    memcpy(&pti->gregorianDateTime, &dt, sizeof(dt));
    dateTime_convertDateFromGregorianToPersian(&pti->solarDateTime, &pti->gregorianDateTime);
    return size;
}
static int resEntryMode(const uint8_t* res) {
    if (!res) return -1;
    return _LEN_ENT_MODE;
}
static int resNii(const uint8_t* res) {
    if (!res) return -1;
    return _LEN_NII / 2;
}
static int resConditionCode(const uint8_t* res) {
    if (!res) return -1;
    if (res[0] != 0x00) {  // pos condition code is always 0
        return -1;
    }
    return 1;
}
static int resPriData35(const uint8_t* res) {
    if (!res) return -1;
    uint8_t lenAd[_LEN_LLVAR + 1] = {0};
    memcpy(lenAd, res, _LEN_LLVAR);
    unsigned long len;
    int ret = bcd2num(lenAd, &len, 1);
    if (ret < 0) return -1;
    return (int)(len + 1) / 2 + _LEN_LLVAR - 1;
}
static int resRetRefNum(const uint8_t* res, uint8_t* sRefrenceNum) {
    if (!res) return -1;
    if (!sRefrenceNum) return -1;
    uint8_t rrn[_LEN_RRN + 1] = {0};
    memset(rrn, 0, _LEN_RRN + 1);
    memcpy(rrn, res, _LEN_RRN);
    // BUGGY: if needed to save rrn do it now
    strcpy((char *)(sRefrenceNum), (const char *)(rrn));
    return _LEN_RRN;
}
static int resAutIdRes(const uint8_t* res, uint8_t* sAutIdRes) {
    if (!res) return -1;
    if (!sAutIdRes) return -1;
    uint8_t autIdRes[_LEN_AUTHID_RES + 1];
    memset(autIdRes, 0, _LEN_AUTHID_RES + 1);
    memcpy(autIdRes, res, _LEN_AUTHID_RES);
    // BUGGY: if needed to save AuthIDRes do it now
    strcpy((char *)(sAutIdRes), (const char *)(autIdRes));
    return _LEN_AUTHID_RES;
}
static int resResCde(const uint8_t* res, int* pResCode) {
    if (!res) return -1;
    if (!pResCode) return -1;
    uint8_t resCde[_LEN_RESCDE + 1];
    memset(resCde, 0, sizeof(resCde));
    memcpy(resCde, res, _LEN_RESCDE);
    //// BUGGY: if needed to save response code, do it now
    int ret = atoi((const char *)(resCde));
    *pResCode = ret;
    return _LEN_RESCDE;
}
static int resTerminalID(const uint8_t* res, char* termId) {
    if (!res) return -1;
    if (!termId) return -1;
    uint8_t terminalID[_LEN_TERMINALID + 1] = {0};

    // BUGGY: check terminal ID here
    if (m_trn == isoNormalCharge ||
        m_trn == isoReversalCharge ||
        m_trn == isoVerifyCharge ||
        m_trn == isoDirectCharge) {
        // strcpy((char*)terminalID, terminalConfig_getChargeTerminalId());
    } else if (m_trn == isoManagement) {
        // strcpy((char*)terminalID, "10000001");
    } else if (m_trn == isoVerify || m_trn == isoReversal) {
        // strcpy((char*)terminalID, termId);
    } else {
        strcpy((char*)terminalID, termId);  // 990508MM
    }
    fmtPad((char*)terminalID, _LEN_TERMINALID, '\x20');
    if (memcmp(terminalID, res, _LEN_TERMINALID) != 0) {
        return -1;
    }

    return _LEN_TERMINALID;
}
static int resMerchantID(const uint8_t* res, uint8_t* merchantId) {
    if (!res) return -1;
    if (!merchantId) return -1;
    uint8_t merchantID[_LEN_MERCHANTID + 1] = {0};
    // BUGGY:
    switch (m_trn) {
        case isoNormalCharge:
        case isoReversalCharge:
        case isoVerifyCharge:
        case isoDirectCharge:
            // strcpy((char*)merchantID, terminalConfig_getChargeMerchantId());
            break;
        case isoManagement:
            // strcpy((char*)merchantID, "000000000000000");
            break;
        case isoVerify:
        case isoReversal:
            // strcpy((char*)merchantID, merchantId);
            break;
        default:
            strcpy((char*)merchantID, (const char *)(merchantId));
            break;
    }

    fmtPad((char*)merchantID, _LEN_MERCHANTID, '\x20');

    if (memcmp(merchantID, res, _LEN_MERCHANTID) != 0) {
        return -1;
    }
    return _LEN_MERCHANTID;
}
static int resPriData46(const uint8_t* res, uint8_t* _F46) {
    if (!res) return -1;
    if (!_F46) return -1;
    uint8_t lenAd[_LEN_LLVAR + 1] = {0};
    memcpy(lenAd, res, _LEN_LLVAR);
    unsigned long len;
    int ret = bcd2num(lenAd, &len, _LEN_LLVAR);
    if (ret < 0) return -1;

    memcpy(_F46, res + 2, len);
    return len + _LEN_LLVAR;
}
static int resPriData48(const uint8_t* res, uint8_t* _F48) {
    if (!res) return -1;
    if (!_F48) return -1;
    uint8_t lenAd[_LEN_LLVAR + 1] = {0};
    memcpy(lenAd, res, _LEN_LLVAR);
    unsigned long len;
    int ret = bcd2num(lenAd, &len, _LEN_LLVAR);
    if (ret < 0) return -1;

    memcpy(_F48, res + 2, len);
    return len + _LEN_LLVAR;
}
static int resPriData54(const uint8_t* res) {
    if (!res) return -1;
    uint8_t lenAd[_LEN_LLLVAR + 1] = {0};
    memcpy(lenAd, res, _LEN_LLLVAR);
    unsigned long len;
    int ret = bcd2num(lenAd, &len, _LEN_LLLVAR);
    if (ret < 0) return -1;

    // printBuffer(res,len + lenLLLVAR -1,"54");
    return len + _LEN_LLLVAR - 1;
}
static int resPriData55(const uint8_t* res) {
    if (!res) return -1;
    uint8_t lenAd[_LEN_LLLVAR + 1];
    memcpy(lenAd, res, _LEN_LLLVAR);
    unsigned long len;
    int ret = bcd2num(lenAd, &len, _LEN_LLLVAR);
    if (ret < 0) return -1;

    // printBuffer(res,len + lenLLLVAR -1,"54");
    return len + _LEN_LLLVAR - 1;
}
static int resPriData60(const uint8_t* res, Transaction* pti) {
    if (!res) return -1;
    if (!pti) return -1;

    uint8_t lenAd[_LEN_LLLVAR + 1] = {0};
    memcpy(lenAd, res, _LEN_LLVAR);
    unsigned long len;
    int ret = bcd2num(lenAd, &len, _LEN_LLVAR);
    if (ret < 0) return -1;

    int idx = 0;
    idx += _LEN_LLVAR;
    idx++;  // pass number of pin count

    uint8_t lenASerial[_LEN_LLVAR + 1];
    memset(lenASerial, 0, sizeof(lenASerial));
    memcpy(lenASerial, res + idx, 1);
    unsigned long lenSerial;
    ret = bcd2num(lenASerial, &lenSerial, 1);
    if (ret < 0) return -1;
    idx++;  // pass  len serial

    uint8_t lenAPin[_LEN_LLVAR + 1];
    memset(lenAPin, 0, sizeof(lenAPin));
    memcpy(lenAPin, res + idx, 1);
    unsigned long lenPin;
    ret = bcd2num(lenAPin, &lenPin, 1);
    if (ret < 0) return -1;
    idx++;  // pass len pin

    uint8_t tmp[_LEN_CHARGE + 1];
    memset(tmp, 0, sizeof(tmp));
    unsigned long lenTemp = lenSerial / 2;
    if (lenSerial % 2)
        lenTemp++;
    bin2hex((char*)tmp, res + idx, lenTemp);
    tmp[lenSerial] = 0;
    // BUGGY: if needed to save charge serial do it here
    strcpy(pti->serialCode, (const char *)((uint8_t*)tmp));

    idx += lenTemp;

    lenTemp = lenPin / 2;
    if (lenPin % 2)
        lenTemp++;
    memset(tmp, 0, _LEN_CHARGE + 1);
    uint8_t tmpPin[_LEN_CHARGE + 1];
    memset(tmpPin, 0, sizeof(tmpPin));
    memcpy(tmp, res + idx, lenTemp);
    uint8_t key[_LEN_KEY + 1] = {0};  // BUGGY: voucher key is set to "\x11\x11\x11\x11\x11\x11\x11\x11"
    strcpy((char*)key, "\x11\x11\x11\x11\x11\x11\x11\x11");
    stdSED(tmpPin, tmp, key);

    memset(tmp, 0, _LEN_CHARGE + 1);
    bin2hex((char*)tmp, tmpPin, lenTemp);
    tmp[lenPin] = 0;

    // BUGGY: if charge PIN needed to be saved , do it now
    strcpy(pti->chargeCode, (char*)tmp);
    return len + _LEN_LLLVAR - 1;
}
static int resPriData61(const uint8_t* res) {
    if (!res) return -1;
    uint8_t lenAd[_LEN_LLLVAR + 1] = {0};
    memcpy(lenAd, res, 2);
    unsigned long len;
    int ret = bcd2num(lenAd, &len, 2);
    if (ret < 0) return -1;

    char hexResponse[ISO_8583_MAXIMUM_BUFFER_LENGTH] = {0};
    bin2hex(hexResponse, res + _LEN_LLLVAR - 1, len);
    char result[800];
    int resultLen;
    //string_convert_hexstring_to_asciistring(result, resultLen, hexResponse);

    if (m_trn == isoManagement) {
        // memset(m_managementCenter.response, 0, sizeof(m_managementCenter.response));
        // memcpy(m_managementCenter.response, result, len);
    }
    return len + _LEN_LLLVAR - 1;
}
static int resPriData62(const uint8_t* res, Transaction* pti) {
    if (!res) return -1;
    uint8_t lenAd[_LEN_LLLVAR + 1] = {0};
    memcpy(lenAd, res, _LEN_LLLVAR - 1);
    unsigned long len;
    int ret = bcd2num(lenAd, &len, _LEN_LLLVAR);
    if (ret < 0) return -1;
    return len + _LEN_LLLVAR - 1;
}
static int resPriData63(const uint8_t* res, Transaction* pti) {
    if (!res) return -1;
    memset(_F63, 0, ARRAY_LENGTH(_F63));
    unsigned char lenAd[2 + 1];
    memcpy(lenAd, res, 2);
    unsigned long len;
    int ret = bcd2num(lenAd, &len, 2);
    if (ret < 0) return -1;

    // DEBUGDWORD(len);
    // memcpy(_F63, res, len + 2);
    memcpy(_F63, res + 2, len);
    // BUGGY: if needed to save field 63 do it here

    // mapPut(traF63, res, len + _LEN_LLLVAR - 1);
    // printBuffer(res,len + lenLLLVAR -1,"63");
    return len + 2;
}
static int resMac(const uint8_t* res, int len) {
    if (!res) return -1;
    enum {
        maxLenght = 256
    };
    uint8_t mac4dig[_LEN_MACBLK + 1];
    uint8_t macCalc[_LEN_MACBLK + 1];
    uint8_t macRecv[_LEN_MACBLK + 1];

    memcpy(macRecv, res + len, _LEN_MACBLK);

    memset(mac4dig, 0, _LEN_MACBLK + 1);
    memset(macCalc, 0, _LEN_MACBLK + 1);

    return _LEN_MACBLK;
}
int32_t iso8583Message_unpack(uint8_t thisByteArray[], uint16_t thisByteArrayLength, Transaction* transaction) {
    if (!thisByteArray || thisByteArrayLength > ISO_8583_MAXIMUM_BUFFER_LENGTH || !transaction) return -1;

#ifdef DEBUG_LEVEL_ON_ISO8583
    {
        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("recieving message to network<<<<<<<<<<<<<<<<<<<<<<<<<<<<<--------------------------------"), NULL);
        uint8_t hexString[ISO_8583_MAXIMUM_BUFFER_LENGTH] = {0};
        uint8array_to_hexstring(hexString, ARRAY_LENGTH(hexString), thisByteArray, thisByteArrayLength);
        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("hexString: %s"), hexString);
    }
#endif

    int ret;
    int pos = 0;
    //================================================================================================
    // tpdu header
    if (thisByteArrayLength < _LEN_TPDU) {
        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("tpdu error"), NULL);
        return -1;
    }
    uint8_t t[_LEN_TPDU + 1] = {0};
    ret = resTpdu(thisByteArray, t, ARRAY_LENGTH(t));
    if (ret < 0) {
        return -1;
    }
    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("parsing tpdu, "), (int8_t *)("tpdu length: %d"), ret);
    ret = _LEN_TPDU;
    FORWARD(thisByteArray, pos, thisByteArrayLength, ret);
    //================================================================================================
    if (thisByteArrayLength < _LEN_MSG_TYPE) {
        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("mti error"), NULL);
        return -1;
    }
    uint8_t messageTypeIndicator[_LEN_MSG_TYPE] = {0};
    ret = resMsgTypId(thisByteArray, messageTypeIndicator, ARRAY_LENGTH(messageTypeIndicator));
    if (ret < 0) {
        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("mti error"), NULL);
        return -1;
    }
    FORWARD(thisByteArray, pos, thisByteArrayLength, ret);
    //================================================================================================
    //  bitmap
    uint8_t bmp[_LEN_MSG_BMP];
    if (thisByteArrayLength < _LEN_MSG_BMP) {
        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("bitmap error"), NULL);
        return -1;
    }
    ret = resBmp(thisByteArray, bmp, ARRAY_LENGTH(bmp));
    if (ret < 0) {
        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("bitmap error"), NULL);
        return -1;
    }
    FORWARD(thisByteArray, pos, thisByteArrayLength, ret);
    //================================================================================================
    uint8_t bitNumber;
    // fetch fileds
    for (bitNumber = 2; bitNumber <= (_LEN_MSG_BMP * 8); bitNumber++) {
        if (bitTest(bmp, bitNumber)) {
            debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("bitNumber: %d"), bitNumber);
            switch (bitNumber) {
                case 1:
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("parsing bit  1, secondary bitmap exists"), NULL);
                    break;
                case 2:  //<! pan
                    if (ret < _LEN_PAN) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    ret = resPan(thisByteArray, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing Pan"), NULL);
                    break;

                case 3:  //<! Processing Code
                    if (thisByteArrayLength < _LEN_PRCCDE) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    ret = resPrcCde(thisByteArray, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing Processing code"), NULL);
                    break;

                case 4:  //<! Amount, Trans.
                    if (thisByteArrayLength < _LEN_AMT) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    switch (m_trn) {
                        case isoBalanceInquiry:
                        case isoBillPaymentInq:
                            ret = resAmount(thisByteArray, transaction->amount);
                            break;
                        case isoNormalCharge:
                        case isoDirectCharge:
                            strcpy(transaction->balance, transaction->amount), ret = resAmount(thisByteArray, transaction->amount);
                            break;
                        default:
                            ret = _LEN_AMT / 2;
                            break;
                    }
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing Amount"), NULL);
                    break;

                case 7:  //<! Private Use
                    ret = resField7(thisByteArray, transaction->field07);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing Field 7"), NULL);
                    break;

                case 11:  //<! Systems Trace No
                    if (thisByteArrayLength < _LEN_SEQ_NUM) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    ret = resSequenceNumber(thisByteArray, transaction->traceNumber);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing Stan"), NULL);
                    break;

                case 12:  //<! Time, Local Trans.
                    if (thisByteArrayLength < 3) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    ret = resCurrentTime(thisByteArray, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing Time local"), NULL);
                    break;

                case 13:  //<! Date, Local Trans.
                    if (thisByteArrayLength < 2) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    ret = resCurrentDate(thisByteArray, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing Date Local"), NULL);
                    break;

                case 22:  //<! POS Entry Mode
                    if (thisByteArrayLength < _LEN_ENT_MODE) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    ret = resEntryMode(thisByteArray);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing Pos entry mode"), NULL);
                    break;

                case 24:  //<! NII
                    if (thisByteArrayLength < (_LEN_NII / 2)) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    ret = resNii(thisByteArray);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing nii"), NULL);
                    break;

                case 25:  //<! POS Condition Code
                    if (thisByteArrayLength < 1) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    ret = resConditionCode(thisByteArray);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing pos Condition code"), NULL);
                    break;

                case 35:  //<! Private Use
                    ret = resPriData35(thisByteArray);
                    if (thisByteArrayLength < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing field 35"), NULL);
                    break;

                case 37:  //<! Retrieval Ref. No.
                    if (thisByteArrayLength < _LEN_RRN) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    ret = resRetRefNum(thisByteArray, (uint8_t *)(transaction->referenceNumber));
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing rrn"), NULL);
                    break;

                case 38:  //<! Auth. Id. Response
                    if (thisByteArrayLength < _LEN_AUTHID_RES) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    ret = resAutIdRes(thisByteArray, (uint8_t *)(transaction->szAutIdRes));
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing Authorization Id"), NULL);
                    break;

                case 39:  //<! Response Code
                    if (thisByteArrayLength < _LEN_RESCDE) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    ret = resResCde(thisByteArray, &transaction->actionCode);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing Response Code"), NULL);
                    break;

                case 41:  //<! Terminal Id
                    if (thisByteArrayLength < _LEN_TERMINALID) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    ret = resTerminalID(thisByteArray, transaction->terminalId);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing terminal id"), NULL);
                    break;

                case 42:  //<! Card Acq. Id
                    if (thisByteArrayLength < _LEN_MERCHANTID) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    ret = resMerchantID(thisByteArray, (uint8_t *)(transaction->merchantId));
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing merchant id"), NULL);
                    break;

                case 46:
                    ret = resPriData46(thisByteArray, (uint8_t *)(transaction->field46));
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing field 46"), NULL);
                    break;
                case 48:
                    switch (transaction->cIsoMsgType) {
                        default:
                            // ret = resPriData62(thisByteArray, transaction);
                            ret = resPriData48(thisByteArray, (uint8_t *)(transaction->field48));
                            break;
                    }
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing Field 48, "), (int8_t *)("transaction->field48: %s"), transaction->field48);
                    break;

                case 52:  //<! Private Use
                    ret = 8;
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing pin block"), NULL);
                    break;

                case 54:  //<! Private Use
                    ret = resPriData54(thisByteArray);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing Field 54"), NULL);
                    break;

                case 55:  //<! Private Use
                    ret = resPriData55(thisByteArray);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing Field 55"), NULL);
                    break;

                case 60:  //<! Private Use
                    ret = resPriData60(thisByteArray, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing Field  60"), NULL);
                    break;

                case 61:  //<! Private Use
                    ret = resPriData61(thisByteArray);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing Field 61"), NULL);
                    break;

                case 62:  //<! Private Use
                    ret = resPriData62(thisByteArray, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing Field 62"), NULL);
                    break;

                case 63:  //<! Private Use
                    ret = resPriData63(thisByteArray, transaction);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing Field 63"), NULL);
                    break;

                case 64:  //<! Message Auth. Code
                    if (thisByteArrayLength < _LEN_MACBLK) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    ret = resMac(thisByteArray - pos + _LEN_TPDU, pos - _LEN_TPDU);
                    if (ret < 0) {
                        debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                        return -1;
                    }
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("Parsing Mac"), NULL);
                    break;

                default:  //<! No function assigned ,error
                    debug_sendToFileStream(DEBUG_LEVEL_ON_ISO8583_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
                    return -1;
            }
            // MOVE;
            FORWARD(thisByteArray, pos, thisByteArrayLength, ret);
        }
    }
    return 0;
}
int32_t iso8583Message_unpackUint8ArrayToTransaction(uint8_t thisByteArray[], uint16_t thisByteArrayTotalLength, Transaction* outputTransaction) {
    if (!thisByteArray || (((int64_t)thisByteArrayTotalLength) <= 0) || !outputTransaction) {
        return 0;
    }
    uint8_t recievingBuffer[ISO_8583_MAXIMUM_BUFFER_LENGTH] = {0};
    uint16_t recievingBufferLength = 0;
    Iso8583Message iso8583Message;
    iso8583Message_iso8583Message(&iso8583Message, recievingBuffer + 2, ARRAY_LENGTH(recievingBuffer) - 2);
    iso8583Message_unpackLengthFromRecievingBuffer(&iso8583Message, thisByteArray, thisByteArrayTotalLength);
    recievingBufferLength = iso8583Message_getByteArrayLength(&iso8583Message);
    memcpy(iso8583Message.__byte__array__, (thisByteArray + 2), iso8583Message.__byte__array__length__);
    return iso8583Message_unpack(iso8583Message.__byte__array__, iso8583Message.__byte__array__length__, outputTransaction);
}
