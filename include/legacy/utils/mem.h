#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "bool.h"   /* اگر ASSERT خاصی داری، این‌جا استفاده می‌شود؛ فعلاً فقط include شده */

// ======================================================================
// Base helpers
// ======================================================================

/* Pointer validity check */
static inline bool mem_is_valid(const void *ptr) {
	return ptr != NULL;
}

/* برای سازگاری با کد قدیمی */
#define memory_is_valid(ptr) mem_is_valid(ptr)

// ======================================================================
// Allocation / Free
// ======================================================================

/**
 * mem_alloc(count, elem_size)
 * - شبیه calloc: همه بایت‌ها را صفر می‌کند.
 * - اگر count == 0 یا elem_size == 0 باشد → NULL
 */
static inline void* mem_alloc(size_t count, size_t elem_size) {
	if (count == 0 || elem_size == 0) {
		return NULL;
	}
	return calloc(count, elem_size);
}

/**
 * mem_free(void **pp)
 * - free روی *pp
 * - بعدش *pp = NULL
 * - اگر pp == NULL → هیچ کاری نمی‌کند
 */
static inline void mem_free(void **pp) {
	if (pp && *pp) {
		free(*pp);
		*pp = NULL;
	}
}

/* سازگاری با macro قبلی: memory_new / memory_delete / memory_renew / memory_resize */

#define memory_new(type, count) \
    ((type *)mem_alloc((count), sizeof(type)))

#define memory_delete(ptr) \
    mem_free((void **)&(ptr))

// ======================================================================
// Resize (realloc با zero-init ناحیه جدید و بدون از دست‌دادن ptr قدیمی)
// ======================================================================

/**
 * mem_resize(ptr, old_count, new_count, elem_size)
 *
 * رفتار:
 * - اگر new_count == 0 یا elem_size == 0:
 *      → free(ptr)، و NULL برمی‌گرداند.
 * - در غیر این صورت:
 *      → realloc(ptr, new_count * elem_size)
 *      → اگر موفق شود و new_count > old_count:
 *            ناحیه‌ی جدید [old_count, new_count) صفر می‌شود.
 *      → اگر realloc شکست بخورد:
 *            ptr قدیمی را برمی‌گرداند (از بین نمی‌رود)
 */
static inline void* mem_resize(void *ptr,
		size_t old_count,
		size_t new_count,
		size_t elem_size) {
	if (new_count == 0 || elem_size == 0) {
		/* آزاد کردن کامل */
		free(ptr);
		return NULL;
	}

	void *p = realloc(ptr, new_count * elem_size);
	if (!p) {
		/* شکست realloc → ptr قدیمی را نگه می‌داریم */
		return ptr;
	}

	if (new_count > old_count) {
		/* zero-init ناحیه‌ی اضافه‌شده */
		size_t grow_count = new_count - old_count;
		memset((unsigned char*) p + old_count * elem_size, 0, grow_count * elem_size);
	}

	return p;
}

/* نسخهٔ type-safe برای C code: */

#define memory_resize(type, ptr, old_count, new_count) \
    ((type *)mem_resize((ptr), (old_count), (new_count), sizeof(type)))

/* اگر در کد قبلی از memory_renew استفاده کرده‌ای، این‌طور map می‌کنیم: */
#define memory_renew(type, ptr, old_count, new_count) \
    memory_resize(type, ptr, old_count, new_count)

// ======================================================================
// Clear / Copy / Move / Compare / Set
// ======================================================================

/**
 * mem_clear(ptr, count, elem_size)
 * - اگر ptr NULL یا count/elem_size صفر بود → هیچ کاری نمی‌کند.
 * - غیر از آن → memset صفر.
 */
static inline void mem_clear(void *ptr, size_t count, size_t elem_size) {
	if (!ptr || count == 0 || elem_size == 0) {
		return;
	}
	memset(ptr, 0, count * elem_size);
}

/* نسخه‌ی type-safe قبلی */
#define memory_clear(type, object, count) \
    mem_clear((object), (count), sizeof(type))

/**
 * mem_copy(dest, src, count, elem_size)
 * - اگر dest یا src NULL یا count/elem_size صفر → هیچ کاری نمی‌کند.
 * - شبیه memcpy (بدون پشتیبانی overlap)
 */
static inline void mem_copy(void *dest,
		const void *src,
		size_t count,
		size_t elem_size) {
	if (!dest || !src || count == 0 || elem_size == 0) {
		return;
	}
	memcpy(dest, src, count * elem_size);
}

#define memory_copy(type, dest, src, count) \
    mem_copy((dest), (src), (count), sizeof(type))

/**
 * mem_move(dest, src, count, elem_size)
 * - safe برای overlap (شبیه memmove)
 */
static inline void mem_move(void *dest,
		const void *src,
		size_t count,
		size_t elem_size) {
	if (!dest || !src || count == 0 || elem_size == 0) {
		return;
	}
	memmove(dest, src, count * elem_size);
}

#define memory_move(type, dest, src, count) \
    mem_move((dest), (src), (count), sizeof(type))

/**
 * mem_compare(a, b, count, elem_size)
 * - اگر a یا b NULL یا count/elem_size صفر → صفر برمی‌گرداند (یعنی "برابری")
 *   (این تصمیم محافظه‌کارانه است تا از UB جلوگیری شود)
 * - غیر از آن → memcmp
 */
static inline int mem_compare(const void *a,
		const void *b,
		size_t count,
		size_t elem_size) {
	if (!a || !b || count == 0 || elem_size == 0) {
		return 0;
	}
	return memcmp(a, b, count * elem_size);
}

#define memory_compare(type, a, b, count) \
    mem_compare((a), (b), (count), sizeof(type))

/**
 * mem_set(dest, src, count, elem_size)
 * - اگر dest یا src NULL یا count/elem_size صفر → هیچ کاری نمی‌کند
 * - ابتدا dest را صفر می‌کند، سپس count عنصر را از src کپی می‌کند.
 */
static inline void mem_set(void *dest,
		const void *src,
		size_t count,
		size_t elem_size) {
	if (!dest || !src || count == 0 || elem_size == 0) {
		return;
	}
	mem_clear(dest, count, elem_size);
	mem_move(dest, src, count, elem_size);
}

/* نسخهٔ type-safe سازگار با قبلی: */
#define memory_set(type, dest, src, count) \
    mem_set((dest), (src), (count), sizeof(type))

#ifdef __cplusplus
}
#endif
