include_guard(GLOBAL)

# Add +<commit> to -dev builds. The commit is taken from this file's
# parent directory, so the function can be called from another project.
function(rid_add_version_commit target)
    get_filename_component(rid_dir "${CMAKE_CURRENT_FUNCTION_LIST_DIR}" DIRECTORY)

    file(READ "${rid_dir}/include/rid/version.h" version_header)
    if(NOT version_header MATCHES "RID_VERSION_STRING[ \t]+\"[^\"]*-dev\"")
        return()
    endif()

    find_package(Git QUIET)
    if(NOT GIT_EXECUTABLE)
        return()
    endif()

    execute_process(
        COMMAND "${GIT_EXECUTABLE}" rev-parse --short=7 HEAD
        WORKING_DIRECTORY "${rid_dir}"
        RESULT_VARIABLE git_result
        OUTPUT_VARIABLE git_commit
        ERROR_QUIET
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    if(NOT git_result EQUAL 0 OR git_commit STREQUAL "")
        return()
    endif()

    target_compile_definitions(${target} PRIVATE "RID_VERSION_COMMIT=\"${git_commit}\"")
endfunction()
