#include "..\Main.hpp"

/*
* Function definitions for "Core Functions.hpp" | Core Functions.hpp
*/

namespace CF
{
	namespace Efficient
	{
		void CloneCharArrayToAnother(char* ArrayToPullDataFrom, char* ArrayToRecieveInput, uint32_t Array1Size, uint32_t Array2Size)
		{
			for (uint32_t i = 0; i < Array1Size && i < Array2Size; i++)
			{
				ArrayToRecieveInput[i] = ArrayToPullDataFrom[i];
			}
		}
	}

	namespace Console
	{
		bool SetTextColor(uint16_t ColorCode)
		{
			return SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), ColorCode);
		}

		bool print(char* Text, uint32_t TextLength)
		{
			return WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), Text, TextLength, new DWORD(0), NULL);
		}

		bool input(char* Message, uint32_t MessageLength, char* Input)
		{
			
		}
	}

	namespace File
	{
		HANDLE GetFileInDirectory(const char* FileName, WIN32_FIND_DATAA& FileConfiguration)
		{
			return FindFirstFileA(FileName, &FileConfiguration);
		}

		HANDLE OpenFileAndRetrieveHandle(const char* FileName, OFSTRUCT &FileInfo)
		{
			return (HANDLE)(uint64_t)OpenFile(FileName, &FileInfo, OF_READWRITE);
		}

		bool DoesFileExist(const char* FileName)
		{
			WIN32_FIND_DATAA FileConfig = {};

			HANDLE Return = FindFirstFileA(FileName, &FileConfig);

			return (Return != INVALID_HANDLE_VALUE && Return > (PVOID)0);
		}

		bool CffReadFile(HANDLE File, char* StorageForOutput, uint32_t NumberOfBytesToRead, DWORD& BytesRead)
		{
			OVERLAPPED overlap = {};
			
			return ReadFile(File, StorageForOutput, NumberOfBytesToRead, &BytesRead, &overlap);
		}

		bool CffWriteFile(HANDLE File, const char* TextToWrite)
		{
			return WriteFile(File, TextToWrite, sizeof(TextToWrite), NPTR, NPTR);
		}

		HANDLE CffCreateFile(const char* FileName)
		{
			return CreateFileA(FileName, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NPTR, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NPTR);
		}
	}

	namespace Debug
	{
		void PullRegisters(Registers* RegisterValues)
		{
#if (defined _X64_)
			void* Rax = nullptr;
			void* Rbx = nullptr;
			void* Rcx = nullptr;
			void* Rdx = nullptr;
			void* Rsi = nullptr;
			void* Rdi = nullptr;
			void* Rsp = nullptr;
			void* Rbp = nullptr;
			__asm
			{
				mov Rax, rax
				mov Rbx, rbx
				mov Rcx, rcx
				mov Rdx, rdx
				mov Rsi, rsi
				mov Rdi, rdi
				mov Rsp, rsp
				mov Rbp, rbp
			}
			*RegisterValues = {
				Rax,
				Rbx,
				Rcx,
				Rdx,
				Rsi,
				Rdi,
				Rsp,
				Rbp
			};
#else
			void* Eax = nullptr;
			void* Ebx = nullptr;
			void* Ecx = nullptr;
			void* Edx = nullptr;
			void* Esi = nullptr;
			void* Edi = nullptr;
			void* Esp = nullptr;
			void* Ebp = nullptr;
			__asm
			{
				mov Eax, eax
				mov Ebx, ebx
				mov Ecx, ecx
				mov Edx, edx
				mov Esi, esi
				mov Edi, edi
				mov Esp, esp
				mov Ebp, ebp
			}
			*RegisterValues = {
				Eax,
				Ebx,
				Ecx,
				Edx,
				Esi,
				Edi,
				Esp,
				Ebp
			};
#endif
		}
	}
}