#pragma once
#include <stddef.h>
#ifdef MUTABLEBUFFER_LUAJIT
typedef uint32_t MutableBuffer_SizeType;
#else
typedef size_t MutableBuffer_SizeType;
#endif
