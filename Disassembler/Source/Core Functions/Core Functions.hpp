/*
* FUNCTION DEFINITONS ARE IN "Core Functions.cpp" | Core Functions.cpp
*/

// [CF] stands for Core Functions, this namespace contains pre-built functions that are mainly to increase the "Main.cpp" file but this namespace contains all the functions that get files, get modules/dlls, get drivers, load dll's & more stuff that falls into the file catagory
namespace CF
{
	namespace Efficient
	{
		// this function does not take characters from one array and place them in the next, it clones them instead, arguments: [1] the array that you want characters to be pulled from (in), [2] the array that you want the cloned characters to go to (in & out)
		void CloneCharArrayToAnother(char* ArrayToPullDataFrom, char* ArrayToRecieveInput, QWORD Array1Size, QWORD Array2Size);
	}
	namespace File
	{
		// this function gets a file from the current directory, arguments: [1] pass the file name (in), [2]: pass an empty WIN32_FIND_DATAA class (out)
		HANDLE GetFileInDirectory(const char* FileName, WIN32_FIND_DATAA& FileConfiguration);

		// checks if the file exists in the current directory, arguments: [1] pass the file name (in)
		bool DoesFileExist(const char* FileName);

		// reads the specified text from a file, arguments: [1] pass the file handle (in), [2] pass the storage for all the text to be placed into (in & out), [3] how many letters of text are you reading (in)
		bool CffReadFile(HANDLE File, char* StorageForOutput, DWORD NumberOfBytesToRead, DWORD& BytesRead);

		// writes to the file, arguments: [1] pass the file handle (in), [2] pass a pointer to the data you want to write to the file (in)
		bool CffWriteFile(HANDLE File, const char* TextToWrite);
		
		// "CreateFile" is already defined so i had to change the name, arguments: [1] file name (in)
		HANDLE CffCreateFile(const char* FileName);
	}

	namespace Debug
	{
		// use this to get all of the values out of all of the registers, arguments: [1] Registers class (in & out)
		void PullRegisters(Registers* RegisterValues);
	}
}