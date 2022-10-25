	#include <iostream>
#include <windows.h>
#include <winhttp.h>
#include <TlHelp32.h>
#include <Psapi.h>

#if (!defined __clang__)
#error This project can only be compiled with clang
#endif

/* Key Definitions (line 10 -> 27) */
typedef unsigned long long QWORD, *PQWORD;

#define delete(address, size) VirtualFree(address, size, MEM_DECOMMIT)
#define deallocate(address, size) VirtualFree(address, size, MEM_RELEASE)
#define allocate(size) VirtualAlloc(NULL, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE)

#define NPTR nullptr
#define ArraySize(array) sizeof(array) / sizeof(array[0])
#define NULLSPACE

#if (defined _M_X64)
#define _X64_ 1
#endif

#pragma clang diagnostic ignored "-Wunused-variable"
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
#pragma clang diagnostic ignored "-Winvalid-token-paste"
#pragma clang diagnostic ignored "-W#warnings"
#pragma clang diagnostic ignored "-Wmicrosoft-cast"
#pragma clang diagnostic ignored "-W#warnings"

/* Console Color Definitions (line 29 -> 39) */
#define CONSOLE_RED 12
#define CONSOLE_GREEN 10
#define CONSOLE_LIGHTBLUE 11
#define CONSOLE_YELLOW 14
#define CONSOLE_WHITE 15
#define CONSOLE_VIOLET 13
#define CONSOLE_BASECOLOR 7
#define CONSOLE_DARKBLUE 9
#define CONSOLE_DARKRED 4
#define CONSOLE_DARKLIGHTBLUE 3
#define CONSOLE_DARKLIGHTGREEN 2

template <class VectorType>
class vector
{
	
};

class Registers
{
public:

	Registers() {};

#if (defined _X64_)
	void* Rax = nullptr;
	void* Rbx = nullptr;
	void* Rcx = nullptr;
	void* Rdx = nullptr;
	void* Rsi = nullptr;
	void* Rdi = nullptr;
	void* Rsp = nullptr;
	void* Rbp = nullptr;

	Registers(void* Rax, void* Rbx, void* Rcx, void* Rdx, void* Rsi, void* Rdi, void* Rsp, void* Rbp)
	{
		this->Rax = Rax;
		this->Rbx = Rbx;
		this->Rcx = Rcx;
		this->Rdx = Rdx;
		this->Rsi = Rsi;
		this->Rdi = Rdi;
		this->Rsp = Rsp;
		this->Rbp = Rbp;
	}
#else
	void* Eax = nullptr;
	void* Ebx = nullptr;
	void* Ecx = nullptr;
	void* Edx = nullptr;
	void* Esi = nullptr;
	void* Edi = nullptr;
	void* Esp = nullptr;
	void* Ebp = nullptr;
	Registers(void* Eax, void* Ebx, void* Ecx, void* Edx, void* Esi, void* Edi, void* Esp, void* Ebp)
	{
		this->Eax = Eax;
		this->Ebx = Ebx;
		this->Ecx = Ecx;
		this->Edx = Edx;
		this->Esi = Esi;
		this->Edi = Edi;
		this->Esp = Esp;
		this->Ebp = Ebp;
	}
#endif

};

// undocumented function for cstring class, can be used for measuring array sizes but preferably use CF::CString::length
uint64_t cstring_length(char* array);

class cstring
{
public:
	cstring(const char* string)
	{
		Length = cstring_length((char*)string) + 1;
		Allocated = Length;

		char* NewString = (char*)allocate(Length);

		for (uint64_t i = 0; i <= Length; i++)
		{
			NewString[i] = string[i];
		}

		StringPointer = (void**)NewString;
	}

	cstring(char* string)
	{
		Length = cstring_length(string) + 1;
		Allocated = Length;

		char* NewString = (char*)allocate(Length);

		for (uint64_t i = 0; i <= Length; i++)
		{
			NewString[i] = string[i];
		}

		StringPointer = (void**)NewString;
	}
	
	cstring(char* string, uint64_t StringMemoryCompacity)
	{
		Length = cstring_length(string) + 1;
		Allocated = StringMemoryCompacity;

		char* NewString = (char*)allocate(Length);

		for (uint64_t i = 0; i <= Length; i++)
		{
			NewString[i] = string[i];
		}

		StringPointer = (void**)NewString;
	}

	~cstring() {};

	bool operator!=(char* string)
	{
		return strcmp((const char*)StringPointer, string);
	}

	bool operator==(char* string)
	{
		return !strcmp((const char*)StringPointer, string);
	}

	char operator[](uint64_t Index)
	{
		return ((const char*)StringPointer)[Index];
	}

	cstring operator+(char* string)
	{
		uint64_t AddedLength = strlen(string) + 1;

		// if pre-allocated size for faster allocation is expended then allocate more
		if (Length + AddedLength > Allocated)
		{
			uint64_t TotalLength = Length + AddedLength;

			char* NewString = (char*)allocate(TotalLength);

			// clone old string data to new string (179 <-> 182)
			for (uint64_t i = 0; i <= Length; i++)
			{
				NewString[i] = ((char*)StringPointer)[i];
			}

			// add the new part of the string (passed in argument of function) to the new string (184 <-> 189)
			uint64_t AddingStringIndex = 0;
			for (uint64_t i = Length; i <= TotalLength; i++, AddingStringIndex++)
			{
				NewString[i] = string[AddingStringIndex];
			}

			// remove old string data and reallocate new
			delete(StringPointer, Length);
			StringPointer = (void**)NewString;

			delete((PVOID)string, AddedLength);

			return *this;
		}

		for (uint64_t i = 0; i <= AddedLength; i++, Length++)
		{
			((char*)StringPointer)[Length] = string[i];
		}
		Allocated = Length;

		((char*)StringPointer)[++Length] = '\0';

		return *this;
	}

	cstring operator+(const char* string)
	{
		uint64_t AddedLength = strlen(string) + 1;

		// if pre-allocated size for faster allocation is expended then allocate more
		if (Length + AddedLength > Allocated)
		{
			uint64_t TotalLength = Length + AddedLength;

			char* NewString = (char*)allocate(TotalLength);

			// clone old string data to new string (179 <-> 182)
			for (uint64_t i = 0; i <= Length; i++)
			{
				NewString[i] = ((char*)StringPointer)[i];
			}

			// add the new part of the string (passed in argument of function) to the new string (184 <-> 189)
			uint64_t AddingStringIndex = 0;
			for (uint64_t i = Length; i <= TotalLength; i++, AddingStringIndex++)
			{
				NewString[i] = string[AddingStringIndex];
			}

			// remove old string data and reallocate new
			delete(StringPointer, Length);
			StringPointer = (void**)NewString;

			delete((PVOID)string, AddedLength);

			return *this;
		}

		for (uint64_t i = 0; i <= AddedLength; i++, Length++)
		{
			((char*)StringPointer)[Length] = string[i];
		}
		Allocated = Length;

		((char*)StringPointer)[++Length] = '\0';

		return *this;
	}

	cstring operator+(char character)
	{
		// if pre-allocated size for faster allocation is expended then allocate more
		if (Length + 1 > Allocated)
		{
			uint64_t TotalLength = Length + 1;

			char* NewString = (char*)allocate(TotalLength);

			// clone old string data to new string (179 <-> 182)
			for (uint64_t i = 0; i < Length; i++)
			{
				NewString[i] = ((char*)StringPointer)[i];
			}

			// add 1 new char to new string & fix the string
			NewString[Length] = character;
			NewString[TotalLength] = '\0';
			Allocated = TotalLength;

			// remove old string data and reallocate new
			delete(StringPointer, Length);
			StringPointer = (void**)NewString;

			return *this;
		}

		// add 1 char to the array and fix size
		((char*)StringPointer)[++Length] = character;
		++Allocated;

		return *this;
	}

	// get the length of the stored string, arguments: none
	uint64_t length()
	{
		return Length;
	}

	// returns a number formatted version of the string if possible
	uint64_t tonumber()
	{
		char* array = (char*)StringPointer;

		uint16_t NumberPlace = 0;
		uint64_t Reconstruct = 0;

		for (int32_t i = Length; i > -1; i--, NumberPlace++)
		{
			//std::cout << NumberPlace << std::endl;
			if (array[i] == '1')
			{
				Reconstruct = Reconstruct + (1 * pow(10, NumberPlace));
				continue;
			}

			if (array[i] == '2')
			{
				Reconstruct = Reconstruct + (2 * pow(10, NumberPlace));
				continue;
			}

			if (array[i] == '3')
			{
				Reconstruct = Reconstruct + (3 * pow(10, NumberPlace));
				continue;
			}

			if (array[i] == '4')
			{
				Reconstruct = Reconstruct + (4 * pow(10, NumberPlace));
				continue;
			}

			if (array[i] == '5')
			{
				Reconstruct = Reconstruct + (5 * pow(10, NumberPlace));
				continue;
			}

			if (array[i] == '6')
			{
				Reconstruct = Reconstruct + (6 * pow(10, NumberPlace));
				continue;
			}

			if (array[i] == '7')
			{
				Reconstruct = Reconstruct + (7 * pow(10, NumberPlace));
				continue;
			}

			if (array[i] == '8')
			{
				Reconstruct = Reconstruct + (8 * pow(10, NumberPlace));
				continue;
			}

			if (array[i] == '9')
			{
				Reconstruct = Reconstruct + (9 * pow(10, NumberPlace));
				continue;
			}

			if (array[i] == '0')
			{
				continue;
			}
			else
			{
			// invalid size or not a number
			return 0;
			}
		}

		return Reconstruct;
	}

	// get the const char* directly from the class with this, arguments: none
	const char* c_str()
	{
		return (const char*)StringPointer;
	}

	char* nodirectoryjustfilename()
	{
		uint64_t LastBackslash = 0;

		const char* string = (const char*)StringPointer;

		for (uint64_t i = 0; i < Length; i++)
		{
			if (string[i] == '\\')
			{
				LastBackslash = i;
			}
		}

		++LastBackslash;

		char* NewString = new char[(Length - LastBackslash)];
		NewString[(Length - LastBackslash)] = '\0';

		uint64_t NewStringIndex = 0;

		for (uint64_t i = LastBackslash; i < Length; i++)
		{
			NewString[NewStringIndex++] = string[i];
		}

		return NewString;
	}

	// get the char* directly from the class with this, arguments: none
	char* noconstc_str()
	{
		return (char*)StringPointer;
	}

	void RemoveNewLines()
	{
		for (uint32_t i = 0; i < Length; i++)
		{
			if ((char)((char*)StringPointer)[i] == '\n')
			{
				((char*)StringPointer)[i] = '\0';
			}
		}
	}

	void clear()
	{
		StringPointer = (void**)"";
		Length = 0;
	}
private:

	uint64_t Length = 0;
	uint64_t Allocated = 0;

	// pointer to the main string array of the class
	void** StringPointer = nullptr;
};

extern "C" {
#include "..\Libraries\Lua\lua.h"
#include "..\Libraries\Lua\lauxlib.h"
#include "..\Libraries\Lua\lualib.h"
#include "..\Libraries\Lua\luaconf.h"
}

#include "Core Functions/Core Functions.hpp"
#include "Hacker/Definitions/Definitions.hpp"
#include "Hacker/Hacker.hpp"
#include "Bytes Reader/Bytes Reader.hpp"
#include "Translators/Assembly Translator/Assembly Translator.hpp"
#include "Translators/C++ Translator/C++ Translator.hpp"
#include "Security/Security.hpp"
#include "Lua/Lua.hpp"

class CommandLine
{
public:
	CommandLine(char* array)
	{
		cstring Cmd = "";

		for (uint32_t i = 0; i < (strlen(array) + 1); i++)
		{
			if (array[i] == ' ' || i == strlen(array))
			{
				char* string = new char[Cmd.length() + 1];

				CF::Efficient::CloneCharArrayToAnother(Cmd.noconstc_str(), string, Cmd.length(), Cmd.length());

				PVOID Segment = VirtualAlloc(NULL, Cmd.length() + 1, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

				memcpy(Segment, string, Cmd.length());

				AddressesArray[CommandEntries] = (uint64_t)Segment;

				Cmd.clear();

				++CommandEntries;

				/* If this is a lua code block */
				if (i + 7 < (strlen(array) + 1) && array[i + 1] == '<' && array[i + 2] == '[' && array[i + 3] == '"')
				{
					bool IsAllocated = false;
					for (uint32_t i1 = i + 4; i1 < strlen(array) + 1; i1++)
					{
						if (i1 + 2 == strlen(array))
						{
							Cmd = "use <[\"print(\"example\")\"]>";
							break;
						}

						if (array[i1] == '"' && array[i1 + 1] == ']' && array[i1 + 2] == '>')
						{
							char* string = new char[Cmd.length() + 1];

							CF::Efficient::CloneCharArrayToAnother(Cmd.noconstc_str(), string, Cmd.length(), Cmd.length());

							PVOID Segment = VirtualAlloc(NULL, Cmd.length() + 1, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

							memcpy(Segment, string, Cmd.length());

							AddressesArray[CommandEntries] = (uint64_t)Segment;

							Cmd.clear();

							++CommandEntries;

							IsAllocated = true;

							break;
						}

						Cmd = Cmd + array[i1];
					}

					if (IsAllocated)
					{
						continue;
					}
				}

				continue;
			}

			if (array[i] == (char)13)
			{
				continue;
			}

			Cmd = Cmd + array[i];
		}
	}

	char* operator[](uint32_t Index)
	{
		return (char*)(PVOID)AddressesArray[Index];
	}

	uint32_t GetCommandEntries()
	{
		return CommandEntries;
	}
private:
	uint32_t CommandEntries = 0;
	uint64_t AddressesArray[100] = {};
};