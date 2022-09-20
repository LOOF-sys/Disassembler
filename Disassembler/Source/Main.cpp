#include "Main.h"

int main()
{
	Registers* DebugOutput;

	CoreFunctions::Debug::PullRegisters(DebugOutput);

	printf("%p%s%u%s", DebugOutput->Rax, "\n", DebugOutput->Rax, "\n");

	std::cout << "troilet" << std::endl;
	return 0;
}