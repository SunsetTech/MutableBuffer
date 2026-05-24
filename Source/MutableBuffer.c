#ifdef COMPAT53_PREFIX
	#include <compat-5.3.h>
#endif
#include "MutableBuffer.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

MutableBuffer* MutableBuffer_New(MutableBuffer_SizeType InitialCapacity) {
	if (InitialCapacity == 0) InitialCapacity = 1;
	MutableBuffer* NewBuffer = malloc(sizeof(MutableBuffer));
	NewBuffer->Size = 0;
	NewBuffer->Capacity = InitialCapacity;
	NewBuffer->Data = malloc(NewBuffer->Capacity * sizeof(char));
	return NewBuffer;
}

void MutableBuffer_Init(MutableBuffer* Buffer, MutableBuffer_SizeType InitialCapacity) {
	Buffer->Size = 0;
	Buffer->Capacity = InitialCapacity;
	Buffer->Data = malloc(Buffer->Capacity * sizeof(char));
}

MutableBuffer_SizeType MutableBuffer_FixIndex(MutableBuffer* Buffer, MutableBuffer_SizeType Index) {
	if (Index > Buffer->Size) return Buffer->Size; // NOTE: We allow an index one past the end so that we can start a write there, it'll be in bounds after resize
	return Index;
}

bool MutableBuffer_Grow(MutableBuffer* Buffer, MutableBuffer_SizeType Atleast) {
    MutableBuffer_SizeType GeometricGrowth = Buffer->Capacity + (Buffer->Capacity >> 1);
    MutableBuffer_SizeType MinRequired = Buffer->Capacity + Atleast;
    MutableBuffer_SizeType NewCapacity = (GeometricGrowth > MinRequired) ? GeometricGrowth : MinRequired;
    if (NewCapacity < 16) {
        NewCapacity = 16;
    }
    
    char* ReallocatedData = realloc(Buffer->Data, NewCapacity * sizeof(char));
    if (ReallocatedData == 0) {
        return false;
    }
    
    Buffer->Data = ReallocatedData;
    Buffer->Capacity = NewCapacity;
    return true;
}

void MutableBuffer_Trim(MutableBuffer* Buffer, MutableBuffer_SizeType To) {
	if (To > Buffer->Size) To = Buffer->Size;
	Buffer->Size = To;
}

void MutableBuffer_Move(MutableBuffer* Buffer, MutableBuffer_SizeType Count, MutableBuffer_SizeType From, MutableBuffer_SizeType To) {
    if (From + Count > Buffer->Size || To + Count > Buffer->Size) return;
    memmove(Buffer->Data + To, Buffer->Data + From, Count);
}

bool MutableBuffer_Write(MutableBuffer* Buffer, MutableBuffer_SizeType* Position, const char* SourceBuffer, MutableBuffer_SizeType Size) {
	if (Size == 0) return false;
    *Position = MutableBuffer_FixIndex(Buffer, *Position);
    MutableBuffer_SizeType End = *Position + Size - 1;

    if (End >= Buffer->Capacity) {
        if (!MutableBuffer_Grow(Buffer, End - Buffer->Capacity + 1))
            return false;
    }

    if (End >= Buffer->Size)
        Buffer->Size = End + 1;

    memcpy(Buffer->Data + *Position, SourceBuffer, Size);
    return true;
}


void MutableBuffer_Clamp(MutableBuffer *Buffer, MutableBuffer_SizeType *From, MutableBuffer_SizeType *Length) {
	if (*From >= Buffer->Size) *From = Buffer->Size;
	MutableBuffer_SizeType To = *From + (*Length - 1);
	if (To >= Buffer->Size) {
		MutableBuffer_SizeType Over = To - (Buffer->Size - 1);
		*Length -= Over;
	}
}

int MutableBuffer_Read(MutableBuffer* Buffer, MutableBuffer_SizeType From, MutableBuffer_SizeType Length, char* Into) {
	MutableBuffer_Clamp(Buffer, &From, &Length);
	memcpy(Into, Buffer->Data + From, Length);
	return Length;
}

void MutableBuffer_Free(MutableBuffer *Buffer) {
	free(Buffer->Data);
	free(Buffer);
}
