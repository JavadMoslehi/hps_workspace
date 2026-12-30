#pragma once

//=========================================================================================================================
#ifdef __cplusplus
extern "C" {
#endif
//=========================================================================================================================
#include "mem.h"
#include "smartenum.h"
//=========================================================================================================================



//=========================================================================================================================

#if defined(__GNUC__) || defined(__clang__)
//------------------------------------
// Auto-cleanup version (RAII style)
//------------------------------------
static inline void free_wrapper(void* ptr) {//this function is called by only GCC and Clang (Gnu mode) compilers (Not microsoft or ...) after exiting scop
    void** p = (void**)ptr;//pointer to variable
    if (*p) {
    	//printf("Auto-free: %p\n", *p);

        free(*p);
        *p = NULL;
    	//memory_delete(*p);
    }
}

// Smart pointer: auto-free at end of scope
// smartpointer_t(type, name, count)
// Defines a pointer that is automatically freed when it goes out of scope
#define smartpointer_t(type, name, count) \
    __attribute__((cleanup(free_wrapper))) type* name = memory_new(type, count)

#define smart_delete(ptr) memory_delete(ptr)  // optional manual free

#else // MSVC or others
//------------------------------------
// Manual cleanup version
//------------------------------------
typedef struct {
    void* ptr;
    void (*deleter)(void*);
} smartpointer_base;

// smartpointer_t(type, name, count)
// Defines a struct that holds pointer and deleter function
#define smartpointer_t(type, name, count) \
    smartpointer_base name = { memory_new(type, count), free }

// manual delete for non-GCC compilers
#define smart_delete(sp) do { if ((sp).ptr) { (sp).deleter((sp).ptr); (sp).ptr = NULL; } } while(0)
#endif
//=========================================================================================================================










/*


//sample usage
#include "smartpointer.h"

//-----------------------------------------------------------------------------------
typedef struct {
    int age;
    char name[32];
} Person;
//-----------------------------------------------------------------------------------
int main(void) {
    smartpointer_t(Person, p, 1);
    p->age = 37;
    strcpy(p->name, "Javad");
    printf("Person: %d, %s\n", p->age, p->name);

#ifdef __GNUC__//memory is auto-management
    //smart_delete(p);//there is no need to free because it is auto free, but if you want you can use
#else//memory is manual-management
    smart_delete(p);//Here it must be called manually to delete memory
#endif

    return 0;
}

*/



//=========================================================================================================================
#ifdef __cplusplus
}
#endif
//=========================================================================================================================
