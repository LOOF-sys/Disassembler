#include <iostream>
#include <windows.h>
#include <TlHelp32.h>
#include <Psapi.h>

typedef unsigned long long QWORD, *PQWORD;

#define NPTR nullptr

#if (defined _M_X64)
#define _X64_ 1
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
#endif

};

#include "Core Functions/Core Functions.h"
#include "Bytes Reader/Bytes Reader.h"
#include "Translators/Assembly Translator/Assembly Translator.h"
#include "Translators/C++ Translator/C++ Translator.h"
#include "Malicious Acts/Malicious Acts.h"