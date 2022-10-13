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

		CF::CString::RemoveNewLines(Cmd, strlen(Cmd));

		CommandLine Commands = Cmd;

		if (Cmd[0] == '!')
		{
			if (!strcmp(Commands[0],"!set"))
			{	
				if (!strcmp(Commands[1], "cmdline"))
				{
					if (!strcmp(Commands[2], "color"))
					{
						uint64_t Code = 0;
						Code = CF::CString::tonumber(Commands[3], CF::CString::length(Commands[3]));

						if (Code == 0)
						{
							continue;
						}

						CF::Console::SetTextColor(Code);
						continue;
					}

					if (!strcmp(Commands[2], "line"))
					{
						char* NewCommandMessage = new char[CF::CString::length(Commands[3]) + 1];
						NewCommandMessage = Commands[3];

						CommandMessage = NewCommandMessage;

						continue;
					}

					continue;
				}
			}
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