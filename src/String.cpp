#include <assert.h>
#include <string.h>  //for c-string functions (strlen, strcpy, ..)

#include <cstdint>
#include <string>  //for std::string functions

#include "String.h"

// Search for TODO

/*
 * String
 *
 * Constructs a String object out of a std::string
 * This constructor would also be called on a c-str
 *
 * Modifies: str and length data members
 */
String::String(std::string str) {
    // Prevent calling constructor with NULL string
    assert(str.length() > 0);

    // TODO
    // Dynamically allocate (use new) an array of chars just large enough to
    // hold the chars of the std::string.
    // Don't store the NULL or allocate space for it.
    //(You don't need the NULL since you are storing the length.)
    // Copy the characters in the std::string (excluding a NULL)
    // into your str array.
    // Set length to the size of the array.
    length = str.length();

    this->str = new char[length];

    for (int32_t i = 0; i < length; i++)
    {
        this->str[i] = str[i];
    }

}

/*
 * getCstr
 *
 * Builds and returns a c-str from the str array of characters.
 */
char* String::getCstr() {
    // TODO
    // You need to dynamically allocate space (array of char) for the
    // c-string that you are building
    // That space needs to include space for a NULL
    // Don't forget to add the NULL.
    char* newStr = new char[length + 1];

    for (int32_t i = 0; i < length; i++)
    {
        newStr[i] = str[i];
    }
    newStr[length] = '\0';
    
    return newStr; 
}

/*
 * getStdstr
 *
 * Build a return a std::string from the array of characters.
 */
std::string String::getStdstr() {
    // TODO
    // You need to declare std::string and append the characters
    //(using a +=) from your str array to it

    std::string newStr;

    for (int32_t i = 0; i < length; i++)
    {
        newStr += str[i];
    }

    return newStr; 
}

/*
 * getLength
 *
 * return the value of the length data member
 */
int32_t String::getLength() {
    // TODO
    return length;
}

/*
 * badIndex
 *
 * Returns true if this index into the str array is
 * invalid (negative or greater than array size)
 */
bool String::badIndex(int32_t idx) {
    // TODO
    return idx < 0 || idx >= length;
}

/*
 * isHex
 * Returns true if the character parameter is hex.
 * Hex characters: '0', ... '9', 'a' ... 'f', 'A', ... 'F'
 */
bool String::isHex(char hexChar) {
    // TODO
    return (hexChar >= '0' && hexChar <= '9') || (hexChar >= 'a' && hexChar <= 'f') || (hexChar >= 'A' && hexChar <= 'F');
}

/*
 * isChar
 * Returns true if str[idx] is equal to what
 *
 * Three cases are possible:
 * 1) returns false if idx is invalid
 * 2) returns true if idx is valid and str[idx] is equal to what
 * 3) returns false if idx is valid and str[idx] is not equal to what
 */
bool String::isChar(char what, int32_t idx) {
    // TODO
    // use your badIndex method

    if (badIndex(idx))
    {
        return false;
    }

    return str[idx] == what;
}

/*
 * isNChar
 *
 * Returns true if the characters in the array from
 * startIdx to endIdx are all the character what.
 *
 * Three cases are possible:
 * 1) returns false if indices are invalid
 * 2) returns false if indices are valid and the characters in
 *    the array at the specified indices are not all the character
 *    what (for example, not all the character ' ')
 * 3) returns true if indices are valid and the characters in the
 *    array at the specified indices are all the character what
 *    (for example, are all the character ' ')
 */

bool String::isNChar(char what, int32_t startIdx, int32_t len) {
    // TODO
    // calculate the ending index based upon starting index and len
    // use your badIndex method to check starting and ending index

  
    int32_t endIdx = startIdx + (len - 1);

    if (badIndex(startIdx) || badIndex(endIdx) || startIdx > endIdx)
    {
        return false;
    }

    for (int32_t i = startIdx; i <= endIdx; i++)
    {
        if (str[i] != what)
        {
            return false;
        }
    }

    return true; 
}

/*
 * isNHex
 * Returns true if the sequence of len characters starting at index
 * idx are hex
 *
 * Three cases are possible:
 * 1) returns false if starting or ending index is invalid
 * 2) returns false if starting and ending indices are valid and
 *    any of the characters in the range are not hex
 * 3) returns true if starting and ending indices are valid and
 *    all of the characters in the range are hex
 */
bool String::isNHex(int32_t startIdx, int len) {
    // TODO
    // use your badIndex and isHex methods
    int32_t endIdx = startIdx + (len - 1);

    if (badIndex(startIdx) || badIndex(endIdx) || startIdx > endIdx)
    {
        return false;
    }

    for (int32_t i = startIdx; i <= endIdx; i++)
    {
        if (!isHex(str[i]))
        {
            return false;
        }
    }

    return true; 
}

/*
 * convert1Hex
 *
 * Takes as input an index to the str array. If that character is a hex
 * char, it returns the equivalent hex value. For example, if it is 'a',
 * it returns 0xa (or 10).
 *
 * Three cases are possible:
 * 1) returns 0xff if the index is invalid
 * 2) returns 0xff if the index is valid and the character
 *    in the str array is not a valid hex char
 * 3) returns the numeric equivalent if the character in the str array
 *    is a valid hex char (and the index is valid)
 */
uint32_t String::convert1Hex(int32_t idx) {
    // TODO
    // use your badIndex and isHex methods
    if (badIndex(idx) || !isHex(str[idx])) 
    {
        return 0xff;
    }

    char c = str[idx];

    if (c >= '0' && c <= '9')
    {
        return c - '0';
    }

    if (c >= 'a' && c <= 'f')
    {
        return (c - 'a') + 10;
    }

    if (c >= 'A' && c <= 'F')
    {
        return (c - 'A') + 10;
    }

    return 0xff;
}

/*
 * convertNHex
 *
 * Builds and returns a number from the values in the array from the starting
 * index to the ending index (calculated from startIdx and len)
 * treating those characters as if they are hex digits.
 * Returns 0 if the indices are invalid or if the characters are not hex.
 *
 * Valid characters for conversion are:
 *  '0', '1' through '9'
 *  'a', 'b' through 'f'
 *  'A', 'B' through 'F'
 *
 *  Three cases are possible:
 *  1) returns converted number if the characters in the specified
 *     indices are valid hex characters
 *  2) returns 0 if the indices are invalid
 *  3) returns 0 if the indices are valid but the characters are not all hex
 */
uint32_t String::convertNHex(int32_t startIdx, int32_t len) {
    // TODO
    // use your badIndex and convert1Hex methods

    // you can use strtoul for this or you can just write the code to do
    // it yourself. Doing it yourself also makes it easier to simultaneously
    // check for errors.  If the array contains '2''a''f' then you would return
    //(2 << 8) + (10 << 4) + 15.  (The shift is by a multiple of 4 since a
    // single hex character can be represented by 4 bits.)
    // You can build it by setting a result variable
    // to 0 and adding to it each time through the loop.
    // First time through loop: result = 0x2
    // Second time through loop: result = 0x2a
    // Third time through loop: result = 0x2af
    int32_t endIdx = startIdx + (len - 1);
     
    if (badIndex(startIdx) || badIndex(endIdx) || startIdx > endIdx)
    {
        return 0;
    }

    int32_t val = 0;

    for (int32_t i = startIdx; i <= endIdx; i++)
    {
        uint32_t hexVal = convert1Hex(i);
    
        if (hexVal == 0xff)
        {
            return 0;
        }

        val = (val << 4) + hexVal;
    }

    return val;
}

/*
 * isSubString
 *
 * Returns true if the c-str subStr is in the str array starting
 * at index idx
 *
 * Three cases are possible:
 * 1) one or both indices are invalid: return false
 * 2) indices are valid and subStr is in str array: return true
 * 3) indices are valid and subStr is not in str array:  return false
 */

bool String::isSubString(const char* subStr, int32_t idx) {
    // TODO
    // use your badIndex method
    // you'll need to calculate the ending index
    // strlen function is helpful

    int32_t s = (int32_t)strlen(subStr);

    if (badIndex(idx) || badIndex(idx + (s - 1)))
    {
        return false;
    }

    for (int32_t i = 0; i < (int32_t) strlen(subStr); i++)
    {
        if (subStr[i] != str[idx])
        {
            return false;
        }

        idx++;
    }

    return true; 

}

/*
 * isSubString
 *
 * Returns true if the std::string subStr is in the str array starting
 * at index idx
 *
 * Three cases are possible:
 * 1) one or both indices are invalid: return false
 * 2) indices are valid and subStr is in str array: return true
 * 3) indices are valid and subStr is not in str array: return false
 */
bool String::isSubString(std::string subStr, int32_t idx) {
    // TODO
    // use your badIndex method
    // you'll need to calculate the ending index
    // std::string length function is helpful
    int32_t s = (int32_t)(subStr.length());

    if (badIndex(idx) || badIndex(idx + (s - 1)))
    {
        return false;
    }

    for (int32_t i = 0; i < (int32_t) subStr.length(); i++)
    {
        if (subStr[i] != str[idx])
        {
            return false;
        }

        idx++;
    }

    return true; 
}
