// this namespace contains pre-built functions that are mainly to increase the "Main.cpp" file but this namespace contains all the functions that get files, get modules/dlls, get drivers, load dll's & more stuff that falls into the file catagory
namespace CoreFunctions
{
	namespace File
	{
		// this function gets a file from the current directory, arguments: [1] pass the file name (in), [2]: pass an empty WIN32_FIND_DATAA class (out)
		HANDLE GetFileInDirectory(const char* FileName, WIN32_FIND_DATAA& FileConfiguration)
		{
			return FindFirstFileA(FileName, &FileConfiguration);
		}

		// reads all the text from a file, arguments: [1] pass the file handle (in), [2] pass the storage for all the text to be placed into (in & out)
		bool ReadAllFromFile(HANDLE File, char* StorageForOutput)
		{
			// EOF = End Of File (read everything)
			return ReadFile(File, StorageForOutput, EOF, NPTR, NPTR);
		}

		// reads the specified text from a file, arguments: [1] pass the file handle (in), [2] pass the storage for all the text to be placed into (in & out), [3] how many letters of text are you reading (in)
		bool ReadFromFile(HANDLE File, char* StorageForOutput, DWORD NumberOfBytesToRead)
		{
			return ReadFile(File, StorageForOutput, NumberOfBytesToRead, NPTR, NPTR);
		}

		bool WriteToAllOfFile(HANDLE File, char* TextToWrite)
		{
			// EOF = End Of File (read everything)
			return WriteFile(File, TextToWrite, EOF, NPTR, NPTR);
		}

		// "CreateFile" is already defined so i had to change the name, arguments: [1] file name (in)
		HANDLE CfCreateFile(const char* FileName)
		{
			return CreateFileA(FileName, GENERIC_READ | GENERIC_WRITE, NULL, NPTR, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NPTR);
		}
	}

	namespace Debug
	{
		void ReturnLastError(const char* OutputHolder)
		{

		}

		// use this to get all of the values out of all of the registers, arguments: [1] Registers class (in & out)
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