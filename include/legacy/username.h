#pragma once
#ifdef __cplusplus
extern "C" {
#endif



//#include "c_core/strlib/cstrfixed_type.h"
//#include "c_core/strlib/cstrfixed_decl.h"
//
//cstrfixed_t(username, 16);
//cstrfixed_declare_methods(username, 16);

#include "c_core/strlib/strlib.h"

enum {
	USERNAME_LENGTH = 50
};

cstrfixed_t_and_declare_methods(username, USERNAME_LENGTH, NUULL);



#ifdef __cplusplus
}
#endif

