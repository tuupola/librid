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

#ifndef RID_SYSTEM_H
#define RID_SYSTEM_H

/**
 * @file system.h
 * @brief System message handling per ASTM F3411-22a.
 *
 * Example usage:
 * @snippet system/example_system.c full_example
 */

#include <float.h>
#include <stddef.h>
#include <stdint.h>

#include "rid/message.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * @brief System message structure per ASTM F3411-22a.
 */
typedef struct rid_system {
    uint8_t protocol_version: 4;
    uint8_t message_type: 4;

    uint8_t operator_location_type: 2;
    uint8_t classification_type: 3;
    uint8_t reserved_1: 3;

    int32_t operator_latitude;
    int32_t operator_longitude;

    uint16_t area_count;
    uint8_t area_radius;
    uint16_t area_ceiling;
    uint16_t area_floor;

    uint8_t ua_classification_class: 4;
    uint8_t ua_classification_category: 4;

    uint16_t operator_altitude;
    uint32_t timestamp;

    uint8_t reserved_2;
} __attribute__((__packed__)) rid_system_t;

/** @brief Maximum area count value. */
#define RID_AREA_COUNT_MAX UINT16_MAX

/** @brief Maximum area radius in meters. */
#define RID_AREA_RADIUS_MAX 2550

/** @brief Minimum area ceiling altitude in meters. */
#define RID_AREA_CEILING_MIN -1000.0f

/** @brief Maximum area ceiling altitude in meters. */
#define RID_AREA_CEILING_MAX 31767.0f

/** @brief Minimum area floor altitude in meters. */
#define RID_AREA_FLOOR_MIN -1000.0f

/** @brief Maximum area floor altitude in meters. */
#define RID_AREA_FLOOR_MAX 31767.0f

/** @brief Value indicating invalid area ceiling altitude. */
#define RID_AREA_CEILING_INVALID -1000.0f

/** @brief Encoded value for invalid area ceiling altitude. */
#define RID_AREA_CEILING_INVALID_ENCODED 0

/** @brief Value indicating invalid area floor altitude. */
#define RID_AREA_FLOOR_INVALID -1000.0f

/** @brief Encoded value for invalid area floor altitude. */
#define RID_AREA_FLOOR_INVALID_ENCODED 0

/** @brief Value indicating invalid operator altitude. */
#define RID_OPERATOR_ALTITUDE_INVALID -1000.0f

/** @brief Encoded value for invalid operator altitude. */
#define RID_OPERATOR_ALTITUDE_INVALID_ENCODED 0

/** @brief Value indicating invalid operator latitude. */
#define RID_OPERATOR_LATITUDE_INVALID DBL_MAX

/** @brief Value indicating invalid operator longitude. */
#define RID_OPERATOR_LONGITUDE_INVALID DBL_MAX

/** @brief Timestamp epoch (2019-01-01 00:00:00 UTC as Unix timestamp). */
#define RID_SYSTEM_TIMESTAMP_EPOCH 1546300800

/**
 * @brief Operator location type per ASTM F3411-22a.
 */
typedef enum rid_operator_location_type {
    RID_OPERATOR_LOCATION_TYPE_TAKEOFF = 0,
    RID_OPERATOR_LOCATION_TYPE_DYNAMIC = 1,
    RID_OPERATOR_LOCATION_TYPE_FIXED = 2,
    RID_OPERATOR_LOCATION_TYPE_MAX = 3,
} rid_operator_location_type_t;

/**
 * @brief Classification type per ASTM F3411-22a.
 */
typedef enum rid_classification_type {
    RID_CLASSIFICATION_TYPE_UNDECLARED = 0,
    RID_CLASSIFICATION_TYPE_EUROPEAN_UNION = 1,
    RID_CLASSIFICATION_TYPE_MAX = 7,
    /* 2-7: reserved */
} rid_classification_type_t;

/**
 * @brief UA classification category per ASTM F3411-22a.
 */
typedef enum rid_ua_classification_category {
    RID_UA_CLASSIFICATION_CATEGORY_UNDEFINED = 0,
    RID_UA_CLASSIFICATION_CATEGORY_OPEN = 1,
    RID_UA_CLASSIFICATION_CATEGORY_SPECIFIC = 2,
    RID_UA_CLASSIFICATION_CATEGORY_CERTIFIED = 3,
    RID_UA_CLASSIFICATION_CATEGORY_MAX = 15,
    /* 4-15: reserved */
} rid_ua_classification_category_t;

/**
 * @brief UA classification class per ASTM F3411-22a.
 */
typedef enum rid_ua_classification_class {
    RID_UA_CLASSIFICATION_CLASS_UNDEFINED = 0,
    RID_UA_CLASSIFICATION_CLASS_0 = 1,
    RID_UA_CLASSIFICATION_CLASS_1 = 2,
    RID_UA_CLASSIFICATION_CLASS_2 = 3,
    RID_UA_CLASSIFICATION_CLASS_3 = 4,
    RID_UA_CLASSIFICATION_CLASS_4 = 5,
    RID_UA_CLASSIFICATION_CLASS_5 = 6,
    RID_UA_CLASSIFICATION_CLASS_6 = 7,
    RID_UA_CLASSIFICATION_CLASS_MAX = 15,
    /* 8-15: reserved */
} rid_ua_classification_class_t;

/**
 * @brief Set the operator location type for a System message.
 *
 * @param system Pointer to the System message structure.
 * @param type The operator location type to set.
 *
 * @retval RID_SUCCESS on success.
 * @retval RID_ERROR_NULL_POINTER if system is NULL.
 */
int rid_system_set_operator_location_type(rid_system_t *system, rid_operator_location_type_t type);

/**
 * @brief Get the operator location type from a System message.
 *
 * @param system Pointer to the System message structure.
 *
 * @return The operator location type or RID_OPERATOR_LOCATION_TYPE_TAKEOFF if system is NULL.
 */
rid_operator_location_type_t rid_system_get_operator_location_type(const rid_system_t *system);

/**
 * @brief Set the classification type for a System message.
 *
 * @param system Pointer to the System message structure.
 * @param type The classification type to set.
 *
 * @retval RID_SUCCESS on success.
 * @retval RID_ERROR_NULL_POINTER if system is NULL.
 */
int rid_system_set_classification_type(rid_system_t *system, rid_classification_type_t type);

/**
 * @brief Get the classification type from a System message.
 *
 * @param system Pointer to the System message structure.
 *
 * @return The classification type or RID_CLASSIFICATION_TYPE_UNDECLARED if system is NULL.
 */
rid_classification_type_t rid_system_get_classification_type(const rid_system_t *system);

/**
 * @brief Set the UA classification category for a System message.
 *
 * @param system Pointer to the System message structure.
 * @param category The UA classification category to set.
 *
 * @retval RID_SUCCESS on success.
 * @retval RID_ERROR_NULL_POINTER if system is NULL.
 */
int rid_system_set_ua_classification_category(rid_system_t *system, rid_ua_classification_category_t category);

/**
 * @brief Get the UA classification category from a System message.
 *
 * @param system Pointer to the System message structure.
 *
 * @return The UA classification category or RID_UA_CLASSIFICATION_CATEGORY_UNDEFINED if system is NULL.
 */
rid_ua_classification_category_t rid_system_get_ua_classification_category(const rid_system_t *system);

/**
 * @brief Set the UA classification class for a System message.
 *
 * @param system Pointer to the System message structure.
 * @param class The UA classification class to set.
 *
 * @retval RID_SUCCESS on success.
 * @retval RID_ERROR_NULL_POINTER if system is NULL.
 * @retval RID_ERROR_OUT_OF_RANGE if classification_class exceeds RID_UA_CLASSIFICATION_CLASS_MAX.
 */
int rid_system_set_ua_classification_class(rid_system_t *system, rid_ua_classification_class_t class);

/**
 * @brief Get the UA classification class from a System message.
 *
 * @param system Pointer to the System message structure.
 *
 * @return The UA classification class or RID_UA_CLASSIFICATION_CLASS_UNDEFINED if system is NULL.
 */
rid_ua_classification_class_t rid_system_get_ua_classification_class(const rid_system_t *system);

/**
 * @brief Check if a System message has operator coordinates.
 *
 * Coordinates are considered invalid if both latitude and longitude
 * are zero.
 *
 * @param system Pointer to the System message structure.
 *
 * @return 1 if coordinates are present.
 * @return 0 if system is NULL or both latitude and longitude are zero.
 */
int rid_system_has_operator_coordinates(const rid_system_t *system);

/**
 * @brief Get the operator latitude from a System message.
 *
 * Decodes latitude from encoded int32_t value per ASTM F3411-22a.
 *
 * @param system Pointer to the System message structure.
 *
 * @return Latitude in degrees or RID_OPERATOR_LATITUDE_INVALID
 *         if system is NULL or if both encoded latitude and longitude are 0.
 */
double rid_system_get_operator_latitude(const rid_system_t *system);

/**
 * @brief Get the operator longitude from a System message.
 *
 * Decodes longitude from encoded int32_t value per ASTM F3411-22a.
 *
 * @param system Pointer to the System message structure.
 *
 * @return Longitude in degrees or RID_OPERATOR_LONGITUDE_INVALID
 *         if system is NULL or if both encoded latitude and longitude are 0.
 */
double rid_system_get_operator_longitude(const rid_system_t *system);

/**
 * @brief Set the operator latitude and longitude for a System message.
 *
 * Encodes both values per ASTM F3411-22a. Pass RID_OPERATOR_LATITUDE_INVALID
 * and RID_OPERATOR_LONGITUDE_INVALID together to set the operator position
 * as unknown. A mixed invalid and valid pair is rejected.
 *
 * @param system Pointer to the System message structure.
 * @param latitude Latitude in degrees (-90.0 to +90.0) or
 *        RID_OPERATOR_LATITUDE_INVALID.
 * @param longitude Longitude in degrees (-180.0 to +180.0) or
 *        RID_OPERATOR_LONGITUDE_INVALID.
 *
 * @retval RID_SUCCESS on success.
 * @retval RID_ERROR_NULL_POINTER if system is NULL.
 * @retval RID_ERROR_INVALID_COMBINATION if only one of latitude or longitude
 *         is invalid.
 * @retval RID_ERROR_INVALID_LATITUDE if latitude is outside the valid range.
 * @retval RID_ERROR_INVALID_LONGITUDE if longitude is outside the valid range.
 */
int rid_system_set_operator_coordinates(rid_system_t *system, double latitude, double longitude);

/**
 * @brief Set the operator altitude for a System message.
 *
 * Stores the altitude with 0.5 m resolution. Minimum value is -1000 and
 * maximum 31767.
 *
 * This is the GNSS height above the WGS-84 reference ellipsoid (HAE).
 * Use the native HAE data from your GNSS. For example the `height` field from
 * the UBX-NAV-POSLLH message. If using NMEA GGA messages HAE = MSL altitude +
 * geoidal separation.
 *
 * @param system Pointer to the System message structure.
 * @param altitude_m Altitude in meters or `RID_OPERATOR_ALTITUDE_INVALID` for
 *        unknown.
 *
 * @retval RID_SUCCESS on success.
 * @retval RID_ERROR_NULL_POINTER if system is NULL.
 * @retval RID_ERROR_OUT_OF_RANGE if altitude_m is outside valid range.
 */
int rid_system_set_operator_altitude(rid_system_t *system, float altitude_m);

/**
 * @brief Get the operator altitude from a System message.
 *
 * This is the GNSS height above the WGS-84 reference ellipsoid (HAE).
 *
 * @param system Pointer to the System message structure.
 *
 * @return Altitude in meters or RID_OPERATOR_ALTITUDE_INVALID when unknown,
 *         including when system is NULL.
 */
float rid_system_get_operator_altitude(const rid_system_t *system);

/**
 * @brief Set the area count for a System message.
 *
 * @param system Pointer to the System message structure.
 * @param count The number of aircraft in the area.
 *
 * @retval RID_SUCCESS on success.
 * @retval RID_ERROR_NULL_POINTER if system is NULL.
 */
int rid_system_set_area_count(rid_system_t *system, uint16_t count);

/**
 * @brief Get the area count from a System message.
 *
 * @param system Pointer to the System message structure.
 *
 * @return The number of aircraft in the area or 0 if system is NULL.
 */
uint16_t rid_system_get_area_count(const rid_system_t *system);

/**
 * @brief Set the area radius for a System message.
 *
 * @param system Pointer to the System message structure.
 * @param meters The radius in meters (0 to 2550, 10m resolution).
 *
 * @retval RID_SUCCESS on success.
 * @retval RID_ERROR_NULL_POINTER if system is NULL.
 * @retval RID_ERROR_OUT_OF_RANGE if meters exceeds 2550.
 */
int rid_system_set_area_radius(rid_system_t *system, uint16_t meters);

/**
 * @brief Get the area radius from a System message.
 *
 * @param system Pointer to the System message structure.
 *
 * @return The radius in meters or 0 if system is NULL.
 */
uint16_t rid_system_get_area_radius(const rid_system_t *system);

/**
 * @brief Set the area ceiling for a System message.
 *
 * Stores the area ceiling with 0.5 m resolution. Minimum value is -1000 and
 * maximum 31767.
 *
 * This is a WGS-84 height above ellipsoid (HAE). It uses the same reference
 * as geodetic altitude.
 *
 * @param system Pointer to the System message structure.
 * @param altitude_m Ceiling altitude in meters or `RID_AREA_CEILING_INVALID`
 *        for unknown.
 *
 * @retval RID_SUCCESS on success.
 * @retval RID_ERROR_NULL_POINTER if system is NULL.
 * @retval RID_ERROR_OUT_OF_RANGE if altitude_m is outside valid range.
 */
int rid_system_set_area_ceiling(rid_system_t *system, float altitude_m);

/**
 * @brief Get the area ceiling from a System message.
 *
 * This is a WGS-84 height above ellipsoid (HAE). It uses the same reference
 * as geodetic altitude.
 *
 * @param system Pointer to the System message structure.
 *
 * @return The ceiling altitude in meters or RID_AREA_CEILING_INVALID
 *         when unknown, including when system is NULL.
 */
float rid_system_get_area_ceiling(const rid_system_t *system);

/**
 * @brief Set the area floor for a System message.
 *
 * Stores the area floor with 0.5 m resolution. Minimum value is -1000 and
 * maximum 31767.
 *
 * This is a WGS-84 height above ellipsoid (HAE). It uses the same reference
 * as geodetic altitude.
 *
 * @param system Pointer to the System message structure.
 * @param altitude_m The floor altitude in meters or `RID_AREA_FLOOR_INVALID`
 *        for unknown.
 *
 * @retval RID_SUCCESS on success.
 * @retval RID_ERROR_NULL_POINTER if system is NULL.
 * @retval RID_ERROR_OUT_OF_RANGE if altitude_m is outside valid range.
 */
int rid_system_set_area_floor(rid_system_t *system, float altitude_m);

/**
 * @brief Get the area floor from a System message.
 *
 * This is a WGS-84 height above ellipsoid (HAE). It uses the same reference
 * as geodetic altitude.
 *
 * @param system Pointer to the System message structure.
 *
 * @return The floor altitude in meters or RID_AREA_FLOOR_INVALID
 *         when unknown, including when system is NULL.
 */
float rid_system_get_area_floor(const rid_system_t *system);

/**
 * @brief Set the timestamp for a System message.
 *
 * @param system Pointer to the System message structure.
 * @param timestamp Seconds since RID epoch (2019-01-01 00:00:00 UTC).
 *
 * @retval RID_SUCCESS on success.
 * @retval RID_ERROR_NULL_POINTER if system is NULL.
 * @retval RID_ERROR_OUT_OF_RANGE if timestamp > UINT32_MAX - RID_SYSTEM_TIMESTAMP_EPOCH.
 */
int rid_system_set_timestamp(rid_system_t *system, uint32_t timestamp);

/**
 * @brief Get the timestamp from a System message.
 *
 * @param system Pointer to the System message structure.
 *
 * @return Seconds since RID epoch (2019-01-01 00:00:00 UTC)
 *         or 0 if system is NULL.
 */
uint32_t rid_system_get_timestamp(const rid_system_t *system);

/**
 * @brief Set the timestamp for a System message from Unix timestamp.
 *
 * Converts Unix timestamp to RID epoch and stores.
 *
 * @param system Pointer to the System message structure.
 * @param unixtime Unix timestamp (seconds since 1970-01-01 00:00:00 UTC).
 *
 * @retval RID_SUCCESS on success.
 * @retval RID_ERROR_NULL_POINTER if system is NULL.
 * @retval RID_ERROR_OUT_OF_RANGE if unixtime is before RID_SYSTEM_TIMESTAMP_EPOCH.
 */
int rid_system_set_unixtime(rid_system_t *system, uint32_t unixtime);

/**
 * @brief Get the timestamp as Unix timestamp.
 *
 * Get RID timestamp as Unix timestamp.
 *
 * @param system Pointer to the System message structure.
 *
 * @return Unix timestamp (seconds since 1970-01-01 00:00:00 UTC)
 *         or 0 if system is NULL.
 */
uint32_t rid_system_get_unixtime(const rid_system_t *system);

/**
 * @brief Initialize a System message with default values.
 *
 * Sets protocol version to 2 and message type to SYSTEM.
 * All other fields are set to zero.
 *
 * @param system Pointer to the System message structure.
 *
 * @retval RID_SUCCESS on success.
 * @retval RID_ERROR_NULL_POINTER if system is NULL.
 */
int rid_system_init(rid_system_t *system);

/**
 * @brief Validate a System message structure.
 *
 * Checks that all fields contain valid encoded values according to
 * ASTM F3411-22a.
 *
 * @param system Pointer to the System message structure to validate.
 *
 * @retval RID_SUCCESS if all fields are valid.
 * @retval RID_ERROR_NULL_POINTER if system is NULL.
 * @retval RID_ERROR_INVALID_PROTOCOL_VERSION if protocol version is invalid.
 * @retval RID_ERROR_UNKNOWN_MESSAGE_TYPE if message type is not SYSTEM.
 * @retval RID_ERROR_INVALID_LATITUDE if operator latitude is out of range.
 * @retval RID_ERROR_INVALID_LONGITUDE if operator longitude is out of range.
 */
int rid_system_validate(const rid_system_t *system);

/**
 * @brief Convert operator location type to string representation.
 *
 * @param type The operator location type to convert.
 *
 * @return String representation of the operator location type.
 *         Returns "UNKNOWN" for invalid values.
 */
const char *rid_operator_location_type_to_string(rid_operator_location_type_t type);

/**
 * @brief Convert classification type to string representation.
 *
 * @param type The classification type to convert.
 *
 * @return String representation of the classification type.
 *         Returns "UNKNOWN" for invalid values.
 */
const char *rid_classification_type_to_string(rid_classification_type_t type);

/**
 * @brief Convert UA classification category to string representation.
 *
 * @param category The UA classification category to convert.
 *
 * @return String representation of the UA classification category.
 *         Returns "UNKNOWN" for invalid values.
 */
const char *rid_ua_classification_category_to_string(rid_ua_classification_category_t category);

/**
 * @brief Convert UA classification class to string representation.
 *
 * @param class The UA classification class to convert.
 *
 * @return String representation of the UA classification class.
 *         Returns "UNKNOWN" for invalid values.
 */
const char *rid_ua_classification_class_to_string(rid_ua_classification_class_t class);

/**
 * @brief Format a System message as a JSON string.
 *
 * @param system Pointer to the System message structure.
 * @param buffer Buffer to store the JSON string or NULL.
 * @param buffer_size Size of the buffer.
 * @param needed_size If non-NULL receives the required buffer size.
 *
 * @retval RID_SUCCESS on success.
 * @retval RID_ERROR_NULL_POINTER if @p system is NULL or if both
 *         @p buffer and @p needed_size are NULL.
 * @retval RID_ERROR_BUFFER_TOO_SMALL if @p buffer is too small.
 */
int rid_system_to_json(const rid_system_t *system, char *buffer, size_t buffer_size, size_t *needed_size);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
