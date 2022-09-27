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
			IMAGE_OPTIONAL_HEADER* OptionalHeader = &((IMAGE_NT_HEADERS*)(DLLBaseAddress + ((IMAGE_DOS_HEADER*)MMData)->e_lfanew))->OptionalHeader;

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

				IMAGE_BASE_RELOCATION* RelocatedData = (IMAGE_BASE_RELOCATION*)DLLBaseAddress + OptionalHeader->DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].VirtualAddress;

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

			}
		}
	}
}