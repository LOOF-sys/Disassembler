// [CF] stands for Core Functions, this namespace contains pre-built functions that are mainly to increase the "Main.cpp" file but this namespace contains all the functions that get files, get modules/dlls, get drivers, load dll's & more stuff that falls into the file catagory
namespace CF
{
	namespace Efficient
	{
		// this function does not take characters from one array and place them in the next, it clones them instead, arguments: [1] the array that you want characters to be pulled from (in), [2] the array that you want the cloned characters to go to (in & out)
		void CloneCharArrayToAnother(char* ArrayToPullDataFrom, char* ArrayToRecieveInput, QWORD Array1Size, QWORD Array2Size)
		{
			for (QWORD i = 0; i < Array1Size && i < Array2Size; i++)
			{
				ArrayToRecieveInput[i] = ArrayToPullDataFrom[i];
			}
		}
	}
	namespace File
	{
		// this function gets a file from the current directory, arguments: [1] pass the file name (in), [2]: pass an empty WIN32_FIND_DATAA class (out)
		HANDLE GetFileInDirectory(const char* FileName, WIN32_FIND_DATAA& FileConfiguration)
		{
			return FindFirstFileA(FileName, &FileConfiguration);
		}

		bool DoesFileExist(const char* FileName)
		{
			WIN32_FIND_DATAA FileConfig = {};

			return (FindFirstFileA(FileName, &FileConfig) != INVALID_HANDLE_VALUE);
		}

		// reads the specified text from a file, arguments: [1] pass the file handle (in), [2] pass the storage for all the text to be placed into (in & out), [3] how many letters of text are you reading (in)
		bool CffReadFile(HANDLE File, char* StorageForOutput, DWORD NumberOfBytesToRead, DWORD &BytesRead)
		{
			OVERLAPPED overlap = {};
			return ReadFile(File, StorageForOutput, NumberOfBytesToRead, &BytesRead, &overlap);
		}

		// writes to the file, arguments: [1] pass the file handle (in), [2] pass a pointer to the data you want to write to the file (in)
		bool CffWriteFile(HANDLE File, const char* TextToWrite)
		{
			return WriteFile(File, TextToWrite, sizeof(TextToWrite), NPTR, NPTR);
		}
		
		// "CreateFile" is already defined so i had to change the name, arguments: [1] file name (in)
		HANDLE CffCreateFile(const char* FileName)
		{
			return CreateFileA(FileName, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NPTR, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NPTR);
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