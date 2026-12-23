#pragma once

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#if defined(__APPLE__)
#include <malloc/malloc.h>
#elif defined(__FreeBSD__) || defined(__DragonFly__)
#include <malloc_np.h>
#elif defined(__NetBSD__) || defined(__OpenBSD__)
#include <stdlib.h>
#else
#include <malloc.h>
#endif

#if !defined(HGL_MEM_ALIGN)
#error HGL_MEM_ALIGN must be defined before including PosixMemory.h
#endif

inline size_t hgl_posix_memory_usable_size(void *ptr)
{
#if defined(__APPLE__)
    return malloc_size(ptr);
#else
    return malloc_usable_size(ptr);
#endif
}

inline size_t hgl_posix_align_normalize_size(size_t align_size)
{
    if(align_size==0)
        align_size=HGL_MEM_ALIGN;
    if(align_size<sizeof(void *))
        align_size=sizeof(void *);
    if((align_size&(align_size-1))==0)
        return align_size;

    size_t aligned=sizeof(void *);
    while(aligned<align_size)
    {
        if(aligned>((size_t)-1)/2)
            return 0;
        aligned<<=1;
    }
    return aligned;
}

inline void *hgl_posix_align_malloc(size_t n,size_t align_size)
{
    if(n==0)
        return(nullptr);

    align_size=hgl_posix_align_normalize_size(align_size);
    if(align_size==0)
        return(nullptr);

    void *ptr=nullptr;
    if(posix_memalign(&ptr,align_size,n)!=0)
        return(nullptr);
    return(ptr);
}

#define hgl_malloc(size)        hgl_posix_align_malloc((size),HGL_MEM_ALIGN)
#define hgl_realloc(ptr,size)   realloc(ptr,size)
#define hgl_free                free

inline void *hgl_align_malloc(size_t n,size_t align_size)
{
    return hgl_posix_align_malloc(n,align_size);
}

template<typename T>
inline T *hgl_align_malloc(size_t n)
{
    if(n==0||n>((size_t)-1)/sizeof(T))
        return(nullptr);
    return (T *)hgl_posix_align_malloc(n*sizeof(T),alignof(T));
}

inline void *hgl_align_realloc(void *ptr,size_t n,size_t align_size)
{
    if(n==0)
    {
        free(ptr);
        return(nullptr);
    }

    align_size=hgl_posix_align_normalize_size(align_size);
    if(align_size==0)
        return(nullptr);

    void *new_ptr=hgl_posix_align_malloc(n,align_size);
    if(!new_ptr)
        return(nullptr);

    if(ptr)
    {
        const size_t old_size=hgl_posix_memory_usable_size(ptr);
        memcpy(new_ptr,ptr,old_size<n?old_size:n);
        free(ptr);
    }

    return(new_ptr);
}

template<typename T>
inline T *hgl_align_realloc(T *ptr,size_t n)
{
    if(ptr&&n>((size_t)-1)/sizeof(T))
        return(nullptr);
    return (T *)hgl_align_realloc((void *)ptr,n*sizeof(T),alignof(T));
}
