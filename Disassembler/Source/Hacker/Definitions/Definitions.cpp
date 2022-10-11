#include "..\..\Main.hpp"

/*
* Function definitions for "Definitions.hpp" | Definitions.hpp
*/

namespace Hacker
{
	namespace MM
	{
		void __stdcall ManualMapShellCode(ManualMapData* MMData)
		{
			if (!MMData)
			{
				return;
			}

			BYTE* DLLBaseAddress = (BYTE*)MMData;
			PIMAGE_OPTIONAL_HEADER OptionalHeader = &((PIMAGE_NT_HEADERS)(DLLBaseAddress + ((PIMAGE_DOS_HEADER)MMData)->e_lfanew))->OptionalHeader;

			// function pointers
			LoadLibraryAFunction _LoadLibraryA = MMData->PLoadLibraryA;
			GetProcAddressFunction _GetProcAddress = MMData->PGetProcAddress;
			DLLEntryPoint DLLMain = (DLLEntryPoint)(DLLBaseAddress + OptionalHeader->AddressOfEntryPoint);

			BYTE* LocationOffset = DLLBaseAddress - OptionalHeader->SizeOfImage;
			if (LocationOffset)
			{
				if (!OptionalHeader->DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].Size)
				{
					return;
				}

				PIMAGE_BASE_RELOCATION RelocatedData = (PIMAGE_BASE_RELOCATION)(DLLBaseAddress + OptionalHeader->DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].VirtualAddress);

				while (RelocatedData->VirtualAddress)
				{
					uint32_t AmountOfEntries = (RelocatedData->SizeOfBlock - sizeof(IMAGE_BASE_RELOCATION)) / sizeof(WORD);

					WORD* RelativeInfo = (WORD*)RelocatedData + 1;

					for (uint32_t i = 0; i < AmountOfEntries; i++, RelativeInfo++)
					{
						if ((*RelativeInfo >> 12) == IMAGE_REL_BASED_HIGHLOW)
						{
							uint32_t* Patch = (uint32_t*)(DLLBaseAddress + RelocatedData->VirtualAddress + (*RelativeInfo & 0xFFF));

							*Patch = *Patch + (uint32_t)LocationOffset;
						}
					}

					RelocatedData = (IMAGE_BASE_RELOCATION*)((BYTE*)RelocatedData + RelocatedData->SizeOfBlock);
				}
			}

			if (OptionalHeader->DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].Size)
			{
				PIMAGE_IMPORT_DESCRIPTOR ImportDescriptor = (PIMAGE_IMPORT_DESCRIPTOR)(DLLBaseAddress + OptionalHeader->DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress);

				while (ImportDescriptor->Name)
				{
					char* ModuleName = (char*)(DLLBaseAddress + ImportDescriptor->Name);

					HMODULE DLL = _LoadLibraryA(ModuleName);

					uint64_t* ThunkReference = (uint64_t*)(DLLBaseAddress + ImportDescriptor->OriginalFirstThunk);
					uint64_t* FunctionReference = (uint64_t*)(DLLBaseAddress + ImportDescriptor->FirstThunk);

					if (!ThunkReference)
					{
						ThunkReference = FunctionReference;
					}

					for (NULLSPACE; *ThunkReference; ++ThunkReference, ++FunctionReference)
					{
						if (IMAGE_SNAP_BY_ORDINAL(*ThunkReference))
						{
							*FunctionReference = _GetProcAddress(DLL, (char*)(*ThunkReference & 0xffff));
						}
						else
						{
							PIMAGE_IMPORT_BY_NAME Import = (PIMAGE_IMPORT_BY_NAME)(DLLBaseAddress + *ThunkReference);
							*FunctionReference = _GetProcAddress(DLL, Import->Name);
						}
					}

					++ImportDescriptor;
				}
			}

			if (OptionalHeader->DataDirectory[IMAGE_DIRECTORY_ENTRY_TLS].Size)
			{
				PIMAGE_TLS_DIRECTORY ImageDirectory = (PIMAGE_TLS_DIRECTORY)(DLLBaseAddress + OptionalHeader->DataDirectory[IMAGE_DIRECTORY_ENTRY_TLS].VirtualAddress);

				// note: this is a double pointer **
				PIMAGE_TLS_CALLBACK* Callback = (PIMAGE_TLS_CALLBACK*)(ImageDirectory->AddressOfCallBacks);

				for (NULLSPACE; Callback && *Callback; ++Callback)
				{
					(*Callback)(DLLBaseAddress, DLL_PROCESS_ATTACH, NPTR);
				}

				DLLMain(DLLBaseAddress, DLL_PROCESS_ATTACH, NPTR);
			}

			MMData->ModuleHandle = (HMODULE)DLLBaseAddress;
		}
	}
}