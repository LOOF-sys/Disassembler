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

		char* StartText = new char[FileSize + 3];
		StartText[FileSize] = '\n';
		StartText[FileSize + 1] = '\n';
		StartText[FileSize + 2] = '\0';

		CF::File::CffReadFile(IntroFile, StartText, FileSize, *new DWORD(0));

		CF::Console::SetTextColor(CONSOLE_RED);
		CF::Console::print(StartText, strlen(StartText));
		CF::Console::SetTextColor(CONSOLE_BASECOLOR);
	}	
	else
	{
		std::cout << "Credits file does not exist, skipping..." << std::endl;
	}

	char* CommandMessage = "[Command] > ";
	char* Cmd = nullptr;

	while (true)
	{
		Cmd = CF::Console::Input(CommandMessage, strlen(CommandMessage));
		
		CommandLine NewCmd = Cmd;

		std::cout << NewCmd.GetCommandEntries() << " " << std::endl;

		CF::Console::print(NewCmd[1], strlen(NewCmd[1]));

		if (Cmd[0] == '!')
		{
			//if (FirstCmd == "")
		}
		
		if (Cmd[0] == '$')
		{

		}

		if (Cmd[0] == '-')
		{

		}
	}
	return 0;
}