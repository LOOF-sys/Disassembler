/*
* THIS HEADER HAS NO DEFINITONS CPP FILE, ALL DEFINITONS ARE DIRECTLY HERE
*/

// this namespace contains functions used for debugging, hijacking, dumping and compromising external processes, mainly used for unpacking/dumping other processes memory but in meme cases can be used to inject cheat dll's
namespace Hacker
{
	// Injection methods for the Inject function
	enum Method
	{
		LOADLIBRARYA,
		LOADLIBRARYEXA,
		MANUALMAP
	};

	// Class used for getting DLL's/Process Modules to do shit
	class Module
	{
	public:
		~Module() {};
		Module(HANDLE Process, const char* ModuleName)
		{
			ParentProcess = Process;

			MODULEENTRY32 ModuleEntry = {};
			ModuleEntry.dwSize = sizeof(ModuleEntry);

			HANDLE Snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, GetProcessId(Process));

			while (Module32Next(Snapshot, &ModuleEntry))
			{
				wchar_t ModulePath[MAX_PATH];

				mbstowcs(ModulePath, ModuleName, MAX_PATH);

				if (wcscmp(ModuleEntry.szModule, ModulePath))
				{
					hModule = ModuleEntry.hModule;
					break;
				}
			}

			if (hModule)
			{
				if (GetModuleInformation(Process, hModule, &ModuleInfo, sizeof(ModuleInfo)))
				{
					BaseAddress = ModuleInfo.lpBaseOfDll;
					ImageSize = ModuleInfo.SizeOfImage;
					EntryPoint = ModuleInfo.EntryPoint;

					return;
				}
			}

			hModule = NULL;

			HMODULE ModuleEntries[1024] = {};

			if (EnumProcessModules(Process, ModuleEntries, sizeof(ModuleEntries), new DWORD(0)))
			{
				char ModulePath[MAX_PATH];

				for (uint16_t i = 0; i < 1024; i++)
				{
					if (GetModuleFileNameExA(Process, ModuleEntries[i], ModulePath, ArraySize(ModuleEntries)))
					{
						cstring ModuleFileName = ModulePath;

						if (!strcmp(ModuleFileName.nodirectoryjustfilename(), ModuleName))
						{
							hModule = ModuleEntries[i];

							if (GetModuleInformation(Process, hModule, &ModuleInfo, sizeof(ModuleInfo)))
							{
								BaseAddress = ModuleInfo.lpBaseOfDll;
								ImageSize = ModuleInfo.SizeOfImage;
								EntryPoint = ModuleInfo.EntryPoint;

								return;
							}
						}
					}
				}
			}
		}

		HANDLE GetParentProcess()
		{
			return ParentProcess;
		}

		HMODULE GetModule()
		{
			return hModule;
		}

		MODULEINFO GetModuleInfo()
		{
			return ModuleInfo;
		}

		PVOID GetBaseAddress()
		{
			return BaseAddress;
		}

		PVOID GetEntryPoint()
		{
			return EntryPoint;
		}

		uint64_t GetImageSize()
		{
			return ImageSize;
		}

		bool operator==(int Value)
		{
			if (Value == 0)
			{
				if (hModule == NULL)
				{
					return true;
				}
			}

			return ((int)(uint64_t)hModule == Value);
		}

	private:
		HMODULE hModule = NULL; // annoying because you cant name members the same as class so pretend its just "Module"

		HANDLE ParentProcess = NPTR;

		MODULEINFO ModuleInfo = { NULL };

		PVOID BaseAddress = nullptr;
		PVOID EntryPoint = nullptr;

		uint64_t ImageSize = 0;
	};

	// Class used to load process's into this program and analyze them, inject dlls, and dump etc...
	class Process
	{
	public:
		Process() {};
		Process(const char* ProcessName)
		{
			PROCESSENTRY32 ProcessEntry = {};
			ProcessEntry.dwSize = sizeof(PROCESSENTRY32);

			HANDLE Snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

			wchar_t ArrayProcessName[MAX_PATH] = {};

			mbstowcs(ArrayProcessName, ProcessName, ArraySize(ArrayProcessName));

			this->ProcessName = (char*)ProcessName;

			if (Process32First(Snapshot, &ProcessEntry))
			{
				if (!wcscmp(ProcessEntry.szExeFile, ArrayProcessName))
				{
					ProcessHandle = OpenProcess(PROCESS_ALL_ACCESS, false, ProcessEntry.th32ProcessID);
					ProcessId = ProcessEntry.th32ProcessID;
					CloseHandle(Snapshot);

					Module hModule = GetLoadedModule(ProcessName);

					if (hModule == NULL)
					{
						std::cout << "Process error" << std::endl;
					}

					BaseAddress = hModule.GetBaseAddress();
					ImageSize = hModule.GetImageSize();

					return;
				}
			}

			while (Process32Next(Snapshot, &ProcessEntry))
			{
				if (!wcscmp(ProcessEntry.szExeFile, ArrayProcessName))
				{
					ProcessHandle = OpenProcess(PROCESS_ALL_ACCESS, false, ProcessEntry.th32ProcessID);
					ProcessId = ProcessEntry.th32ProcessID;
					CloseHandle(Snapshot);

					Module hModule = GetLoadedModule(ProcessName);

					if (hModule == NULL)
					{
						std::cout << "Process error" << std::endl;
					}

					BaseAddress = hModule.GetBaseAddress();
					ImageSize = hModule.GetImageSize();

					return;
				}
			}

			ProcessHandle = INVALID_HANDLE_VALUE;
			ProcessId = 0;

			CloseHandle(Snapshot);
		}

		Module GetLoadedModule(const char* ModuleName)
		{
			return Module(ProcessHandle, ModuleName);
		}

		HANDLE GetProcessHandle()
		{
			return ProcessHandle;
		}

		DWORD GetProcessId()
		{
			return ProcessId;
		}

		PVOID GetBaseAddress()
		{
			return BaseAddress;
		}

		uint64_t GetImageSize()
		{
			return ImageSize;
		}

		cstring GetProcessName()
		{
			return ProcessName;
		}

		bool Initalized()
		{
			return initalized;
		}

		bool Inject(Method InjectionMethod, const char* DLLName)
		{
			char DLLPath[MAX_PATH];
			if (!GetFullPathNameA(DLLName, MAX_PATH, DLLPath, NPTR))
			{
				return false;
			}

			if (!CF::File::DoesFileExist(DLLPath))
			{
				return false;
			}

			HMODULE Kernel32 = GetModuleHandleA("kernel32.dll");
			if (Kernel32 == NULL)
			{
				return false;
			}

			if (InjectionMethod == Method::LOADLIBRARYA)
			{
				PVOID LoadLibraryAFunction = GetProcAddress(Kernel32, "LoadLibraryA");
				if (!LoadLibraryAFunction)
				{
					return false;
				}

				PVOID DLLPathAddress = VirtualAllocEx(ProcessHandle, NPTR, strlen(DLLPath) + 1, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
				if (!DLLPathAddress)
				{
					return false;
				}

				if (!WriteProcessMemory(ProcessHandle, DLLPathAddress, DLLPath, strlen(DLLPath), NPTR))
				{
					return false;
				}

				HANDLE Thread = CreateRemoteThread(ProcessHandle, NPTR, 0, (PTHREAD_START_ROUTINE)LoadLibraryAFunction, DLLPath, 0, NPTR);
				if (!Thread)
				{
					return false;
				}

				return true;
			}

			if (InjectionMethod == Method::MANUALMAP)
			{
				// BYTE data type because we are going to be pointing to an array filled with all of the *bytes* within a file
				BYTE* DLLSource = nullptr;
				BYTE* DLLBaseAddress = nullptr;

				// olds
				IMAGE_NT_HEADERS* OldNtHeaders = nullptr;
				IMAGE_OPTIONAL_HEADER* OldOptionalHeader = nullptr;
				IMAGE_FILE_HEADER* OldFileHeader = nullptr;

				// news
				IMAGE_SECTION_HEADER* SectionHeader = nullptr;

				WIN32_FIND_DATAA FileConfiguration;

				HANDLE DLL = CF::File::GetFileInDirectory(DLLPath, FileConfiguration);

				DWORD FileSize = GetFileSize(DLL, NPTR);

				if (FileSize < 0x1000)
				{
					// file too small
					return false;
				}

				DLLSource = new BYTE[FileSize];
				if (!DLLSource)
				{
					// file has no source somehow
					return false;
				}

				if (!CF::File::CffReadFile(DLL, (char*)DLLSource, FileSize, *new DWORD(0)))
				{
					return false;
				}

				// [0x5A, 0x4D] = MZ when outputed as chars
				if (((IMAGE_DOS_HEADER*)DLLSource)->e_magic != 0x5A4D)
				{
					return false;
				}

				OldNtHeaders = (IMAGE_NT_HEADERS*)(DLLSource + ((IMAGE_DOS_HEADER*)DLLSource)->e_lfanew);
				OldOptionalHeader = &OldNtHeaders->OptionalHeader;
				OldFileHeader = &OldNtHeaders->FileHeader;

#if (defined _X64_)
				if (OldFileHeader->Machine != IMAGE_FILE_MACHINE_AMD64)
				{
					std::cout << "Invalid file type" << std::endl;
					return false;
				}

				/* Allocate DLL Size to process to inject the DLL into */

				DLLBaseAddress = (BYTE*)VirtualAllocEx(ProcessHandle, (PVOID)OldOptionalHeader->ImageBase, OldOptionalHeader->SizeOfImage, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

				if (!DLLBaseAddress)
				{
					DLLBaseAddress = (BYTE*)VirtualAllocEx(ProcessHandle, NPTR, OldOptionalHeader->SizeOfImage, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

					if (!DLLBaseAddress)
					{
						return false;
					}
				}

				Hacker::MM::ManualMapData ManualMapData = {};

				ManualMapData.PLoadLibraryA = (Hacker::MM::LoadLibraryAFunction)GetProcAddress(Kernel32, "LoadLibraryA");
				ManualMapData.PGetProcAddress = (Hacker::MM::GetProcAddressFunction)GetProcAddress(Kernel32, "GetProcAddress");

				/* Map Sections & Headers */

				SectionHeader = IMAGE_FIRST_SECTION(OldNtHeaders);

				for (uint32_t i = 0; i < OldFileHeader->NumberOfSections; i++)
				{
					if (SectionHeader->SizeOfRawData)
					{
						if (!WriteProcessMemory(ProcessHandle, DLLBaseAddress + SectionHeader->VirtualAddress, DLLSource + SectionHeader->PointerToRawData, SectionHeader->SizeOfRawData, NPTR))
						{
							std::cout << "Manual Map Failed [1]" << std::endl;
							VirtualFreeEx(ProcessHandle, DLLBaseAddress, sizeof(DLLBaseAddress), MEM_RELEASE);
							return false;
						}
					}
				}

				/* Load the DLL into memory */

				memcpy(DLLSource, &ManualMapData, sizeof(ManualMapData));
				
				if (!WriteProcessMemory(ProcessHandle, DLLBaseAddress, DLLSource, 0x1000, NPTR))
				{
					std::cout << "Failed to write structure to memory [3]" << std::endl;
					return false;
				}

				// allocate shellcode
				PVOID Shellcode = VirtualAllocEx(ProcessHandle, NPTR, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
				if (!Shellcode)
				{
					std::cout << "Manual Map Memory Allocation Failed [2]" << std::endl;
					VirtualFreeEx(ProcessHandle, DLLBaseAddress, sizeof(DLLBaseAddress), MEM_RELEASE);
					return false;
				}

				// write shellcode
				if (!WriteProcessMemory(ProcessHandle, Shellcode, Hacker::MM::ManualMapShellCode, 0x1000, NPTR))
				{
					std::cout << "Failed to execute shellcode [4]" << std::endl;
					return false;
				}

				// execute shellcode
				HANDLE Thread = CreateRemoteThread(ProcessHandle, NPTR, NULL, (PTHREAD_START_ROUTINE)Shellcode, DLLBaseAddress, NULL, NPTR);
				if (!Thread)
				{
					std::cout << "Thread Invalid" << std::endl;
					VirtualFreeEx(ProcessHandle, DLLBaseAddress, sizeof(DLLBaseAddress), MEM_RELEASE);
					return false;
				}

				CloseHandle(Thread);

				HMODULE Check = NULL;
				while (!Check)
				{
					Hacker::MM::ManualMapData CheckedMM = {};
					ReadProcessMemory(ProcessHandle, DLLBaseAddress, CheckedMM.ModuleHandle, sizeof(CheckedMM), NPTR);
					Sleep(10);
					Check = CheckedMM.ModuleHandle;
				}

				return true;

#elif (defined _X86_)
				if (OldFileHeader->Machine != IMAGE_FILE_MACHINE_I386)
				{
					delete &FileSize;
					delete &DLLSource;
					delete[] DLLSource;
					std::cout << "Invalid file type" << std::endl;
					return false;
				}
				return true;
#endif
			}

			return false;
		}

	private:
		cstring ProcessName = "";

		HANDLE ProcessHandle = nullptr;

		PVOID BaseAddress = nullptr;

		DWORD ProcessId = 0;

		uint64_t ImageSize = 0; // Base Address -> End Address

		bool initalized = false;
	};
}