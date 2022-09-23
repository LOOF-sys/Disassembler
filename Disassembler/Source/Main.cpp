#include "Main.h"

int main()
{
	DeleteFileA("NewFile.txt");
	HANDLE NewFile = CF::File::CffCreateFile("NewFile.txt");

	CF::File::CffWriteFile(NewFile, "Niggre");

	char* Storage = new char[GetFileSize(NewFile, NPTR)];

	DWORD BytesRead = 0;

	std::cout << CF::File::CffReadFile(NewFile, Storage, sizeof(Storage) + 1, BytesRead) << std::endl;

	std::cout << "Read " << BytesRead << std::endl;
	std::cout << Storage << std::endl;
	return 0;
}