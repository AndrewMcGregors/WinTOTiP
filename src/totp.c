
#include <time.h>
#include <stdint.h>

#include "str.h"
#include "bytes.h"
#include "sha1.h"
#include "hmac.h"
#include "totp.h"




int base32_decode(const uint8_t *encoded, uint8_t *result, int bufSize)
{
    int buffer = 0;
    int bitsLeft = 0;
    int count = 0;

    for (const uint8_t *ptr = encoded; count < bufSize && *ptr; ++ptr)
    {
        uint8_t ch = *ptr;

        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '-')
            continue;

        buffer <<= 5;

        // Look up one base32 digit
        if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z'))
            	ch = (ch & 0x1F) - 1;
        else
	if (ch >= '2' && ch <= '7')
            	ch -= '2' - 26;
        else	return -1;

        buffer |= ch;
        bitsLeft += 5;

        if (bitsLeft >= 8)
	{
            result[count++] = buffer >> (bitsLeft - 8);
            bitsLeft -= 8;
        }
    }

    result[count] = 0;
    return count;
}




void get_2fa_code(char *secret, char code[7])
{
    char key[20];
    char hash[20];
    int key_len;
    uint64_t msg;

    str_upper(secret);                                          	    // Switch to uppercase for a Base32 format
    key_len = base32_decode((uint8_t*)secret, (uint8_t*)key, 20);           // Decode secret to an array of bytes
    msg = time(NULL) / 30;                                                  // TOTP is HOTP with a seed of 30 seconds

    bytes_array_reverse((uint8_t*)&msg, 8);                                 // Revert endian
    hmac(hash, key, key_len, (uint8_t*)&msg, 8, sha1, 64, 20);              // Generate hmac hash

    int offset = hash[19] & 0xF;                                            // Get last nible (half-byte)
    int header = bytes_array_to_int((uint8_t*)hash, offset, offset + 4);    // Truncate 4 bytes starting at the offset
    header = header & 0x7fffffff;                                           // Remove the most significant bit
    header = header % 1000000;                                              // Generate a remainder less than 7 digits

    int_to_str(header, code, 7);    					    // Transform code into string
    str_pad_left(code, '0', 6);     					    // Pad code with 0 from the left
									    // until length of code is 6
}




