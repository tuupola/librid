#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "greatest.h"
#include "rid/auth.h"
#include "rid/basic_id.h"
#include "rid/location.h"
#include "rid/message.h"
#include "rid/message_pack.h"
#include "rid/operator_id.h"
#include "rid/self_id.h"
#include "rid/system.h"

/* Captured from a booting DroneTag */
static uint8_t buffer[] = {
    0xf2, 0x19, 0x04, 0x02, 0x10, 0x31, 0x35, 0x39, 0x36, 0x41,
    0x33, 0x30, 0x44, 0x30, 0x30, 0x31, 0x46, 0x45, 0x43, 0x33,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x12, 0x13,
    0xb5, 0xff, 0x7e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x37, 0x09, 0x00, 0x00, 0xd0, 0x07, 0x00, 0x00,
    0x86, 0x06, 0x00, 0x00, 0x42, 0x04, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x10, 0x00, 0x00, 0x57, 0xf8, 0xee, 0x0e, 0x00,
    0x52, 0x00, 0x46, 0x49, 0x4e, 0x38, 0x37, 0x61, 0x73, 0x74,
    0x72, 0x64, 0x67, 0x65, 0x31, 0x32, 0x6b, 0x38, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00
};

TEST test_message_pack_init(void) {
    rid_message_pack_t message;

    int status = rid_message_pack_init(NULL);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, status);

    status = rid_message_pack_init(&message);
    ASSERT_EQ(RID_SUCCESS, status);

    ASSERT_EQ(RID_PROTOCOL_VERSION_2, message.protocol_version);
    ASSERT_EQ(RID_MESSAGE_TYPE_MESSAGE_PACK, message.message_type);
    ASSERT_EQ(RID_MESSAGE_SIZE, message.message_size);
    ASSERT_EQ(0, message.message_count);

    for (size_t i = 0; i < sizeof(message.messages); i++) {
        ASSERT_EQ(0, message.messages[i]);
    }

    PASS();
}

TEST test_message_pack_sizeof(void) {
    ASSERT_EQ(228, sizeof(rid_message_pack_t));
    PASS();
}

TEST test_get_count_null_pointer(void) {
    uint8_t count = rid_message_pack_message_count(NULL);
    ASSERT_EQ(0, count);
    PASS();
}

TEST test_message_pack_get_size_null_pointer(void) {
    size_t size = rid_message_pack_size(NULL);
    ASSERT_EQ(0, size);
    PASS();
}

TEST test_message_pack_get_size_empty(void) {
    rid_message_pack_t pack;
    rid_message_pack_init(&pack);
    ASSERT_EQ(RID_MESSAGE_PACK_HEADER_SIZE, rid_message_pack_size(&pack));
    PASS();
}

TEST test_message_pack_size(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    rid_operator_id_t operator_id;
    rid_self_id_t self_id;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_operator_id_init(&operator_id);
    rid_self_id_init(&self_id);

    rid_message_pack_add_message(&pack, &basic_id);
    ASSERT_EQ(28, rid_message_pack_size(&pack));

    rid_message_pack_add_message(&pack, &operator_id);
    ASSERT_EQ(53, rid_message_pack_size(&pack));

    rid_message_pack_add_message(&pack, &self_id);
    ASSERT_EQ(78, rid_message_pack_size(&pack));

    PASS();
}

TEST test_message_pack_get_messages_size_null_pointer(void) {
    size_t size = rid_message_pack_messages_size(NULL);
    ASSERT_EQ(0, size);
    PASS();
}

TEST test_message_pack_get_messages_size_empty(void) {
    rid_message_pack_t pack;
    rid_message_pack_init(&pack);
    ASSERT_EQ(0, rid_message_pack_messages_size(&pack));
    PASS();
}

TEST test_message_pack_get_messages_size(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    rid_operator_id_t operator_id;
    rid_self_id_t self_id;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_operator_id_init(&operator_id);
    rid_self_id_init(&self_id);

    rid_message_pack_add_message(&pack, &basic_id);
    ASSERT_EQ(25, rid_message_pack_messages_size(&pack));

    rid_message_pack_add_message(&pack, &operator_id);
    ASSERT_EQ(50, rid_message_pack_messages_size(&pack));

    rid_message_pack_add_message(&pack, &self_id);
    ASSERT_EQ(75, rid_message_pack_messages_size(&pack));

    PASS();
}

TEST test_message_pack_get_messages_null_pointer(void) {
    const void *ptr = rid_message_pack_get_messages(NULL);
    ASSERT(ptr == NULL);
    PASS();
}

TEST test_message_pack_get_messages(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_basic_id_set_uas_id(&basic_id, "TEST123", strlen("TEST123"));

    rid_message_pack_add_message(&pack, &basic_id);

    const void *ptr = rid_message_pack_get_messages(&pack);
    ASSERT(ptr != NULL);
    ASSERT_EQ(&pack.messages, ptr);

    PASS();
}

TEST test_decode_message_pack_buffer(void) {
    rid_message_pack_t *message = (rid_message_pack_t *)buffer;

    ASSERT_EQ(RID_PROTOCOL_VERSION_2, rid_message_get_protocol_version(message));
    ASSERT_EQ(RID_MESSAGE_TYPE_MESSAGE_PACK, rid_message_get_type(message));
    // ASSERT_EQ(RID_MESSAGE_SIZE, rid_message_get_message_size());

    ASSERT_EQ(4, rid_message_pack_message_count(message));

    PASS();
}

TEST test_add_message(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_basic_id_set_uas_id(&basic_id, "1596A3037164309A", strlen("1596A3037164309A"));
    rid_basic_id_set_type(&basic_id, RID_ID_TYPE_SERIAL_NUMBER);
    rid_basic_id_set_ua_type(&basic_id, RID_UA_TYPE_HELICOPTER_OR_MULTIROTOR);

    int status = rid_message_pack_add_message(&pack, &basic_id);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(1, rid_message_pack_message_count(&pack));

    PASS();
}

TEST test_add_message_multiple(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;

    rid_message_pack_init(&pack);

    for (uint8_t i = 0; i < RID_MESSAGE_PACK_MAX_MESSAGES; ++i) {
        rid_basic_id_init(&basic_id);
        basic_id.uas_id[0] = '0' + i;
        int status = rid_message_pack_add_message(&pack, &basic_id);
        ASSERT_EQ(RID_SUCCESS, status);
        ASSERT_EQ(i + 1, rid_message_pack_message_count(&pack));

        /* Verify the message was stored at correct offset */
        size_t offset = i * RID_MESSAGE_SIZE;
        ASSERT_EQ('0' + i, pack.messages[offset + 2]);
    }

    PASS();
}

TEST test_add_message_pack_full(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);

    /* Fill the pack */
    for (uint8_t i = 0; i < RID_MESSAGE_PACK_MAX_MESSAGES; ++i) {
        rid_message_pack_add_message(&pack, &basic_id);
    }

    /* Try adding one more */
    int status = rid_message_pack_add_message(&pack, &basic_id);
    ASSERT_EQ(RID_ERROR_OUT_OF_RANGE, status);
    ASSERT_EQ(RID_MESSAGE_PACK_MAX_MESSAGES, rid_message_pack_message_count(&pack));

    PASS();
}

TEST test_add_message_auth_not_allowed(void) {
    rid_message_pack_t pack;
    rid_auth_t auth;

    rid_message_pack_init(&pack);
    rid_auth_init(&auth);

    int status = rid_message_pack_add_message(&pack, &auth);
    ASSERT_EQ(RID_ERROR_INVALID_MESSAGE_TYPE, status);
    ASSERT_EQ(0, rid_message_pack_message_count(&pack));

    PASS();
}

TEST test_add_message_null_pointer(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);

    int status = rid_message_pack_add_message(NULL, &basic_id);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, status);

    status = rid_message_pack_add_message(&pack, NULL);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, status);

    status = rid_message_pack_add_message(NULL, NULL);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, status);

    PASS();
}

TEST test_get_message_at(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    char uas_id[RID_UAS_ID_SIZE + 1];
    char expected[RID_UAS_ID_SIZE + 1];

    rid_message_pack_init(&pack);

    for (uint8_t i = 0; i < 3; ++i) {
        rid_basic_id_init(&basic_id);
        snprintf(uas_id, sizeof(uas_id), "DRONE%03u", i + 1);
        rid_basic_id_set_uas_id(&basic_id, uas_id, strlen(uas_id));
        rid_message_pack_add_message(&pack, &basic_id);
    }

    for (uint8_t i = 0; i < 3; ++i) {
        const rid_basic_id_t *msg = rid_message_pack_get_message_at(&pack, i);
        ASSERT(msg != NULL);

        rid_basic_id_get_uas_id(msg, uas_id, sizeof(uas_id));
        snprintf(expected, sizeof(expected), "DRONE%03u", i + 1);
        ASSERT_STR_EQ(expected, uas_id);
    }

    PASS();
}

TEST test_get_message_at_null_pointer(void) {
    const void *msg = rid_message_pack_get_message_at(NULL, 0);
    ASSERT(msg == NULL);

    PASS();
}

TEST test_get_message_at_out_of_range(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_message_pack_add_message(&pack, &basic_id);

    const void *msg = rid_message_pack_get_message_at(&pack, 0);
    ASSERT(msg != NULL);

    msg = rid_message_pack_get_message_at(&pack, 1);
    ASSERT(msg == NULL);

    msg = rid_message_pack_get_message_at(&pack, UINT8_MAX);
    ASSERT(msg == NULL);

    PASS();
}

TEST test_find_message_index_by_type(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    rid_location_t location;
    rid_operator_id_t operator_id;
    uint8_t index;
    int rc;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_location_init(&location);
    rid_operator_id_init(&operator_id);

    rid_message_pack_add_message(&pack, &basic_id);
    rid_message_pack_add_message(&pack, &location);
    rid_message_pack_add_message(&pack, &operator_id);

    rc = rid_message_pack_find_message_index_by_type(&pack, RID_MESSAGE_TYPE_BASIC_ID, 0, &index);
    ASSERT_EQ(RID_SUCCESS, rc);
    ASSERT_EQ(0, index);

    rc = rid_message_pack_find_message_index_by_type(&pack, RID_MESSAGE_TYPE_LOCATION, 0, &index);
    ASSERT_EQ(RID_SUCCESS, rc);
    ASSERT_EQ(1, index);

    rc = rid_message_pack_find_message_index_by_type(&pack, RID_MESSAGE_TYPE_OPERATOR_ID, 0, &index);
    ASSERT_EQ(RID_SUCCESS, rc);
    ASSERT_EQ(2, index);

    PASS();
}

TEST test_find_message_index_by_type_with_start_index(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id, basic_id_2;
    rid_location_t location;
    uint8_t index;
    int rc;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_location_init(&location);
    rid_basic_id_init(&basic_id_2);

    rid_basic_id_set_uas_id(&basic_id, "DRONE0000000000001", strlen("DRONE0000000000001"));
    rid_basic_id_set_uas_id(&basic_id_2, "DRONE0000000000002", strlen("DRONE0000000000002"));

    rid_message_pack_add_message(&pack, &basic_id);
    rid_message_pack_add_message(&pack, &location);
    rid_message_pack_add_message(&pack, &basic_id_2);

    /* First match at index 0. */
    rc = rid_message_pack_find_message_index_by_type(&pack, RID_MESSAGE_TYPE_BASIC_ID, 0, &index);
    ASSERT_EQ(RID_SUCCESS, rc);
    ASSERT_EQ(0, index);

    /* Starting past the first match should return the second one. */
    rc = rid_message_pack_find_message_index_by_type(&pack, RID_MESSAGE_TYPE_BASIC_ID, 1, &index);
    ASSERT_EQ(RID_SUCCESS, rc);
    ASSERT_EQ(2, index);

    /* Starting at 1 the Location is found at index 1. */
    rc = rid_message_pack_find_message_index_by_type(&pack, RID_MESSAGE_TYPE_LOCATION, 1, &index);
    ASSERT_EQ(RID_SUCCESS, rc);
    ASSERT_EQ(1, index);

    PASS();
}

TEST test_find_message_index_by_type_not_found(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    rid_location_t location;
    rid_operator_id_t operator_id;
    uint8_t index = 255;
    int rc;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_location_init(&location);
    rid_operator_id_init(&operator_id);

    rid_message_pack_add_message(&pack, &basic_id);
    rid_message_pack_add_message(&pack, &location);
    rid_message_pack_add_message(&pack, &operator_id);

    /* Type not present in the pack. */
    rc = rid_message_pack_find_message_index_by_type(&pack, RID_MESSAGE_TYPE_SYSTEM, 0, &index);
    ASSERT_EQ(RID_ERROR_NOT_FOUND, rc);

    /* Type present before start index. */
    rc = rid_message_pack_find_message_index_by_type(&pack, RID_MESSAGE_TYPE_BASIC_ID, 1, &index);
    ASSERT_EQ(RID_ERROR_NOT_FOUND, rc);

    /* Start index bigger than count but still a valid slot. */
    rc = rid_message_pack_find_message_index_by_type(&pack, RID_MESSAGE_TYPE_BASIC_ID, 4, &index);
    ASSERT_EQ(RID_ERROR_NOT_FOUND, rc);

    /* Start index same as count. */
    rc = rid_message_pack_find_message_index_by_type(&pack, RID_MESSAGE_TYPE_BASIC_ID, 3, &index);
    ASSERT_EQ(RID_ERROR_NOT_FOUND, rc);

    /* Last valid slot. */
    rc = rid_message_pack_find_message_index_by_type(
        &pack, RID_MESSAGE_TYPE_BASIC_ID, RID_MESSAGE_PACK_MAX_MESSAGES - 1, &index
    );
    ASSERT_EQ(RID_ERROR_NOT_FOUND, rc);

    /* Empty pack with a valid start index. */
    rid_message_pack_init(&pack);
    rc = rid_message_pack_find_message_index_by_type(&pack, RID_MESSAGE_TYPE_BASIC_ID, 0, &index);
    ASSERT_EQ(RID_ERROR_NOT_FOUND, rc);

    rc = rid_message_pack_find_message_index_by_type(&pack, RID_MESSAGE_TYPE_BASIC_ID, 1, &index);
    ASSERT_EQ(RID_ERROR_NOT_FOUND, rc);

    PASS();
}

TEST test_find_message_index_by_type_null_pointer(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    uint8_t index;
    int rc;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_message_pack_add_message(&pack, &basic_id);

    rc = rid_message_pack_find_message_index_by_type(NULL, RID_MESSAGE_TYPE_BASIC_ID, 0, &index);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, rc);

    rc = rid_message_pack_find_message_index_by_type(&pack, RID_MESSAGE_TYPE_BASIC_ID, 0, NULL);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, rc);

    rc = rid_message_pack_find_message_index_by_type(NULL, RID_MESSAGE_TYPE_BASIC_ID, 0, NULL);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, rc);

    PASS();
}

TEST test_find_message_index_by_type_start_index_out_of_range(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    uint8_t index;
    int rc;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_message_pack_add_message(&pack, &basic_id);

    /* Max is RID_MESSAGE_PACK_MAX_MESSAGES - 1. */
    rc = rid_message_pack_find_message_index_by_type(
        &pack, RID_MESSAGE_TYPE_BASIC_ID, RID_MESSAGE_PACK_MAX_MESSAGES, &index
    );
    ASSERT_EQ(RID_ERROR_OUT_OF_RANGE, rc);

    rc = rid_message_pack_find_message_index_by_type(&pack, RID_MESSAGE_TYPE_BASIC_ID, UINT8_MAX, &index);
    ASSERT_EQ(RID_ERROR_OUT_OF_RANGE, rc);

    PASS();
}

TEST test_get_auth_single_page(void) {
    rid_message_pack_t pack;
    rid_auth_t auth;
    rid_auth_t result;
    uint8_t signature[17] = {0x01, 0x02, 0x03, 0x04};

    rid_message_pack_init(&pack);
    rid_auth_init(&auth);

    rid_auth_set_type(&auth, RID_AUTH_TYPE_MESSAGE_SET_SIGNATURE);
    rid_auth_set_timestamp(&auth, 1000);
    rid_auth_set_signature(&auth, signature, sizeof(signature));

    int status = rid_message_pack_set_auth(&pack, &auth);
    ASSERT_EQ(RID_SUCCESS, status);

    status = rid_message_pack_get_auth(&pack, &result);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(RID_AUTH_TYPE_MESSAGE_SET_SIGNATURE, rid_auth_get_type(&result));
    ASSERT_EQ(1000, rid_auth_get_timestamp(&result));
    ASSERT_EQ(17, rid_auth_get_length(&result));

    uint8_t retrieved[17];
    rid_auth_get_signature(&result, retrieved, sizeof(retrieved));
    ASSERT_EQ(0, memcmp(signature, retrieved, 4));

    PASS();
}

TEST test_get_auth_multiple_pages(void) {
    rid_message_pack_t pack;
    rid_auth_t auth;
    rid_auth_t result;
    uint8_t signature[64];

    memset(signature, 0xAB, sizeof(signature));

    rid_message_pack_init(&pack);
    rid_auth_init(&auth);

    rid_auth_set_type(&auth, RID_AUTH_TYPE_MESSAGE_SET_SIGNATURE);
    rid_auth_set_timestamp(&auth, 2000);
    rid_auth_set_signature(&auth, signature, sizeof(signature));

    int status = rid_message_pack_set_auth(&pack, &auth);
    ASSERT_EQ(RID_SUCCESS, status);

    uint8_t page_count = rid_auth_get_page_count(&auth);
    ASSERT_EQ(4, page_count);
    ASSERT_EQ(4, rid_message_pack_message_count(&pack));

    status = rid_message_pack_get_auth(&pack, &result);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(RID_AUTH_TYPE_MESSAGE_SET_SIGNATURE, rid_auth_get_type(&result));
    ASSERT_EQ(2000, rid_auth_get_timestamp(&result));
    ASSERT_EQ(64, rid_auth_get_length(&result));

    uint8_t retrieved[64];
    rid_auth_get_signature(&result, retrieved, sizeof(retrieved));
    ASSERT_EQ(0, memcmp(signature, retrieved, 64));

    PASS();
}

TEST test_get_auth_reversed_pages(void) {
    uint8_t signature[64], retrieved[64];
    uint8_t pages[4][RID_MESSAGE_SIZE];
    int status;
    rid_message_pack_t pack;
    rid_auth_t auth;
    rid_auth_t result;

    memset(signature, 0xAB, sizeof(signature));

    rid_message_pack_init(&pack);
    rid_auth_init(&auth);

    rid_auth_set_type(&auth, RID_AUTH_TYPE_MESSAGE_SET_SIGNATURE);
    rid_auth_set_timestamp(&auth, 2727);
    rid_auth_set_signature(&auth, signature, sizeof(signature));

    status = rid_message_pack_set_auth(&pack, &auth);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(4, rid_message_pack_message_count(&pack));

    /* Reverse the order of auth pages in the pack. */
    for (uint8_t i = 0; i < 4; ++i) {
        memcpy(pages[i], rid_message_pack_get_message_at(&pack, i), RID_MESSAGE_SIZE);
    }

    for (uint8_t i = 0; i < 4; ++i) {
        status = rid_message_pack_set_message_at(&pack, i, pages[3 - i]);
        ASSERT_EQ(RID_SUCCESS, status);
    }

    /* Make sure we can still get a working auth structure. */
    status = rid_message_pack_get_auth(&pack, &result);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(RID_AUTH_TYPE_MESSAGE_SET_SIGNATURE, rid_auth_get_type(&result));
    ASSERT_EQ(2727, rid_auth_get_timestamp(&result));
    ASSERT_EQ(64, rid_auth_get_length(&result));

    rid_auth_get_signature(&result, retrieved, sizeof(retrieved));
    ASSERT_EQ(0, memcmp(signature, retrieved, 64));

    PASS();
}

TEST test_get_auth_not_found(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    rid_auth_t result;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_message_pack_add_message(&pack, &basic_id);

    int status = rid_message_pack_get_auth(&pack, &result);
    ASSERT_EQ(RID_ERROR_NOT_FOUND, status);

    PASS();
}

TEST test_get_auth_null_pointer_pack(void) {
    rid_auth_t auth;
    rid_auth_init(&auth);

    int status = rid_message_pack_get_auth(NULL, &auth);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, status);

    PASS();
}

TEST test_get_auth_null_pointer_auth(void) {
    rid_message_pack_t pack;
    rid_message_pack_init(&pack);

    int status = rid_message_pack_get_auth(&pack, NULL);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, status);

    PASS();
}

TEST test_set_auth_single_page(void) {
    rid_message_pack_t pack;
    rid_auth_t auth;

    rid_message_pack_init(&pack);
    rid_auth_init(&auth);
    rid_auth_set_type(&auth, RID_AUTH_TYPE_MESSAGE_SET_SIGNATURE);
    rid_auth_set_timestamp(&auth, 1000);

    int status = rid_message_pack_set_auth(&pack, &auth);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(1, rid_message_pack_message_count(&pack));

    rid_auth_t result;
    status = rid_message_pack_get_auth(&pack, &result);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(RID_AUTH_TYPE_MESSAGE_SET_SIGNATURE, rid_auth_get_type(&result));
    ASSERT_EQ(1000, rid_auth_get_timestamp(&result));

    PASS();
}

TEST test_set_auth_replace_existing(void) {
    rid_message_pack_t pack;
    rid_auth_t auth;
    rid_auth_t new_auth;

    rid_message_pack_init(&pack);
    rid_auth_init(&auth);
    rid_auth_set_type(&auth, RID_AUTH_TYPE_MESSAGE_SET_SIGNATURE);
    rid_auth_set_timestamp(&auth, 1000);
    rid_message_pack_set_auth(&pack, &auth);
    ASSERT_EQ(1, rid_message_pack_message_count(&pack));

    rid_auth_init(&new_auth);
    rid_auth_set_type(&new_auth, RID_AUTH_TYPE_MESSAGE_SET_SIGNATURE);
    rid_auth_set_timestamp(&new_auth, 2000);

    int status = rid_message_pack_set_auth(&pack, &new_auth);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(1, rid_message_pack_message_count(&pack));

    rid_auth_t result;
    status = rid_message_pack_get_auth(&pack, &result);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(2000, rid_auth_get_timestamp(&result));

    PASS();
}

TEST test_set_auth_replace_multipage_with_single(void) {
    rid_message_pack_t pack;
    rid_auth_t auth;
    uint8_t signature[64];
    rid_auth_t single;

    memset(signature, 0xAB, sizeof(signature));

    rid_message_pack_init(&pack);

    rid_auth_init(&auth);
    rid_auth_set_type(&auth, RID_AUTH_TYPE_MESSAGE_SET_SIGNATURE);
    rid_auth_set_timestamp(&auth, 1000);
    rid_auth_set_signature(&auth, signature, sizeof(signature));
    rid_message_pack_set_auth(&pack, &auth);
    ASSERT_EQ(4, rid_message_pack_message_count(&pack));

    rid_auth_init(&single);
    rid_auth_set_type(&single, RID_AUTH_TYPE_MESSAGE_SET_SIGNATURE);
    rid_auth_set_timestamp(&single, 2000);

    int status = rid_message_pack_set_auth(&pack, &single);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(1, rid_message_pack_message_count(&pack));

    rid_auth_t result;
    status = rid_message_pack_get_auth(&pack, &result);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(2000, rid_auth_get_timestamp(&result));

    PASS();
}

TEST test_set_auth_null_pointer_pack(void) {
    rid_auth_t auth;
    rid_auth_init(&auth);

    int status = rid_message_pack_set_auth(NULL, &auth);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, status);

    PASS();
}

TEST test_set_auth_null_pointer_auth(void) {
    rid_message_pack_t pack;
    rid_message_pack_init(&pack);

    int status = rid_message_pack_set_auth(&pack, NULL);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, status);

    PASS();
}

TEST test_delete_message_at(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    char uas_id[RID_UAS_ID_SIZE + 1];

    rid_message_pack_init(&pack);

    /* Add 5 messages: DRONE001 through DRONE005 */
    for (uint8_t i = 0; i < 5; ++i) {
        rid_basic_id_init(&basic_id);
        snprintf(uas_id, sizeof(uas_id), "DRONE%03u", i + 1);
        rid_basic_id_set_uas_id(&basic_id, uas_id, strlen(uas_id));
        rid_message_pack_add_message(&pack, &basic_id);
    }
    ASSERT_EQ(5, rid_message_pack_message_count(&pack));

    /* Delete middle message (index 2, DRONE003) */
    int status = rid_message_pack_delete_message_at(&pack, 2);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(4, rid_message_pack_message_count(&pack));

    /* Verify remaining messages shifted correctly */
    const rid_basic_id_t *msg = rid_message_pack_get_message_at(&pack, 0);
    rid_basic_id_get_uas_id(msg, uas_id, sizeof(uas_id));
    ASSERT_STR_EQ("DRONE001", uas_id);

    msg = rid_message_pack_get_message_at(&pack, 1);
    rid_basic_id_get_uas_id(msg, uas_id, sizeof(uas_id));
    ASSERT_STR_EQ("DRONE002", uas_id);

    msg = rid_message_pack_get_message_at(&pack, 2);
    rid_basic_id_get_uas_id(msg, uas_id, sizeof(uas_id));
    ASSERT_STR_EQ("DRONE004", uas_id);

    msg = rid_message_pack_get_message_at(&pack, 3);
    rid_basic_id_get_uas_id(msg, uas_id, sizeof(uas_id));
    ASSERT_STR_EQ("DRONE005", uas_id);

    /* Make sure there is no trailing garbage. */
    for (size_t i = rid_message_pack_message_count(&pack) * RID_MESSAGE_SIZE; i < sizeof(pack.messages); ++i) {
        ASSERT_EQ(0, pack.messages[i]);
    }

    PASS();
}

TEST test_delete_message_at_first(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    char uas_id[RID_UAS_ID_SIZE + 1];

    rid_message_pack_init(&pack);

    for (uint8_t i = 0; i < 3; ++i) {
        rid_basic_id_init(&basic_id);
        snprintf(uas_id, sizeof(uas_id), "DRONE%03u", i + 1);
        rid_basic_id_set_uas_id(&basic_id, uas_id, strlen(uas_id));
        rid_message_pack_add_message(&pack, &basic_id);
    }

    int status = rid_message_pack_delete_message_at(&pack, 0);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(2, rid_message_pack_message_count(&pack));

    const rid_basic_id_t *msg = rid_message_pack_get_message_at(&pack, 0);
    rid_basic_id_get_uas_id(msg, uas_id, sizeof(uas_id));
    ASSERT_STR_EQ("DRONE002", uas_id);

    msg = rid_message_pack_get_message_at(&pack, 1);
    rid_basic_id_get_uas_id(msg, uas_id, sizeof(uas_id));
    ASSERT_STR_EQ("DRONE003", uas_id);

    PASS();
}

TEST test_delete_message_at_last(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    char uas_id[RID_UAS_ID_SIZE + 1];

    rid_message_pack_init(&pack);

    for (uint8_t i = 0; i < 3; ++i) {
        rid_basic_id_init(&basic_id);
        snprintf(uas_id, sizeof(uas_id), "DRONE%03u", i + 1);
        rid_basic_id_set_uas_id(&basic_id, uas_id, strlen(uas_id));
        rid_message_pack_add_message(&pack, &basic_id);
    }

    int status = rid_message_pack_delete_message_at(&pack, 2);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(2, rid_message_pack_message_count(&pack));

    const rid_basic_id_t *msg = rid_message_pack_get_message_at(&pack, 0);
    rid_basic_id_get_uas_id(msg, uas_id, sizeof(uas_id));
    ASSERT_STR_EQ("DRONE001", uas_id);

    msg = rid_message_pack_get_message_at(&pack, 1);
    rid_basic_id_get_uas_id(msg, uas_id, sizeof(uas_id));
    ASSERT_STR_EQ("DRONE002", uas_id);

    /* Make sure there is no trailing garbage. */
    for (size_t i = rid_message_pack_message_count(&pack) * RID_MESSAGE_SIZE; i < sizeof(pack.messages); ++i) {
        ASSERT_EQ(0, pack.messages[i]);
    }

    PASS();
}

TEST test_delete_message_at_null_pointer(void) {
    int status = rid_message_pack_delete_message_at(NULL, 0);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, status);

    PASS();
}

TEST test_delete_message_at_out_of_range(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_message_pack_add_message(&pack, &basic_id);

    int status = rid_message_pack_delete_message_at(&pack, 1);
    ASSERT_EQ(RID_ERROR_OUT_OF_RANGE, status);

    status = rid_message_pack_delete_message_at(&pack, UINT8_MAX);
    ASSERT_EQ(RID_ERROR_OUT_OF_RANGE, status);

    /* Empty pack */
    rid_message_pack_init(&pack);
    status = rid_message_pack_delete_message_at(&pack, 0);
    ASSERT_EQ(RID_ERROR_OUT_OF_RANGE, status);

    PASS();
}

TEST test_set_message_at(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    char uas_id[RID_UAS_ID_SIZE + 1];

    rid_message_pack_init(&pack);

    /* Add 3 messages */
    for (uint8_t i = 0; i < 3; ++i) {
        rid_basic_id_init(&basic_id);
        snprintf(uas_id, sizeof(uas_id), "DRONE%03u", i + 1);
        rid_basic_id_set_uas_id(&basic_id, uas_id, strlen(uas_id));
        rid_message_pack_add_message(&pack, &basic_id);
    }

    /* Replace middle message */
    rid_basic_id_init(&basic_id);
    rid_basic_id_set_uas_id(&basic_id, "REPLACED", strlen("REPLACED"));
    int status = rid_message_pack_set_message_at(&pack, 1, &basic_id);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(3, rid_message_pack_message_count(&pack));

    /* Verify messages */
    const rid_basic_id_t *msg = rid_message_pack_get_message_at(&pack, 0);
    rid_basic_id_get_uas_id(msg, uas_id, sizeof(uas_id));
    ASSERT_STR_EQ("DRONE001", uas_id);

    msg = rid_message_pack_get_message_at(&pack, 1);
    rid_basic_id_get_uas_id(msg, uas_id, sizeof(uas_id));
    ASSERT_STR_EQ("REPLACED", uas_id);

    msg = rid_message_pack_get_message_at(&pack, 2);
    rid_basic_id_get_uas_id(msg, uas_id, sizeof(uas_id));
    ASSERT_STR_EQ("DRONE003", uas_id);

    PASS();
}

TEST test_set_message_at_null_pointer(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_message_pack_add_message(&pack, &basic_id);

    int status = rid_message_pack_set_message_at(NULL, 0, &basic_id);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, status);

    status = rid_message_pack_set_message_at(&pack, 0, NULL);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, status);

    status = rid_message_pack_set_message_at(NULL, 0, NULL);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, status);

    PASS();
}

TEST test_set_message_at_out_of_range(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_message_pack_add_message(&pack, &basic_id);

    int status = rid_message_pack_set_message_at(&pack, 1, &basic_id);
    ASSERT_EQ(RID_ERROR_OUT_OF_RANGE, status);

    status = rid_message_pack_set_message_at(&pack, 6, &basic_id);
    ASSERT_EQ(RID_ERROR_OUT_OF_RANGE, status);

    /* Empty pack */
    rid_message_pack_init(&pack);
    status = rid_message_pack_set_message_at(&pack, 0, &basic_id);
    ASSERT_EQ(RID_ERROR_OUT_OF_RANGE, status);

    PASS();
}

TEST test_copy_message_at(void) {
    rid_message_pack_t pack;
    rid_message_t copy;
    rid_basic_id_t basic_id;
    rid_location_t location;
    rid_system_t system;
    int rc;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_location_init(&location);
    rid_system_init(&system);

    rid_message_pack_add_message(&pack, &basic_id);
    rid_message_pack_add_message(&pack, &location);
    rid_message_pack_add_message(&pack, &system);

    memset(&copy, 0, sizeof(copy));

    rc = rid_message_pack_copy_message_at(&pack, 0, &copy);
    ASSERT_EQ(RID_SUCCESS, rc);
    ASSERT_EQ(RID_MESSAGE_TYPE_BASIC_ID, rid_message_get_type(&copy));

    rc = rid_message_pack_copy_message_at(&pack, 1, &copy);
    ASSERT_EQ(RID_SUCCESS, rc);
    ASSERT_EQ(RID_MESSAGE_TYPE_LOCATION, rid_message_get_type(&copy));

    rc = rid_message_pack_copy_message_at(&pack, 2, &copy);
    ASSERT_EQ(RID_SUCCESS, rc);
    ASSERT_EQ(RID_MESSAGE_TYPE_SYSTEM, rid_message_get_type(&copy));

    PASS();
}

TEST test_copy_message_at_null_pointer(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    int rc;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_message_pack_add_message(&pack, &basic_id);

    rc = rid_message_pack_copy_message_at(NULL, 0, &basic_id);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, rc);

    rc = rid_message_pack_copy_message_at(&pack, 0, NULL);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, rc);

    rc = rid_message_pack_copy_message_at(NULL, 0, NULL);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, rc);

    PASS();
}

TEST test_copy_message_at_out_of_range(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    int rc;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_message_pack_add_message(&pack, &basic_id);

    rc = rid_message_pack_copy_message_at(&pack, 1, &basic_id);
    ASSERT_EQ(RID_ERROR_OUT_OF_RANGE, rc);

    rc = rid_message_pack_copy_message_at(&pack, UINT8_MAX, &basic_id);
    ASSERT_EQ(RID_ERROR_OUT_OF_RANGE, rc);

    /* Empty pack */
    rid_message_pack_init(&pack);
    rc = rid_message_pack_copy_message_at(&pack, 0, &basic_id);
    ASSERT_EQ(RID_ERROR_OUT_OF_RANGE, rc);

    PASS();
}

TEST test_message_pack_validate_valid(void) {
    rid_message_pack_t pack;

    rid_message_pack_init(&pack);

    int status = rid_message_pack_validate(&pack);
    ASSERT_EQ(RID_SUCCESS, status);

    PASS();
}

TEST test_message_pack_validate_null_pointer(void) {
    int status = rid_message_pack_validate(NULL);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, status);

    PASS();
}

TEST test_message_pack_validate_invalid_protocol_version(void) {
    rid_message_pack_t pack;

    rid_message_pack_init(&pack);

    /* Value between 2 and 0x0F is invalid */
    pack.protocol_version = 5;
    int status = rid_message_pack_validate(&pack);
    ASSERT_EQ(RID_ERROR_INVALID_PROTOCOL_VERSION, status);

    /* Valid versions should pass */
    pack.protocol_version = RID_PROTOCOL_VERSION_0;
    status = rid_message_pack_validate(&pack);
    ASSERT_EQ(RID_SUCCESS, status);

    pack.protocol_version = RID_PROTOCOL_VERSION_1;
    status = rid_message_pack_validate(&pack);
    ASSERT_EQ(RID_SUCCESS, status);

    pack.protocol_version = RID_PROTOCOL_VERSION_2;
    status = rid_message_pack_validate(&pack);
    ASSERT_EQ(RID_SUCCESS, status);

    pack.protocol_version = RID_PROTOCOL_PRIVATE_USE;
    status = rid_message_pack_validate(&pack);
    ASSERT_EQ(RID_SUCCESS, status);

    PASS();
}

TEST test_message_pack_validate_invalid_message_type(void) {
    rid_message_pack_t pack;

    rid_message_pack_init(&pack);
    pack.message_type = RID_MESSAGE_TYPE_LOCATION;

    int status = rid_message_pack_validate(&pack);
    ASSERT_EQ(RID_ERROR_UNKNOWN_MESSAGE_TYPE, status);

    PASS();
}

TEST test_message_pack_validate_invalid_message_size(void) {
    rid_message_pack_t pack;

    rid_message_pack_init(&pack);
    pack.message_size = 24;

    int status = rid_message_pack_validate(&pack);
    ASSERT_EQ(RID_ERROR_INVALID_MESSAGE_SIZE, status);

    pack.message_size = 26;
    status = rid_message_pack_validate(&pack);
    ASSERT_EQ(RID_ERROR_INVALID_MESSAGE_SIZE, status);

    PASS();
}

TEST test_message_pack_validate_invalid_message_count(void) {
    rid_message_pack_t pack;

    rid_message_pack_init(&pack);
    pack.message_count = RID_MESSAGE_PACK_MAX_MESSAGES + 1;

    int status = rid_message_pack_validate(&pack);
    ASSERT_EQ(RID_ERROR_INVALID_MESSAGE_COUNT, status);

    pack.message_count = UINT8_MAX;
    status = rid_message_pack_validate(&pack);
    ASSERT_EQ(RID_ERROR_INVALID_MESSAGE_COUNT, status);

    PASS();
}

TEST test_message_pack_validate_messages(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    rid_location_t location;
    rid_self_id_t self_id;
    rid_system_t system;
    rid_operator_id_t operator_id;
    rid_auth_t auth;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_location_init(&location);
    rid_self_id_init(&self_id);
    rid_system_init(&system);
    rid_operator_id_init(&operator_id);
    rid_auth_init(&auth);

    rid_message_pack_add_message(&pack, &basic_id);
    rid_message_pack_add_message(&pack, &location);
    rid_message_pack_add_message(&pack, &self_id);
    rid_message_pack_add_message(&pack, &system);
    rid_message_pack_add_message(&pack, &operator_id);
    rid_message_pack_set_auth(&pack, &auth);

    int status = rid_message_pack_validate(&pack);
    ASSERT_EQ(RID_SUCCESS, status);

    PASS();
}

TEST test_message_pack_validate_invalid_location(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    rid_location_t location;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_location_init(&location);
    location.latitude = 900000001;

    rid_message_pack_add_message(&pack, &basic_id);
    rid_message_pack_add_message(&pack, &location);

    int status = rid_message_pack_validate(&pack);
    ASSERT_EQ(RID_ERROR_INVALID_LATITUDE, status);

    pack.protocol_version = 5;
    status = rid_message_pack_validate(&pack);
    ASSERT_EQ(RID_ERROR_INVALID_PROTOCOL_VERSION, status);

    PASS();
}

TEST test_message_pack_validate_unknown_message_type(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    basic_id.message_type = 0x6;

    rid_message_pack_add_message(&pack, &basic_id);

    int status = rid_message_pack_validate(&pack);
    ASSERT_EQ(RID_ERROR_UNKNOWN_MESSAGE_TYPE, status);

    PASS();
}

TEST test_message_pack_validate_nested_message_pack(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    basic_id.message_type = RID_MESSAGE_TYPE_MESSAGE_PACK;

    rid_message_pack_add_message(&pack, &basic_id);

    int status = rid_message_pack_validate(&pack);
    ASSERT_EQ(RID_ERROR_INVALID_MESSAGE_TYPE, status);

    PASS();
}

TEST test_message_pack_validate_invalid_auth_page(void) {
    rid_message_pack_t pack;
    rid_auth_t auth;

    rid_message_pack_init(&pack);
    rid_auth_init(&auth);
    auth.page_0.length = 1;

    rid_message_pack_set_auth(&pack, &auth);

    int status = rid_message_pack_validate(&pack);
    ASSERT_EQ(RID_ERROR_NON_EMPTY_SIGNATURE, status);

    PASS();
}

TEST test_message_pack_sort_null_pointer(void) {
    int status = rid_message_pack_sort(NULL);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, status);

    PASS();
}

TEST test_message_pack_sort_empty(void) {
    rid_message_pack_t pack;

    rid_message_pack_init(&pack);

    int status = rid_message_pack_sort(&pack);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(0, rid_message_pack_message_count(&pack));

    PASS();
}

TEST test_message_pack_sort_single(void) {
    rid_message_pack_t pack;
    rid_self_id_t self_id;

    rid_message_pack_init(&pack);
    rid_self_id_init(&self_id);
    rid_self_id_set_description(&self_id, "FEEBDEAD");
    rid_message_pack_add_message(&pack, &self_id);

    int status = rid_message_pack_sort(&pack);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(1, rid_message_pack_message_count(&pack));

    const void *msg = rid_message_pack_get_message_at(&pack, 0);
    ASSERT_EQ(RID_MESSAGE_TYPE_SELF_ID, rid_message_get_type(msg));

    PASS();
}

TEST test_message_pack_sort_already_sorted(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    rid_location_t location;
    rid_self_id_t self_id;
    rid_system_t system;
    rid_operator_id_t operator_id;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_location_init(&location);
    rid_self_id_init(&self_id);
    rid_system_init(&system);
    rid_operator_id_init(&operator_id);

    rid_message_pack_add_message(&pack, &basic_id);
    rid_message_pack_add_message(&pack, &location);
    rid_message_pack_add_message(&pack, &self_id);
    rid_message_pack_add_message(&pack, &system);
    rid_message_pack_add_message(&pack, &operator_id);

    int status = rid_message_pack_sort(&pack);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(5, rid_message_pack_message_count(&pack));

    ASSERT_EQ(RID_MESSAGE_TYPE_BASIC_ID, rid_message_get_type(rid_message_pack_get_message_at(&pack, 0)));
    ASSERT_EQ(RID_MESSAGE_TYPE_LOCATION, rid_message_get_type(rid_message_pack_get_message_at(&pack, 1)));
    ASSERT_EQ(RID_MESSAGE_TYPE_SELF_ID, rid_message_get_type(rid_message_pack_get_message_at(&pack, 2)));
    ASSERT_EQ(RID_MESSAGE_TYPE_SYSTEM, rid_message_get_type(rid_message_pack_get_message_at(&pack, 3)));
    ASSERT_EQ(RID_MESSAGE_TYPE_OPERATOR_ID, rid_message_get_type(rid_message_pack_get_message_at(&pack, 4)));

    PASS();
}

TEST test_message_pack_sort_shuffled(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    rid_location_t location;
    rid_self_id_t self_id;
    rid_system_t system;
    rid_operator_id_t operator_id;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_location_init(&location);
    rid_self_id_init(&self_id);
    rid_system_init(&system);
    rid_operator_id_init(&operator_id);

    rid_message_pack_add_message(&pack, &operator_id);
    rid_message_pack_add_message(&pack, &system);
    rid_message_pack_add_message(&pack, &self_id);
    rid_message_pack_add_message(&pack, &location);
    rid_message_pack_add_message(&pack, &basic_id);

    int status = rid_message_pack_sort(&pack);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(5, rid_message_pack_message_count(&pack));

    ASSERT_EQ(RID_MESSAGE_TYPE_BASIC_ID, rid_message_get_type(rid_message_pack_get_message_at(&pack, 0)));
    ASSERT_EQ(RID_MESSAGE_TYPE_LOCATION, rid_message_get_type(rid_message_pack_get_message_at(&pack, 1)));
    ASSERT_EQ(RID_MESSAGE_TYPE_SELF_ID, rid_message_get_type(rid_message_pack_get_message_at(&pack, 2)));
    ASSERT_EQ(RID_MESSAGE_TYPE_SYSTEM, rid_message_get_type(rid_message_pack_get_message_at(&pack, 3)));
    ASSERT_EQ(RID_MESSAGE_TYPE_OPERATOR_ID, rid_message_get_type(rid_message_pack_get_message_at(&pack, 4)));

    PASS();
}

TEST test_message_pack_sort_with_auth(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    rid_location_t location;
    rid_self_id_t self_id;
    rid_auth_t auth;
    uint8_t signature[64];

    memset(signature, 0xCD, sizeof(signature));

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_location_init(&location);
    rid_self_id_init(&self_id);
    rid_auth_init(&auth);

    rid_auth_set_type(&auth, RID_AUTH_TYPE_MESSAGE_SET_SIGNATURE);
    rid_auth_set_timestamp(&auth, 3000);
    rid_auth_set_signature(&auth, signature, sizeof(signature));

    rid_message_pack_add_message(&pack, &self_id);
    rid_message_pack_add_message(&pack, &location);
    rid_message_pack_set_auth(&pack, &auth);
    rid_message_pack_add_message(&pack, &basic_id);

    uint8_t page_count = rid_auth_get_page_count(&auth);
    ASSERT_EQ(4, page_count);
    ASSERT_EQ(7, rid_message_pack_message_count(&pack));

    int status = rid_message_pack_sort(&pack);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(7, rid_message_pack_message_count(&pack));

    /* Should be BASIC_ID, LOCATION, AUTH, SELF_ID. */
    ASSERT_EQ(RID_MESSAGE_TYPE_BASIC_ID, rid_message_get_type(rid_message_pack_get_message_at(&pack, 0)));
    ASSERT_EQ(RID_MESSAGE_TYPE_LOCATION, rid_message_get_type(rid_message_pack_get_message_at(&pack, 1)));
    ASSERT_EQ(RID_MESSAGE_TYPE_AUTH, rid_message_get_type(rid_message_pack_get_message_at(&pack, 2)));
    ASSERT_EQ(RID_MESSAGE_TYPE_AUTH, rid_message_get_type(rid_message_pack_get_message_at(&pack, 3)));
    ASSERT_EQ(RID_MESSAGE_TYPE_AUTH, rid_message_get_type(rid_message_pack_get_message_at(&pack, 4)));
    ASSERT_EQ(RID_MESSAGE_TYPE_AUTH, rid_message_get_type(rid_message_pack_get_message_at(&pack, 5)));
    ASSERT_EQ(RID_MESSAGE_TYPE_SELF_ID, rid_message_get_type(rid_message_pack_get_message_at(&pack, 6)));

    /* Auth pages must remain in page number order. */
    const rid_auth_page_0_t *page_0 = rid_message_pack_get_message_at(&pack, 2);
    ASSERT_EQ(0, page_0->page_number);
    const rid_auth_page_x_t *page_1 = rid_message_pack_get_message_at(&pack, 3);
    ASSERT_EQ(1, page_1->page_number);
    const rid_auth_page_x_t *page_2 = rid_message_pack_get_message_at(&pack, 4);
    ASSERT_EQ(2, page_2->page_number);
    const rid_auth_page_x_t *page_3 = rid_message_pack_get_message_at(&pack, 5);
    ASSERT_EQ(3, page_3->page_number);

    /* Make sure reconstructed Auth is still valid after sort. */
    rid_auth_t result;
    status = rid_message_pack_get_auth(&pack, &result);
    ASSERT_EQ(RID_SUCCESS, status);
    ASSERT_EQ(3000, rid_auth_get_timestamp(&result));
    ASSERT_EQ(64, rid_auth_get_length(&result));

    uint8_t retrieved[64];
    rid_auth_get_signature(&result, retrieved, sizeof(retrieved));
    ASSERT_EQ(0, memcmp(signature, retrieved, 64));

    PASS();
}

TEST test_message_pack_to_json(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    rid_location_t location;
    char buffer[2048];

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_location_init(&location);

    rid_basic_id_set_uas_id(&basic_id, "1ABCD2345EF678XYZ", strlen("1ABCD2345EF678XYZ"));
    rid_location_set_coordinates(&location, 60.1699, 24.9384);

    rid_message_pack_add_message(&pack, &basic_id);
    rid_message_pack_add_message(&pack, &location);

    ASSERT_EQ(RID_SUCCESS, rid_message_pack_to_json(&pack, buffer, sizeof(buffer), NULL));
    ASSERT(strstr(buffer, "\"message_count\":2") != NULL);
    ASSERT(strstr(buffer, "\"messages\":") != NULL);
    ASSERT(strstr(buffer, "1ABCD2345EF678XYZ") != NULL);

    PASS();
}

TEST test_message_pack_to_json_null(void) {
    rid_message_pack_t pack;
    char buffer[2048];

    rid_message_pack_init(&pack);

    ASSERT_EQ(RID_ERROR_NULL_POINTER, rid_message_pack_to_json(NULL, buffer, sizeof(buffer), NULL));
    ASSERT_EQ(RID_ERROR_NULL_POINTER, rid_message_pack_to_json(&pack, NULL, sizeof(buffer), NULL));
    ASSERT_EQ(RID_ERROR_NULL_POINTER, rid_message_pack_to_json(&pack, NULL, 0, NULL));

    PASS();
}

TEST test_message_pack_to_json_needed(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    char buffer[2048];
    size_t needed = 0;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_basic_id_set_uas_id(&basic_id, "1ABCD2345EF678XYZ", strlen("1ABCD2345EF678XYZ"));
    rid_message_pack_add_message(&pack, &basic_id);

    ASSERT_EQ(RID_SUCCESS, rid_message_pack_to_json(&pack, NULL, 0, &needed));
    ASSERT(needed > 0);
    ASSERT_EQ(RID_SUCCESS, rid_message_pack_to_json(&pack, buffer, needed, NULL));

    PASS();
}

#ifdef RID_ENABLE_DRIP
TEST test_message_pack_to_json_with_drip(void) {
    rid_message_pack_t pack;
    rid_auth_t auth;
    uint8_t link[137];
    char buffer[2048];
    int status;

    memset(link, 0, sizeof(link));
    link[0] = 0x01;

    rid_message_pack_init(&pack);
    rid_auth_init(&auth);
    rid_auth_set_type(&auth, RID_AUTH_TYPE_SPECIFIC_METHOD);
    status = rid_auth_set_signature(&auth, link, sizeof(link));
    ASSERT_EQ(RID_SUCCESS, status);
    status = rid_message_pack_set_auth(&pack, &auth);
    ASSERT_EQ(RID_SUCCESS, status);

    ASSERT_EQ(RID_SUCCESS, rid_message_pack_to_json(&pack, buffer, sizeof(buffer), NULL));
    ASSERT(strstr(buffer, "\"signature\":{") != NULL);
    ASSERT(strstr(buffer, "\"child_det\":") != NULL);

    PASS();
}
#endif

TEST test_get_message_type_at(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    rid_location_t location;
    rid_operator_id_t operator_id;
    rid_message_type_t type;
    int rc;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_location_init(&location);
    rid_operator_id_init(&operator_id);

    rid_message_pack_add_message(&pack, &basic_id);
    rid_message_pack_add_message(&pack, &location);
    rid_message_pack_add_message(&pack, &operator_id);

    rc = rid_message_pack_get_message_type_at(&pack, 0, &type);
    ASSERT_EQ(RID_SUCCESS, rc);
    ASSERT_EQ(RID_MESSAGE_TYPE_BASIC_ID, type);

    rc = rid_message_pack_get_message_type_at(&pack, 1, &type);
    ASSERT_EQ(RID_SUCCESS, rc);
    ASSERT_EQ(RID_MESSAGE_TYPE_LOCATION, type);

    rc = rid_message_pack_get_message_type_at(&pack, 2, &type);
    ASSERT_EQ(RID_SUCCESS, rc);
    ASSERT_EQ(RID_MESSAGE_TYPE_OPERATOR_ID, type);

    PASS();
}

TEST test_get_message_type_at_null_pointer(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    rid_message_type_t type;
    int rc;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_message_pack_add_message(&pack, &basic_id);

    rc = rid_message_pack_get_message_type_at(NULL, 0, &type);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, rc);

    rc = rid_message_pack_get_message_type_at(&pack, 0, NULL);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, rc);

    rc = rid_message_pack_get_message_type_at(NULL, 0, NULL);
    ASSERT_EQ(RID_ERROR_NULL_POINTER, rc);

    PASS();
}

TEST test_get_message_type_at_out_of_range(void) {
    rid_message_pack_t pack;
    rid_basic_id_t basic_id;
    rid_message_type_t type;
    int rc;

    rid_message_pack_init(&pack);
    rid_basic_id_init(&basic_id);
    rid_message_pack_add_message(&pack, &basic_id);

    rc = rid_message_pack_get_message_type_at(&pack, 1, &type);
    ASSERT_EQ(RID_ERROR_OUT_OF_RANGE, rc);

    rc = rid_message_pack_get_message_type_at(&pack, UINT8_MAX, &type);
    ASSERT_EQ(RID_ERROR_OUT_OF_RANGE, rc);

    PASS();
}

TEST test_get_message_type_at_empty(void) {
    rid_message_pack_t pack;
    rid_message_type_t type;
    int rc;

    rid_message_pack_init(&pack);

    rc = rid_message_pack_get_message_type_at(&pack, 0, &type);
    ASSERT_EQ(RID_ERROR_OUT_OF_RANGE, rc);

    PASS();
}

SUITE(message_pack_suite) {
    RUN_TEST(test_message_pack_init);
    RUN_TEST(test_message_pack_sizeof);

    RUN_TEST(test_get_count_null_pointer);
    RUN_TEST(test_message_pack_get_size_null_pointer);
    RUN_TEST(test_message_pack_get_size_empty);
    RUN_TEST(test_message_pack_size);
    RUN_TEST(test_message_pack_get_messages_size_null_pointer);
    RUN_TEST(test_message_pack_get_messages_size_empty);
    RUN_TEST(test_message_pack_get_messages_size);
    RUN_TEST(test_message_pack_get_messages_null_pointer);
    RUN_TEST(test_message_pack_get_messages);
    RUN_TEST(test_decode_message_pack_buffer);

    RUN_TEST(test_add_message);
    RUN_TEST(test_add_message_multiple);
    RUN_TEST(test_add_message_pack_full);
    RUN_TEST(test_add_message_null_pointer);
    RUN_TEST(test_add_message_auth_not_allowed);

    RUN_TEST(test_get_message_at);
    RUN_TEST(test_get_message_at_null_pointer);
    RUN_TEST(test_get_message_at_out_of_range);

    RUN_TEST(test_get_message_type_at);
    RUN_TEST(test_get_message_type_at_null_pointer);
    RUN_TEST(test_get_message_type_at_out_of_range);
    RUN_TEST(test_get_message_type_at_empty);

    RUN_TEST(test_find_message_index_by_type);
    RUN_TEST(test_find_message_index_by_type_with_start_index);
    RUN_TEST(test_find_message_index_by_type_not_found);
    RUN_TEST(test_find_message_index_by_type_null_pointer);
    RUN_TEST(test_find_message_index_by_type_start_index_out_of_range);

    RUN_TEST(test_get_auth_single_page);
    RUN_TEST(test_get_auth_multiple_pages);
    RUN_TEST(test_get_auth_reversed_pages);
    RUN_TEST(test_get_auth_not_found);
    RUN_TEST(test_get_auth_null_pointer_pack);
    RUN_TEST(test_get_auth_null_pointer_auth);

    RUN_TEST(test_set_auth_single_page);
    RUN_TEST(test_set_auth_replace_existing);
    RUN_TEST(test_set_auth_replace_multipage_with_single);
    RUN_TEST(test_set_auth_null_pointer_pack);
    RUN_TEST(test_set_auth_null_pointer_auth);

    RUN_TEST(test_delete_message_at);
    RUN_TEST(test_delete_message_at_first);
    RUN_TEST(test_delete_message_at_last);
    RUN_TEST(test_delete_message_at_null_pointer);
    RUN_TEST(test_delete_message_at_out_of_range);

    RUN_TEST(test_set_message_at);
    RUN_TEST(test_set_message_at_null_pointer);
    RUN_TEST(test_set_message_at_out_of_range);

    RUN_TEST(test_copy_message_at);
    RUN_TEST(test_copy_message_at_null_pointer);
    RUN_TEST(test_copy_message_at_out_of_range);

    RUN_TEST(test_message_pack_validate_valid);
    RUN_TEST(test_message_pack_validate_null_pointer);
    RUN_TEST(test_message_pack_validate_invalid_protocol_version);
    RUN_TEST(test_message_pack_validate_invalid_message_type);
    RUN_TEST(test_message_pack_validate_invalid_message_size);
    RUN_TEST(test_message_pack_validate_invalid_message_count);
    RUN_TEST(test_message_pack_validate_messages);
    RUN_TEST(test_message_pack_validate_invalid_location);
    RUN_TEST(test_message_pack_validate_unknown_message_type);
    RUN_TEST(test_message_pack_validate_nested_message_pack);
    RUN_TEST(test_message_pack_validate_invalid_auth_page);

    RUN_TEST(test_message_pack_sort_null_pointer);
    RUN_TEST(test_message_pack_sort_empty);
    RUN_TEST(test_message_pack_sort_single);
    RUN_TEST(test_message_pack_sort_already_sorted);
    RUN_TEST(test_message_pack_sort_shuffled);
    RUN_TEST(test_message_pack_sort_with_auth);

    RUN_TEST(test_message_pack_to_json);
    RUN_TEST(test_message_pack_to_json_null);
    RUN_TEST(test_message_pack_to_json_needed);
#ifdef RID_ENABLE_DRIP
    RUN_TEST(test_message_pack_to_json_with_drip);
#endif
}
