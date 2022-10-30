#include <iostream>
#include <windows.h>
#include <winhttp.h>
#include <tlhelp32.h>
#include <psapi.h>
#include <DbgHelp.h>

// only exception of a std lib because c++ is an autistic dumb fucking retard
#include <thread>

#if (!defined __clang__)
#error This project can only be compiled with clang
#endif

/* Key Definitions (line 10 -> 27) */
typedef unsigned long long QWORD, *PQWORD;

#define delete(address, size) VirtualFree(address, size, MEM_DECOMMIT)
#define deallocate(address, size) VirtualFree(address, size, MEM_RELEASE)
#define allocate(size) VirtualAlloc(NULL, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE)

#define BadLength(Length) Length == ULLONG_MAX || Length == 0

#define NPTR nullptr
#define ArraySize(array) sizeof(array) / sizeof(array[0])
#define NULLSPACE
#define MAX_ADDRESS 0x7fffffffffff
#define HUGE_ADDRESS 0x2AAAAAAAAAAA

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

#if (defined urmom)
// function pointers for the ntdll structure
namespace ntdllfp
{
	using RtlImageNtHeader = PIMAGE_NT_HEADERS(__stdcall*)(PVOID);
}

// used for gaining access directly to ntdll functions from the ntdll
struct ntdll
{
	ntdll()
	{
		HMODULE ntdll = (GetModuleHandleA("ntdll.dll") == NULL) ? LoadLibraryA("ntdll.dll") : GetModuleHandleA("ntdll.dll");
		RtlImageNtHeader = (ntdllfp::RtlImageNtHeader)GetProcAddress(ntdll, "RtlImageNtHeader");
	}

	~ntdll() {};

	ntdllfp::RtlImageNtHeader RtlImageNtHeader;
};

typedef ntdll* ntdll;
#define ntdllfp ntdll
#endif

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
	cstring(char* string)
	{
		Length = cstring_length(string) + 1;

		if (BadLength(Length))
		{
			Length = 0;
			Allocated = 0;
			return;
		}

		// create a new string for the class
		char* newstring = (char*)allocate(Length + 1);
		memcpy(newstring, string, Length);
		newstring[Length] = '\0';

		// set the allocated space and set the string
		Allocated = Length;
		String = (void**)newstring;
	}

	// "space" is the amount of pre-allocated space for the string (for faster +'ing strings)
	cstring(char* string, uint64_t space)
	{
		Length = cstring_length(string) + 1;

		if ((BadLength(Length)) || (BadLength(space)) || (Length > space))
		{
			Length = 0;
			Allocated = 0;
			return;
		}

		// create a new string for the class
		char* newstring = (char*)allocate(space + 1);
		memcpy(newstring, string, Length);
		newstring[Length] = '\0';

		Allocated = space;

		String = (void**)newstring;
	}

	cstring operator=(char* string)
	{
		uint64_t NewLength = cstring_length(string) + 1;

		if (BadLength(NewLength)) return *this;

		char* newstring = (char*)allocate(NewLength + 1);
		memcpy(newstring, string, NewLength);
		newstring[NewLength] = '\0';

		// delete the old string source & replace with new
		delete(String, Length);
		String = (void**)newstring;

		Length = NewLength;
		Allocated = Length;

		return *this;
	}

	cstring operator+(char* string)
	{
		uint64_t newstringlen = cstring_length(string) + 1;

		if (BadLength(newstringlen)) return *this;

		// if the length of the string + concated one exceeds the pre-allocated space then allocate more
		if (Length + newstringlen > Allocated)
		{
			uint64_t newsize = Length + newstringlen;
			// since visual studio has a retarded brain cancer rape case i have to add this retarded shit here just so it doesnt fucking delete newsize
			__asm
			{
				add newsize, 0
			}

			char* newstring = (char*)allocate(newsize + 1);

			// copies the old string source into the new one, copy the adding string source into the new one, add the new string additions length to the current length, set the end of the string to '\0' and increment Length back to normal (the length in bytes)
			memcpy(newstring, String, Length);
			memcpy(&newstring[Length], string, newstringlen);
			Length = Length + newstringlen;
			newstring[Length] = '\0';

			// delete the old string source & replace with new
			delete(String, Length);
			String = (void**)newstring;
			return *this;
		}

		__asm
		{
			add newstringlen, 0
		}

		// we do string address - length because we need the direct byte to modify since [index] does + 2 each, add the new string segment to the main string, add newstringlen to Length, set the end of the string to '\0' (it works like that because Length is +1 ahead of the index always) and finally add 1 to index to restore 1 index ahead of the '\0' or the total length in bytes
		memcpy((void*)((uint64_t)String + Length), string, newstringlen);
		Length = Length + newstringlen;
		((char*)String)[Length] = '\0';

		return *this;
	}

	cstring operator+(char character)
	{
		if (Length + 1 > Allocated)
		{
			// create a new string for the strings source, clone the old string source into it & add the 1 char (we subtract 1 because the Length is +1 ahead of the '\0' which is 1 ahead in the index of the end of the string so we need to go back 1 to line it up again), fix the end of the string and reincrement the index back to normal
			char* newstring = (char*)allocate(Length + 2);
			memcpy(newstring, String, Length);
			newstring[Length] = character;
			newstring[++Length] = '\0';
			Allocated++;

			// delete the old string source & replace with new
			delete(String, Length);
			String = (void**)newstring;
			return *this;
		}

		((char*)String)[++Length] = character;
		++Allocated;

		return *this;
	}

	const char* c_str()
	{
		return (const char*)String;
	}

	char* noconstc_str()
	{
		return (char*)String;
	}

	// this function was ported from the old cstring (very ass one)
	char* nodirectoryjustfilename()
	{
		uint64_t LastBackslash = 0;

		const char* string = (const char*)String;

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

	// this function was ported from the old cstring (very ass one)
	void RemoveNewLines()
	{
		for (uint32_t i = 0; i < Length; i++)
		{
			if ((char)((char*)String)[i] == '\n')
			{
				((char*)String)[i] = '\0';
			}
		}
	}

	void clear()
	{
		Length = 0;
		Allocated = 0;
		char* newstring = (char*)allocate(1);
		String = (void**)newstring;
	}

	// returns a number formatted version of the string if possible
	uint64_t tonumber()
	{
		char* array = (char*)String;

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

	uint64_t length()
	{
		return Length;
	}

private:
	uint64_t Length = 0;
	uint64_t Allocated = 0;

	void** String = nullptr;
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

		for (uint64_t i = 0; i <= strlen(array); i++)
		{
			if (array[i] == ' ' || i == strlen(array))
			{
				// create new char array and allocates the cmd to it
				char* string = new char[Cmd.length() + 1];
				CF::Efficient::CloneCharArrayToAnother(Cmd.noconstc_str(), string, Cmd.length(), Cmd.length());

				// create the cmd inside of memory to be analyzed, allocate the string to it then set its index in the address table
				PVOID Segment = VirtualAlloc(NULL, Cmd.length() + 1, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
				memcpy(Segment, string, Cmd.length());
				AddressesArray[CommandEntries] = (uint64_t)Segment;

				// clear & fix the index
				Cmd.clear();
				++CommandEntries;

				/* If this is a lua code block */
				if (i + 7 <= strlen(array) && array[i + 1] == '<' && array[i + 2] == '[' && array[i + 3] == '"')
				{
					bool IsAllocated = false;

					for (uint64_t i1 = i + 4; i1 <= strlen(array); i1++)
					{
						if (i1 + 2 == strlen(array))
						{
							Cmd = "use <[\"print(\"example\")\"]>";
							break;
						}

						// if the code end indicator is coming up
						if (array[i1] == '"' && array[i1 + 1] == ']' && array[i1 + 2] == '>')
						{
							// create a new char array and clone lua code text data to it
							char* string = new char[Cmd.length() + 1];
							CF::Efficient::CloneCharArrayToAnother(Cmd.noconstc_str(), string, Cmd.length(), Cmd.length());

							// place lua code data into a free address and allocate it to the address table
							PVOID Segment = VirtualAlloc(NULL, Cmd.length() + 1, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
							memcpy(Segment, string, Cmd.length());
							AddressesArray[CommandEntries] = (uint64_t)Segment;

							// clear cmd and fix index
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

			// whitespace character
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