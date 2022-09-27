/*
* FUNCTION DEFINITONS ARE IN "Definitions.cpp" | Definitions.cpp
*/

namespace Hacker
{
	// Manual Map definitions namespace
	namespace MM
	{
		typedef	HMODULE*	(__stdcall* LoadLibraryAFunction)(const char* Module);
		typedef	int32_t*	(__stdcall* GetProcAddressFunction)(HMODULE Module, const char* FunctionName);
		typedef	bool*		(__stdcall* DLLEntryPoint)(HANDLE Module, DWORD CallReason, void* ReservedPointer);

		// "P" stands for pointer in the names of the members in the struct, manual map data structure
		struct ManualMapData
		{
			LoadLibraryAFunction PLoadLibraryA	= nullptr;
			GetProcAddressFunction PGetProcAddress = nullptr;
			HMODULE	ModuleHandle = NULL;
		};

		// manual map shellcode function that is injected into the target process to map the DLL, arguments: [1] Manual Map Data structure (in)
		void __stdcall ManualMapShellCode(ManualMapData* MMData);
	}
}