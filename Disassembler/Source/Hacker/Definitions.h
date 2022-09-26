namespace Hacker
{
	// Manual Map definitions namespace
	namespace MM
	{
		typedef	HMODULE*	(__stdcall* LoadLibraryAFunction)(const char* Module);
		typedef	int32_t*	(__stdcall* GetProcAddressFunction)(HMODULE Module, const char* FunctionName);
		typedef	bool*		(__stdcall* DLLEntryPoint)(HANDLE Module, DWORD CallReason, void* ReservedPointer);

		// "P" stands for pointer in the names of the members in the struct
		struct ManualMapData
		{
			LoadLibraryAFunction PLoadLibraryA	= nullptr;
			GetProcAddressFunction PGetProcAddress = nullptr;
			HMODULE	ModuleHandle = NULL;
		};

		void __stdcall ManualMapShellCode(ManualMapData* MMData)
		{
			if (!MMData)
			{
				return;
			}

			BYTE* DLLBaseAddress = (BYTE*)MMData;
			IMAGE_OPTIONAL_HEADER* OptionalHeader = &((IMAGE_NT_HEADERS*)(DLLBaseAddress + ((IMAGE_DOS_HEADER*)MMData)->e_lfanew))->OptionalHeader;

			LoadLibraryAFunction _LoadLibraryA = MMData->PLoadLibraryA;
			GetProcAddressFunction _GetProcAddress = MMData->PGetProcAddress;
			DLLEntryPoint DLLMain = (DLLEntryPoint)(DLLBaseAddress + OptionalHeader->AddressOfEntryPoint);
		}
	}
}