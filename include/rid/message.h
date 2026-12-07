/*

MIT License

Copyright (c) 2025-2026 Mika Tuupola

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

-cut-

This file is part of librid: https://github.com/tuupola/librid

SPDX-License-Identifier: MIT

*/

#ifndef RID_MESSAGE_H
#define RID_MESSAGE_H

/**
 * @file message.h
 * @brief Message header handling per ASTM F3411-22a.
 *
 * Example usage:
 * @snippet message/example_message.c full_example
 */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/** @brief Size of a single message in bytes. */
#define RID_MESSAGE_SIZE 25

typedef enum {
    RID_SUCCESS = 0,
    RID_ERROR_NULL_POINTER = -1,
    RID_ERROR_BUFFER_TOO_SMALL = -2,
    RID_ERROR_BUFFER_TOO_LARGE = -3,
    RID_ERROR_INVALID_CHARACTER = -4,
    RID_ERROR_OUT_OF_RANGE = -5,
    RID_ERROR_UNKNOWN_MESSAGE_TYPE = -6,
    RID_ERROR_INVALID_LATITUDE = -7,
    RID_ERROR_INVALID_LONGITUDE = -8,
    RID_ERROR_INVALID_TRACK_DIRECTION = -9,
    RID_ERROR_INVALID_TIMESTAMP = -10,
    RID_ERROR_INVALID_PROTOCOL_VERSION = -11,
    RID_ERROR_INVALID_MESSAGE_COUNT = -12,
    RID_ERROR_INVALID_MESSAGE_SIZE = -13,
    RID_ERROR_INVALID_LAST_PAGE_INDEX = -14,
    RID_ERROR_INVALID_PAGE_NUMBER = -15,
    RID_ERROR_NON_EMPTY_SIGNATURE = -16,
    RID_ERROR_INVALID_UUID_VERSION = -17,
    RID_ERROR_INVALID_UUID_VARIANT = -18,
    RID_ERROR_INVALID_UUID_PADDING = -19,
    RID_ERROR_INVALID_SERIAL_NUMBER = -20,
    RID_ERROR_INVALID_CAA_REGISTRATION_ID = -21,
    RID_ERROR_NOT_FOUND = -22,
    RID_ERROR_INVALID_MESSAGE_TYPE = -23,
    RID_ERROR_NOT_IMPLEMENTED = -24,
    RID_ERROR_INVALID_COMBINATION = -25,
    RID_ERROR_INVALID_COORDINATES = -26,
} rid_error_t;

/**
 * @brief Generic message structure for any Remote ID message.
 *
 * All messages are 25 bytes with a common header. Cast to specific
 * message type after checking message_type field.
 */
typedef struct rid_message {
    uint8_t protocol_version: 4;
    uint8_t message_type: 4;
    uint8_t body[24];
} __attribute__((__packed__)) rid_message_t;

typedef enum rid_message_type {
    RID_MESSAGE_TYPE_BASIC_ID = 0x00,
    RID_MESSAGE_TYPE_LOCATION = 0x01,
    RID_MESSAGE_TYPE_AUTH = 0x02,
    RID_MESSAGE_TYPE_SELF_ID = 0x03,
    RID_MESSAGE_TYPE_SYSTEM = 0x04,
    RID_MESSAGE_TYPE_OPERATOR_ID = 0x05,
    RID_MESSAGE_TYPE_MESSAGE_PACK = 0x0F,
} rid_message_type_t;

typedef enum rid_protocol_version {
    RID_PROTOCOL_VERSION_0 = 0x00,
    RID_PROTOCOL_VERSION_1 = 0x01,
    RID_PROTOCOL_VERSION_2 = 0x02,
    RID_PROTOCOL_PRIVATE_USE = 0x0F,
} rid_protocol_version_t;

/**
 * @brief Get the message type from a generic message structure.
 *
 * @code
 * rid_basic_id_t basic_id;
 * rid_message_type_t type;
 *
 * rid_basic_id_init(&basic_id);
 * type = rid_message_get_type(&basic_id);
 * printf("%d\n", type);
 * @endcode
 *
 * @param message Pointer to the message structure.
 *
 * @return The message type or RID_MESSAGE_TYPE_BASIC_ID if message is NULL.
 */
rid_message_type_t rid_message_get_type(const void *message);

/**
 * @brief Get the protocol version from a generic message structure.
 *
 * @code
 * rid_location_t location;
 * rid_protocol_version_t version;
 *
 * rid_location_init(&location);
 * version = rid_message_get_protocol_version(&location);
 * printf("%d\n", version);
 * @endcode
 *
 * @param message Pointer to the message structure.
 *
 * @return The protocol version or RID_PROTOCOL_VERSION_0 if message is NULL.
 */
rid_protocol_version_t rid_message_get_protocol_version(const void *message);

/**
 * @brief Get the size of a Remote ID message in bytes.
 *
 * Returns the packed size for RID_MESSAGE_TYPE_MESSAGE_PACK or
 * RID_MESSAGE_SIZE for all other message types.
 *
 * @code
 * rid_message_pack_t pack;
 * rid_basic_id_t basic_id;
 * size_t size;
 *
 * rid_message_pack_init(&pack);
 * rid_basic_id_init(&basic_id);
 * rid_message_pack_add_message(&pack, &basic_id);
 * size = rid_message_size(&pack);
 * printf("%zu\n", size);
 * @endcode
 *
 * @param message Pointer to the message structure.
 *
 * @return The size in bytes or 0 if message is NULL.
 */
size_t rid_message_size(const void *message);

/**
 * @brief Convert message type to string representation.
 *
 * @code
 * rid_self_id_t self_id;
 * rid_message_type_t type;
 *
 * rid_self_id_init(&self_id);
 * type = rid_message_get_type(&self_id);
 * printf("%s\n", rid_message_type_to_string(type));
 * @endcode
 *
 * @param type The message type to convert.
 *
 * @return String representation of the message type.
 *         Returns "UNKNOWN" for invalid values.
 */
const char *rid_message_type_to_string(rid_message_type_t type);

/**
 * @brief Convert protocol version to string representation.
 *
 * @code
 * rid_system_t system;
 * rid_protocol_version_t version;
 *
 * rid_system_init(&system);
 * version = rid_message_get_protocol_version(&system);
 * printf("%s\n", rid_protocol_version_to_string(version));
 * @endcode
 *
 * @param version The protocol version to convert.
 *
 * @return String representation of the protocol version.
 *         Returns "UNKNOWN" for invalid values.
 */
const char *rid_protocol_version_to_string(rid_protocol_version_t version);

/**
 * @brief Convert error code to string representation.
 *
 * @code
 * rid_operator_id_t operator_id;
 * int rc;
 *
 * rid_operator_id_init(&operator_id);
 * rc = rid_message_validate(&operator_id);
 * printf("%s\n", rid_error_to_string(rc));
 * @endcode
 *
 * @param error The error code to convert.
 *
 * @return String representation of the error code.
 *         Returns "UNKNOWN" for invalid values.
 */
const char *rid_error_to_string(rid_error_t error);

/**
 * @brief Validate any Remote ID message.
 *
 * Dispatches to the appropriate type-specific validation function
 * based on the message type field.
 *
 * @code
 * rid_basic_id_t basic_id;
 * int rc;
 *
 * rid_basic_id_init(&basic_id);
 * rc = rid_message_validate(&basic_id);
 * printf("%s\n", rid_error_to_string(rc));
 * @endcode
 *
 * @param message Pointer to the message structure to validate.
 *
 * @retval RID_SUCCESS if validation passes.
 * @retval RID_ERROR_NULL_POINTER if message is NULL.
 * @retval RID_ERROR_UNKNOWN_MESSAGE_TYPE if message type is not recognized.
 * @retval Other error codes from type-specific validators.
 */
int rid_message_validate(const void *message);

/**
 * @brief Format any Remote ID message as a JSON string.
 *
 * Determines the message type and calls the appropriate type-specific
 * JSON function.
 *
 * @code
 * rid_location_t location;
 * char json[4096];
 * int rc;
 *
 * rid_location_init(&location);
 * rc = rid_message_to_json(&location, json, sizeof(json), NULL);
 *
 * if (rc == RID_SUCCESS) {
 *     printf("%s\n", json);
 * }
 * @endcode
 *
 * @param message Pointer to any Remote ID message structure.
 * @param buffer Buffer to store the JSON string or NULL.
 * @param buffer_size Size of the buffer.
 * @param needed_size If non-NULL receives the required buffer size.
 *
 * @retval RID_SUCCESS on success.
 * @retval RID_ERROR_NULL_POINTER if @p message is NULL or if both
 *         @p buffer and @p needed_size are NULL.
 * @retval RID_ERROR_BUFFER_TOO_SMALL if @p buffer is too small.
 * @retval RID_ERROR_NOT_IMPLEMENTED if JSON support is disabled.
 */
int rid_message_to_json(const void *message, char *buffer, size_t buffer_size, size_t *needed_size);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
