# Changelog

All notable changes to this project will be documented in this file, in reverse
chronological order by release.

## [0.8.0-dev](https://github.com/tuupola/librid/compare/0.7.0...master) - unreleased

### Changed

- `rid_auth_get_page_count()` was renamed to `rid_auth_page_count()`. ([#126](https://github.com/tuupola/librid/commit/xxxxxxx))
- `rid_auth_get_length()` was renamed to `rid_auth_length()`. ([#127](https://github.com/tuupola/librid/commit/xxxxxxx))

## [0.7.0](https://github.com/tuupola/librid/compare/0.6.0...0.7.0) - 2026-12-09

### Added

- Convenience macros for Bluetooth. ([#104](https://github.com/tuupola/librid/commit/7e2569d))
- Helper to determine if location has valid coordinates. ([#105](https://github.com/tuupola/librid/commit/71e1734))
- Function to get location coordinates. ([#106](https://github.com/tuupola/librid/commit/1490f00))
- Trailing garbage is zeroed after deleting a message from a message pack. ([#107](https://github.com/tuupola/librid/commit/d351574))
- Functions to validate separate auth pages. ([#108](https://github.com/tuupola/librid/commit/c63580a))
- Helper to determine if operator has valid coordinates. ([#113](https://github.com/tuupola/librid/commit/4d43ba1))
- Helper for getting a message size without knowing the message type. ([#117](https://github.com/tuupola/librid/commit/0914dab))
- JSON functions can now optionally parse DRIP formats. Requires librid sources and compiling with `-DRID_ENABLE_DRIP=ON`. ([#119](https://github.com/tuupola/librid/commit/14cabeb))

### Changed

- BLUETOOTH was shortened to BT in macros and enums. ([#103](https://github.com/tuupola/librid/commit/5245f0e))
- Timestamp setters now reject offsets that would overflow unixtime. ([#114](https://github.com/tuupola/librid/commit/1245afc))
- Auth validation now makes sure length and capacity agree with each other. ([#115](https://github.com/tuupola/librid/commit/16d8863))
- Language standard was bumped from C99 to C11. ([#120](https://github.com/tuupola/librid/commit/7900e42))
- Development build version strings now include the commit hash. ([#124](https://github.com/tuupola/librid/commit/xxxxxxx))

### Fixed

- Message Pack validation now validates also all messages. ([#109](https://github.com/tuupola/librid/commit/34b47ec))
- Auth now uses page number ordering when constructin the struct. Fixes the case when received auth pages were in random order. ([#110](https://github.com/tuupola/librid/commit/a48dda9))
- Auth validation now validates also all pages and their page number. ([#111](https://github.com/tuupola/librid/commit/178eb07))
- Message Pack JSON output now preserves the message order. ([#112](https://github.com/tuupola/librid/commit/e750b2f))

### Removed

- The compile time switch to disable JSON. ([#123](https://github.com/tuupola/librid/commit/8f41620))

## [0.6.0](https://github.com/tuupola/librid/compare/0.5.0...0.6.0) - 2026-11-17

This release is mostly about removing footguns and surprising behaviour.

### Added

- Functions the set both latitude and longitude at the same time. This is to avoid situations where only one of the coordinates was marked invalid. ([#94](https://github.com/tuupola/librid/commit/6121b6b), [#95](https://github.com/tuupola/librid/commit/0b89e51))

### Changed

- The UAS ID functions now handle binary data properly. ([#75](https://github.com/tuupola/librid/commit/f4d832c), [#81](https://github.com/tuupola/librid/commit/ede5f75))
- Self ID and Operator ID now reject ASCII control characters. ([#82](https://github.com/tuupola/librid/commit/9943554), [#85](https://github.com/tuupola/librid/commit/059c2bb))
- `RID_ID_TYPE_OPERATOR_ID` was renamed to `RID_OPERATOR_ID_TYPE_DEFAULT`. ([#88](https://github.com/tuupola/librid/commit/b30aa27))
- Non-empty signatures are now rejected for `RID_AUTH_TYPE_NONE` and `RID_AUTH_TYPE_NETWORK_REMOTE_ID`. ([#92](https://github.com/tuupola/librid/commit/ed18684), [#93](https://github.com/tuupola/librid/commit/a28dc47), [#97](https://github.com/tuupola/librid/commit/7c702b3))
- `rid_message_pack_find_message_index_by_type()` now returns `RID_ERROR_OUT_OF_RANGE` only if `start_index` is greater than or equal to `RID_MESSAGE_PACK_MAX_MESSAGES`. A valid `start_index` with no match returns `RID_ERROR_NOT_FOUND`. ([#102](https://github.com/tuupola/librid/commit/776c01c))

### Fixed

- `rid_auth_set_signature()` now clears any lingering data if new signature is shorter than the previous. ([#83](https://github.com/tuupola/librid/commit/e5020a5))
- `rid_auth_set_signature()` now accepts NULL if signature length is 0. ([#84](https://github.com/tuupola/librid/commit/0557fc0))
- All setter functions now have range checks. ([#87](https://github.com/tuupola/librid/commit/f155189), [#91](https://github.com/tuupola/librid/commit/fb00286))
- Reserved bits caused Auth message to fail validation. ([#96](https://github.com/tuupola/librid/commit/a4ec55a))

### Removed

- Functions to set only latitude or longitude. This is to avoid situations where only one of the coordinates was marked invalid. ([#94](https://github.com/tuupola/librid/commit/6121b6b), [#95](https://github.com/tuupola/librid/commit/0b89e51))

## [0.5.0](https://github.com/tuupola/librid/compare/0.4.0...0.5.0) - 2026-08-24

This release is mostly about JSON output correctness. Invalid and missing values
are either rendered as `null` or `0`. The latitude and longitude values are
rendered with seven decimals and all floats with two decimals. Any binary data
is rendered as a hex string.

### Added

- Reduce flash usage by adding `RID_DISABLE_JSON` compile time flag and hex and uuid json helpers. ([#72](https://github.com/tuupola/librid/commit/e422c7e), [#73](https://github.com/tuupola/librid/commit/ed59935))

### Changed

- Invalid and missing values are now rendered as `null` in JSON output ([#44](https://github.com/tuupola/librid/commit/2e4a834), [#49](https://github.com/tuupola/librid/commit/bed97d5), [#50](https://github.com/tuupola/librid/commit/3304c51), [#52](https://github.com/tuupola/librid/commit/215f57e), [#55](https://github.com/tuupola/librid/commit/e44910c), [#58](https://github.com/tuupola/librid/commit/c998d07), [#62](https://github.com/tuupola/librid/commit/973f8a3), [#63](https://github.com/tuupola/librid/commit/b3630ac))
- Value of `RID_VERTICAL_SPEED_INVALID` sentinel is now `FLT_MAX`. ([#45](https://github.com/tuupola/librid/commit/a7b23aa))
- All getters now return `RID_XXX_INVALID` sentinel for missing and invalid values. ([#46](https://github.com/tuupola/librid/commit/99b79c4), [#47](https://github.com/tuupola/librid/commit/c6b7765), [#48](https://github.com/tuupola/librid/commit/9456b0a), [#54](https://github.com/tuupola/librid/commit/f7d48f6))
- Location timestamp is now initialised as `RID_TIMESTAMP_INVALID`. ([#51](https://github.com/tuupola/librid/commit/5773340))
- Latitude and longitude precision in JSON output is now seven decimals instead of six. ([#53](https://github.com/tuupola/librid/commit/ddf5545))
- All setters now accept `RID_XXX_INVALID` sentinel as input for missing and invalid values. ([#56](https://github.com/tuupola/librid/commit/a94b8aa), [#61](https://github.com/tuupola/librid/commit/4e6b7e6))
- All floats are now rendered with two decimals in JSON output. ([#57](https://github.com/tuupola/librid/commit/168e4e9))
- All `rid_*_to_json()` functions now take an optional `needed_size` parameter which receives the required buffer size. The function return value is now only an error code. ([#67](https://github.com/tuupola/librid/commit/21591d9), [#68](https://github.com/tuupola/librid/commit/8bbe610))
- All getter functions now return either `RID_X_INVALID`, `RID_X_UNKNOWN` or `0` when the input message is `NULL`. ([#69](https://github.com/tuupola/librid/commit/896f6bf))
- Binary session id is now rendered as hex in JSON. ([#70](https://github.com/tuupola/librid/commit/0952f44))

### Fixed

- Setting system unixtime before `RID_SYSTEM_TIMESTAMP_EPOCH` reported success but produced garbage timestamp. ([#59](https://github.com/tuupola/librid/commit/2b7732f))

## [0.4.0](https://github.com/tuupola/librid/compare/0.3.0...0.4.0) - 2026-06-17

### Added

- `rid_message_pack_messages_size()` function to get combined size of messages in a Message Pack. ([#25](https://github.com/tuupola/librid/commit/c9c7224), [#36](https://github.com/tuupola/librid/commit/da20dd4))
- `rid_message_pack_get_messages()` function to get pointer to messages in a Message Pack. ([#26](https://github.com/tuupola/librid/commit/d7612e4))
- `rid_message_pack_get_auth()` function to get the Auth message from a Message Pack. ([#28](https://github.com/tuupola/librid/commit/7ff02eb))
- `rid_message_pack_set_auth()` function to set the Auth message in a Message Pack. ([#29](https://github.com/tuupola/librid/commit/616616c))
- `rid_auth_sign()` and `rid_auth_verify()` functions to sign and verify a message. ([#31](https://github.com/tuupola/librid/commit/142efaf))
- `rid_message_pack_sort()` function to sort messages in a Message Pack by type. ([#32](https://github.com/tuupola/librid/commit/95127a3))
- `rid_message_pack_copy_message_at()` function to copy a message from a Message Pack. ([#38](https://github.com/tuupola/librid/commit/b4af9ce))
- `rid_message_pack_find_message_index_by_type()` function to find the index of the first message of a given type. ([#39](https://github.com/tuupola/librid/commit/e680884))
- `rid_message_pack_get_message_type_at()` function to get the message type at a given index. ([#42](https://github.com/tuupola/librid/commit/a4550a2))

### Changed

- `rid_message_pack_add_message()` now also handles Auth messages. ([#27](https://github.com/tuupola/librid/commit/1d2c51c))
- JSON output now includes the assembled Auth message. ([#30](https://github.com/tuupola/librid/commit/81ac214))
- `rid_message_pack_get_size()` renamed to `rid_message_pack_size()`. ([#36](https://github.com/tuupola/librid/commit/da20dd4))
- `rid_message_pack_get_message_count()` renamed to `rid_message_pack_message_count()`. ([#36](https://github.com/tuupola/librid/commit/da20dd4))
- `rid_message_pack_replace_message_at()` renamed to `rid_message_pack_set_message_at()`. ([#37](https://github.com/tuupola/librid/commit/1401f87))

### Fixed

- CMake name collisions when using `FetchContent`. ([#33](https://github.com/tuupola/librid/commit/4b82155))
- JSON output when Message Pack contains only Auth messages. ([#34](https://github.com/tuupola/librid/commit/7390392))

## [0.3.0](https://github.com/tuupola/librid/compare/0.2.0...0.3.0) - 2026-04-20

### Added

- `rid_message_pack_get_size()` function to get Message Pack size in bytes. ([#21](https://github.com/tuupola/librid/commit/06bf138))
- CMake now creates `compile_commands.json` file by default. ([#16](https://github.com/tuupola/librid/commit/3322e4d))
- MAVlink encode/decode roundtrip to examples. ([#15](https://github.com/tuupola/librid/commit/9f0d7f5))
- `RID_ID_TYPE_UTM_ASSIGNED_UUID` ID type is now parsed to human readable format. ([#20](https://github.com/tuupola/librid/commit/5b9005a))

### Removed

- `rid_message_pack_set_message_count()` function from public API. Message count is set automatically. ([#17](https://github.com/tuupola/librid/commit/7b694cc))

### Changed

- `RID_ERROR_INVALID_SERIAL_NUMBER` error is now returned when Basic ID serial number validation fails. ([#19](https://github.com/tuupola/librid/commit/ce37c91))
- `RID_ERROR_INVALID_CAA_REGISTRATION_ID` error is now returned when Basic ID CAA registration validation fails. ([#22](https://github.com/tuupola/librid/commit/2b26214))

## [0.2.0](https://github.com/tuupola/librid/compare/0.1.0...0.2.0) - 2026-03-11

### Added

- `rid_system_get_unixtime()` function to get system timestamp as Unix timestamp. ([#9](https://github.com/tuupola/librid/commit/b5db54c))

### Removed

- `rid_ew_direction_to_string()` function from public API. EW direction flag is internal to the implementation. ([#8](https://github.com/tuupola/librid/commit/34a3701))

## 0.1.0 - 2026-01-27

Initial release.
