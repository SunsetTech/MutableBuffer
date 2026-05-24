require"JiFFI"
local ffi = require"ffi"

ffi.cdef[[
typedef struct _MutableBuffer {
	char* Data;
	uint32_t Size;
	uint32_t Capacity;
} MutableBuffer;

MutableBuffer* MutableBuffer_New(uint32_t InitialCapacity);
uint32_t MutableBuffer_FixIndex(MutableBuffer* Buffer, uint32_t Index);
void MutableBuffer_Init(MutableBuffer* Buffer, uint32_t InitialCapacity);
bool MutableBuffer_Grow(MutableBuffer* Buffer, uint32_t Atleast);
void MutableBuffer_Trim(MutableBuffer* Buffer, uint32_t To);
void MutableBuffer_Move(MutableBuffer* Buffer, uint32_t Count, uint32_t From, uint32_t To); 
bool MutableBuffer_Write(MutableBuffer* Buffer, uint32_t* Position, const char* SourceBuffer, uint32_t Size);
void MutableBuffer_Clamp(MutableBuffer* Buffer, uint32_t* From, uint32_t* Length);
int MutableBuffer_Read(MutableBuffer* Buffer, uint32_t From, uint32_t Length, char* Into);
void MutableBuffer_Free(MutableBuffer* Buffer);

typedef struct _MutableBuffer_Class {
	MutableBuffer* Inner;
} MutableBuffer_Class;]]

local Library = ffi.load"MutableBuffer"

local Position = ffi.new"uint32_t[1]"
local Class = {
	Size = function(self)
		return self.Inner.Size
	end;
	Capacity = function(self)
		return self.Inner.Capacity
	end;
	Trim = function(self, To)
		Library.MutableBuffer_Trim(self.Inner, To-1)
	end;
	Move = function(self, Count, From, To)
		Library.MutableBuffer_Move(self.Inner, Count, From-1, To-1)
	end;
	Write = function(self, Contents, At)
		if At == nil then
			At = self.Inner.Size
		end
		At = At - 1
		Position[0] = At
		local Success = Library.MutableBuffer_Write(self.Inner, Position, Contents, #Contents)
		return Success
	end;
	Read = function(self, From, Length)
		if From == nil then
			From = 1
		end
		if Length == nil then
			Length = self.Inner.Size
		end
		From = From - 1
		local Buffer = ffi.C.malloc(Length)
		local Count = Library.MutableBuffer_Read(self.Inner, From, Length, Buffer)
		local Contents = ffi.string(Buffer, Count)
		ffi.C.free(Buffer)
		return Contents
	end;
};

ffi.metatype(
	"MutableBuffer_Class", {
		__index = Class;
	}
)

local Free = function(Object)
	Library.MutableBuffer_Free(Object.Inner)
end;
local Module; Module = {
	New = function(InitialCapacity)
		if InitialCapacity == nil then
			InitialCapacity = 256
		end
		local Instance = Library.MutableBuffer_New(InitialCapacity)
		return ffi.gc(
			ffi.new("MutableBuffer_Class", Instance),
			Free
		)
	end;
}; return Module
