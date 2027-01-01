#include <mustbeorganized/bigint.h>
/* ---------- توابع داخلی کمکی (static) ---------- */

static bool bigint_is_zero(const bigint_t *a) {
    return (a->size == 0);
}

static void bigint_normalize(bigint_t *a) {
    while (a->size > 0 && a->data[a->size - 1] == 0) {
        a->size--;
    }
    if (a->size == 0) {
        a->sign = 1; // صفر را همیشه مثبت نگه می‌داریم
    }
}


static void bigint_reserve(bigint_t *a, size_t new_cap) {
    if (new_cap <= a->capacity) return;
    uint32_t *new_data = (uint32_t*)calloc(new_cap, sizeof(uint32_t));
    if (!new_data) {
        perror("calloc");
        exit(1);
    }
    if (a->size > 0) {
        memcpy(new_data, a->data, a->size * sizeof(uint32_t));
    }
    free(a->data);
    a->data = new_data;
    a->capacity = new_cap;
}

/* ---------- جمع / تفریق قدرمطلق ---------- */

static bigint_t* bigint_abs_add(const bigint_t *a, const bigint_t *b) {
    size_t n = (a->size > b->size) ? a->size : b->size;
    bigint_t *res = bigint_new();
    if (res->capacity < n + 1)
        bigint_reserve(res, n + 1);

    uint32_t carry = 0;
    for (size_t i = 0; i < n || carry; ++i) {
        uint32_t sum = carry;
        if (i < a->size) sum += a->data[i];
        if (i < b->size) sum += b->data[i];
        res->data[res->size++] = sum % BIGINT_BASE;
        carry = sum / BIGINT_BASE;
    }
    bigint_normalize(res);
    return res;
}

static bigint_t* bigint_abs_sub(const bigint_t *a, const bigint_t *b) {//suppose |a| >= |b|
    // فرض: |a| >= |b|
    bigint_t *res = bigint_new();
    if (res->capacity < a->size)
        bigint_reserve(res, a->size);

    long long borrow = 0;
    for (size_t i = 0; i < a->size; ++i) {
        long long diff = (long long)a->data[i]
                       - (i < b->size ? b->data[i] : 0)
                       - borrow;
        if (diff < 0) {
            diff += BIGINT_BASE;
            borrow = 1;
        } else {
            borrow = 0;
        }
        res->data[res->size++] = (uint32_t)diff;
    }
    bigint_normalize(res);
    return res;
}

static void bigint_abs_sub_inplace(bigint_t *a, const bigint_t *b) {// a = |a| - |b|
    // فرض: |a| >= |b|
    long long borrow = 0;
    for (size_t i = 0; i < a->size; ++i) {
        long long diff = (long long)a->data[i]
                       - (i < b->size ? b->data[i] : 0)
                       - borrow;
        if (diff < 0) {
            diff += BIGINT_BASE;
            borrow = 1;
        } else {
            borrow = 0;
        }
        a->data[i] = (uint32_t)diff;
    }
    bigint_normalize(a);
}

/* ---------- ضرب با عدد کوچک (برای تقسیم) ---------- */

static void bigint_mul_small_to(const bigint_t *a, uint32_t m, bigint_t *res) {
    if (m == 0 || bigint_is_zero(a)) {
        res->size = 0;
        res->sign = 1;
        return;
    }

    if (res->capacity < a->size + 2)
        bigint_reserve(res, a->size + 2);

    unsigned long long carry = 0;
    size_t i;
    for (i = 0; i < a->size; ++i) {
        unsigned long long cur = (unsigned long long)a->data[i] * m + carry;
        res->data[i] = (uint32_t)(cur % BIGINT_BASE);
        carry = cur / BIGINT_BASE;
    }
    if (carry) {
        res->data[i++] = (uint32_t)carry;
    }
    res->size = i;
    res->sign = 1;
    bigint_normalize(res);
}

/* ---------- سازنده / مخرب ---------- */

bigint_t* bigint_new(void) {
	bigint_t *a = memory_new(bigint_t,1);
    if (!a) {
//        perror("malloc");
//        exit(1);
    	return NULL;
    }
    a->sign = 1;
    a->size = 0;
    a->capacity = 1;
    a->data = memory_new(uint32_t, a->capacity);
//    if (!a->data) {
//        perror("calloc");
//        exit(1);
//    }
    return a;
}

void bigint_delete(bigint_t *a) {
    if (!a) return;
    memory_delete(a->data);
    memory_delete(a);
}





/* ---------- سازنده‌ها ---------- */

bigint_t* bigint_from_int(int64_t x) {
    bigint_t *a = bigint_new();
    if (x == 0) return a;

    int32_t sign = 1;
    uint64_t v;

    if (x < 0) {
        sign = -1;
        // هشدار: برای LLONG_MIN این روش دقیق نیست ولی برای استفاده معمول اوکیه
        v = (uint64_t)(-x);
    } else {
        v = (uint64_t)x;
    }

    while (v > 0) {
        if (a->size == a->capacity)
            bigint_reserve(a, a->capacity * 2);
        a->data[a->size++] = (uint32_t)(v % BIGINT_BASE);
        v /= BIGINT_BASE;
    }

    a->sign = sign;
    bigint_normalize(a);
    return a;
}

bigint_t* bigint_from_string(const char *s) {
    bigint_t *a = bigint_new();
    if (!s) return a;

    // skip spaces
    while (isspace((uint8_t)*s)) s++;

    int sign = 1;
    if (*s == '+' || *s == '-') {
        if (*s == '-') sign = -1;
        s++;
    }

    // skip leading zeros
    while (*s == '0') s++;

    if (!*s) {
        // عدد صفر
        return a;
    }

    size_t len = strlen(s);
    // از انتهای رشته هر بار 4 رقم می‌خوانیم
    for (size_t pos = len; pos > 0;) {
        size_t start = (pos >= BIGINT_BASE_DIGITS) ? pos - BIGINT_BASE_DIGITS : 0;
        int block = 0;
        for (size_t i = start; i < pos; ++i) {
            if (!isdigit((uint8_t)s[i])) {
//                fprintf(stderr, "Invalid digit in bigint_from_string\n");
                bigint_delete(a);
                return bigint_new();
            }
            block = block * 10 + (s[i] - '0');
        }
        if (a->size == a->capacity)
            bigint_reserve(a, a->capacity * 2);
        a->data[a->size++] = (uint32_t)block;
        if (start == 0) break;
        pos = start;
    }

    a->sign = sign;
    bigint_normalize(a);
    return a;
}

bigint_t* bigint_clone(const bigint_t *src) {
    bigint_t *a = bigint_new();
    if (src->size > a->capacity)
        bigint_reserve(a, src->size);
    a->size = src->size;
    a->sign = src->sign;
    if (src->size > 0)
        memcpy(a->data, src->data, src->size * sizeof(uint32_t));
    return a;
}

/* ---------- چاپ ---------- */
uint8_t* bigint_to_string(bigint_t *a, uint8_t* output_string, size_t output_string_total_capacity) {
//	if(!a || !array_is_valid(output_string,output_string_total_capacity)) {
//		return output_string ? output_string : NULL;
//	}
    if (bigint_is_zero(a)) {
    	string_append_string(output_string,output_string_total_capacity, (const uint8_t *)("%s"), (const uint8_t *)("0"));
        return output_string;
    }
    if (a->sign < 0) {
    	snprintf((char *)(output_string+string_length(output_string)),output_string_total_capacity, "%s", "-");
    }
    // پرینت خانه‌ی آخر بدون صفرهای پیشرو
    sprintf((char *)(output_string+string_length(output_string)), "%u", a->data[a->size - 1]);
    // بقیه خانه‌ها با width ثابت (BIGINT_BASE_DIGITS) و صفر پر می‌کنیم
    for (size_t i = a->size; i-- > 1;) {
    	sprintf((char *)(output_string+string_length(output_string)),"%0*u", BIGINT_BASE_DIGITS, a->data[i - 1]);
    }
	return output_string;
}
/* ---------- مقایسه ---------- */

int bigint_cmp_abs(const bigint_t *a, const bigint_t *b) {
    if (a->size != b->size)
        return (a->size > b->size) ? 1 : -1;
    for (size_t i = a->size; i-- > 0;) {
        if (a->data[i] != b->data[i])
            return (a->data[i] > b->data[i]) ? 1 : -1;
    }
    return 0;
}

int bigint_cmp(const bigint_t *a, const bigint_t *b) {
    if (bigint_is_zero(a) && bigint_is_zero(b)) return 0;

    if (a->sign != b->sign)
        return (a->sign > b->sign) ? 1 : -1;

    int cmp = bigint_cmp_abs(a, b);
    return (a->sign > 0) ? cmp : -cmp;
}

/* ---------- جمع / تفریق با علامت ---------- */

bigint_t* bigint_add(const bigint_t *a, const bigint_t *b) {
    if (a->sign == b->sign) {
        bigint_t *res = bigint_abs_add(a, b);
        res->sign = a->sign;
        if (bigint_is_zero(res))
            res->sign = 1;
        return res;
    } else {
        int cmp = bigint_cmp_abs(a, b);
        if (cmp == 0) {
            // صفر
            return bigint_new();
        } else if (cmp > 0) {
            bigint_t *res = bigint_abs_sub(a, b);
            res->sign = a->sign;
            return res;
        } else {
            bigint_t *res = bigint_abs_sub(b, a);
            res->sign = b->sign;
            return res;
        }
    }
}

bigint_t* bigint_sub(const bigint_t *a, const bigint_t *b) {
    bigint_t tmp = *b;      // کپی سطحی (فقط برای تغییر sign)
    tmp.sign = -tmp.sign;
    return bigint_add(a, &tmp);
}

/* ---------- ضرب ---------- */

bigint_t* bigint_multiply(const bigint_t *a, const bigint_t *b) {
    if (bigint_is_zero(a) || bigint_is_zero(b))
        return bigint_new();

    bigint_t *res = bigint_new();
    size_t n = a->size + b->size;
    if (res->capacity < n)
        bigint_reserve(res, n);

    // صفر کردن
    for (size_t i = 0; i < n; ++i)
        res->data[i] = 0;

    for (size_t i = 0; i < a->size; ++i) {
        unsigned long long carry = 0;
        for (size_t j = 0; j < b->size || carry; ++j) {
            unsigned long long cur = res->data[i + j] + carry;
            if (j < b->size)
                cur += (unsigned long long)a->data[i] * b->data[j];
            res->data[i + j] = (uint32_t)(cur % BIGINT_BASE);
            carry = cur / BIGINT_BASE;
        }
    }

    res->size = n;
    bigint_normalize(res);
    res->sign = a->sign * b->sign;
    if (bigint_is_zero(res))
        res->sign = 1;
    return res;
}


/* ---------- تقسیم ---------- */

void bigint_devide_mode(const bigint_t *a, const bigint_t *b,
               bigint_t **q_out, bigint_t **r_out) {
    if (bigint_is_zero(b)) {
        //fprintf(stderr, "bigint_t division by zero\n");
        exit(1);
    }

    if (bigint_is_zero(a)) {
        *q_out = bigint_new();
        *r_out = bigint_new();
        return;
    }

    int cmp = bigint_cmp_abs(a, b);
    if (cmp < 0) {
        // |a| < |b| → q = 0, r = a
        *q_out = bigint_new();
        *r_out = bigint_clone(a);
        return;
    }

    bigint_t *q = bigint_new();
    if (q->capacity < a->size)
        bigint_reserve(q, a->size);
    // صفر کردن
    for (size_t i = 0; i < q->capacity; ++i)
        q->data[i] = 0;
    q->size = a->size;

    bigint_t *rem = bigint_new();
    if (rem->capacity < a->size + 1)
        bigint_reserve(rem, a->size + 1);
    rem->size = 0;

    bigint_t *prod = bigint_new();
    if (prod->capacity < b->size + 2)
        bigint_reserve(prod, b->size + 2);

    // long division بر اساس base
    for (size_t k = a->size; k-- > 0;) {
        // rem = rem * BASE + a->data[k]
        if (rem->size > 0) {
            // شیفت یک خانه بالا
            for (size_t j = rem->size; j-- > 0;) {
                rem->data[j + 1] = rem->data[j];
            }
            rem->size++;
        } else {
            rem->size = 1;
        }
        rem->data[0] = a->data[k];
        bigint_normalize(rem);

        if (bigint_cmp_abs(rem, b) < 0) {
            q->data[k] = 0;
            continue;
        }

        // جستجوی دودویی برای پیدا کردن بزرگترین digit در [0, BASE-1]
        uint32_t low = 0, high = BIGINT_BASE - 1, best = 0;
        while (low <= high) {
            uint32_t mid = (low + high) / 2;
            bigint_mul_small_to(b, mid, prod);
            int c2 = bigint_cmp_abs(prod, rem);
            if (c2 <= 0) {
                best = mid;
                low = mid + 1;
            } else {
                if (mid == 0) break;
                high = mid - 1;
            }
        }

        if (best > 0) {
            bigint_mul_small_to(b, best, prod);
            bigint_abs_sub_inplace(rem, prod);
        }

        q->data[k] = best;
    }

    bigint_normalize(q);
    q->sign = (a->sign == b->sign) ? 1 : -1;
    if (bigint_is_zero(q))
        q->sign = 1;

    rem->sign = bigint_is_zero(rem) ? 1 : a->sign;

    *q_out = q;
    *r_out = rem;

    bigint_delete(prod);
}

bigint_t* bigint_devide(const bigint_t *a, const bigint_t *b) {
    bigint_t *q, *r;
    bigint_devide_mode(a, b, &q, &r);
    bigint_delete(r);
    return q;
}

bigint_t* bigint_mod(const bigint_t *a, const bigint_t *b) {
    bigint_t *q, *r;
    bigint_devide_mode(a, b, &q, &r);
    bigint_delete(q);
    return r;
}

/* ---------- توان (a^exp) با exp >= 0 ---------- */

bigint_t* bigint_pow_uint(const bigint_t *a, unsigned int exp) {
    bigint_t *result = bigint_from_int(1);
    bigint_t *base   = bigint_clone(a);
    unsigned int e = exp;

    while (e > 0) {
        if (e & 1) {
            bigint_t *tmp = bigint_multiply(result, base);
            bigint_delete(result);
            result = tmp;
        }
        e >>= 1;
        if (e) {
            bigint_t *tmp2 = bigint_multiply(base, base);
            bigint_delete(base);
            base = tmp2;
        }
    }

    bigint_delete(base);
    return result;
}





