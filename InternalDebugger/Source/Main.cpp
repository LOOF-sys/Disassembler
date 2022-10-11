#include "Main.hpp"

bool __stdcall DllMain(HMODULE Module, DWORD CallReason, PVOID ReservedPointer)
{
	switch (CallReason)
	{
	case DLL_PROCESS_ATTACH:
		std::cout << "DLL Injected" << std::endl;
		return true;
	}
}