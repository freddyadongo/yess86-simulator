#include <cstdint>
#include <fstream>

#include "Loader.h"
#include "Memory.h"
#include "String.h"

/*
 * Loader
 * Initializes the private data members
 */
Loader::Loader(int argc, char *argv[]) {
    // this method is COMPLETE

    // keep track of last mem byte written to for error checking
    this->lastAddress = -1;
    this->mem = Memory::getInstance();  // memory instance
    this->inputFile = NULL;
    if (argc > 1) inputFile = new String(argv[1]);  // input file name
}

/*
 * printErrMsg
 * Prints an error message and returns false (load failed)
 * If the line number is not -1, it also prints the line where the error
 * occurred
 *
 * which - indicates error number
 * lineNumber - number of line in input file on which error occurred (if
 * applicable) line - line on which error occurred (if applicable)
 */
bool Loader::printErrMsg(int32_t which, int32_t lineNumber, String *line) {
    // this method is COMPLETE

    static char *errMsg[Loader::numerrs] = {
        (char *)"Usage: yess <file.yo>\n",  // Loader::usage
        (char
             *)"Input file name must end with .yo extension\n",  // Loader::badfile
        (char *)"File open failed\n",             // Loader::openerr
        (char *)"Badly formed data record\n",     // Loader::baddata
        (char *)"Badly formed comment record\n",  // Loader::badcomment
    };
    if (which >= Loader::numerrs) {
        std::cout << "Unknown error: " << which << "\n";
    } else {
        std::cout << errMsg[which];
        if (lineNumber != -1 && line != NULL) {
            std::cout << "Error on line " << std::dec << lineNumber << ": "
                      << line->getStdstr() << std::endl;
        }
    }
    return false;  // load fails
}

/* Note:
 * All of the functions below need some work.
 *
 * You need to use the methods that will be part of your String class.
 * That class has methods to look for specific characters, look for hex
 * characters, convert hex characters to a number, etc.
 *
 * The Loader.h file contains a bunch of static const that you will need to
 * use. Be sure to use those instead of "magic" numbers.
 *
 * Plus Loader.h contains a pointer to the Memory singleton. Use that instead
 * of call getInstance.  (It is initialized in the Loader constructor.)
 */

/*
 * openFile
 * The name of the file is in the data member openFile (could be NULL if
 * no command line argument provided)
 * Checks to see if the file name is well-formed and can be opened
 * If there is an error, it prints an error message and returns false
 * by calling printErrMsg.
 * Otherwise, the file is opened and the function returns true
 *
 * modifies inf data member (file handle) if file is opened
 */
bool Loader::openFile() {
    if (inputFile == NULL) {
        return printErrMsg(Loader::usage, -1, NULL);
    }

    if (isBadFileName(inputFile)) {
        return printErrMsg(Loader::badfile, -1, NULL);
    }

    inf.open(inputFile->getCstr());

    if (!inf.is_open()) {
        return printErrMsg(Loader::openerr, -1, NULL);
    }

    return true;
}

/*
 * load
 * Opens the .yo file
 * Reads the lines in the file line by line and
 * loads the data bytes in data records into the Memory
 * If a line has an error in it, then NONE of the line will be
 * loaded into memory and the load function will return false
 *
 * Returns true if load succeeded (no errors in the input)
 * and false otherwise
 */
bool Loader::load() {
    if (!openFile()) return false;

    std::string line;
    int lineNumber = 1;

    while (getline(inf, line)) {
        String inputLine(line);

        if (isDataRecord(inputLine)) {
            if (errorInDataRecord(inputLine)) {
                return printErrMsg(Loader::baddata, lineNumber, &inputLine);
            }

            if (hasData(inputLine)) {
                loadLine(inputLine);
            }
        } else {
            if (errorInCommentRecord(inputLine)) {
                return printErrMsg(Loader::badcomment, lineNumber, &inputLine);
            }
        }

        lineNumber++;
    }

    return true;
}

/*
 * isBadFileName
 * returns true if the name of the file passed in is a properly
 * formed .yo filename. A properly formed .yo file name is at least
 * four characters in length and ends with a .yo extension.
 *
 * @return false - if the filename is properly formed
 *         true - otherwise
 */
bool Loader::isBadFileName(String *filename) {
    // TODO

    // length must be greater than 3; needs to end with a .yo

    if (filename->getLength() < 4) {
        return true;
    }

    int32_t start = filename->getLength() - 3;

    if (!filename->isSubString(".yo", start)) {
        return true;
    }

    return false;
}

/*
 * isDataRecord
 * returns true if the line passed in has an address on it.
 * A line that has an address has a "0x" in columns 0 and 1.
 * Otherwise, the line doesn't have an address on it.
 *
 * @param line - a String containing a line of input from
 *               a .yo file
 * @return true, if the line has an address on it
 *         false, otherwise
 */
bool Loader::isDataRecord(String line) {
    // TODO

    // Easy: data records start with "0x" (only check that)

    return line.isSubString("0x", 0);  // is not a data record
}

/*
 * hasData
 * returns true if the line passed in has data on it.
 * A line that has an data will have a hex character
 * at index Loader::databegin.
 * Otherwise, the line does not have data on it.
 *
 * @param line - a String containing a line of input from
 *               a .yo file
 * @return true, if the line has data in it
 *         false, otherwise
 */
bool Loader::hasData(String line) {
    // TODO

    // if there is a hex character in the databegin column
    // then the record has data

    return line.isNHex(Loader::databegin, 1);  // does not have data
}

/*
 * loadLine
 * The line that is passed in contains an address and data
 * and is free from errors.
 * This method loads that data into memory byte by byte.
 * Also, the method updates Loader::lastAddress with the
 * last address used in a call to Memory::putByte
 *
 * @param line - a String containing a line of valid input from
 *               a .yo file. The line contains an address and
 *               a variable number of bytes of data (at least one)
 */
void Loader::loadLine(String line) {
    // TODO

    // get starting address

    // loop while there is data on the line
    // get two hex characters at a time (one byte); convert them;
    // call putByte to put the byte in the Memory
    // update lastAddress to the last address written to

    int32_t address =
        line.convertNHex(Loader::addrbegin,
                         Loader::addrend - Loader::addrbegin + 1);

    int32_t idx = Loader::databegin;
    bool mem_error;

    while (line.isNHex(idx, 2)) {
        uint8_t value =
            static_cast<uint8_t>(line.convertNHex(idx, 2));

        mem->putByte(value, address, mem_error);

        lastAddress = address;
        address++;
        idx += 2;
    }
}

/*
 * errorInDataRecord
 * This is used to check to see if a data record has errors.
 * A valid data record has:
 * 1) a well-formed address field
 * 2) a sequence of 0 to Loader::maxbytes of hex data
 * 3) a | in column Loader::comment
 *
 * @param line from the .yo file
 * @return true if the line has an error and false otherwise
 */
bool Loader::errorInDataRecord(String line) {
    // TODO

    // is there an error in the address? (call errorAddr)

    // is there an error in the bytes of data? (call errorData)

    // is the | character in the correct spot?

    if (errorAddr(line)) {
        return true;
    }

    if (errorData(line)) {
        return true;
    }

    if (!line.isChar('|', Loader::comment)) {
        return true;
    }

    return false;  // no error
}

/*
 * errorData
 * Determines whether the data bytes in a data record are formatted properly.
 *
 * A valid sequence of data bytes:
 * 1) contains 0 to Loader::maxBytes of
 *    data in hex starting in column Loader::addrbegin.
 * 2) contains spaces after the last byte of data up to but excluding
 *    the | in column Loader::comment
 * 3) no write of the data bytes to memory will exceed the bounds of
 *    the memory. To check this, you will need to use the address in the
 *    line as well as the number of data bytes on the line. For example,
 *    0xffe: 2030
 *    Since the address is 0xffe and the number of data bytes is 2,
 *    the second byte wouldn't be able to be stored in memory
 *
 * @param line from the .yo file
 * @return false if the line is formatted properly
 *         and true otherwise
 */
bool Loader::errorData(String line) {
    int32_t idx = Loader::databegin;
    int32_t hexCount = 0;

    while (idx < Loader::comment && line.isNHex(idx, 1)) {
        hexCount++;
        idx++;
    }

    if (hexCount > Loader::maxbytes * 2) {
        return true;
    }

    if (hexCount % 2 != 0) {
        return true;
    }

    while (idx < Loader::comment) {
        if (!line.isChar(' ', idx)) {
            return true;
        }
        idx++;
    }

    int32_t address =
        line.convertNHex(Loader::addrbegin,
                         Loader::addrend - Loader::addrbegin + 1);

    int32_t numBytes = hexCount / 2;

    if (address + numBytes > Memory::size) {
        return true;
    }

    return false;
}

/*
 * errorInCommentRecord
 * Checks to make sure a comment line is formatted
 * properly.  A properly formatted comment line contains
 * spaces from column 0 up to the '|' and contains a '|' in
 * column Loader::comment
 *
 * @param line from the .yo file
 * @returns true if the line contains an error and false
 *          otherwise
 */
bool Loader::errorInCommentRecord(String line) {
   if (!line.isNChar(' ', 0, Loader::comment)) {
    return true;
   }

   if (!line.isChar('|', Loader::comment)) {
    return true;
   }

   return false;
}

/*
 * errorAddr
 * This function is called when the line contains an address in order
 * to check whether the address is properly formed.  An address is of
 * this format: 0xHHH: where HHH are valid hex digits. The colon must be
 * followed by one space.
 *
 * Also, a valid address must be greater than the address that was last
 * passed to a call to Memory::putByte
 *
 * @param line from a .yo input file
 * @return true if the address is not properly formed and false otherwise
 */
bool Loader::errorAddr(String line) {

    if (!line.isSubString("0x", 0)) {
        return true;
    }

    if (!line.isNHex(Loader::addrbegin,
                     Loader::addrend - Loader::addrbegin + 1)) {
        return true;
    }

    if (!line.isChar(':', Loader::addrend + 1)) {
        return true;
    }

    if (!line.isChar(' ', Loader::addrend + 2)) {
        return true;
    }

    int32_t address =
        line.convertNHex(Loader::addrbegin,
                         Loader::addrend - Loader::addrbegin + 1);

    if (address <= lastAddress) {
        return true;
    }

    return false;
}
