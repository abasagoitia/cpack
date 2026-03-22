/**
* @file
* @brief This is the debug.h file.
*
* This header file is a crucial part of the en_networking project whenever debugging is needed. It
* provides macro definitions and function declarations to log debug information for various aspects
* of the system including:
*
* - Macro Definitions: Various macro definitions that enable or disable debugging information.
*
* - Logging Function Declarations: Declaration for functions that log debugging information such as
*   errors, data dumps, function calls, program flow to the console, files or other desired output mediums.
*
* - Error Reporting: Declares error reporting functions for more detailed logging of error-prone or
*   failback operations.
*
* Using the functionality declared in this header, you can log verbose information about the operations
* of your system which can greatly assist in hunting bugs and errors. Remember to disable these verbose
* logs appropriately when deploying or releasing your software.
*/

#ifndef EN_DEBUG_H
#define EN_DEBUG_H

#include <string.h>

#ifdef NDEBUG
/**
* @def debug_print(fmt)
* @brief A No operation in non-debug mode.
*/
#define debug_print(fmt) ((void) 0)

/**
* @def debug_printf(fmt, ...)
* @brief A No operation in non-debug mode.
*/
#define debug_print(fmt, ...) ((void) 0)

/**
 * @def debug_strerror(fmt)
 * @brief A No operation in non-debug mode.
 */
#define debug_strerror(fmt) ((void) 0)

/**
 * @def debug_strerrorf(fmt, ...)
 * @brief A No operation in non-debug mode.
 */
#define debug_strerrorf(fmt, ...) ((void) 0)
#else

/**
 * @def STATIC
 * @brief In debug mode, it does not alter the linkage of functions or variables.
 */
#define STATIC signed

/**
 * @def debug_print(fmt)
 * @brief Macro for printing debug messages. Prints the file, line number, function name, and custom message in debug mode.
 * @note Does not take a formatted string
 */
#define debug_print(fmt)                                                     \
    do {                                                                     \
        fprintf(stderr, "[X] DEBUG: %s: %d: %s(): " fmt, __FILE__, __LINE__, \
                __func__);                                                   \
    } while (0)

/**
 * @def debug_print(fmt, ...)
 * @brief Macro for printing debug messages. Prints the file, line number, function name, and custom message in debug mode.
 * @note Does take a formatted string
 */
#define debug_printf(fmt, ...)                                               \
    do {                                                                     \
        fprintf(stderr, "[X] DEBUG: %s: %d: %s(): " fmt, __FILE__, __LINE__, \
                __func__, ##__VA_ARGS__);                                    \
    } while (0)

/**
 * @def debug_strerror(fmt, ...)
 * @brief Macro for printing debug error messages. It prints error message from system, file, line number, function name, and custom message in debug mode.
 * @note Does not accept a formatted string
 */
#define debug_strerror(fmt)                                                                        \
    do {                                                                                           \
        size_t buflen = 255;                                                                       \
        char buf[buflen];                                                                          \
        strerror_r(errno, buf, buflen);                                                            \
        fprintf(stderr, "[X] DEBUG: %s: %d: %s()\n%s\n: " fmt, __FILE__, __LINE__, __func__, buf); \
    } while (0)

/**
 * @def debug_strerror(fmt, ...)
 * @brief Macro for printing debug error messages. It prints error message from system, file, line number, function name, and custom message in debug mode.
 * @note Does accept a formatted string
 */
#define debug_strerrorf(fmt, ...)                                                                                 \
    do {                                                                                                          \
        size_t buflen = 255;                                                                                      \
        char buf[buflen];                                                                                         \
        strerror_r(errno, buf, buflen);                                                                           \
        fprintf(stderr, "[X] DEBUG: %s: %d: %s()\n%s\n: " fmt, __FILE__, __LINE__, __func__, buf, ##__VA_ARGS__); \
    } while (0)
#endif
#endif