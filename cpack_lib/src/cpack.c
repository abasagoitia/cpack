/**
* @file en_serialization.c
* @author everythingnice
* @date 2024
* @brief File containing the method declarations for serialization and deserialization of basic datatypes.
*/

#include <cpack.h>

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wimplicit-int-conversion"

void packi16(uint8_t *buf, uint16_t i) {
    assert(NULL != buf);
    *buf++ = i >> 8;
    *buf = i;
}

void packi32(uint8_t *buf, uint32_t i) {
    assert(NULL != buf);
    *buf++ = i >> 24;
    *buf++ = i >> 16;
    *buf++ = i >> 8;
    *buf = i;
}

void packi64(uint8_t *buf, uint64_t i) {
    *buf++ = i >> 56;
    *buf++ = i >> 48;
    *buf++ = i >> 40;
    *buf++ = i >> 32;
    *buf++ = i >> 24;
    *buf++ = i >> 16;
    *buf++ = i >> 8;
    *buf = i;
}

int16_t unpacki16(const uint8_t *buf) {
    uint16_t i2 = ((uint16_t) buf[0] << 8) | buf[1];
    int16_t i;

    // change unsigned numbers to signed
    if (i2 <= 0x7fffu) {
        i = (int16_t) i2;
    } else {
        i = (int16_t) (-1 - (uint16_t) (0xffffu - i2));
    }

    return i;
}

uint16_t unpacku16(const uint8_t *buf) {
    return ((uint16_t) buf[0] << 8) | buf[1];
}

int32_t unpacki32(const uint8_t *buf) {
    uint32_t i2 = ((uint32_t) buf[0] << 24) |
                  ((uint32_t) buf[1] << 16) |
                  ((uint32_t) buf[2] << 8) |
                  buf[3];
    int32_t i;

    // change unsigned numbers to signed
    if (i2 <= 0x7fffffffu) {
        i = (int32_t) i2;
    } else {
        i = -1 - (int32_t) (0xffffffffu - i2);
    }

    return i;
}

uint32_t unpacku32(const uint8_t *buf) {
    return ((uint32_t) buf[0] << 24) |
           ((uint32_t) buf[1] << 16) |
           ((uint32_t) buf[2] << 8) |
           buf[3];
}

int64_t unpacki64(const uint8_t *buf) {
    unsigned long long int i2 = ((uint64_t) buf[0] << 56) |
                                ((uint64_t) buf[1] << 48) |
                                ((uint64_t) buf[2] << 40) |
                                ((uint64_t) buf[3] << 32) |
                                ((uint64_t) buf[4] << 24) |
                                ((uint64_t) buf[5] << 16) |
                                ((uint64_t) buf[6] << 8) |
                                buf[7];
    long long int i;

    // change unsigned numbers to signed
    if (i2 <= 0x7fffffffffffffffu) {
        i = (int64_t) i2;
    } else {
        i = -1 - (int64_t) (0xffffffffffffffffu - i2);
    }

    return i;
}

uint64_t unpacku64(const uint8_t *buf) {
    return ((uint64_t) buf[0] << 56) |
           ((uint64_t) buf[1] << 48) |
           ((uint64_t) buf[2] << 40) |
           ((uint64_t) buf[3] << 32) |
           ((uint64_t) buf[4] << 24) |
           ((uint64_t) buf[5] << 16) |
           ((uint64_t) buf[6] << 8) |
           buf[7];
}

uint64_t pack(uint8_t *buf, char *format, ...) {
    va_list ap;

    int8_t c;
    uint8_t C;

    int16_t h;
    uint16_t H;

    int32_t l;
    uint32_t L;

    int64_t q;
    uint64_t Q;

    char *s;
    uint64_t len;

    uint64_t size = 0;

    va_start(ap, format);

    for (; *format != '\0'; format++) {
        switch (*format) {
            case 'c':// 8-bit
                size += 1;
                c = (int8_t) va_arg(ap, int);// promoted
                *buf++ = c;
                break;

            case 'C':// 8-bit unsigned
                size += 1;
                C = (uint8_t) va_arg(ap, unsigned int);// promoted
                *buf++ = C;
                break;

            case 'h':// 16-bit
                size += 2;
                h = va_arg(ap, int);
                packi16(buf, h);
                buf += 2;
                break;

            case 'H':// 16-bit unsigned
                size += 2;
                H = va_arg(ap, unsigned int);
                packi16(buf, H);
                buf += 2;
                break;

            case 'l':// 32-bit
                size += 4;
                l = va_arg(ap, long int);
                packi32(buf, l);
                buf += 4;
                break;

            case 'L':// 32-bit unsigned
                size += 4;
                L = va_arg(ap, unsigned long int);
                packi32(buf, L);
                buf += 4;
                break;

            case 'q':// 64-bit
                size += 8;
                q = va_arg(ap, long long int);
                packi64(buf, q);
                buf += 8;
                break;

            case 'Q':// 64-bit unsigned
                size += 8;
                Q = va_arg(ap, unsigned long long int);
                packi64(buf, Q);
                buf += 8;
                break;

            case 's':// string
                s = va_arg(ap, char *);
                len = strlen(s);
                size += len + 2;
                packi16(buf, len);
                buf += 2;
                memcpy(buf, s, len);
                buf += len;
                break;
            default:
                va_end(ap);
                return PACK_ERROR;
        }
    }

    va_end(ap);

    return size;
}

void unpack(unsigned char *buf, char *format, ...) {
    va_list ap;

    int8_t *c;
    uint8_t *C;

    int16_t *h;
    uint16_t *H;

    int32_t *l;
    uint32_t *L;

    int64_t *q;
    uint64_t *Q;

    char *s;
    uint32_t len;
    uint32_t maxstrlen = 0;
    uint32_t count;

    va_start(ap, format);

    for (; *format != '\0'; format++) {
        switch (*format) {
            case 'c':
                c = va_arg(ap, signed char *);
                if (*buf <= 0x7f) {
                    *c = (int8_t) *buf;
                } else {
                    *c = (int8_t) (-1 - (int8_t) (0xffu - *buf));
                }

                buf++;
                break;

            case 'C':// 8-bit unsigned
                C = va_arg(ap, unsigned char *);
                *C = *buf++;
                break;

            case 'h':// 16-bit
                h = (int16_t *) va_arg(ap, int *);
                *h = unpacki16(buf);
                buf += 2;
                break;

            case 'H':// 16-bit unsigned
                H = (uint16_t *) va_arg(ap, unsigned int *);
                *H = unpacku16(buf);
                buf += 2;
                break;

            case 'l':// 32-bit
                l = (int32_t *) va_arg(ap, long int *);
                *l = unpacki32(buf);
                buf += 4;
                break;

            case 'L':// 32-bit unsigned
                L = (uint32_t *) va_arg(ap, unsigned long int *);
                *L = unpacku32(buf);
                buf += 4;
                break;

            case 'q':// 64-bit
                q = (int64_t *) va_arg(ap, long long int *);
                *q = unpacki64(buf);
                buf += 8;
                break;

            case 'Q':// 64-bit unsigned
                Q = (uint64_t *) va_arg(ap, unsigned long long int *);
                *Q = unpacku64(buf);
                buf += 8;
                break;

            case 's':// string
                s = va_arg(ap, char *);
                len = unpacku16(buf);
                buf += 2;

                if (maxstrlen > 0 && len > maxstrlen) {
                    count = maxstrlen - 1;
                } else {
                    count = len;
                }

                memcpy(s, buf, count);
                s[count] = '\0';
                buf += len;
                break;

            default:
                if (isdigit(*format)) {// track max str len
                    maxstrlen = maxstrlen * 10 + (*format - '0');
                }
        }

        if (!isdigit(*format)) maxstrlen = 0;
    }

    va_end(ap);
}

#pragma clang diagnostic pop