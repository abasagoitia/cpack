
/**
 * @file
 * @author everythingnice
 * @date 2024
 * @brief This file contains a set of functions for packing and unpacking various types of data.
 *
 * The pack and unpack family of functions are used to convert between native data types and a packed byte format.
 * This is useful when you want to, for example, send integers over a network socket, store data in a portable format,
 * or encrypt and decrypt data.
 *
 * Each pack function takes a buffer and a value. It packs the value into the buffer, in big-endian format.
 * The unpack functions reverse the operation: they take a buffer and return a packed value.
 */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <debug.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <stdarg.h>
#include <string.h>
#include <stdint.h>

#define PACK_ERROR UINT64_MAX;

/**
 * @brief Packs a 16-bit integer into a buffer
 *
 * This function packs a 16-bit integer into a buffer by storing the most significant
 * byte in the first location, followed by the least significant byte.
 *
 * @param buf Pointer to the buffer where the packed integer will be stored
 * @param i   The 16-bit integer to be packed
 *
 * @note The buffer must be large enough to accommodate the packed integer
 * @pre The buffer pointer must not be NULL
 */
void packi16(uint8_t *buf, uint16_t i);

/**
 * @brief Packs a 32-bit integer into a byte array.
 *
 * This function packs a 32-bit integer into a byte array in big endian format.
 * The resulting byte array stores the most significant byte of the integer in the first element.
 *
 * @param buf Pointer to the byte array where the packed integer will be stored. Must not be NULL.
 * @param i The 32-bit integer to be packed.
 *
 * @return None.
 */
void packi32(uint8_t *buf, uint32_t i);

/**
 * @brief Packs a 64-bit integer into an array of bytes.
 *
 * @param buf Pointer to the array of bytes.
 * @param i The 64-bit integer to be packed.
 */
void packi64(uint8_t *buf, uint64_t i);

/**
 * @brief Unpacks a 16-bit signed integer from a buffer
 *
 * This function takes a buffer containing two bytes and unpacks them into a signed 16-bit integer.
 * If the number in the buffer is already signed, it returns the value as is. If the number in the buffer is unsigned,
 * it converts it to a signed number.
 *
 * @param buf Pointer to the buffer containing the two bytes to be unpacked
 * @return The unpacked signed 16-bit integer
 */
int16_t unpacki16(const uint8_t *buf);

/**
 * @brief Unpacks a 16-bit unsigned integer from a buffer.
 *
 * This function takes a pointer to a buffer containing two bytes and unpacks
 * them as a 16-bit unsigned integer. The first byte is shifted 8 bits to the
 * left and combined with the second byte using bitwise OR operation.
 *
 * @param buf Pointer to the buffer containing the two bytes.
 * @return The unpacked 16-bit unsigned integer.
 */
uint16_t unpacku16(const uint8_t *buf);

/**
 * @brief Unpacks a 32-bit integer from a byte array
 *
 * This function takes a byte array as input and unpacks the 32-bit integer
 * stored in the array. It performs the necessary bitwise operations to
 * convert the array data into a signed integer.
 *
 * @param buf The byte array containing the integer
 * @return The unpacked 32-bit integer
 */
int32_t unpacki32(const uint8_t *buf);

/**
 * @brief Unpacks a 32-bit unsigned integer from a byte array.
 *
 * This function converts a 4-byte array into a 32-bit unsigned integer.
 * The bytes are assumed to be in big-endian order.
 *
 * @param buf Pointer to the byte array containing the 4 bytes.
 *
 * @return The unpacked 32-bit unsigned integer.
 */
uint32_t unpacku32(const uint8_t *buf);

/**
 * Unpacks a 64-bit signed integer from a buffer.
 *
 * This function takes a buffer of 8 bytes and unpacks them into a 64-bit signed integer.
 * The unpacking is performed by interpreting the bytes as big-endian format (the most significant byte at the beginning).
 * If the most significant bit of the unpacked value is set, indicating a negative number, it is converted to a signed representation.
 *
 * @param buf Pointer to the buffer containing the 8 bytes to unpack.
 * @return The unpacked 64-bit signed integer.
 */
int64_t unpacki64(const uint8_t *buf);

/**
 * @brief Unpacks an array of 8 bytes into a 64-bit unsigned integer.
 *
 * This function takes an array of 8 bytes and unpacks it into a 64-bit unsigned integer.
 * The bytes in the array are combined in big-endian order.
 *
 * @param buf Pointer to the array of 8 bytes to be unpacked.
 * @return The unpacked 64-bit unsigned integer value.
 */
uint64_t unpacku64(const uint8_t *buf);

/**
 * @brief Packs data into a buffer according to a given format string.
 *
 * This function takes a format string and a variable number of arguments of different types and packs them into a buffer.
 *
 *   |bits|signed|unsigned|string|
 *   |:----:|:--:|:------:|:----:|
 *   |   8  | c  |   C    |  -   |
 *   |  16  | h  |   H    |  -   |
 *   |  32  | l  |   L    |  -   |
 *   |  64  | q  |   Q    |  -   |
 *   |   -  | -  |   -    |  s   |
 *
 *  (16-bit unsigned length is automatically prepended to strings)
 *
 * @param[in] buf The buffer to pack the data into.
 * @param[in] format The format string specifying the types of the data to be packed.
 * @param[in] ... The variable arguments to be packed into the buffer.
 *
 * @return The number of bytes packed into the buffer.
 */
uint64_t pack(uint8_t *buf, char *format, ...);

/**
 * @brief Unpacks data from a buffer using a given format string.
 *
 * This function unpacks data from a buffer using a specified format string. The unpacked
 * data is stored in the corresponding provided variables passed as arguments. The format
 * string indicates the type and order of the data to be unpacked.
 *
 *   |bits|signed|unsigned|string|
 *   |:--:|:----:|:------:|:----:|
 *   |  8 |   c  |     C  |  -   |
 *   | 16 |   h  |     H  |  -   |
 *   | 32 |   l  |     L  |  -   |
 *   | 64 |   q  |     Q  |  -   |
 *   |  - |   -  |     -  |  s   |
 *
 *  (string is extracted based on its stored length, but 's' can be
 *  prepended with a max length)
 *
 * @param buf The buffer containing the packed data.
 * @param format The format string specifying the type and order of the unpacked data.
 * @param ... The variables in which the unpacked data will be stored.
 */
void unpack(uint8_t *buf, char *format, ...);

