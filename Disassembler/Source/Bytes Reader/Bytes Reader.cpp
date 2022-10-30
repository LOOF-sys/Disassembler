#include "..\Main.hpp"

/*
* FUNCTION DEFINITONS ARE IN "Bytes Reader.cpp" | Bytes Reader.cpp
*/

namespace BytesReader
{
    namespace InternalFunctions
    {
        unsigned char signedchar_to_unsignedchar(char character) {
            unsigned char NewChar;
            return (character < 0 ? NewChar = ((character + 128) + 127) : NewChar = character);
        }

        void unsignedchar_tohex(unsigned char character, char* directString) {
            unsigned char Quotient = character;
            unsigned char Numbers[2] = {};
            char Reconstruct[2];

            Numbers[0] = Quotient % 16;
            Quotient = Quotient / 16;

            Numbers[1] = Quotient % 16;
            Quotient = Quotient / 16;

            /* First Index */
            switch (Numbers[0])
            {
            case 0:
                Reconstruct[0] = '0';
                break;
            case 1:
                Reconstruct[0] = '1';
                break;
            case 2:
                Reconstruct[0] = '2';
                break;
            case 3:
                Reconstruct[0] = '3';
                break;
            case 4:
                Reconstruct[0] = '4';
                break;
            case 5:
                Reconstruct[0] = '5';
                break;
            case 6:
                Reconstruct[0] = '6';
                break;
            case 7:
                Reconstruct[0] = '7';
                break;
            case 8:
                Reconstruct[0] = '8';
                break;
            case 9:
                Reconstruct[0] = '9';
                break;
            case 10:
                Reconstruct[0] = 'A';
                break;
            case 11:
                Reconstruct[0] = 'B';
                break;
            case 12:
                Reconstruct[0] = 'C';
                break;
            case 13:
                Reconstruct[0] = 'D';
                break;
            case 14:
                Reconstruct[0] = 'E';
                break;
            case 15:
                Reconstruct[0] = 'F';
                break;
            default:
                std::cout << Numbers[0] << std::endl;
                std::cout << "ANOMALY DETECTED" << std::endl;
                system("pause");
                break;
            }

            /* 2nd Index */
            switch (Numbers[1])
            {
            case 0:
                Reconstruct[1] = '0';
                break;
            case 1:
                Reconstruct[1] = '1';
                break;
            case 2:
                Reconstruct[1] = '2';
                break;
            case 3:
                Reconstruct[1] = '3';
                break;
            case 4:
                Reconstruct[1] = '4';
                break;
            case 5:
                Reconstruct[1] = '5';
                break;
            case 6:
                Reconstruct[1] = '6';
                break;
            case 7:
                Reconstruct[1] = '7';
                break;
            case 8:
                Reconstruct[1] = '8';
                break;
            case 9:
                Reconstruct[1] = '9';
                break;
            case 10:
                Reconstruct[1] = 'A';
                break;
            case 11:
                Reconstruct[1] = 'B';
                break;
            case 12:
                Reconstruct[1] = 'C';
                break;
            case 13:
                Reconstruct[1] = 'D';
                break;
            case 14:
                Reconstruct[1] = 'E';
                break;
            case 15:
                Reconstruct[1] = 'F';
                break;
            default:
                std::cout << Numbers[1] << std::endl;
                std::cout << "ANOMALY DETECTED" << std::endl;
                system("pause");
                break;
            }
            directString[0] = Reconstruct[0];
            directString[1] = Reconstruct[1];
        }
    }

    namespace Running
    {
        void ReadAllExeBytes(Hacker::Process Process, cstring &Bytes)
        {
            char GlobalHex[3] = {};
            GlobalHex[2] = '\0';

            uint64_t ImageSize = Process.GetImageSize();
            uint64_t BytesRead = 0;

            HANDLE ProcessHandle = Process.GetProcessHandle();

            BYTE* BytesArray = new BYTE[ImageSize];

            if (ReadProcessMemory(ProcessHandle, Process.GetBaseAddress(), BytesArray, ImageSize, &BytesRead))
            {
                if (BytesRead > 0xffff)
                {
                    uint64_t Bytes1 = 0; // 0 -> 1
                    uint64_t Bytes2 = BytesRead / 5; // 1 -> 2
                    uint64_t Bytes3 = (BytesRead / 5) + Bytes2; // 2 -> 3
                    uint64_t Bytes4 = (BytesRead / 5) + Bytes3; // 3 -> 4
                    uint64_t Bytes5 = (BytesRead / 5) + Bytes4; // 4 -> 5 (end)

                    cstring Segment1 = "";
                    cstring Segment2 = "";
                    cstring Segment3 = "";
                    cstring Segment4 = "";
                    cstring Segment5 = "";

                    bool Finished1 = false;
                    bool Finished2 = false;
                    bool Finished3 = false;
                    bool Finished4 = false;

                    // scans segment 1 of memory
                    std::thread([&]() -> void
                    {
                        char Hex[3] = {};
                        Hex[2] = '\0';
                        for (uint64_t i = 0; i < Bytes2; i++)
                        {
                            InternalFunctions::unsignedchar_tohex(BytesArray[i], Hex);
                            Segment1 = Segment1 + Hex + ' ';
                        }
                        Finished1 = true;
                    }).detach();

                    // scans segment 2 of memory
                    std::thread([&]() -> void
                    {
                        char Hex[3] = {};
                        Hex[2] = '\0';
                        for (uint64_t i = Bytes2; i < Bytes3; i++)
                        {
                            InternalFunctions::unsignedchar_tohex(BytesArray[i], Hex);
                            Segment2 = Segment2 + Hex + ' ';
                        }
                        Finished2 = true;
                    }).detach();

                    // scans segment 3 of memory
                    std::thread([&]() -> void
                    {
                        char Hex[3] = {};
                        Hex[2] = '\0';
                        for (uint64_t i = Bytes3; i < Bytes4; i++)
                        {
                            InternalFunctions::unsignedchar_tohex(BytesArray[i], Hex);
                            Segment3 = Segment3 + Hex + ' ';
                        }
                        Finished3 = true;
                    }).detach();

                    // scans segment 4 of memory
                    std::thread([&]() -> void
                    {
                        char Hex[3] = {};
                        Hex[2] = '\0';
                        for (uint64_t i = Bytes4; i < Bytes5; i++)
                        {
                            InternalFunctions::unsignedchar_tohex(BytesArray[i], Hex);
                            Segment4 = Segment4 + Hex + ' ';
                        }
                        Finished4 = true;
                    }).detach();

                    // scans segment 5 of memory
                    char Hex[3] = {};
                    Hex[2] = '\0';
                    for (uint64_t i = Bytes5; i < ImageSize; i++)
                    {
                        InternalFunctions::unsignedchar_tohex(BytesArray[i], Hex);
                        Segment5 = Segment5 + Hex + ' ';
                    }

                    // wait for all other threads to finish
                    while (!Finished1 || !Finished2 || !Finished3 || !Finished4)
                    {
                        Sleep(1);
                    }

                    Bytes = Bytes + Segment1.noconstc_str() + Segment2.noconstc_str() + Segment3.noconstc_str() + Segment4.noconstc_str() + Segment5.noconstc_str();
                    std::cout << "Read" << std::endl;
                }

                for (uint64_t i = 0; i < ImageSize; i++)
                {
                    InternalFunctions::unsignedchar_tohex(BytesArray[i], GlobalHex);
                    Bytes = Bytes + GlobalHex + ' ';
                }
            }
            else
            {
                std::cout << GetLastError() << std::endl;
            }
        }
            
        void GetExeSections(Hacker::Process Process, PSECTIONS Sections)
        {
            uint64_t ImageSize = Process.GetImageSize();

            BYTE* Bytes = new BYTE[ImageSize];

            if (!ReadProcessMemory(Process.GetProcessHandle(), Process.GetBaseAddress(), Bytes, ImageSize, NPTR))
            {
                std::cout << GetLastError() << std::endl;
                system("pause");
            }

            PIMAGE_DOS_HEADER ExeDos = (PIMAGE_DOS_HEADER)Bytes;

            PIMAGE_NT_HEADERS ExeNtInfo = (PIMAGE_NT_HEADERS)(Bytes + ExeDos->e_lfanew);

            PIMAGE_SECTION_HEADER Section = IMAGE_FIRST_SECTION(ExeNtInfo);
            
            Sections->AmountOfSections = ExeNtInfo->FileHeader.NumberOfSections;
            Sections->Sections = (void**)allocate(ExeNtInfo->FileHeader.NumberOfSections * 8);

            for (uint16_t i = 0; i < ExeNtInfo->FileHeader.NumberOfSections; i++)
            {
                Sections->Sections[i] = Section;
                Section++;
            }
        }

        void ReadExeSectionBytes(Hacker::Process Process, cstring &Bytes, const char* SectionName)
        {
            
        }
    }

    namespace Files
    {

    }
}