#include <strlib/borrow_ownership/cstrinterop.h>

cstrview_t cstrbuffer_view(const cstrbuffer_t* b) {
    return (cstrview_t){ b->buf, b->len };

}

cstrview_t cstrbuilder_view(const cstrbuilder_t* b) {
    return (cstrview_t){ b->buf, b->len };
}
