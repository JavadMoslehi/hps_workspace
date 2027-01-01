#include "ResponseApdu.h"
#include "uint8array.h"
ResponseApdu* responseApdu_reset(ResponseApdu* thisResponseApdu) {
    return thisResponseApdu ? (memset(thisResponseApdu, 0, sizeof(thisResponseApdu)), thisResponseApdu) : NULL;
}
ResponseApdu* responseApdu_new() {
    ResponseApdu* responseApdu = (ResponseApdu*)malloc(sizeof(ResponseApdu));
    return responseApdu != NULL ? responseApdu_reset(responseApdu) : NULL;
}
void responseApdu_delete(ResponseApdu* thisResponseApdu) {
    thisResponseApdu ? free(thisResponseApdu) : NULL;
}
uint8_t responseApdu_getSw1(ResponseApdu* thisResponseApdu) {
    return thisResponseApdu ? thisResponseApdu->SWA : 0;
}
uint8_t responseApdu_getSw2(ResponseApdu* thisResponseApdu) {
    return thisResponseApdu ? thisResponseApdu->SWB : 0;
}
uint16_t responseApdu_getOutputLength(ResponseApdu* thisResponseApdu) {
    return thisResponseApdu ? thisResponseApdu->LenOut : 0;
}
void responseApdu_getOutput(ResponseApdu* thisResponseApdu, uint8_t outputData[], uint16_t* outputDataLength) {
    if (thisResponseApdu && outputData, outputDataLength) {
        *outputDataLength = thisResponseApdu->LenOut;
        memcpy(outputData, thisResponseApdu->DataOut, thisResponseApdu->LenOut);
    }
}
//====================================================================================================================
void responseApdu_parse(ResponseApdu* thisResponseApdu, uint16_t* outputDataLength, uint8_t outputData[], uint8_t* outputSw1, uint8_t* outputSw2) {
    if (thisResponseApdu && outputDataLength && outputData && outputSw1 && outputSw2) {
        *outputDataLength = responseApdu_getOutputLength(thisResponseApdu);
        responseApdu_getOutput(thisResponseApdu, outputData, outputDataLength);
        *outputSw1 = responseApdu_getSw1(thisResponseApdu);
        *outputSw2 = responseApdu_getSw2(thisResponseApdu);
    }
}
bool responseApdu_isOk(ResponseApdu* thisResponseApdu) {
    return thisResponseApdu ? (thisResponseApdu->SWA == 0x90 && thisResponseApdu->SWB == 0x00) : false;
}
uint8_t* responseApdu_getDescriptionOfSw1Sw2(ResponseApdu* thisResponseApdu, uint8_t* outputString) {
    if (!thisResponseApdu || !outputString) {
        return outputString ? outputString : NULL;
    }
    uint8_t* p = NULL;
    switch (thisResponseApdu->SWA) {
            //=====================================================================================================
        case 0x61:
            p = (uint8_t *)("Command successfully executed");
            break;
            //=====================================================================================================
        case 0x62:
            switch (thisResponseApdu->SWB) {
                    //-------------------------------------------------------------------------------------------------
                case 0x00:
                    p = (uint8_t *)("No information given (NV-Ram not changed)");
                    break;
                    //-------------------------------------------------------------------------------------------------
                case 0x01:
                    p = (uint8_t *)("NV-Ram not changed 1.");
                    break;
                    //-------------------------------------------------------------------------------------------------
                case 0x81:
                    p = (uint8_t *)("Part of returned data may be corrupted");
                    break;
                    //-------------------------------------------------------------------------------------------------
                case 0x82:
                    p = (uint8_t *)("End of file/record reached before reading Le bytes");
                    break;
                    //-------------------------------------------------------------------------------------------------
                case 0x83:
                    p = (uint8_t *)("Selected file invalidated");
                    break;
                    //-------------------------------------------------------------------------------------------------
                case 0x84:
                    p = (uint8_t *)("Selected file is not valid. FCI not formated according to ISO");
                    break;
                    //-------------------------------------------------------------------------------------------------
                case 0x85:
                    p = (uint8_t *)("No input data available from a sensor on the card. No Purse Engine enslaved for R3bc");
                    break;
                    //-------------------------------------------------------------------------------------------------
                case 0xA2:
                    p = (uint8_t *)("Wrong R-MAC");
                    break;
                    //-------------------------------------------------------------------------------------------------
                case 0xA4:
                    p = (uint8_t *)("Card locked (during reset())");
                    break;
                    //-------------------------------------------------------------------------------------------------
                case 0xC0:
                case 0xC1:
                case 0xC2:
                case 0xC3:
                case 0xC4:
                case 0xC5:
                case 0xC6:
                case 0xC7:
                case 0xC8:
                case 0xC9:
                case 0xCA:
                case 0xCB:
                case 0xCC:
                case 0xCD:
                case 0xCE:
                case 0xCF:
                    p = (uint8_t *)("Counter with value x (command dependent)");
                    break;
                    //-------------------------------------------------------------------------------------------------
                case 0xF1:
                    p = (uint8_t *)("Wrong C-MAC");
                    break;
                    //-------------------------------------------------------------------------------------------------
                case 0xF3:
                    p = (uint8_t *)("Internal reset");
                    break;
                    //-------------------------------------------------------------------------------------------------
                case 0xF5:
                    p = (uint8_t *)("Default agent locked");
                    break;
                    //-------------------------------------------------------------------------------------------------
                case 0xF7:
                    p = (uint8_t *)("Cardholder locked");
                    break;
                    //-------------------------------------------------------------------------------------------------
                case 0xF8:
                    p = (uint8_t *)("Basement is current agent");
                    break;
                    //-------------------------------------------------------------------------------------------------
                case 0xF9:
                    p = (uint8_t *)("CALC Key Set not unblocked");
                    break;
                    //-------------------------------------------------------------------------------------------------
            }
            break;
            //=====================================================================================================
        case 0x63:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("No information given (NV-Ram changed)");
                    break;
                case 0x81:
                    p = (uint8_t *)("File filled up by the last write. Loading/updating is not allowed.");
                    break;
                case 0x82:
                    p = (uint8_t *)("Card key not supported.");
                    break;
                case 0x83:
                    p = (uint8_t *)("Reader key not supported.");
                    break;
                case 0x84:
                    p = (uint8_t *)("Plaintext transmission not supported.");
                    break;
                case 0x85:
                    p = (uint8_t *)("Secured transmission not supported.");
                    break;
                case 0x86:
                    p = (uint8_t *)("Volatile memory is not available.");
                    break;
                case 0x87:
                    p = (uint8_t *)("Non-volatile memory is not available.");
                    break;
                case 0x88:
                    p = (uint8_t *)("Key number not valid.");
                    break;
                case 0x89:
                    p = (uint8_t *)("Key length is not correct.");
                    break;
                case 0xC0:
                    p = (uint8_t *)("Verify fail, no try left.");
                    break;
                case 0xC1:
                    p = (uint8_t *)("Verify fail, 1 try left.");
                    break;
                case 0xC2:
                    p = (uint8_t *)("Verify fail, 2 tries left.");
                    break;
                case 0xC3:
                    p = (uint8_t *)("Verify fail, 3 tries left.");
                    break;
                case 0xC4:
                case 0xC5:
                case 0xC6:
                case 0xC7:
                case 0xC8:
                case 0xC9:
                case 0xCA:
                case 0xCB:
                case 0xCC:
                case 0xCD:
                case 0xCE:
                case 0xCF:
                    p = (uint8_t *)("The counter has reached the value ‘x’ (0 = x = 15) (command dependent).");
                    break;
                case 0xF1:
                    p = (uint8_t *)("More data expected.");
                    break;
                case 0xF2:
                    p = (uint8_t *)("More data expected and proactive command pending.");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x64:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("No information given (NV-Ram not changed)");
                    break;
                case 0x01:
                    p = (uint8_t *)("Command timeout. Immediate response required by the card.");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x65:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("No information given");
                    break;
                case 0x01:
                    p = (uint8_t *)("Write error. Memory failure. There have been problems in writing or reading the EEPROM. Other hardware problems may also bring this error.");
                    break;
                case 0x81:
                    p = (uint8_t *)("Memory failure");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x66:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("Error while receiving (timeout)");
                    break;
                case 0x01:
                    p = (uint8_t *)("Error while receiving (character parity error)");
                    break;
                case 0x02:
                    p = (uint8_t *)("Wrong checksum");
                    break;
                case 0x03:
                    p = (uint8_t *)("The current DF file without FCI");
                    break;
                case 0x04:
                    p = (uint8_t *)("No SF or KF under the current DF");
                    break;
                case 0x69:
                    p = (uint8_t *)("Incorrect Encryption/Decryption Padding");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x67:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("Wrong length");
                    break;
                default:
                    p = (uint8_t *)("length incorrect (procedure)(ISO 7816-3)");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x68:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("No information given (The request function is not supported by the card)");
                    break;
                case 0x81:
                    p = (uint8_t *)("Logical channel not supported");
                    break;
                case 0x82:
                    p = (uint8_t *)("Secure messaging not supported");
                    break;
                case 0x83:
                    p = (uint8_t *)("Last command of the chain expected");
                    break;
                case 0x84:
                    p = (uint8_t *)("Command chaining not supported");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x69:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("No information given (Command not allowed)");
                    break;
                case 0x01:
                    p = (uint8_t *)("Command not accepted (inactive state)");
                    break;
                case 0x81:
                    p = (uint8_t *)("Command incompatible with file structure");
                    break;
                case 0x82:
                    p = (uint8_t *)("Security condition not satisfied.");
                    break;
                case 0x83:
                    p = (uint8_t *)("Authentication method blocked");
                    break;
                case 0x84:
                    p = (uint8_t *)("Referenced data reversibly blocked (invalidated)");
                    break;
                case 0x85:
                    p = (uint8_t *)("Conditions of use not satisfied.");
                    break;
                case 0x86:
                    p = (uint8_t *)("Command not allowed (no current EF)");
                    break;
                case 0x87:
                    p = (uint8_t *)("Expected secure messaging (SM) object missing");
                    break;
                case 0x88:
                    p = (uint8_t *)("Incorrect secure messaging (SM) data object");
                    break;
                case 0x96:
                    p = (uint8_t *)("Data must be updated again");
                    break;
                case 0xE1:
                    p = (uint8_t *)("POL1 of the currently Enabled Profile prevents this action.");
                    break;
                case 0xF0:
                    p = (uint8_t *)("Permission Denied");
                    break;
                case 0xF1:
                    p = (uint8_t *)("Permission Denied – Missing Privilege");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x6A:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("No information given (Bytes P1 and/or P2 are incorrect)");
                    break;
                case 0x80:
                    p = (uint8_t *)("The parameters in the data field are incorrect.");
                    break;
                case 0x81:
                    p = (uint8_t *)("Function not supported");
                    break;
                case 0x82:
                    p = (uint8_t *)("File not found");
                    break;
                case 0x83:
                    p = (uint8_t *)("Record not found");
                    break;
                case 0x84:
                    p = (uint8_t *)("There is insufficient memory space in record or file");
                    break;
                case 0x85:
                    p = (uint8_t *)("Lc inconsistent with TLV structure");
                    break;
                case 0x86:
                    p = (uint8_t *)("Incorrect P1 or P2 parameter.");
                    break;
                case 0x87:
                    p = (uint8_t *)("Lc inconsistent with P1-P2");
                    break;
                case 0x88:
                    p = (uint8_t *)("Referenced data not found");
                    break;
                case 0x89:
                    p = (uint8_t *)("File already exists");
                    break;
                case 0x8A:
                    p = (uint8_t *)("DF name already exists.");
                    break;
                case 0xF0:
                    p = (uint8_t *)("Wrong parameter value");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x6B:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("Wrong parameter(s) P1-P2");
                    break;
                default:
                    p = (uint8_t *)("Reference incorrect (procedure byte), (ISO 7816-3)");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x6C:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("Incorrect P3 length.");
                    break;
                default:
                    p = (uint8_t *)("Bad length value in Le; ‘xx’ is the correct exact Le");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x6D:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("Instruction code not supported or invalid");
                    break;
                default:
                    p = (uint8_t *)("Instruction code not programmed or invalid (procedure byte), (ISO 7816-3)");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x6E:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("Class not supported");
                    break;
                default:
                    p = (uint8_t *)("Instruction class not supported (procedure byte), (ISO 7816-3)");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x6F:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("Command aborted – more exact diagnosis not possible (e.g., operating system error).");
                    break;
                    break;
                case 0xFF:
                    p = (uint8_t *)("Card dead (overuse, …)");
                    break;
                    break;
                default:
                    p = (uint8_t *)("No precise diagnosis (procedure byte), (ISO 7816-3)");
                    break;
                    break;
            }
            break;
            //=====================================================================================================
        case 0x90:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("Command successfully executed (OK).");
                    break;
                case 0x04:
                    p = (uint8_t *)("PIN not succesfully verified, 3 or more PIN tries left");
                    break;
                case 0x08:
                    p = (uint8_t *)("Key/file not found");
                    break;
                case 0x80:
                    p = (uint8_t *)("Unblock Try Counter has reached zero");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x91:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("OK");
                    break;
                case 0x01:
                    p = (uint8_t *)("States.activity, States.lock Status or States.lockable has wrong value");
                    break;
                case 0x02:
                    p = (uint8_t *)("Transaction number reached its limit");
                    break;
                case 0x0C:
                    p = (uint8_t *)("No changes");
                    break;
                case 0x0E:
                    p = (uint8_t *)("Insufficient NV-Memory to complete command");
                    break;
                case 0x1C:
                    p = (uint8_t *)("Command code not supported");
                    break;
                case 0x1E:
                    p = (uint8_t *)("CRC or MAC does not match data");
                    break;
                case 0x40:
                    p = (uint8_t *)("Invalid key number specified");
                    break;
                case 0x7E:
                    p = (uint8_t *)("Length of command string invalid");
                    break;
                case 0x9D:
                    p = (uint8_t *)("Not allow the requested command");
                    break;
                case 0x9E:
                    p = (uint8_t *)("Value of the parameter invalid");
                    break;
                case 0xA0:
                    p = (uint8_t *)("Requested AID not present on PICC");
                    break;
                case 0xA1:
                    p = (uint8_t *)("Unrecoverable error within application");
                    break;
                case 0xAE:
                    p = (uint8_t *)("Authentication status does not allow the requested command");
                    break;
                case 0xAF:
                    p = (uint8_t *)("Additional data frame is expected to be sent");
                    break;
                case 0xBE:
                    p = (uint8_t *)("Out of boundary");
                    break;
                case 0xC1:
                    p = (uint8_t *)("Unrecoverable error within PICC");
                    break;
                case 0xCA:
                    p = (uint8_t *)("Previous Command was not fully completed");
                    break;
                case 0xCD:
                    p = (uint8_t *)("PICC was disabled by an unrecoverable error");
                    break;
                case 0xCE:
                    p = (uint8_t *)("Number of Applications limited to 28");
                    break;
                case 0xDE:
                    p = (uint8_t *)("File or application already exists");
                    break;
                case 0xEE:
                    p = (uint8_t *)("Could not complete NV-write operation due to loss of power");
                    break;
                case 0xF0:
                    p = (uint8_t *)("Specified file number does not exist");
                    break;
                case 0xF1:
                    p = (uint8_t *)("Unrecoverable error within file");
                    break;
                default:
                    p = (uint8_t *)("");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x92:
            switch (thisResponseApdu->SWB) {
                case 0x01:
                case 0x02:
                case 0x03:
                case 0x04:
                case 0x05:
                case 0x06:
                case 0x07:
                case 0x08:
                case 0x09:
                case 0x0A:
                case 0x0B:
                case 0x0C:
                case 0x0D:
                case 0x0E:
                case 0x0F:
                    p = (uint8_t *)("I	Writing to EEPROM successful after ‘x’ attempts.");
                    break;
                case 0x10:
                    p = (uint8_t *)("E	Insufficient memory. No more storage available.");
                    break;
                case 0x40:
                    p = (uint8_t *)("E	Writing to EEPROM not successful.");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x93:
            switch (thisResponseApdu->SWB) {
                case 0x01:
                    p = (uint8_t *)("Integrity error");
                    break;
                case 0x02:
                    p = (uint8_t *)("Candidate S2 invalid");
                    break;
                case 0x03:
                    p = (uint8_t *)("Application is permanently locked");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x94:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("No EF selected.");
                    break;
                case 0x01:
                    p = (uint8_t *)("Candidate currency code does not match purse currency");
                    break;
                case 0x02:
                    p = (uint8_t *)("Candidate amount too high/Address range exceeded.");
                    break;
                case 0x03:
                    p = (uint8_t *)("Candidate amount too low");
                    break;
                case 0x04:
                    p = (uint8_t *)("FID not found, record not found or comparison pattern not found.");
                    break;
                case 0x05:
                    p = (uint8_t *)("Problems in the data field");
                    break;
                case 0x06:
                    p = (uint8_t *)("Required MAC unavailable");
                    break;
                case 0x07:
                    p = (uint8_t *)("Bad currency : purse engine has no slot with R3bc currency");
                    break;
                case 0x08:
                    p = (uint8_t *)("R3bc currency not supported in purse engine/Selected file type does not match command.");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x95:
            switch (thisResponseApdu->SWB) {
                case 0x80:
                    p = (uint8_t *)("Bad sequence");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x96:
            switch (thisResponseApdu->SWB) {
                case 0x81:
                    p = (uint8_t *)("Slave not found");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x97:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("PIN blocked and Unblock Try Counter is 1 or 2");
                    break;
                case 0x02:
                    p = (uint8_t *)("Main keys are blocked");
                    break;
                case 0x04:
                    p = (uint8_t *)("PIN not succesfully verified, 3 or more PIN tries left");
                    break;
                case 0x84:
                    p = (uint8_t *)("Base key");
                    break;
                case 0x85:
                    p = (uint8_t *)("Limit exceeded – C-MAC key");
                    break;
                case 0x86:
                    p = (uint8_t *)("SM error – Limit exceeded – R-MAC key");
                    break;
                case 0x87:
                    p = (uint8_t *)("Limit exceeded – sequence counter");
                    break;
                case 0x88:
                    p = (uint8_t *)("Limit exceeded – R-MAC length");
                    break;
                case 0x89:
                    p = (uint8_t *)("Service not available");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x98:
            switch (thisResponseApdu->SWB) {
                case 0x02:
                    p = (uint8_t *)("No PIN defined.");
                    break;
                case 0x04:
                    p = (uint8_t *)("Access conditions not satisfied, authentication failed.");
                    break;
                case 0x35:
                    p = (uint8_t *)("ASK RANDOM or GIVE RANDOM not executed.");
                    break;
                case 0x40:
                    p = (uint8_t *)("PIN verification not successful.");
                    break;
                case 0x50:
                    p = (uint8_t *)("INCREASE or DECREASE could not be executed because a limit has been reached.");
                    break;
                case 0x62:
                    p = (uint8_t *)("Authentication Error, application specific (incorrect MAC)");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x99:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("1 PIN try left");
                    break;
                case 0x04:
                    p = (uint8_t *)("PIN not succesfully verified, 1 PIN try left");
                    break;
                case 0x85:
                    p = (uint8_t *)("Wrong status – Cardholder lock");
                    break;
                case 0x86:
                    p = (uint8_t *)("Missing privilege");
                    break;
                case 0x87:
                    p = (uint8_t *)("PIN is not installed");
                    break;
                case 0x88:
                    p = (uint8_t *)("Wrong status – R-MAC state");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x9A:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("2 PIN try left");
                    break;
                case 0x04:
                    p = (uint8_t *)("PIN not succesfully verified, 2 PIN try left");
                    break;
                case 0x71:
                    p = (uint8_t *)("Wrong parameter value – Double agent AID");
                    break;
                case 0x72:
                    p = (uint8_t *)("Wrong parameter value – Double agent Type");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x9D:
            switch (thisResponseApdu->SWB) {
                case 0x05:
                    p = (uint8_t *)("Incorrect certificate type");
                    break;
                case 0x07:
                    p = (uint8_t *)("Incorrect session data size");
                    break;
                case 0x08:
                    p = (uint8_t *)("Incorrect DIR file record size");
                    break;
                case 0x09:
                    p = (uint8_t *)("Incorrect FCI record size");
                    break;
                case 0x0A:
                    p = (uint8_t *)("Incorrect code size");
                    break;
                case 0x10:
                    p = (uint8_t *)("Insufficient memory to load application");
                    break;
                case 0x11:
                    p = (uint8_t *)("Invalid AID");
                    break;
                case 0x12:
                    p = (uint8_t *)("Duplicate AID");
                    break;
                case 0x13:
                    p = (uint8_t *)("Application previously loaded");
                    break;
                case 0x14:
                    p = (uint8_t *)("Application history list full");
                    break;
                case 0x15:
                    p = (uint8_t *)("Application not open");
                    break;
                case 0x17:
                    p = (uint8_t *)("Invalid offset");
                    break;
                case 0x18:
                    p = (uint8_t *)("Application already loaded");
                    break;
                case 0x19:
                    p = (uint8_t *)("Invalid certificate");
                    break;
                case 0x1A:
                    p = (uint8_t *)("Invalid signature");
                    break;
                case 0x1B:
                    p = (uint8_t *)("Invalid KTU");
                    break;
                case 0x1D:
                    p = (uint8_t *)("MSM controls not set");
                    break;
                case 0x1E:
                    p = (uint8_t *)("Application signature does not exist");
                    break;
                case 0x1F:
                    p = (uint8_t *)("KTU does not exist");
                    break;
                case 0x20:
                    p = (uint8_t *)("Application not loaded");
                    break;
                case 0x21:
                    p = (uint8_t *)("Invalid Open command data length");
                    break;
                case 0x30:
                    p = (uint8_t *)("Check data parameter is incorrect (invalid start address)");
                    break;
                case 0x31:
                    p = (uint8_t *)("Check data parameter is incorrect (invalid length)");
                    break;
                case 0x32:
                    p = (uint8_t *)("Check data parameter is incorrect (illegal memory check area)");
                    break;
                case 0x40:
                    p = (uint8_t *)("Invalid MSM Controls ciphertext");
                    break;
                case 0x41:
                    p = (uint8_t *)("MSM controls already set");
                    break;
                case 0x42:
                    p = (uint8_t *)("Set MSM Controls data length less than 2 bytes");
                    break;
                case 0x43:
                    p = (uint8_t *)("Invalid MSM Controls data length");
                    break;
                case 0x44:
                    p = (uint8_t *)("Excess MSM Controls ciphertext");
                    break;
                case 0x45:
                    p = (uint8_t *)("Verification of MSM Controls data failed");
                    break;
                case 0x50:
                    p = (uint8_t *)("Invalid MCD Issuer production ID");
                    break;
                case 0x51:
                    p = (uint8_t *)("Invalid MCD Issuer ID");
                    break;
                case 0x52:
                    p = (uint8_t *)("Invalid set MSM controls data date");
                    break;
                case 0x53:
                    p = (uint8_t *)("Invalid MCD number");
                    break;
                case 0x54:
                    p = (uint8_t *)("Reserved field error");
                    break;
                case 0x55:
                    p = (uint8_t *)("Reserved field error");
                    break;
                case 0x56:
                    p = (uint8_t *)("Reserved field error");
                    break;
                case 0x57:
                    p = (uint8_t *)("Reserved field error");
                    break;
                case 0x60:
                    p = (uint8_t *)("MAC verification failed");
                    break;
                case 0x61:
                    p = (uint8_t *)("Maximum number of unblocks reached");
                    break;
                case 0x62:
                    p = (uint8_t *)("Card was not blocked");
                    break;
                case 0x63:
                    p = (uint8_t *)("Crypto functions not available");
                    break;
                case 0x64:
                    p = (uint8_t *)("No application loaded");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x9E:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("PIN not installed");
                    break;
                case 0x04:
                    p = (uint8_t *)("PIN not succesfully verified, PIN not installed");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x9F:
            switch (thisResponseApdu->SWB) {
                case 0x00:
                    p = (uint8_t *)("PIN blocked and Unblock Try Counter is 3");
                    break;
                    break;
                case 0x04:
                    p = (uint8_t *)("PIN not succesfully verified, PIN blocked and Unblock Try Counter is 3");
                    break;
                    break;
                default:
                    p = (uint8_t *)("Command successfully executed; ‘xx’ bytes of data are available and can be requested using GET RESPONSE.");
                    break;
            }
            break;
            //=====================================================================================================
        case 0x9B:
        case 0x9C:
            p = (uint8_t *)("Application related status, (ISO 7816-3)");
            break;

            //=====================================================================================================
            //=====================================================================================================
            //=====================================================================================================
        default:
            p = (uint8_t *)("No description");
            break;
            //=====================================================================================================
    }
    p ? strncpy((char *)(outputString), (const char *)(p), string_length(p)) : NULL;
    return outputString;
}

//must be test
ResponseApdu* responseApdu_convertUint8ArrayToReponseApdu(ResponseApdu* thisResponseApdu, uint8_t inputResponseApduByteArray[], size_t inputResponseApduByteArrayLength) {
    if (!thisResponseApdu || !inputResponseApduByteArray || (int64_t)inputResponseApduByteArrayLength <= 0) {
        return thisResponseApdu ? thisResponseApdu : NULL;
    }
    size_t remainOfInputResponseApduByteArrayLength = inputResponseApduByteArrayLength;
    //=========================calculate length=======================================
    // In the context of APDUs (Application Protocol Data Units) for smart cards, the length of the response data is typically
    // indicated by the response APDU itself. The length can be represented by either one byte or two bytes, depending on the
    // size of the response data.
    //
    // Here’s how you can determine the length of the response data in a response APDU:
    //
    //
    // 1. For one-byte length:
    // If the most significant bit (bit 8) of the first byte of the response APDU is set to 0, then the response data length
    // is indicated by the value of the first byte. This means the response data length can range from 0 to 255 bytes.
    //
    //
    // 2. For two-byte length:
    // If the most significant bit (bit 8) of the first byte of the response APDU is set to 1, the following 8 bits (bits 7-1) provide a count of the number of subsequent bytes which indicate the length of the response data.
    // The response data length then becomes the value represented by the remaining bytes after the first byte.
    //=========================calculate length=======================================
    size_t positionOfStartOfData = 0;

    if (inputResponseApduByteArray[0] >> 7) {
        // The most significant bit is set, indicating two-byte length
        uint8_t numberOfBytesForCalculatingLength = inputResponseApduByteArray[0] & 0x7F;
        // The response data length is encoded in subsequent 'lengthBytes' bytes
        // You'll need to parse these bytes to determine the actual response data length
        size_t i;
        uint16_t length = 0;
        for (i = 0; i < numberOfBytesForCalculatingLength; i++) {
            length = (length << 8) | inputResponseApduByteArray[i + 1];
        }
        //=============================================
        thisResponseApdu->LenOut = length;
        //=============================================
        positionOfStartOfData = (1 + numberOfBytesForCalculatingLength);
        //=============================================
        remainOfInputResponseApduByteArrayLength -= (1 + numberOfBytesForCalculatingLength);
        //=============================================
    } else {
        // The most significant bit is not set, indicating one-byte length
        //
        // The response data length is indicated by the value of the first byte
        uint8_t length = inputResponseApduByteArray[0];
        //=============================================
        thisResponseApdu->LenOut = length;
        //=============================================
        positionOfStartOfData = 1;
        //=============================================
        remainOfInputResponseApduByteArrayLength -= 1;
        //=============================================
    }
    if ((thisResponseApdu->LenOut > 0) && (inputResponseApduByteArray - remainOfInputResponseApduByteArrayLength - 2 > 0)) {
        memset(thisResponseApdu->DataOut,0,sizeof(thisResponseApdu->DataOut));
        memmove(thisResponseApdu->DataOut, inputResponseApduByteArray + positionOfStartOfData, inputResponseApduByteArrayLength - remainOfInputResponseApduByteArrayLength - 2 /*2 for sw1 and sw2*/);
    }
    thisResponseApdu->SWA = inputResponseApduByteArray[inputResponseApduByteArrayLength - 2];
    thisResponseApdu->SWA = inputResponseApduByteArray[inputResponseApduByteArrayLength - 1];

    return thisResponseApdu;
}

//must be test
size_t responseApdu_toUint8Array(ResponseApdu* const thisResponseApdu, uint8_t outputArray[], size_t outputArrayTotalCapacity) {
    if (!thisResponseApdu || !outputArray || outputArrayTotalCapacity <= 0) {
        return -1;
    }
    size_t outputArrayLength = 0;
    if (outputArrayTotalCapacity > 0 && thisResponseApdu->LenOut > 0 && (outputArrayTotalCapacity >= (thisResponseApdu->LenOut <= 0xff ? sizeof(uint8_t) : sizeof(uint16_t)))) {
        if (thisResponseApdu->LenOut <= 0xff) {
            memmove(outputArray + outputArrayLength, &thisResponseApdu->LenOut, sizeof(uint8_t));
            outputArrayLength += sizeof(uint8_t);
            outputArrayTotalCapacity -= sizeof(uint8_t);
        } else {
            memmove(outputArray + outputArrayLength, &thisResponseApdu->LenOut, sizeof(uint16_t));
            outputArrayLength += sizeof(uint16_t);
            outputArrayTotalCapacity -= sizeof(uint16_t);
        }
    } else {
        return outputArrayLength;
    }
    if (outputArrayTotalCapacity > 0 && thisResponseApdu->LenOut > 0) {
        memmove(outputArray + outputArrayLength, &thisResponseApdu->DataOut[0], thisResponseApdu->LenOut);
        outputArrayLength += thisResponseApdu->LenOut;
        outputArrayTotalCapacity -= thisResponseApdu->LenOut;
    } else {
        return outputArrayLength;
    }
    if (outputArrayTotalCapacity > 0) {
        memmove(outputArray + outputArrayLength, &thisResponseApdu->SWA, sizeof(uint8_t));
        outputArrayLength += sizeof(uint8_t);
        outputArrayTotalCapacity -= sizeof(uint8_t);
    }
        if (outputArrayTotalCapacity > 0) {
        memmove(outputArray + outputArrayLength, &thisResponseApdu->SWB, sizeof(uint8_t));
        outputArrayLength += sizeof(uint8_t);
        outputArrayTotalCapacity -= sizeof(uint8_t);
    }
    return outputArrayLength;
}

//must be test
void responseApdu_debug(bool debugLevel, uint8_t* thisFile, const uint8_t* thisFunction, size_t thisLine, uint8_t* title, const ResponseApdu* const thisResponseApdu) {
    debug_sendToFileStream(debugLevel, (int8_t *)(thisFile), (const int8_t *)(thisFunction), thisLine, (int8_t *)("host<-------------------Smart Card"), NULL);
    uint8_t byteArray[2 * RESPONSE_APDU_MAXIMUM_OUTPUT_BUFFER_LENGTH] = {0};
    size_t byteArrayLength = responseApdu_toUint8Array((ResponseApdu*)thisResponseApdu, byteArray, ARRAY_LENGTH(byteArray));
    debug_uint8Array_sendToFileStream(debugLevel, (int8_t *)(thisFile), (const int8_t *)(thisFunction), thisLine, (int8_t *)(title), (int8_t *)(byteArray), byteArrayLength, NULL);
    debug_sendToFileStream(debugLevel, (int8_t *)(thisFile), (const int8_t *)(thisFunction), thisLine, (int8_t *)("host<-------------------Smart Card"), NULL);
}
