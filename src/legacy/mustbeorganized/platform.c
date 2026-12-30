#include <mustbeorganized/platform.h>
#include "uint8array.h"


#if defined(_WIN32)
#include <windows.h>
#elif defined(__APPLE__)
#include <sys/utsname.h>
#elif defined(__linux__)
#include <sys/utsname.h>
#endif


uint8_t* system_compiler_getName(uint8_t* outputType, size_t outputTypeTotalCapacity) {
//	if (ARRAY_IS_NOT_VALID(outputType, outputTypeTotalCapacity)||ARRAY_LENGTH_IS_LESS_THAN(outputTypeTotalCapacity - 1, 1)) {
//		return outputType ? outputType : NULL;
//	}
	memset(outputType, 0, outputTypeTotalCapacity);
	snprintf((char*)outputType, outputTypeTotalCapacity, "Compiler: %s", SYSTEM_COMPILER_NAME);
	return outputType;
}
uint8_t* system_compiler_getVersion(uint8_t* outputVersion, size_t outputVersionTotalCapacity) {
//	if (ARRAY_IS_NOT_VALID(outputVersion, outputVersionTotalCapacity)||ARRAY_LENGTH_IS_LESS_THAN(outputVersionTotalCapacity - 1, 1)) {
//		return outputVersion ? outputVersion : NULL;
//	}
	snprintf((char*)outputVersion, outputVersionTotalCapacity, "Version: %d.%d.%d", SYSTEM_COMPILER_VERSION_MAJOR, SYSTEM_COMPILER_VERSION_MINOR, SYSTEM_COMPILER_VERSION_PATCH);
	return outputVersion;
}
uint8_t* system_os_getName(uint8_t* outputPlatform, size_t outputPlatformTotalCapacity) {
//	if (ARRAY_IS_NOT_VALID(outputPlatform, outputPlatformTotalCapacity)||ARRAY_LENGTH_IS_LESS_THAN(outputPlatformTotalCapacity - 1, 1)) {
//		return outputPlatform ? outputPlatform : NULL;
//	}
	memset(outputPlatform, 0, outputPlatformTotalCapacity);
	snprintf((char*)outputPlatform, outputPlatformTotalCapacity, "OS(Platform): %s", SYSTEM_OS_PLATFORM_NAME);
	return outputPlatform;
}
uint8_t* system_os_getArchitecture(uint8_t* outputArchitecture, size_t outputArchitectureTotalCapacity) {
//	if (ARRAY_IS_NOT_VALID(outputArchitecture, outputArchitectureTotalCapacity)||ARRAY_LENGTH_IS_LESS_THAN(outputArchitectureTotalCapacity - 1, 1)) {
//		return outputArchitecture ? outputArchitecture : NULL;
//	}
	memset(outputArchitecture, 0, outputArchitectureTotalCapacity);
	snprintf((char*)outputArchitecture, outputArchitectureTotalCapacity, "OS(Architecture): %s", SYSTEM_OS_PLATFORM_NAME);
	return outputArchitecture;
}

uint8_t* system_os_getVersion(uint8_t* outputOsVersion, size_t outputOsVersionTotalCapacity) {
//	if (ARRAY_IS_NOT_VALID(outputOsVersion, outputOsVersionTotalCapacity)||ARRAY_LENGTH_IS_LESS_THAN(outputOsVersionTotalCapacity - 1, 1)) {
//		return outputOsVersion ? outputOsVersion : NULL;
//	}
	memset(outputOsVersion, 0, outputOsVersionTotalCapacity);
#if defined(_WIN32)
    OSVERSIONINFOEX info = { 0 };
    info.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEX);
    if (GetVersionEx((OSVERSIONINFO*)&info)) {
        snprintf((char*)outputOsVersion, outputOsVersionTotalCapacity, "OS Version: %lu.%lu (Build %lu)", info.dwMajorVersion, info.dwMinorVersion, info.dwBuildNumber);
    } else {
        snprintf((char*)outputOsVersion, outputOsVersionTotalCapacity, "OS Version: Unknown (Windows)");
    }
#elif defined(__APPLE__)
    struct utsname sysinfo;
    if (uname(&sysinfo) == 0) {
        snprintf((char*)outputOsVersion, outputOsVersionTotalCapacity, "OS Version: %s %s", sysinfo.sysname, sysinfo.release);
    } else {
        snprintf((char*)outputOsVersion, outputOsVersionTotalCapacity, "OS Version: Unknown (macOS)");
    }
#elif defined(__linux__)
    struct utsname sysinfo;
    if (uname(&sysinfo) == 0) {
        snprintf((char*)outputOsVersion, outputOsVersionTotalCapacity, "OS Version: %s %s", sysinfo.sysname, sysinfo.release);
    } else {
        snprintf((char*)outputOsVersion, outputOsVersionTotalCapacity, "OS Version: Unknown (Linux)");
    }
#else
    snprintf((char*)outputOsVersion, outputOsVersionTotalCapacity, "OS Version: Unknown platform");
#endif
	return outputOsVersion;
}
bool system_compiler_isStandard() {
    bool result = false;
#ifdef __STDC__
    //printf("Standard C compiler detected.\n");
    result = true;
#else
    //fprintf(stdout, "Non-standard compiler detected.\n");
    result = false;
#endif
    return result;
}

uint8_t* system_compiler_getStandardOfC(uint8_t* outputCStandardVersion, size_t outputCStandardVersionTotalCapacity) {
//	if (ARRAY_IS_NOT_VALID(outputCStandardVersion, outputCStandardVersionTotalCapacity)||ARRAY_LENGTH_IS_LESS_THAN(outputCStandardVersionTotalCapacity - 1, 1)) {
//		return outputCStandardVersion ? outputCStandardVersion : NULL;
//	}
	uint8_t* p = NULL;
#ifdef __STDC_VERSION__
    printf("__STDC_VERSION__ is defined: %ld\n", __STDC_VERSION__);
    if (__STDC_VERSION__ < 199409L) {
    	p = (uint8_t*)"Standard: C90 (ISO/IEC 9899:1990) (Pre-C99 (possibly C90))";
    } else if (__STDC_VERSION__ == 199409L) {
    	p = (uint8_t*)"Standard: C90 with Amendment 1(C95)";
    } else if (__STDC_VERSION__ == 199901L) {
    	p = (uint8_t*)"Standard: ISO C99";
    } else if (__STDC_VERSION__ == 201112L) {
    	p = (uint8_t*)"Standard: ISO C11";
    } else if (__STDC_VERSION__ == 201710L) {
    	p = (uint8_t*)"Standard: ISO C17";
    } else if (__STDC_VERSION__ == 202311L) {
    	p = (uint8_t*)"Standard: ISO C23";
    } else if (__STDC_VERSION__ > 202311L) {
    	p = (uint8_t *)"Standard: Future C23 (post C23)";
    }
#else
    p = (uint8_t *)"__STDC_VERSION__ is not defined. Probably C89/C90.";
#endif

	memset(outputCStandardVersion, 0, outputCStandardVersionTotalCapacity);
    snprintf((char*)outputCStandardVersion, outputCStandardVersionTotalCapacity, "%s", p);
    return outputCStandardVersion;
}






bool compiler_isSupportedComplexNumber() {
    bool result = false;
#ifdef __STDC_NO_COMPLEX__
    result = false;
#else
    result = true;
#endif

    return result;
}
bool compiler_isSupportedVariableLengthArray() {
    //         size_t size = 0;
    //         fprintf(stdout, "Enter number of array:\n");
    //         fscanf(stdin, "%zd", &size);
    //
    //         float s[size];
    //         for (size_t i = 0; i < size; i++) {
    //             *(s + i) = (float)i;
    //             // fprintf(stdout, "%d, %f\n",i, *(s + i));
    //         }
    //         for (size_t i = 0; i < size; i++) {
    //             fprintf(stdout, "%f, ", *(s + i));
    //         }
    //         fprintf(stdout, "\n");
    bool result = false;
#ifdef __STDC_NO_VLA__
    result = false;
#else
    result = true;
#endif
}





