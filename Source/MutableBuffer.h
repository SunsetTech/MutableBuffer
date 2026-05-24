#pragma once
#include <stdbool.h>
#include <stddef.h>
#include "Typedefs.h"
typedef struct {
	char* Data;
	MutableBuffer_SizeType Size;
	MutableBuffer_SizeType Capacity;
} MutableBuffer;

MutableBuffer* MutableBuffer_New(MutableBuffer_SizeType InitialCapacity);
MutableBuffer_SizeType MutableBuffer_FixIndex(MutableBuffer* Buffer, MutableBuffer_SizeType Index);
void MutableBuffer_Init(MutableBuffer* Buffer, MutableBuffer_SizeType InitialCapacity);
bool MutableBuffer_Grow(MutableBuffer* Buffer, MutableBuffer_SizeType Atleast);
void MutableBuffer_Trim(MutableBuffer* Buffer, MutableBuffer_SizeType To);
void MutableBuffer_Move(MutableBuffer* Buffer, MutableBuffer_SizeType Count, MutableBuffer_SizeType From, MutableBuffer_SizeType To); 
bool MutableBuffer_Write(MutableBuffer* Buffer, MutableBuffer_SizeType* Position, const char* SourceBuffer, MutableBuffer_SizeType Size);
void MutableBuffer_Clamp(MutableBuffer* Buffer, MutableBuffer_SizeType* From, MutableBuffer_SizeType* Length);
int MutableBuffer_Read(MutableBuffer* Buffer, MutableBuffer_SizeType From, MutableBuffer_SizeType Length, char* Into);
void MutableBuffer_Free(MutableBuffer* Buffer);
