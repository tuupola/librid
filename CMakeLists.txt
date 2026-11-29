if(ESP_PLATFORM)
    set(RID_SRCS
        "src/basic_id.c"
        "src/location.c"
        "src/message.c"
        "src/system.c"
        "src/message_pack.c"
        "src/auth.c"
        "src/auth_page.c"
        "src/operator_id.c"
        "src/self_id.c"
        "src/transport.c"
        "src/version.c"
    )
    if(NOT DEFINED RID_ENABLE_JSON)
        set(RID_ENABLE_JSON ON)
    endif()
    if(RID_ENABLE_JSON)
        list(APPEND RID_SRCS "src/json.c")
    endif()
    idf_component_register(
        SRCS ${RID_SRCS}
        INCLUDE_DIRS "include"
    )
    if(RID_ENABLE_JSON)
        target_compile_definitions(${COMPONENT_LIB} PUBLIC RID_ENABLE_JSON)
    endif()
else()
    cmake_minimum_required(VERSION 3.10)
    project(librid LANGUAGES C)

    set(CMAKE_C_STANDARD 11)
    set(CMAKE_C_STANDARD_REQUIRED ON)
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

    if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
        add_custom_target(compile_commands_symlink ALL
            COMMAND ${CMAKE_COMMAND} -E create_symlink
                    ${CMAKE_BINARY_DIR}/compile_commands.json
                    ${CMAKE_SOURCE_DIR}/compile_commands.json
            DEPENDS ${CMAKE_BINARY_DIR}/compile_commands.json
            COMMENT "Creating compile_commands.json symlink"
            WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        )
    endif()

    option(RID_BUILD_EXAMPLES "Build example programs" OFF)
    option(RID_BUILD_TESTS "Build unit tests" OFF)
    option(RID_ENABLE_JSON "Enable JSON serialization" ON)
    option(RID_ENABLE_DRIP "Enable DRIP support via libdrip" OFF)

    set(RID_SRCS
        src/basic_id.c
        src/location.c
        src/message.c
        src/system.c
        src/message_pack.c
        src/auth.c
        src/auth_page.c
        src/operator_id.c
        src/self_id.c
        src/transport.c
        src/version.c
    )
    if(RID_ENABLE_JSON)
        list(APPEND RID_SRCS src/json.c)
    endif()

    add_library(rid ${RID_SRCS})

    target_include_directories(rid PUBLIC include)
    target_compile_options(rid PRIVATE -Wall -Wextra -Wdouble-promotion)
    if(RID_ENABLE_JSON)
        target_compile_definitions(rid PUBLIC RID_ENABLE_JSON)
    endif()

    if(RID_ENABLE_DRIP)
        find_package(libdrip CONFIG QUIET)
        if(NOT libdrip_FOUND)
            set(DRIP_LOCAL_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../libdrip")
            if(EXISTS "${DRIP_LOCAL_DIR}/CMakeLists.txt")
                message(STATUS "Using local libdrip from ${DRIP_LOCAL_DIR}")
                set(CMAKE_SKIP_INSTALL_RULES TRUE)
                add_subdirectory("${DRIP_LOCAL_DIR}" libdrip-build EXCLUDE_FROM_ALL)
                unset(CMAKE_SKIP_INSTALL_RULES)
            else()
                message(FATAL_ERROR "RID_ENABLE_DRIP=ON but libdrip not found")
            endif()
        endif()

        target_link_libraries(rid PRIVATE drip)
        target_link_libraries(rid INTERFACE $<LINK_ONLY:drip>)
        target_compile_definitions(rid PRIVATE RID_ENABLE_DRIP)
    endif()

    find_program(RID_SIZE_COMMAND size)

    if(RID_SIZE_COMMAND)
        if(CMAKE_BUILD_TYPE)
            set(RID_SIZE_BUILD_TYPE "${CMAKE_BUILD_TYPE}")
        else()
            set(RID_SIZE_BUILD_TYPE "unspecified")
        endif()

        add_custom_target(size
            COMMAND ${CMAKE_COMMAND} -E echo "=== Flash ${RID_SIZE_BUILD_TYPE} ==="
            COMMAND ${RID_SIZE_COMMAND} -t $<TARGET_FILE:rid>
            DEPENDS rid
            COMMENT "Report library flash size"
            VERBATIM
        )
    endif()

    include(GNUInstallDirs)

    install(TARGETS rid
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    )

    install(DIRECTORY include/rid DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

    if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
        add_custom_target(uninstall
            COMMAND echo "Removing ${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_INCLUDEDIR}/rid"
            COMMAND rm -rf ${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_INCLUDEDIR}/rid
            COMMAND echo "Removing ${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_LIBDIR}/librid*"
            COMMAND rm -f ${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_LIBDIR}/librid*
        )
    endif()

    if(RID_BUILD_EXAMPLES)
        add_subdirectory(examples)
    endif()

    if(RID_BUILD_TESTS)
        enable_testing()
        add_subdirectory(tests)
    endif()
endif()
