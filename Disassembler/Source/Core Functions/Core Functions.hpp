/*
* FUNCTION DEFINITONS ARE IN "Core Functions.cpp" | Core Functions.cpp
*/

// [CF] stands for Core Functions, this namespace contains pre-built functions that are mainly to increase the "Main.cpp" file but this namespace contains all the functions that get files, get modules/dlls, get drivers, load dll's & more stuff that falls into the file catagory
namespace CF
{
	namespace Efficient
	{
		// this function does not take characters from one array and place them in the next, it clones them instead, arguments: [1] the array that you want characters to be pulled from (in), [2] the array that you want the cloned characters to go to (in & out)
		void CloneCharArrayToAnother(char* ArrayToPullDataFrom, char* ArrayToRecieveInput, uint64_t Array1Size, uint64_t Array2Size);
	}

	namespace CString
	{
		// this function converts a string into a number, arguments: [1] string / char* / char[] to be converted into number (in), [2] the length/size of the string / char array
		uint64_t tonumber(char* array, uint16_t arraySize);

		// this function removes the "\n" character from string arrays and replaces it with a terminate character "\0", arguments: [1] the string / char array that yo want to have no lines (in & out), [2] the array size / length (in)
		void RemoveNewLines(char* array, uint64_t arraySize);

		// this function gets the length of the string based off of where the terminated string character is, arguments: [1] string / char array to get the size from (in)
		uint64_t length(char* array);
	}

	namespace Console
	{
		// set the lines printed after this is called's text color to the specified, arguments: [1] pass the color code (in)
		bool SetTextColor(uint16_t ColorCode);

		// this function directly outputs to the console (strings only), arguments: [1] string to be outputted char* / char[] (in), [2] length/size of the array or chars (in)
		bool print(char* Text, uint32_t TextLength);

		// this function is used to get input from the console (std::cin), arguments: [1] string / char* / char[] to store the command in (in & out), [2] the pre-allocated size of the string / char array (in)
		char* Input(char* Message, uint32_t MessageLength);
	}

	namespace File
	{
		// this function gets a file from the current directory, arguments: [1] pass the file name (in), [2]: pass an empty WIN32_FIND_DATAA class (out)
		HANDLE GetFileInDirectory(const char* FileName, WIN32_FIND_DATAA& FileConfiguration);

		// this function gets & returns an opened file handle to the file specified, use this when trying to read/write, arguments: [1] pass the file name (in), [2] pass an OFSTRUCT for file info (in & out)
		HANDLE OpenFileAndRetrieveHandle(const char* FileName, OFSTRUCT& FileInfo);

		// checks if the file exists in the current directory, arguments: [1] pass the file name (in)
		bool DoesFileExist(const char* FileName);

		// reads the specified text from a file, arguments: [1] pass the file handle (in), [2] pass the storage for all the text to be placed into (in & out), [3] how many letters of text are you reading (in)
		bool CffReadFile(HANDLE File, char* StorageForOutput, uint32_t NumberOfBytesToRead, DWORD& BytesRead);

		// writes to the file, arguments: [1] pass the file handle (in), [2] pass a pointer to the data you want to write to the file (in)
		bool CffWriteFile(HANDLE File, const char* TextToWrite);

		// "CreateFile" is already defined so i had to change the name, arguments: [1] file name (in)
		HANDLE CffCreateFile(const char* FileName);
	}

	namespace Https
	{
		
	}

	namespace Debug
	{
		// use this to get all of the values out of all of the registers, arguments: [1] Registers class (in & out)
		void PullRegisters(Registers* RegisterValues);
	}
}