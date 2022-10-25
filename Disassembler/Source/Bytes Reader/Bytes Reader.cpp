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
        void ReadAllExeBytes(Hacker::Process Process, std::string& Bytes)
        {
            BYTE BytesArray[16] = {};

            BYTE Byte = 0;
            char Hex[3] = {};
            Hex[2] = '\0';

            uint64_t BaseAddress = (uint64_t)Process.GetBaseAddress();
            uint64_t EndAddress = (uint64_t)BaseAddress + Process.GetImageSize();

            HANDLE ProcessHandle = Process.GetProcessHandle();

            while (BaseAddress < EndAddress)
            {
                if (ReadProcessMemory(ProcessHandle, (PVOID)BaseAddress, BytesArray, 16, NPTR))
                {
                    for (BYTE i = 0; i < 16; i++)
                    {
                        InternalFunctions::unsignedchar_tohex(BytesArray[i], Hex);

                        Bytes = Bytes + Hex;
                        Bytes = Bytes + " ";
                    }
                    BaseAddress = BaseAddress + 16;
                }
                else
                {
                    ReadProcessMemory(ProcessHandle, (PVOID)BaseAddress, &Byte, 1, NPTR);

                    InternalFunctions::unsignedchar_tohex(Byte, Hex);

                    Bytes = Bytes + Hex;
                    Bytes = Bytes + " ";
                    BaseAddress++;
                }
            }
        }
    }

    namespace Files
    {

    }
}