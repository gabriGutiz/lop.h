/* lop - v0.0.1 - https://github.com/gabriGutiz/lop.h */

#ifndef LOP_H
#define LOP_H

#include <stddef.h>
#include <string.h>

#if defined(LOP_REALLOC) && !defined(LOP_FREE) ||                              \
    !defined(LOP_REALLOC) && defined(LOP_FREE)
#error "You must define LOP_REALLOC and LOP_FREE, or neither."
#endif
#if !defined(LOP_REALLOC) && !defined(LOP_FREE)
#include <stdlib.h>
#define LOP_REALLOC(c, p, s) realloc(p, s)
#define LOP_FREE(c, p) free(p)
#endif

#ifndef LOP_NO_PREFIX
#define LOP_NO_PREFIX
#endif // LOP_NO_PREFIX

#endif // LOP_H

#ifdef LOP_IMPLEMENTATION

#endif // LOP_IMPLEMENTATION
