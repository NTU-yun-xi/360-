#include "CRC.h"

unsigned int CRC32::crcTable[256];

void CRC32::initCRCTable()
{
    unsigned int crc;

    for (unsigned int i = 0; i < 256; i++)
    {
        crc = i;

        for (unsigned int j = 0; j < 8; j++)
        {
            if (crc & 1)
            {
                crc = (crc >> 1) ^ 0xEDB88320;
            }
            else
            {
                crc >>= 1;
            }
        }

        crcTable[i] = crc;
    }
}

unsigned int CRC32::crc32(
    const unsigned char* data,
    unsigned int length
)
{
    static bool init = false;

    if (!init)
    {
        initCRCTable();
        init = true;
    }

    unsigned int crc = 0xFFFFFFFF;

    for (unsigned int i = 0; i < length; i++)
    {
        unsigned char index =
            (crc ^ data[i]) & 0xFF;

        crc = (crc >> 8) ^ crcTable[index];
    }

    return crc ^ 0xFFFFFFFF;
}