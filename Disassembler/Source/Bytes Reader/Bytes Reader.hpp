/*
* FUNCTION DEFINITONS ARE IN "Bytes Reader.cpp" | Bytes Reader.cpp
*/

namespace BytesReader
{
	// this namespace contains functions used by the functions in "BytesReader" namespace
	namespace InternalFunctions
	{
		// converts a type unsigned char to a hex (byte), arguments: [1] unsigned character (in), [2] a char array with 2 characters (this will contain 2 characters holding the hex represented in text)
		void unsignedchar_tohex(unsigned char character, char* directString);

		// 
		void DisassembleFile();
	}
}