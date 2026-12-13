#include <cstdint>
#include <cstdlib>
#include <string>

#include "Tools.h"

/*
Testing the comments
*/


/*
 * Hints/Notes:
 * 1) Pay attention to what the comments say.
 * 2) Sometimes a function returns the source input if input validation
 *    fails, sometimes it returns 0, and sometimes it simply returns
 *    (void return type).
 * 3) Pay attention to the "rules".
 * 4) You won't get credit for a method if it passes the tests but
 *    breaks the "rules".
 * 5) if the rule is no loops then you cannot use while, do-while, for
 * 6) if the rule is no conditionals then you cannot use if, if-else,
 *    switch or ternary statements
 * 7) If you shift a variable by an amount that is equal to or
 *    larger than its size, then the shift doesn't happen. For example,
 *    if n is a 64 bit unsigned int then n >> 64 is n (not 0).
 * 8) If you need a 64 bit constant, you need to follow the constant
 *    by either ul (unsigned long), l (long), ull (unsigned long long),
 *    or ll (long long). For example, 3ul, 3l, 3ull, 3ll are all eight bytes.
 *    By default, 3 without the suffix is a 32 bit int.
 * 9) >> (right shift) shifts off low order bits
 * 10) << (left shift) shifts off high order bits
 * 11) right shift of a signed variable maintains the sign bit;
 *     right shift of an unsigned variable brings in 0 as the sign bit
 *
 */

/**
 * builds a 64-bit long out of an array of 8 bytes
 *
 * @param bytes an array of 8 bytes
 * @return uint64_t where the low order byte is bytes[0] and
 *         the high order byte is bytes[7]
 *
 * RULES:
 *   1) no more than ten lines of code
 *   2) use a loop
 */
uint64_t Tools::buildLong(uint8_t bytes[LONGSIZE]) 
{
    uint64_t result = 0;

    for (int i = 0; i < LONGSIZE; i++) {
        result |= static_cast<uint64_t>(bytes[i]) << (i * 8);
    }

    return result;
}

/**
 * accepts as input a uint64_t and returns the designated byte
 * within the uint64_t; returns 0 if the indicated byte number
 * is out of range
 *
 * for example, getByte(0x1122334455667788, 7) returns 0x11
 *              getByte(0x1122334455667788, 1) returns 0x77
 *              getByte(0x1122334455667788, 8) returns 0
 *
 * @param source The source data
 * @param byteNum The byte to return (0 through 7), where byte 0
 *                is the low order byte
 * @return 0 if byteNum is out of range
 *         byte 0, 1, .., or 7 of source if byteNum is within range
 *
 * RULES:
 * 1) you can use an if to handle error checking on input
 * 2) no loops or conditionals (other than for 1) or switch
 */
uint8_t Tools::getByte(uint64_t source, int8_t byteNum) 
{
    if (byteNum < 0 || byteNum > 7)
    {
        return 0;
    }

    return uint8_t((source >> (byteNum * 8)) & 0xFFULL);
}

/**
 * accepts as input an uint64_t and sets the designated byte
 * within the uint64_t to 0xff; simply returns if the indicated byte number
 * is out of range
 *
 * for example, setByte(0x1122334455667788, 7) sets source to 0xff22334455667788
 *              setByte(0x1122334455667788, 1) sets source to 0x112233445566ff88
 *
 * @param source The source data, possibly modified by this call
 * @param byteNum The byte to modify (0 through 7), byte 0 is the low order byte
 *
 * RULES:
 * 1) you can use an if to handle error checking on input
 * 2) no loops or conditionals (other than for 1) or switch
 */
void Tools::setByte(uint64_t& source, int8_t byteNum) {
    if (byteNum < 0 || byteNum > 7) {
        return;
    }
    
    source |= (0xFFULL << (byteNum * 8));
}

/**
 * accepts as input an uint64_t and returns the bits low through
 * high of the uint64_t. bit 0 is the low order bit and bit 63
 * is the high order bit. returns 0 if the low or high bit numbers
 * are out of range
 *
 * for example, getBits(0x8877665544332211, 0, 7) returns 0x11
 *              getBits(0x8877665544332211, 4, 11) returns 0x21
 *              getBits(0x8877665544332211, 0, 63) returns 0x8877665544332211
 *              getBits(0x8877665544332211, 0, 64) returns 0
 *
 * @param source The source data, holds the bits to be grabbed and returned
 * @param low The bit number of the lowest numbered bit to be returned
 * @param high The bit number of the highest numbered bit to be returned
 * @return a uint64_t that holds a subset of the source bits that is returned
 *         in the low order bits; returns 0 if low or high is out of range
 *
 * RULES:
 * 1) you can use an if to handle error checking on input
 * 2) no loops or conditionals (other than for 1) or switch
 */
uint64_t Tools::getBits(uint64_t source, int8_t low, int8_t high) {
    if (low < 0 || high < 0 || low > 63 || high > 63 || low > high){
        return 0;
    }
    return (source >> low) & (~0ULL >> (63 - high + low));
}

/**
 * sets the bits of source in the range specified by the low and high
 * parameters to 1. simply returns source if bit numbers are out of range
 *
 * for example,
 *    setBits(0x1122334455667788, 0, 7) sets source to
 *      0x11223344556677ff
 *    setBits(0x1122334455667788, 8, 0xf) sets source to
 *      0x112233445566ff88
 *    setBits(0x1122334455667788, 8, 64) doesn't modify source
 *      because 64 is out of range
 *
 * @param source The source data, possibly modified by this call
 * @param low The bit number of the lowest numbered bit to be set to 1
 * @param high The bit number of the highest numbered bit to be set to 1
 *
 * RULES:
 * 1) you can use an if to handle error checking on input
 * 2) no loops or conditionals (other than for 1) or switch
 * 3) you can use other functions you have written, for example, getBits
 */
void Tools::setBits(uint64_t& source, int8_t low, int8_t high) 
{
    if (low < 0 || high < 0 || low > 63 || high > 63 || low > high){
        return;
    }

    source |= getBits(~0ULL, 0, high - low) << low;
}

/**
 * clears the bits of source in the range low to high to 0 (clears them).
 * simply returns if the low or high bit numbers are out of range
 *
 * for example, clearBits(0x1122334455667788, 0, 7) returns 0x1122334455667700
 *              clearBits(0x1122334455667788, 8, f) returns 0x1122334455660088
 *
 * @param source The source data, possibly modified by this call
 * @param low The bit number of the lowest numbered bit to be set to 0
 * @param high The bit number of the highest numbered bit to be set to 0
 *
 * RULES:
 * 1) you can use an if to handle error checking on input
 * 2) no loops or conditionals (other than for 1) or switch
 * 3) you can use other functions you have written, for example, getBits
 */
void Tools::clearBits(uint64_t& source, int8_t low, int8_t high) {
    if (low < 0 || high < 0 || low > 63 || high > 63 || low > high){
        return;
    }
    
    source &= ~(getBits(~0ULL, 0, high - low) << low);
    
}

/**
 * flips the bits of source in the range low to high to (changes 0 to 1 and
 * 1 to 0). simply returns if the low or high bit numbers are out of range
 *
 * for example, 
 *      flipBits(0x1122334455667788, 0, 7) sets source to
 *          0x1122334455667777 
 *      flipBits(0x1122334455667788, 8, f) sets source to
 *          0x1122334455668888
 *
 * @param source The source data, possibly modified by this call
 * @param low The bit number of the lowest numbered bit to be flipped
 * @param high The bit number of the highest numbered bit to be flipped
 *
 * RULES:
 * 1) you can use an if to handle error checking on input
 * 2) no loops or conditionals (other than for 1) or switch
 * 3) you can use other functions you have written, for example, getBits
 */
void Tools::flipBits(uint64_t& source, int8_t low, int8_t high) {
    if (low < 0 || high < 0 || low > 63 || high > 63 || low > high){
        return;
    }
    
    source ^= getBits(~0ULL, 0, high - low) << low;
}

/**
 *
 * assumes source contains a 64 bit two's complement value and
 * returns the sign (1 or 0)
 *
 * for example, sign(0xffffffffffffffff) returns 1
 *              sign(0x0000000000000000) returns 0
 *              sign(0x8000000000000000) returns 1
 *
 * @param source the source data
 * @return 1 if source is negative when treated as a two's complement
 *         value and 0 otherwise
 *
 * RULES:
 * 1) no loops or conditionals
 * 2) you can use other functions you have written, for example, getBits
 */
uint8_t Tools::sign(uint64_t source) {
    
    return getBits(source, 63, 63);
}

/**
 * assumes that op1 and op2 contain 64 bit two's complement values
 * and returns true if an overflow would occur if they are summed
 * and false otherwise
 *
 * for example, addOverflow(0x8000000000000000, 0x8000000000000000) returns 1
 *              addOverflow(0x7fffffffffffffff, 0x7fffffffffffffff) returns 1
 *              addOverflow(0x8000000000000000, 0x7fffffffffffffff) returns 0
 *
 * @param op1 that is one of the operands of the addition
 * @param op2 that is the other operand of the addition
 * @return true if op1 + op2 would result in an overflow assuming that op1
 *         and op2 contain 64-bit two's complement values
 *
 * RULES:
 * 1) no loops
 * 2) you can use other functions you have written, for example, sign
 * 3) no more than 10 lines of code
 */
bool Tools::addOverflow(uint64_t op1, uint64_t op2) {
    
    uint64_t result = op1 + op2;

    return (sign(op1) == sign(op2)) && (sign(result) != sign(op1));
    
}

/**
 * assumes that op1 and op2 contain 64 bit two's complement values
 * and returns true if an overflow would occur from op2 - op1
 * and false otherwise
 *
 * for example, subOverflow(0x8000000000000000, 0x8000000000000000) returns 0
 *              subOverflow(0x7fffffffffffffff, 0x7fffffffffffffff) returns 0
 *              subOverflow(0x8000000000000000, 0x7fffffffffffffff) returns 1
 *
 * @param op1 that is one of the operands of the subtraction
 * @param op2 that is the other operand of the subtraction
 * @return true if op2 - op1 would result in an overflow assuming that op1
 *         and op2 contain 64-bit two's complement values
 *
 * RULES:
 * 1) no loops
 * 2) you can use other functions you have written, for example, sign
 * 3) you cannot use addOverflow (it doesn't work in all cases).
 * 4) no more than 10 lines of code
 */
bool Tools::subOverflow(uint64_t op1, uint64_t op2) {

    uint64_t result = op2 - op1;

    return (sign(op2) != sign(op1)) && (sign(result) != sign(op2));
    
}
