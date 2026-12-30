#ifndef CSTR_INTEROP_H
#define CSTR_INTEROP_H

#include "c_core/strlib/borrow_ownership/cstrview.h"
#include "c_core/strlib/borrow_ownership/cstrbuffer.h"
#include "c_core/strlib/borrow_ownership/cstrbuilder.h"

#ifdef __cplusplus
extern "C" {
#endif

cstrview_t cstrbuffer_view(const cstrbuffer_t* b);
cstrview_t cstrbuilder_view(const cstrbuilder_t* b);

#ifdef __cplusplus
}
#endif

#endif /* CSTR_INTEROP_H */
