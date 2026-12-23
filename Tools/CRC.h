#pragma once

#include <iostream>

using namespace std;

class CRC32
{
public:
    static unsigned int crc32(
        const unsigned char* data,
        unsigned int length
    );

private:
    static unsigned int crcTable[256];

    static void initCRCTable();
};