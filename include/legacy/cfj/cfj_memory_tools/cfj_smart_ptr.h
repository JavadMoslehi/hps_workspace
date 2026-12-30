#ifndef CFJ_SMART_PTR_H
#define CFJ_SMART_PTR_H

#include <stdlib.h>

#include <newapp/sdk/cfj/cfj_core/cfj_stddef.h>
#include <newapp/sdk/cfj/cfj_core/cfj_stdbool.h>
#include <newapp/sdk/cfj/cfj_config/cfj_compiler.h>
#include <newapp/sdk/cfj/cfj_config/cfj_attr.h>

/*
 * cfj_smart_ptr.h
 *
 * Small scoped pointer helper.
 *
 * In GCC/Clang C mode, CFJ_SMART_PTR() uses __attribute__((cleanup)).
 * In other compilers, it degrades to a normal pointer and must be released
 * with CFJ_SMART_DELETE().
 *
 * This helper uses malloc/free. For custom allocators, prefer project-specific
 * wrappers around CFJ_SMART_PTR_FROM().
 */

#ifdef __cplusplus
extern "C" {
#endif

#if (CFJ_COMPILER_GCC || CFJ_COMPILER_CLANG) && !defined(__cplusplus)
#	define CFJ_HAS_GNU_CLEANUP 1
#else
#	define CFJ_HAS_GNU_CLEANUP 0
#endif

cfj_static_inline void* cfj_malloc_array(size_t item_size, size_t item_count)
{
	if ((item_size == 0u) || (item_count == 0u)) {
		return NULL;
	}

	if (item_count > ((size_t)-1) / item_size) {
		return NULL;
	}

	return malloc(item_size * item_count);
}

cfj_static_inline void cfj_free_ptr(void** ptr)
{
	if ((ptr != NULL) && (*ptr != NULL)) {
		free(*ptr);
		*ptr = NULL;
	}
}

#if CFJ_HAS_GNU_CLEANUP

cfj_static_inline void cfj_autofree_cleanup(void* ptr_address)
{
	cfj_free_ptr((void**)ptr_address);
}

#define CFJ_AUTOFREE __attribute__((cleanup(cfj_autofree_cleanup)))

#define CFJ_SMART_PTR_FROM(type, name, init_ptr) \
	CFJ_AUTOFREE type* name = (init_ptr)

#define CFJ_SMART_PTR(type, name, count) \
	CFJ_SMART_PTR_FROM(type, name, (type*)cfj_malloc_array(sizeof(type), (count)))

#else

#define CFJ_AUTOFREE

#define CFJ_SMART_PTR_FROM(type, name, init_ptr) \
	type* name = (init_ptr)

#define CFJ_SMART_PTR(type, name, count) \
	CFJ_SMART_PTR_FROM(type, name, (type*)cfj_malloc_array(sizeof(type), (count)))

#endif

#define CFJ_SMART_DELETE(ptr) \
	do { \
		void* cfj_smart_delete_tmp_ = (void*)(ptr); \
		if (cfj_smart_delete_tmp_ != NULL) { \
			free(cfj_smart_delete_tmp_); \
			(ptr) = NULL; \
		} \
	} while (0)

#ifdef __cplusplus
}
#endif

#endif /* CFJ_SMART_PTR_H */
