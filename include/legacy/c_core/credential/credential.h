#pragma once
//=========================================================================================================================
#ifdef __cplusplus
extern "C" {
#endif
//=========================================================================================================================

#include "newapp/sdk/utils/utils.h"
//=========================================================================================================================
typedef struct {
    char username[LENGTH_USERNAME + 1];
    char password[LENGTH_PASSWORD + 1];
} credential_t;
//=========================================================================================================================


//void credential_set_username(out(credential_t) __this__, in(char) username) nonnullable(1, 2);
//void credential_set_password(out(credential_t) __this__, in(char) password) nonnullable(1, 2);
//cref(char) credential_get_username(in(credential_t) __this__) nonnullable(1);
//cref(char) credential_get_password(in(credential_t) __this__) nonnullable(1);
//
//out(credential_t) credential_init(out(credential_t) __this__, in(char) username, in(char) password) nonnullable(1, 2, 3);
//out(credential_t) credential_copy(out(credential_t) __this__, in(credential_t) other) nonnullable(1, 2);
//out(credential_t) credential_default(out(credential_t) __this__)nonnullable(1);
//ref(char) credential_to_string(in(credential_t) __this__, out(char) out_cstr, cval(size_t) out_cstr_capacity) nonnullable(1, 2) FOUNDATION_ACCESS_WRITE(2, 3);


//=========================================================================================================================


//=========================================================================================================================
#ifdef __cplusplus
}
#endif
//=========================================================================================================================
