#include "Main.hpp"

int main()
{
	WIN32_FIND_DATAA FileData = {};
	CF::File::GetFileInDirectory("custom_startup.txt", FileData);

	OFSTRUCT FileInfo = {};
	HANDLE IntroFile = CF::File::OpenFileAndRetrieveHandle("custom_startup.txt", FileInfo);

	if (IntroFile != INVALID_HANDLE_VALUE)
	{
		DWORD FileSize = (FileData.nFileSizeHigh) ? FileData.nFileSizeHigh : FileData.nFileSizeLow;

		char* StartText = new char[FileSize + 2];
		StartText[FileSize] = '\n';
		StartText[FileSize + 1] = '\0';

		CF::File::CffReadFile(IntroFile, StartText, FileSize, *new DWORD(0));

		CF::Console::SetTextColor(CONSOLE_RED);
		CF::Console::print(StartText, strlen(StartText));
		CF::Console::SetTextColor(CONSOLE_BASECOLOR);
	}	
	else
	{
		std::cout << "Credits file does not exist, skipping..." << std::endl;
	}

	char troilet[] = "yo bro";
	char Command[512] = {};
	//ReadConsoleA(GetStdHandle(STD_INPUT_HANDLE), Command, *new DWORD(0), NPTR, NULL);
	

	return 0;
}