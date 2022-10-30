#include "Main.hpp"

int main()
{
	WIN32_FIND_DATAA FileData = {};
	CF::File::GetFileInDirectory("custom_startup.txt", FileData);

	OFSTRUCT FileInfo = {};
	HANDLE IntroFile = CF::File::OpenFileAndRetrieveHandle("custom_startup.txt", FileInfo);

	if (IntroFile != INVALID_HANDLE_VALUE)
	{
		DWORD FileSize = FileData.nFileSizeHigh + FileData.nFileSizeLow;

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

	system("echo off");

	SetConsoleTitleA("Cyphassembler - [Disassembler]");

	lua_State* L = luaL_newstate();
	luaL_openlibs(L);
	Lua::Initalize(L);

	Hacker::Process* Process = {};

	Hacker::Process Disassembler = "Disassembler.exe";

	BytesReader::Running::SECTIONS Sections = {};
	BytesReader::Running::GetExeSections(Disassembler, &Sections);
	std::cout << Sections[3]->Name << std::endl;
	return 0;

	while (true)
	{
		Cmd = CF::Console::Input(CommandMessage, strlen(CommandMessage));

		CF::CString::RemoveNewLines(Cmd, strlen(Cmd));

		CommandLine Commands = Cmd;

		if (Cmd[0] == '!')
		{
			if (!strcmp(Commands[0], "!lua"))
			{
				if (!strcmp(Commands[1], "run"))
				{
					if (!strcmp(Commands[2], "string"))
					{
						if (Commands[3] == nullptr)
						{
							continue;
						}

						Lua::ExecuteCode(L, Commands[3]);
					}

					if (!strcmp(Commands[2], "file"))
					{
						if (Commands[3] == nullptr)
						{
							continue;
						}

						if (CF::File::DoesFileExist(Commands[3]))
						{
							WIN32_FIND_DATAA FileInfo = {};

							CF::File::GetFileInDirectory(Commands[3], FileInfo);

							HANDLE File = CF::File::OpenFileAndRetrieveHandle(Commands[3], *new OFSTRUCT());

							if (File == INVALID_HANDLE_VALUE)
							{
								continue;
							}
							
							uint64_t FileSize = FileInfo.nFileSizeHigh + FileInfo.nFileSizeLow;
							char* LuaCode = new char[FileSize + 1];

							if (!CF::File::CffReadFile(File, LuaCode, FileSize, *new DWORD(0)))
							{
								std::cout << GetLastError() << std::endl;
							}

							Lua::ExecuteCode(L, LuaCode);
						}
					}
				}

				if (!strcmp(Commands[1], "runpreset"))
				{

				}

				continue;
			}

			if (!strcmp(Commands[0],"!set"))
			{	
				if (!strcmp(Commands[1], "cmdline"))
				{
					if (!strcmp(Commands[2], "color"))
					{
						if (Commands[2] == nullptr)
						{
							continue;
						}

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
						if (Commands[2] == nullptr)
						{
							continue;
						}

						char* NewCommandMessage = new char[CF::CString::length(Commands[3]) + 1];
						NewCommandMessage = Commands[3];

						CommandMessage = NewCommandMessage;

						continue;
					}

					continue;
				}

				if (!strcmp(Commands[1], "console"))
				{
					if (!strcmp(Commands[2], "name"))
					{
						if (Commands[3] == nullptr)
						{
							continue;
						}

						SetConsoleTitleA(Commands[3]);
					}

					if (!strcmp(Commands[2], "color"))
					{
						if (Commands[3] == nullptr)
						{
							continue;
						}

						cstring Color = "color ";
						Color = Color + Commands[3];

						system(Color.c_str());
						continue;
					}
					continue;
				}
				continue;
			}

			if (!strcmp(Commands[0], "!debug"))
			{
				CF::Console::print("Console is active", strlen("Console is active"));
				Sleep(1000);
				CF::Console::print(".", 1);
				Sleep(1000);
				CF::Console::print(".", 1);
				Sleep(1000);
				CF::Console::print(".", 1);
				CF::Console::print("\n", 1);
				continue;
			}
		}
		
		if (Cmd[0] == '$')
		{
			if (!strcmp(Commands[0], "$process"))
			{
				if (!strcmp(Commands[1], "load"))
				{
					if (Commands[2] == nullptr)
					{
						continue;
					}

					Process = new Hacker::Process(Commands[2]);

					std::cout << Process->GetProcessName().c_str() << std::endl;
				}

				if (!strcmp(Commands[1], "bytes"))
				{
					if (!strcmp(Commands[2], "read"))
					{
						if (!strcmp(Commands[3], "all"))
						{
							// create the dump file name
							cstring FileName = (char*)Process->GetProcessName().c_str();
							FileName = FileName + "_allbytes.txt";

							// create byte reciever
							cstring Bytes = {"", Process->GetImageSize()};
							//cstring Bytes = "";

							// create the dump file, read all of the bytes into the bytes reciever & write them to the file
							HANDLE File = CF::File::CffCreateFile(FileName.c_str());
							BytesReader::Running::ReadAllExeBytes(*Process, Bytes);
							CF::File::CffWriteFile(File, Bytes.c_str());

							cstring PrintMessage = "[Disassembler]: Written to file ";
							PrintMessage = PrintMessage + FileName.noconstc_str();
							PrintMessage = PrintMessage + "\n";

							CF::Console::print(PrintMessage.noconstc_str(), PrintMessage.length());
							CloseHandle(File);
						}

						if (!strcmp(Commands[3], "process"))
						{

						}

						if (!strcmp(Commands[3], "section"))
						{

						}

						if (!strcmp(Commands[3], "startaddress->endaddress"))
						{

						}
					}

					if (!strcmp(Commands[2], "write"))
					{

					}
				}
			}
		}
	}
	return 0;
}

// Main.h function definitions

uint64_t cstring_length(char* array)
{
	for (uint64_t i = 0; NULLSPACE; i++)
	{
		if (i >= HUGE_ADDRESS)
		{
			return 0;
		}
		if (array[i] == '\0')
		{
			return i - 1;
		}
	}
	return 0;
}