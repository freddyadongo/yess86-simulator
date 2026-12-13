#include <cstdint>
#define LONGSIZE 8
#ifndef TOOLS_H
#define TOOLS_H

class Tools {
   public:
    static uint64_t buildLong(uint8_t bytes[LONGSIZE]);
    static uint8_t getByte(uint64_t source, int8_t byteNum);
    static void setByte(uint64_t& source, int8_t byteNum);
    static uint64_t getBits(uint64_t source, int8_t low, int8_t high);
    static void setBits(uint64_t& source, int8_t low, int8_t high);
    static void clearBits(uint64_t& source, int8_t low, int8_t high);
    static void flipBits(uint64_t& source, int8_t low, int8_t high);
    static uint8_t sign(uint64_t op);
    static bool addOverflow(uint64_t op1, uint64_t op2);
    static bool subOverflow(uint64_t op1, uint64_t op2);
};
#endif