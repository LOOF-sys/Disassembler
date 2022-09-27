#include "Main.hpp"

int main()
{
	Hacker::Process NewProcess = "HackThis.exe";
	std::cout << NewProcess.GetLoadedModule("ntdll.dll") << std::endl;
	return 0;
}