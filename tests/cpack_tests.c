//
// Created by everythingnice on 5/12/24.
//

#include <CUnit/Basic.h>
#include <CUnit/TestDB.h>
#include "cpack.h"
#include <inttypes.h>
#include <endian.h>
#include <stdlib.h>
#include <string.h>

void test_packi16(void) {
    int16_t val = 0;
    uint8_t *pack_buff = calloc(1, sizeof(uint16_t));
    packi16(pack_buff, val);
    CU_ASSERT_EQUAL(*((uint16_t *) (pack_buff)), htobe16(val))

    val = INT16_MAX;
    memset(pack_buff, '\0', sizeof(int16_t));
    packi16(pack_buff, val);
    CU_ASSERT_EQUAL(*((uint16_t *) (pack_buff)), htobe16(val))

    val = -INT16_MAX;
    memset(pack_buff, '\0', sizeof(int16_t));
    packi16(pack_buff, val);
    CU_ASSERT_EQUAL(*((int16_t *) (pack_buff)), htobe16(val))

    free(pack_buff);
}

void test_packi32(void) {
    uint32_t val = 0;
    uint8_t *pack_buff = calloc(1, sizeof(uint32_t));
    packi32(pack_buff, val);
    CU_ASSERT_EQUAL(*((uint32_t *) (pack_buff)), htobe32(val))


    val = UINT32_MAX;
    memset(pack_buff, '\0', sizeof(uint32_t));
    packi32(pack_buff, val);
    CU_ASSERT_EQUAL(*((uint32_t *) (pack_buff)), htobe32(val))

    val = -UINT32_MAX;
    memset(pack_buff, '\0', sizeof(int32_t));
    packi32(pack_buff, val);
    CU_ASSERT_EQUAL(*((int32_t *) (pack_buff)), htobe32(val))

    free(pack_buff);
}

void test_packi64(void) {
    uint64_t val = 0;
    uint8_t *pack_buff = calloc(1, sizeof(uint64_t));
    packi64(pack_buff, val);
    CU_ASSERT_EQUAL(*((uint32_t *) (pack_buff)), htobe64(val))

    val = UINT64_MAX;
    memset(pack_buff, '\0', sizeof(uint64_t));
    packi64(pack_buff, val);
    CU_ASSERT_EQUAL(*((uint64_t *) (pack_buff)), htobe64(val))

    val = -UINT64_MAX;
    memset(pack_buff, '\0', sizeof(uint64_t));
    packi64(pack_buff, val);
    CU_ASSERT_EQUAL(*((uint64_t *) (pack_buff)), htobe64(val))

    free(pack_buff);
}

void test_unpacku16(void) {
    uint16_t val = 0;
    uint8_t *pack_buff = calloc(1, sizeof(uint16_t));
    packi16(pack_buff, val);
    CU_ASSERT_EQUAL(unpacku16(pack_buff), val)

    val = UINT16_MAX;
    memset(pack_buff, '\0', sizeof(uint16_t));
    packi16(pack_buff, val);
    CU_ASSERT_EQUAL(unpacku16(pack_buff), val)

    free(pack_buff);
}

void test_unpacku32(void) {
    uint32_t val = 0;
    uint8_t *pack_buff = calloc(1, sizeof(uint32_t));
    packi32(pack_buff, val);
    CU_ASSERT_EQUAL(unpacku32(pack_buff), val)

    val = UINT32_MAX;
    memset(pack_buff, '\0', sizeof(uint32_t));
    packi32(pack_buff, val);
    CU_ASSERT_EQUAL(unpacku32(pack_buff), val)

    free(pack_buff);
}

void test_unpacku64(void) {
    uint64_t val = 0;
    uint8_t *pack_buff = calloc(1, sizeof(uint64_t));
    packi64(pack_buff, val);
    CU_ASSERT_EQUAL(unpacku64(pack_buff), val)

    val = UINT64_MAX;
    memset(pack_buff, '\0', sizeof(uint64_t));
    packi64(pack_buff, val);
    CU_ASSERT_EQUAL(unpacku64(pack_buff), val)

    free(pack_buff);
}

void test_unpacki16(void) {
    int16_t val = 0;
    uint16_t uval = 0;
    uint8_t *pack_buff = calloc(1, sizeof(int16_t));
    packi16(pack_buff, val);
    CU_ASSERT_EQUAL(unpacki16(pack_buff), val)

    val = INT16_MAX;
    memset(pack_buff, '\0', sizeof(int16_t));
    packi16(pack_buff, val);
    CU_ASSERT_EQUAL(unpacki16(pack_buff), val)

    val = -INT16_MAX;
    memset(pack_buff, '\0', sizeof(int16_t));
    packi16(pack_buff, val);
    CU_ASSERT_EQUAL(unpacki16(pack_buff), val)

    free(pack_buff);
}

void test_unpacki32(void) {
    int32_t val = 0;
    uint8_t *pack_buff = calloc(1, sizeof(int32_t));
    packi32(pack_buff, val);
    CU_ASSERT_EQUAL(unpacki32(pack_buff), val)

    val = INT32_MAX;
    memset(pack_buff, '\0', sizeof(int32_t));
    packi32(pack_buff, val);
    CU_ASSERT_EQUAL(unpacki32(pack_buff), val)

    val = -INT32_MAX;
    memset(pack_buff, '\0', sizeof(int32_t));
    packi32(pack_buff, val);
    CU_ASSERT_EQUAL(unpacki32(pack_buff), val)

    free(pack_buff);
}

void test_unpacki64(void) {
    int64_t val = 0;
    uint8_t *pack_buff = calloc(1, sizeof(int64_t));
    packi64(pack_buff, val);
    CU_ASSERT_EQUAL(unpacki64(pack_buff), val)

    val = INT64_MAX;
    memset(pack_buff, '\0', sizeof(int64_t));
    packi64(pack_buff, val);
    CU_ASSERT_EQUAL(unpacku64(pack_buff), val)

    val = -INT64_MAX;
    memset(pack_buff, '\0', sizeof(int64_t));
    packi64(pack_buff, val);
    CU_ASSERT_EQUAL(unpacku64(pack_buff), val)

    free(pack_buff);
}

void test_pack(void) {
    int16_t expected_size = 44;
    uint64_t packet_size;
    uint8_t *buff = calloc(1, expected_size);
    char *str = "Hello World!";

    int8_t c_out;
    uint8_t C_out;
    int16_t h_out;
    uint16_t H_out;
    int32_t l_out;
    uint32_t L_out;
    int64_t q_out;
    uint64_t Q_out;
    char s_out[strlen(str)];

    packet_size = pack(buff, "cChHlLqQs",
                       (int8_t) -1,          // c 1
                       (uint8_t) 'a',        // C 1
                       (int16_t) -INT16_MAX, // h 2
                       (uint16_t) UINT16_MAX,// H 2
                       (int32_t) -INT32_MAX, // l 4
                       (uint32_t) UINT32_MAX,// L 4
                       (int64_t) -INT64_MAX, // q 8
                       (uint64_t) INT64_MAX, // Q 8
                       (char *) str);        // s

    CU_ASSERT_EQUAL(packet_size, expected_size)
    unpack(buff, "cChHlLqQs", &c_out,
           &C_out,
           &h_out,
           &H_out,
           &l_out,
           &L_out,
           &q_out,
           &Q_out,
           s_out);

    CU_ASSERT_EQUAL(-1, c_out)
    CU_ASSERT_EQUAL('a', C_out)
    CU_ASSERT_EQUAL(-INT16_MAX, h_out)
    CU_ASSERT_EQUAL(UINT16_MAX, H_out)
    CU_ASSERT_EQUAL(-INT32_MAX, l_out)
    CU_ASSERT_EQUAL(UINT32_MAX, L_out)
    CU_ASSERT_EQUAL(-INT64_MAX, q_out)
    CU_ASSERT_EQUAL(INT64_MAX, Q_out)
    CU_ASSERT_STRING_EQUAL(str, s_out)
    free(buff);
}

int main() {
    // Initialize the CUnit test registry
    if (CUE_SUCCESS != CU_initialize_registry()) {
        return CU_get_error();
    }

    CU_TestInfo tests[] = {
            {"test_pack_uint16", test_packi16},
            {"test_pack_uint32", test_packi32},
            {"test_pack_uint64", test_packi64},
            {"test_unpack_uint16", test_unpacku16},
            {"test_unpack_uint32", test_unpacku32},
            {"test_unpack_uint64", test_unpacku64},
            {"test_unpack_int16", test_unpacki16},
            {"test_unpack_int32", test_unpacki32},
            {"test_unpack_int64", test_unpacki64},
            {"test_pack", test_pack},
            CU_TEST_INFO_NULL};

    CU_SuiteInfo suites[] = {
            {.pName = "suite_uint",
             .pTests = tests},
            CU_SUITE_INFO_NULL};


    if (0 != CU_register_suites(suites)) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    // Run all tests using the CUnit Basic interface
    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();
    CU_basic_show_failures(CU_get_failure_list());
    CU_cleanup_registry();
    return CU_get_error();
}