#ifndef CFJ_CONTRACT_H
#define CFJ_CONTRACT_H


#include <newapp/sdk/cfj/cfj_config/cfj_config.h>

/*
 * cfj_contract.h
 *
 * Runtime and compile-time contract helpers.
 *
 * This header intentionally does not depend on <assert.h>, <stdio.h> or
 * <stdlib.h> by default, because embedded/POS targets may not provide or want
 * those facilities.
 */

/* ========================================================================== */
/* Trap / panic                                                               */
/* ========================================================================== */

#ifndef CFJ_TRAP
#	if CFJ_COMPILER_GCC || CFJ_COMPILER_CLANG
#		define CFJ_TRAP() __builtin_trap()
#	elif CFJ_COMPILER_MSVC
#		define CFJ_TRAP() __debugbreak()
#	else
#		define CFJ_TRAP() do { for (;;) { } } while (0)
#	endif
#endif

#ifndef CFJ_PANIC
#	define CFJ_PANIC(message_) \
		do { cfj_unused_param(message_); CFJ_TRAP(); } while (0)
#endif

/* ========================================================================== */
/* Assertions                                                                 */
/* ========================================================================== */

#ifndef CFJ_ASSERT
#	define CFJ_ASSERT(condition_) \
		do { if (!(condition_)) { CFJ_PANIC("CFJ_ASSERT failed: " #condition_); } } while (0)
#endif

#ifndef CFJ_DEBUG_ASSERT
#	if defined(CFJ_DEBUG) || defined(DEBUG) || !defined(NDEBUG)
#		define CFJ_DEBUG_ASSERT(condition_) CFJ_ASSERT(condition_)
#	else
#		define CFJ_DEBUG_ASSERT(condition_) ((void)0)
#	endif
#endif

#ifndef CFJ_REQUIRE
#	define CFJ_REQUIRE(condition_) CFJ_ASSERT(condition_)
#endif

#ifndef CFJ_ENSURE
#	define CFJ_ENSURE(condition_) CFJ_ASSERT(condition_)
#endif

/* ========================================================================== */
/* Function contract attributes                                               */
/* ========================================================================== */

#ifndef CFJ_NONNULL
#	if CFJ_COMPILER_GCC || CFJ_COMPILER_CLANG
#		define CFJ_NONNULL(...) __attribute__((nonnull(__VA_ARGS__)))
#	else
#		define CFJ_NONNULL(...)
#	endif
#endif

/*
 * GCC access attribute is available in newer GCC versions.
 * It is not universally available on older embedded GCC versions.
 */
#if (CFJ_COMPILER_GCC && (CFJ_COMPILER_VERSION_MAJOR >= 10)) || CFJ_HAS_ATTRIBUTE(access)
#	define CFJ_ACCESS_READ(ptr_index_, size_index_) \
		__attribute__((access(read_only, ptr_index_, size_index_)))
#	define CFJ_ACCESS_WRITE(ptr_index_, size_index_) \
		__attribute__((access(write_only, ptr_index_, size_index_)))
#	define CFJ_ACCESS_READ_WRITE(ptr_index_, size_index_) \
		__attribute__((access(read_write, ptr_index_, size_index_)))
#else
#	define CFJ_ACCESS_READ(ptr_index_, size_index_)
#	define CFJ_ACCESS_WRITE(ptr_index_, size_index_)
#	define CFJ_ACCESS_READ_WRITE(ptr_index_, size_index_)
#endif

#endif /* CFJ_CONTRACT_H */
