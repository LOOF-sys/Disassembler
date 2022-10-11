#include <iostream>
#include <windows.h>
#include <TlHelp32.h>
#include <Psapi.h>

#if (!defined __clang__)
#error This project can only be compiled with clang
#endif

/* Key Definitions (line 10 -> 27) */
typedef unsigned long long QWORD, *PQWORD;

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

class cstring
{
public:
	cstring(const char* string)
	{
		StringPointer = (void**)string;
		Length = strlen(string);
	}

	cstring(char* string)
	{
		StringPointer = (void**)string;
		Length = strlen(string);
	}

	~cstring() {};

	cstring operator!=(const char* string)
	{
		CompareValue = strcmp((const char*)StringPointer, string);
		return *this;
	}

	cstring operator+(const char* string)
	{
		char* array = new char[Length + strlen(string) + 1];
		
		for (uint64_t i = 0; i < Length; i++)
		{
			array[i] = (char)((const char*)StringPointer)[i];
		}

		uint64_t StringIndex = 0;
		for (uint64_t i = Length; i < Length + strlen(string); i++, StringIndex++)
		{
			array[i] = string[StringIndex];
		}

		StringPointer = (void**)array;

		Length = strlen(array);

		return array;
	}

	// get the length of the stored string, arguments: none
	uint64_t length()
	{
		return Length;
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

		QWORD NewStringIndex = 0;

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

	// check the compare result (after doing a ==/!= operation), arguments: none
	bool CompareResult()
	{
		return CompareValue;
	}
private:

	bool CompareValue = false;
	uint64_t Length = 0;

	// pointer to the main string array of the class
	void** StringPointer = nullptr;
};

#include "Core Functions/Core Functions.hpp"
#include "Bytes Reader/Bytes Reader.hpp"
#include "Translators/Assembly Translator/Assembly Translator.hpp"
#include "Translators/C++ Translator/C++ Translator.hpp"
#include "Security/Security.hpp"
#include "Hacker/Definitions/Definitions.hpp"
#include "Hacker/Hacker.hpp"
#include "Deobfuscators/Themida/Themida.hpp"