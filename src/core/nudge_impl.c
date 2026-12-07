#ifdef _WIN32
    #include <malloc.h>

    #define aligned_alloc(alignment, size) _aligned_malloc((size), (alignment))
#endif

#define CKIT_IMPLEMENTATION
#include "ckit.h"

#include "nudge.h"
#include "nudge.c"
