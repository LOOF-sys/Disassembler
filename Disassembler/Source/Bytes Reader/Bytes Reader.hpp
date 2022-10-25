/*
* FUNCTION DEFINITONS ARE IN "Bytes Reader.cpp" | Bytes Reader.cpp
*/

namespace BytesReader
{
	// this namespace contains functions used by the functions in "BytesReader" namespace
	namespace InternalFunctions
	{
		// converts a char type (character) into an unsigned char / character, arguments: [1] a character to be converted into an unsigned char (in)
		unsigned char signedchar_to_unsignedchar(char character);

		// converts a type unsigned char to a hex (byte), arguments: [1] unsigned character (in), [2] a char array with 2 characters (this will contain 2 characters holding the hex represented in text)
		void unsignedchar_tohex(unsigned char character, char* directString);
	}

	// this namespace is for running processes/loaded things that are not files
	namespace Running
	{
		// this function is used to extract the bytes from a file and import them into a char array to be read, arguments: [1] a handle to a Process class that is initalized, [2] the storage string / char array for the bytes
		void ReadAllExeBytes(Hacker::Process Process, std::string& Bytes);
	}
}