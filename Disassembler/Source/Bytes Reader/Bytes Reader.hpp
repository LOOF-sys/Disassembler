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
		void ReadAllExeBytes(Hacker::Process Process, cstring &Bytes);

		// this function reads all of the bytes out of a section, useful for getting data more effectively, argument: [1] handle to the Process class that is the target process you want to attack, [2] cstring class to store the bytes inside of, [3] the name of the section to be searched for
		void ReadExeSectionBytes(Hacker::Process, cstring &Bytes, const char* SectionName);

		typedef struct SECTIONS
		{
			// pointer to pointer image section headers: void array [ ptr image section header, ptr image section header ]
			void** Sections = nullptr;

			// this is also the number of slots are allocated in Sections
			uint16_t AmountOfSections = 0;

			PIMAGE_SECTION_HEADER operator[](uint16_t Index)
			{
				return (PIMAGE_SECTION_HEADER)Sections[Index];
			}
		} *PSECTIONS;

		// retrieves the exe sections of an exe lol, arguments: [1] handle to the process class of the target process, [2] a pointer to the SECTIONS class located in this namespace (caps because Sections was already a named variable)
		void GetExeSections(Hacker::Process Process, PSECTIONS Sections);
	}
}