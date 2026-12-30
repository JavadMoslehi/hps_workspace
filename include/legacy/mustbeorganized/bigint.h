#pragma once

#include "utils/utils.h"

#define BIGINT_BASE         10000u   // 10^4
#define BIGINT_BASE_DIGITS  4        // number of decimal digits per limb

typedef struct {
    int32_t sign;          // +1 یا -1 ؛ برای صفر هم +1 می‌گذاریم
    size_t size;       // تعداد خانه‌های استفاده‌شده در data
    size_t capacity;   // ظرفیت آرایه data
    uint32_t *data;    // اعداد به صورت little-endian (خانه 0 کم‌ارزش‌ترین)
} bigint_t;

/* سازنده / مخرب */
bigint_t* bigint_new(void);                 // عدد 0
void    bigint_delete(bigint_t *a);




bigint_t* bigint_from_int(int64_t x);     // تبدیل از int
bigint_t* bigint_from_string(const char *s);   // تبدیل از رشته ده‌دهی
bigint_t* bigint_clone(const bigint_t *a);    // کپی عمیق

uint8_t* bigint_to_string(bigint_t *a, uint8_t* output_string, size_t output_string_total_capacity);


/* مقایسه */
int     bigint_cmp(const bigint_t *a, const bigint_t *b);      // با علامت
int     bigint_cmp_abs(const bigint_t *a, const bigint_t *b);  // فقط قدرمطلق

/* عملگرها (همه‌شون bigint_t جدید روی heap برمی‌گردونن) */
bigint_t* bigint_add(const bigint_t *a, const bigint_t *b);
bigint_t* bigint_sub(const bigint_t *a, const bigint_t *b);
bigint_t* bigint_multiply(const bigint_t *a, const bigint_t *b);

void    bigint_devide_mode(const bigint_t *a, const bigint_t *b,
                  bigint_t **q_out, bigint_t **r_out);  // a = q*b + r
bigint_t* bigint_devide(const bigint_t *a, const bigint_t *b);   // خارج‌قسمت
bigint_t* bigint_mod(const bigint_t *a, const bigint_t *b);   // باقی‌مانده

bigint_t* bigint_pow_uint(const bigint_t *a, unsigned int exp); // a^exp (exp ≥ 0)





