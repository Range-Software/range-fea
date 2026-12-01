cmake_minimum_required(VERSION 3.25)

# Minimum macOS version - macOS 26 (Tahoe) is the last release running on Intel
# processors. Set before project() so every library and the application are
# built for the same version; an explicit -DCMAKE_OSX_DEPLOYMENT_TARGET wins.
if(NOT CMAKE_OSX_DEPLOYMENT_TARGET)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "26.0" CACHE STRING "Minimum macOS version" FORCE)
endif()

project(RangeFea)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(Config.cmake)

set(DEBUG_EXT "")
set(PROJECT_HUMAN_REL_NAME "${PROJECT_HUMAN_NAME}")
set(PROJECT_SHORT_REL_NAME "${PROJECT_SHORT_NAME}")
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(DEBUG_EXT "_debug")
    add_compile_definitions(DEBUG)
    set(PROJECT_HUMAN_REL_NAME "${PROJECT_HUMAN_REL_NAME} (${CMAKE_BUILD_TYPE})")
    set(PROJECT_SHORT_REL_NAME "${PROJECT_SHORT_REL_NAME} (${CMAKE_BUILD_TYPE})")
endif()

set(BUILD_SHARED_LIBS OFF)

# Open MP configuration -------------------------------------------------------
if(APPLE AND (CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang"))
    # GUI apps (Qt Creator, CLion, ...) do not inherit the shell PATH, so look
    # for brew in the standard Homebrew locations as well.
    find_program(BREW_EXECUTABLE brew
                 HINTS /opt/homebrew/bin /usr/local/bin
                 DOC "Homebrew executable")

    if(NOT OMP_PREFIX AND BREW_EXECUTABLE)
        execute_process(COMMAND "${BREW_EXECUTABLE}" --prefix libomp
                        OUTPUT_VARIABLE OMP_PREFIX
                        OUTPUT_STRIP_TRAILING_WHITESPACE
                        ERROR_QUIET)
    endif()

    if(NOT OMP_PREFIX)
        foreach(_omp_candidate /opt/homebrew/opt/libomp /usr/local/opt/libomp)
            if(EXISTS "${_omp_candidate}/include/omp.h")
                set(OMP_PREFIX "${_omp_candidate}")
                break()
            endif()
        endforeach()
    endif()

    if(NOT OMP_PREFIX)
        message(FATAL_ERROR "libomp not found. Install it with 'brew install libomp' or pass -DOMP_PREFIX=<path>.")
    endif()

    message(STATUS "libomp prefix: ${OMP_PREFIX}")

    # macOS + Clang + possibly Homebrew or MacPorts
    find_path(OpenMP_INCLUDES
        NAMES omp.h
        PATHS "${OMP_PREFIX}/include"
        NO_DEFAULT_PATH
        NO_CMAKE_FIND_ROOT_PATH
        REQUIRED
        DOC "Path to OpenMP headers"
    )
    find_library(OpenMP_LIBRARY
        NAMES omp
        PATHS "${OMP_PREFIX}/lib"
        NO_DEFAULT_PATH
        NO_CMAKE_FIND_ROOT_PATH
        REQUIRED
        DOC "Path to OpenMP library"
    )

    if(OpenMP_INCLUDES AND OpenMP_LIBRARY)
        message(STATUS "Found OpenMP headers at: ${OpenMP_INCLUDES}")
        message(STATUS "Found OpenMP library at: ${OpenMP_LIBRARY}")

        set(OpenMP_C_FLAGS "-Xpreprocessor -fopenmp -I${OpenMP_INCLUDES}")
        set(OpenMP_CXX_FLAGS "-Xpreprocessor -fopenmp -I${OpenMP_INCLUDES}")
        set(OpenMP_C_LIB_NAMES "omp")
        set(OpenMP_CXX_LIB_NAMES "omp")
        set(OpenMP_omp_LIBRARY ${OpenMP_LIBRARY})
    else()
        message(WARNING "OpenMP not found. Please install libomp (e.g., brew install libomp).")
        if(NOT OpenMP_INCLUDES)
            message(WARNING "OpenMP header not found.")
        endif()
        if(NOT OpenMP_LIBRARY)
            message(WARNING "OpenMP library not found.")
        endif()
    endif()
endif()
# Open MP configuration - End  ------------------------------------------------

find_package(OpenGL REQUIRED)
if(MSVC)
    set(OpenMP_RUNTIME_MSVC llvm)
endif()
find_package(OpenMP REQUIRED)
find_package(Qt6 6.12 REQUIRED COMPONENTS Core Concurrent Gui GuiPrivate HttpServer Network Widgets OpenGL OpenGLWidgets Multimedia PrintSupport LinguistTools)
qt_standard_project_setup()

# Unit tests (opt-in). Configure with -DRANGE_BUILD_TESTS=ON and run `ctest`.
option(RANGE_BUILD_TESTS "Build unit tests" OFF)
if(RANGE_BUILD_TESTS)
    enable_testing()
endif()

# Store builds (opt-in). Configure with -DRANGE_STORE_BUILD=ON to produce a
# submission ready artifact: a sandboxed, App Store signed .pkg on macOS and an
# MSIX package on Windows. Both stores forbid an application from installing
# software updates itself, so STORE_BUILD also removes the built-in updater.
option(RANGE_STORE_BUILD "Build for Apple App Store / Microsoft Store submission" OFF)

# Both stores reject an upload whose build version they have already seen, which
# a resubmission of the same release after a rejection would be. A store build
# therefore takes a build number that grows with every run (the CI run number);
# 0 means none and leaves the versions derived from PROJECT_VERSION alone.
set(RANGE_BUILD_NUMBER "0" CACHE STRING
    "Store build number, increasing with every store upload; 0 for none")
if(NOT RANGE_BUILD_NUMBER MATCHES "^[0-9]+$" OR RANGE_BUILD_NUMBER GREATER 65535)
    message(FATAL_ERROR "RANGE_BUILD_NUMBER must be an integer between 0 and 65535, got '${RANGE_BUILD_NUMBER}'")
endif()

# --- Apple App Store ---------------------------------------------------------
set(MACOS_TEAM_ID "" CACHE STRING
    "Apple Developer Team ID; must match the team of the provisioning profile")
set(MACOS_BUNDLE_IDENTIFIER "com.range-software.fea" CACHE STRING
    "CFBundleIdentifier; must match the application record in App Store Connect")
set(MACOS_APP_CATEGORY "public.app-category.productivity" CACHE STRING
    "LSApplicationCategoryType of the application bundle")
set(MACOS_APP_STORE_APP_CERT "" CACHE STRING
    "Signing identity for the bundle, '3rd Party Mac Developer Application: ...'")
set(MACOS_APP_STORE_INSTALLER_CERT "" CACHE STRING
    "Signing identity for the package, '3rd Party Mac Developer Installer: ...'")
set(MACOS_PROVISION_PROFILE "" CACHE FILEPATH
    "Mac App Store provisioning profile embedded into the bundle")

# --- Microsoft Store ---------------------------------------------------------
set(MSIX_IDENTITY_NAME "RangeSoftware.RangeFEA" CACHE STRING
    "MSIX Identity/Name; must match the name reserved in Partner Center")
set(MSIX_PUBLISHER "CN=Range Software" CACHE STRING
    "MSIX Identity/Publisher; must match the publisher ID shown in Partner Center")
set(MSIX_PUBLISHER_DISPLAY_NAME "${PROJECT_FAMILY_NAME}" CACHE STRING
    "Publisher name shown in the Microsoft Store")
set(MSIX_APPLICATION_ID "RangeFEA" CACHE STRING
    "MSIX Application/Id; letters and digits only")

# Project metadata goes to a generated UTF-8 header instead of -D flags. Non-ASCII
# text on the compiler command line (the author name) is re-encoded through the
# console code page by some Windows generators (MinGW Makefiles), which garbles it.
file(CONFIGURE
    OUTPUT "${CMAKE_BINARY_DIR}/generated/range_vendor.h"
    CONTENT [[
#ifndef RANGE_VENDOR_H
#define RANGE_VENDOR_H

#define VERSION "@PROJECT_VERSION@"
#define YEAR @PROJECT_YEAR@
#define PACKAGENAME "@PROJECT_PACKAGE_NAME@"
#define NAME "@PROJECT_HUMAN_REL_NAME@"
#define SHORTNAME "@PROJECT_SHORT_NAME@"
#define FAMILYNAME "@PROJECT_FAMILY_NAME@"
#define TITLE "@PROJECT_TITLE@"
#define DESCRIPTION "@PROJECT_DESCRIPTION@"
#define AUTHOR "@PROJECT_AUTHOR@"
#define EMAIL "@PROJECT_EMAIL@"
#define WWW "@PROJECT_WWW@"
#define WWWDOMAIN "@PROJECT_WWW_DOMAIN@"

#endif // RANGE_VENDOR_H
]]
    @ONLY
)

add_library(common_defines INTERFACE)
target_include_directories(common_defines INTERFACE "${CMAKE_BINARY_DIR}/generated")
if(MSVC)
    # Read sources and the generated header as UTF-8 regardless of the system code page.
    target_compile_options(common_defines INTERFACE /utf-8)
endif()

if(RANGE_STORE_BUILD)
    target_compile_definitions(common_defines INTERFACE STORE_BUILD)
endif()

function(set_debug_suffix_if_needed target_name)
    if(CMAKE_CONFIGURATION_TYPES)  # Multi-config (e.g. Visual Studio, Xcode)
        set_target_properties(${target_name} PROPERTIES
            OUTPUT_NAME_DEBUG "${target_name}${DEBUG_EXT}"
            OUTPUT_NAME_RELEASE "${target_name}"
        )
    elseif(CMAKE_BUILD_TYPE STREQUAL "Debug")  # Single-config (e.g. Make, Ninja)
        set_target_properties(${target_name} PROPERTIES
            OUTPUT_NAME "${target_name}${DEBUG_EXT}"
        )
    else()
        set_target_properties(${target_name} PROPERTIES
            OUTPUT_NAME "${target_name}"
        )
    endif()
endfunction()

set(all_targets range-base-lib range-cloud-lib range-ai-lib range-gui-lib range-element-lib range-model-lib range-solver-lib fea-solver fea)

foreach(tgt IN LISTS all_targets)
    add_subdirectory(${tgt})
    set_debug_suffix_if_needed(${tgt})
    if(EXISTS "${CMAKE_SOURCE_DIR}/${tgt}/doc/RELEASE_NOTES.md")
        # On macOS a bundle's output directory is Contents/MacOS, where only
        # binaries may live (macdeployqt and codesign reject anything else);
        # its release notes go to Contents/Resources/doc during deployment.
        get_target_property(_tgt_is_bundle ${tgt} MACOSX_BUNDLE)
        if(NOT (APPLE AND _tgt_is_bundle))
            # The copy carries the target name, because several targets can share
            # one output directory (fea and fea-solver both land in the build root)
            # and a plain RELEASE_NOTES.md would be overwritten by the last one.
            add_custom_target(copy-release-notes-${tgt} ALL
                COMMAND ${CMAKE_COMMAND} -E copy
                        "${CMAKE_SOURCE_DIR}/${tgt}/doc/RELEASE_NOTES.md"
                        "$<TARGET_FILE_DIR:${tgt}>/RELEASE_NOTES_${tgt}.md"
                DEPENDS ${tgt}
                COMMENT "Copying RELEASE_NOTES.md for ${tgt}"
                VERBATIM
            )
        endif()
        if(NOT APPLE)
            install(FILES "${CMAKE_SOURCE_DIR}/${tgt}/doc/RELEASE_NOTES.md"
                    DESTINATION doc
                    RENAME "RELEASE_NOTES_${tgt}.md"
                    COMPONENT Application)
        endif()
        list(APPEND _release_notes_targets ${tgt})
    endif()
endforeach()

# Generate RELEASE_NOTES.json (all platforms)
# Chapters are listed in reverse all_targets order, so the top level
# applications come first and the foundational libraries last.
if(_release_notes_targets)
    set(_rn_json_targets ${_release_notes_targets})
    list(REVERSE _rn_json_targets)
    set(_rn_json_chapters "")
    foreach(_rn_tgt IN LISTS _rn_json_targets)
        if(_rn_json_chapters)
            string(APPEND _rn_json_chapters ",\n")
        endif()
        string(APPEND _rn_json_chapters
            "        {\n            \"title\": \"${_rn_tgt}\",\n            \"file\": \"RELEASE_NOTES_${_rn_tgt}.md\"\n        }")
    endforeach()
    set(_rn_json_path "${CMAKE_BINARY_DIR}/RELEASE_NOTES.json")
    file(WRITE "${_rn_json_path}"
        "{\n    \"chapters\": [\n${_rn_json_chapters}\n    ]\n}\n")
endif()

# Define OpenSSL ROOT directory -----------------------------------------------

set(OPENSSL_ROOT "" CACHE PATH "OpenSSL prefix")

if(OPENSSL_ROOT STREQUAL "" AND DEFINED ENV{OPENSSL_ROOT})
  set(OPENSSL_ROOT "$ENV{OPENSSL_ROOT}" CACHE PATH "OpenSSL prefix" FORCE)
endif()

# Resolve symlinks so install_name_tool -change matches the actual embedded paths
if(OPENSSL_ROOT AND APPLE)
  file(REAL_PATH "${OPENSSL_ROOT}" OPENSSL_ROOT_REAL)
else()
  set(OPENSSL_ROOT_REAL "${OPENSSL_ROOT}")
endif()

# Deploy Qt -------------------------------------------------------------------

get_target_property(_qmake_executable Qt6::qmake IMPORTED_LOCATION)
get_filename_component(_qt_bin_dir "${_qmake_executable}" DIRECTORY)

set(_qt_deploy_dir "$<TARGET_FILE_DIR:${PROJECT_TARGET_NAME}>/qtlib")

if(WIN32)
    find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${_qt_bin_dir}")
    set(DEPLOY_COMMAND
        ${WINDEPLOYQT_EXECUTABLE}
        $<TARGET_FILE:${PROJECT_TARGET_NAME}>
        --dir ${_qt_deploy_dir}
        --force-openssl
        # Rendering is OpenGL - the Direct3D 12 shader compiler is not needed.
        --no-system-dxc-compiler
    )

    add_custom_target(deploy-qt ALL
        COMMAND ${DEPLOY_COMMAND}
        DEPENDS fea
        COMMENT "Deploying Windows Qt libraries"
        VERBATIM
    )
elseif(APPLE)
    # Put fea-solver into FEA.app/Contents/MacOS on macOS ---------------------
    # This copies the already-built fea-solver next to the main executable inside the bundle
    add_custom_target(embed-fea-solver ALL
        COMMAND ${CMAKE_COMMAND} -E copy
                $<TARGET_FILE:fea-solver>
                $<TARGET_FILE_DIR:fea>
        DEPENDS fea fea-solver
        COMMENT "Embedding fea-solver into FEA.app/Contents/MacOS"
        VERBATIM
    )

    # Create custom .DS_Store on MacOS ----------------------------------------
    set(APP_DIR_OLD "$<TARGET_BUNDLE_DIR:${PROJECT_TARGET_NAME}>")
    set(APP_DIR_TMP "${CMAKE_BINARY_DIR}/${PROJECT_TARGET_NAME}/${PROJECT_SHORT_REL_NAME}_tmp.app")
    set(APP_DIR_NEW "${CMAKE_BINARY_DIR}/${PROJECT_TARGET_NAME}/${PROJECT_SHORT_REL_NAME}.app")
    set(DSSTORE_FILE "${CMAKE_BINARY_DIR}/${PROJECT_TARGET_NAME}.dsstore")

    add_custom_target(app-rename ALL
        COMMAND ${CMAKE_COMMAND} -E rm -rf ${APP_DIR_TMP}
        COMMAND ${CMAKE_COMMAND} -E rename ${APP_DIR_OLD} ${APP_DIR_TMP}
        COMMAND ${CMAKE_COMMAND} -E rm -rf ${APP_DIR_NEW}
        COMMAND ${CMAKE_COMMAND} -E rename ${APP_DIR_TMP} ${APP_DIR_NEW}
        DEPENDS embed-fea-solver
        COMMENT "Renaming ${APP_DIR_OLD} bundle to ${APP_DIR_NEW}"
        VERBATIM
    )

    find_program(MACDEPLOYQT_EXECUTABLE macdeployqt HINTS "${_qt_bin_dir}")
    set(DEPLOY_COMMAND
        ${MACDEPLOYQT_EXECUTABLE}
        ${APP_DIR_NEW}
        -executable=${APP_DIR_NEW}/Contents/MacOS/fea-solver
    )

    add_custom_target(deploy-qt ALL
        COMMAND ${DEPLOY_COMMAND}
        DEPENDS app-rename
        COMMENT "Deploying MacOS Qt libraries"
        VERBATIM
    )

    add_custom_target(deploy-data ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/${PROJECT_TARGET_NAME}/help ${APP_DIR_NEW}/Contents/Resources/help
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/${PROJECT_TARGET_NAME}/data ${APP_DIR_NEW}/Contents/Resources/data
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/${PROJECT_TARGET_NAME}/etc ${APP_DIR_NEW}/Contents/Resources/etc
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/${PROJECT_TARGET_NAME}/materials ${APP_DIR_NEW}/Contents/Resources/materials
        COMMAND ${CMAKE_COMMAND} -E make_directory ${APP_DIR_NEW}/Contents/Resources/doc
        COMMAND ${CMAKE_COMMAND} -E copy           ${CMAKE_BINARY_DIR}/LICENSE.txt ${APP_DIR_NEW}/Contents/Resources/doc/LICENSE.txt
        COMMAND ${CMAKE_COMMAND} -E copy           ${CMAKE_BINARY_DIR}/PRIVACY_POLICY.txt ${APP_DIR_NEW}/Contents/Resources/doc/PRIVACY_POLICY.txt
        DEPENDS deploy-qt
        COMMENT "Deploying application data"
        VERBATIM
    )

    add_custom_target(gen-dsstore ALL
        COMMAND "${CMAKE_SOURCE_DIR}/range-build-tools/create_dsstore.sh"
                --app-bundle=${APP_DIR_NEW}
                --background=${CMAKE_SOURCE_DIR}/${PROJECT_TARGET_NAME}/pixmaps/range-dmg_background.png
                --icon=${CMAKE_SOURCE_DIR}/${PROJECT_TARGET_NAME}/pixmaps/${PROJECT_PACKAGE_NAME}.icns
                --ds-store=${DSSTORE_FILE}
        DEPENDS deploy-data
        COMMENT "Generating custom .DS_Store for Drag-and-Drop DMG"
        VERBATIM
    )

    # Copy submodule release notes and RELEASE_NOTES.json into app bundle
    if(_release_notes_targets)
        set(_rn_cmds)
        foreach(_rn_tgt IN LISTS _release_notes_targets)
            list(APPEND _rn_cmds
                COMMAND ${CMAKE_COMMAND} -E copy
                        "${CMAKE_SOURCE_DIR}/${_rn_tgt}/doc/RELEASE_NOTES.md"
                        "${APP_DIR_NEW}/Contents/Resources/doc/RELEASE_NOTES_${_rn_tgt}.md"
            )
        endforeach()
        list(APPEND _rn_cmds
            COMMAND ${CMAKE_COMMAND} -E copy
                    "${_rn_json_path}"
                    "${APP_DIR_NEW}/Contents/Resources/doc/RELEASE_NOTES.json"
        )
        add_custom_target(deploy-submodule-release-notes ALL
            ${_rn_cmds}
            DEPENDS deploy-data
            COMMENT "Copying submodule release notes into bundle"
            VERBATIM
        )
        add_dependencies(gen-dsstore deploy-submodule-release-notes)
    endif()

    # Put openssl tool into Contents/MacOS on macOS ---------------------------
    if (OPENSSL_ROOT)
        # The openssl tool is not needed when keys and CSRs are generated with Security framework,
        # the libraries are still used by the Qt TLS backend
        set(_openssl_tool_cmds "")
        if (NOT RANGE_NATIVE_KEY_TOOL)
            set(_openssl_tool_cmds
                COMMAND ${CMAKE_COMMAND} -E copy ${OPENSSL_ROOT}/bin/openssl ${APP_DIR_NEW}/Contents/MacOS/
                # Fix openssl binary references and add rpath
                COMMAND install_name_tool -change ${OPENSSL_ROOT_REAL}/lib/libssl.3.dylib @rpath/libssl.3.dylib ${APP_DIR_NEW}/Contents/MacOS/openssl
                COMMAND install_name_tool -change ${OPENSSL_ROOT_REAL}/lib/libcrypto.3.dylib @rpath/libcrypto.3.dylib ${APP_DIR_NEW}/Contents/MacOS/openssl
                COMMAND install_name_tool -add_rpath @executable_path/../Frameworks ${APP_DIR_NEW}/Contents/MacOS/openssl
            )
        endif()

        # This copies the already-built openssl libraries (and tool) into the bundle
        add_custom_target(embed-openssl-tool ALL
            COMMAND ${CMAKE_COMMAND} -E copy ${OPENSSL_ROOT}/lib/libcrypto.3.dylib ${APP_DIR_NEW}/Contents/Frameworks/
            COMMAND ${CMAKE_COMMAND} -E copy ${OPENSSL_ROOT}/lib/libssl.3.dylib ${APP_DIR_NEW}/Contents/Frameworks/
            # Fix dylib identities
            COMMAND install_name_tool -id @rpath/libcrypto.3.dylib ${APP_DIR_NEW}/Contents/Frameworks/libcrypto.3.dylib
            COMMAND install_name_tool -id @rpath/libssl.3.dylib ${APP_DIR_NEW}/Contents/Frameworks/libssl.3.dylib
            # Fix libssl -> libcrypto reference (use REAL path to match what's embedded in the binary)
            COMMAND install_name_tool -change ${OPENSSL_ROOT_REAL}/lib/libcrypto.3.dylib @rpath/libcrypto.3.dylib ${APP_DIR_NEW}/Contents/Frameworks/libssl.3.dylib
            ${_openssl_tool_cmds}
            DEPENDS deploy-qt
            COMMENT "Embedding openssl-tool"
            VERBATIM
        )

        add_dependencies(gen-dsstore embed-openssl-tool)
    endif()

    # Explicit sign with Hardened Runtime -------------------------------------
    # A store build is signed by the 'mac-app-store' target with the App Store
    # identity instead; signing the same bundle twice would leave whichever of
    # the two ran last, which is not something to leave to build order.
    if(DEFINED CODESIGN_ID AND RANGE_STORE_BUILD)
        message(WARNING "CODESIGN_ID is ignored because RANGE_STORE_BUILD is ON; the bundle is signed for the Apple App Store")
    endif()
    if(DEFINED CODESIGN_ID AND NOT RANGE_STORE_BUILD)
        add_custom_target(codesign ALL
            COMMAND /bin/echo "Signing with: ${CODESIGN_ID}"
            COMMAND /bin/chmod -R u+w "${APP_DIR_NEW}"
            # Files copied from Finder or taken as screenshots carry extended
            # attributes (e.g. com.apple.FinderInfo) that codesign rejects as
            # "detritus"; strip them from the whole bundle before signing.
            COMMAND /usr/bin/xattr -cr "${APP_DIR_NEW}"
            COMMAND /usr/bin/codesign -vvv --deep --strict --force --options runtime --timestamp --sign "${CODESIGN_ID}" "${APP_DIR_NEW}"
            DEPENDS gen-dsstore
            COMMENT "Codesign"
            VERBATIM
        )
    endif()
else()
    get_filename_component(_qt_dir "${_qt_bin_dir}" DIRECTORY)
    set(DEPLOY_COMMAND
        ${CMAKE_SOURCE_DIR}/range-build-tools/linux_deploy_qt.sh
        --executable=$<TARGET_FILE:${PROJECT_TARGET_NAME}>
        --install-to=${_qt_deploy_dir}
        --only-qt
        --qt-path=${_qt_dir}
    )

    add_custom_target(deploy-qt ALL
        COMMAND ${DEPLOY_COMMAND}
        DEPENDS fea
        COMMENT "Deploying Linux Qt libraries"
        VERBATIM
    )
endif()

# Install ---------------------------------------------------------------------

if(WIN32)
    install(TARGETS fea DESTINATION bin COMPONENT Application)
    install(TARGETS fea-solver DESTINATION bin COMPONENT Application)
    install(DIRECTORY ${PROJECT_TARGET_NAME}/help/ DESTINATION help COMPONENT Application)
    install(DIRECTORY ${PROJECT_TARGET_NAME}/data/ DESTINATION data COMPONENT Application)
    install(DIRECTORY ${PROJECT_TARGET_NAME}/etc/ DESTINATION etc COMPONENT Application)
    install(DIRECTORY ${PROJECT_TARGET_NAME}/materials/ DESTINATION materials COMPONENT Application)
    install(DIRECTORY ${_qt_deploy_dir}/ DESTINATION bin COMPONENT Application)
    install(FILES ${CMAKE_BINARY_DIR}/LICENSE.txt DESTINATION doc COMPONENT Application)
    install(FILES ${CMAKE_BINARY_DIR}/PRIVACY_POLICY.txt DESTINATION doc COMPONENT Application)
    if(_rn_json_path)
        install(FILES ${_rn_json_path} DESTINATION doc COMPONENT Application)
    endif()
    if(OPENSSL_ROOT)
        set(_openssl_exe "${OPENSSL_ROOT}/bin/openssl.exe")
        set(_openssl_crypto "${OPENSSL_ROOT}/bin/libcrypto-3-x64.dll")
        set(_openssl_ssl "${OPENSSL_ROOT}/bin/libssl-3-x64.dll")
        if(EXISTS "${_openssl_exe}" AND EXISTS "${_openssl_crypto}" AND EXISTS "${_openssl_ssl}")
            install(FILES "${_openssl_exe}" DESTINATION bin COMPONENT Application)
            install(FILES "${_openssl_crypto}" DESTINATION bin COMPONENT Application)
            install(FILES "${_openssl_ssl}" DESTINATION bin COMPONENT Application)
        else()
            message(WARNING "OPENSSL_ROOT is set to '${OPENSSL_ROOT}', but required OpenSSL runtime files were not found. Skipping bundling OpenSSL into the installer.")
        endif()
    endif()

    # MSVC LLVM OpenMP runtime (OpenMP_RUNTIME_MSVC llvm). Neither windeployqt
    # nor vc_redist provides it, so without it fea.exe fails to start.
    if(MSVC)
        if(CMAKE_SYSTEM_PROCESSOR MATCHES "ARM64|aarch64")
            set(_omp_arch arm64)
            set(_omp_dll libomp140.aarch64.dll)
        else()
            set(_omp_arch x64)
            set(_omp_dll libomp140.x86_64.dll)
        endif()
        get_filename_component(_msvc_bin_dir "${CMAKE_CXX_COMPILER}" DIRECTORY)
        # Visual Studio ships the release DLL only under debug_nonredist. Outside
        # a developer prompt VCToolsRedistDir is not set, so fall back to the
        # Redist folders next to the compiler (VC/Tools/MSVC/<ver>/bin/Host*/<arch>).
        set(_omp_redist_roots)
        if(DEFINED ENV{VCToolsRedistDir})
            file(TO_CMAKE_PATH "$ENV{VCToolsRedistDir}" _vc_tools_redist_dir)
            list(APPEND _omp_redist_roots "${_vc_tools_redist_dir}")
        endif()
        get_filename_component(_msvc_vc_dir "${_msvc_bin_dir}/../../../../../.." ABSOLUTE)
        file(GLOB _msvc_redist_version_dirs LIST_DIRECTORIES true "${_msvc_vc_dir}/Redist/MSVC/14.*")
        list(SORT _msvc_redist_version_dirs COMPARE NATURAL ORDER DESCENDING)
        list(APPEND _omp_redist_roots ${_msvc_redist_version_dirs})
        set(_omp_redist_dirs)
        foreach(_root IN LISTS _omp_redist_roots)
            file(GLOB _dirs LIST_DIRECTORIES true
                "${_root}/${_omp_arch}/Microsoft.VC*.OpenMP.LLVM"
                "${_root}/debug_nonredist/${_omp_arch}/Microsoft.VC*.OpenMP.LLVM")
            list(APPEND _omp_redist_dirs ${_dirs})
        endforeach()
        find_file(MSVC_OPENMP_LLVM_DLL ${_omp_dll}
            HINTS ${_omp_redist_dirs} "${_msvc_bin_dir}"
            NO_DEFAULT_PATH
            DOC "MSVC LLVM OpenMP runtime bundled with the application"
        )
        if(MSVC_OPENMP_LLVM_DLL)
            install(FILES "${MSVC_OPENMP_LLVM_DLL}" DESTINATION bin COMPONENT Application)
        else()
            message(FATAL_ERROR "MSVC OpenMP runtime ${_omp_dll} not found; the installed application would not start")
        endif()
    endif()

    # MinGW runtime DLLs
    if(MINGW)
        get_filename_component(_mingw_bin_dir "${CMAKE_CXX_COMPILER}" DIRECTORY)
        foreach(_dll IN ITEMS
                libgomp-1.dll
                libgcc_s_seh-1.dll
                libstdc++-6.dll
                libwinpthread-1.dll)
            if(EXISTS "${_mingw_bin_dir}/${_dll}")
                install(FILES "${_mingw_bin_dir}/${_dll}" DESTINATION bin COMPONENT Application)
            else()
                message(WARNING "MinGW runtime DLL not found, skipping: ${_mingw_bin_dir}/${_dll}")
            endif()
        endforeach()
    endif()
elseif(APPLE)
    install(DIRECTORY ${CMAKE_BINARY_DIR}/${PROJECT_TARGET_NAME}/${PROJECT_SHORT_REL_NAME}.app DESTINATION . USE_SOURCE_PERMISSIONS COMPONENT Application)
else()
    set(CMAKE_INSTALL_PREFIX "/opt/${PROJECT_FAMILY_NAME}/${PROJECT_SHORT_REL_NAME}" CACHE PATH "Install path prefix" FORCE)
    set(CPACK_SET_DESTDIR ON)
    set(CPACK_PACKAGING_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

    install(TARGETS fea DESTINATION bin COMPONENT Application)
    install(TARGETS fea-solver DESTINATION bin COMPONENT Application)
    install(DIRECTORY ${PROJECT_TARGET_NAME}/help/ DESTINATION help COMPONENT Application)
    install(DIRECTORY ${PROJECT_TARGET_NAME}/data/ DESTINATION data COMPONENT Application)
    install(DIRECTORY ${PROJECT_TARGET_NAME}/etc/ DESTINATION etc COMPONENT Application)
    install(DIRECTORY ${PROJECT_TARGET_NAME}/materials/ DESTINATION materials COMPONENT Application)
    install(DIRECTORY ${_qt_deploy_dir}/ DESTINATION . COMPONENT Application)
    install(FILES ${CMAKE_BINARY_DIR}/LICENSE.txt DESTINATION doc COMPONENT Application)
    install(FILES ${CMAKE_BINARY_DIR}/PRIVACY_POLICY.txt DESTINATION doc COMPONENT Application)
    install(FILES ${PROJECT_TARGET_NAME}/pixmaps/${PROJECT_PACKAGE_NAME}.svg DESTINATION pixmaps COMPONENT Application)
    if(_rn_json_path)
        install(FILES ${_rn_json_path} DESTINATION doc COMPONENT Application)
    endif()

    # ---- DEB/RPM
    set(DESKTOP_ABS "${CMAKE_BINARY_DIR}/desktop/${PROJECT_PACKAGE_NAME}.desktop")
    set(EXEC_PATH "${CMAKE_INSTALL_PREFIX}/bin/${PROJECT_TARGET_NAME}${DEBUG_EXT}")

    configure_file(
        ${CMAKE_SOURCE_DIR}/range-build-tools/packaging/app.desktop.in
        ${DESKTOP_ABS}
        @ONLY
    )

    install(FILES ${DESKTOP_ABS} DESTINATION desktop COMPONENT Application)
endif()

# CPack -----------------------------------------------------------------------

set(CPACK_COMPONENTS_ALL
    Application
)

set(CPACK_PACKAGE_NAME "${PROJECT_PACKAGE_NAME}${DEBUG_EXT}")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_RELEASE "1")
set(CPACK_PACKAGE_CONTACT "${PROJECT_EMAIL}")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "${PROJECT_DESCRIPTION}")
set(CPACK_PACKAGE_HOMEPAGE_URL "${PROJECT_WWW}")
set(_qt_kernel "${CMAKE_SYSTEM_NAME}")
string(TOLOWER "${_qt_kernel}" _qt_kernel)
if(_qt_kernel STREQUAL "windows")
  set(_qt_kernel "winnt")
endif()
set(CPACK_SYSTEM_NAME "${_qt_kernel}")
set(_qt_processor "${CMAKE_SYSTEM_PROCESSOR}")
string(TOLOWER "${_qt_processor}" _qt_processor)
if(_qt_processor STREQUAL "AMD64")
  set(_qt_processor "x86_64")
endif()
if(_qt_processor STREQUAL "aarch64")
  set(_qt_processor "arm64")
endif()
set(CPACK_PACKAGE_FILE_NAME "${CPACK_PACKAGE_NAME}-${CPACK_PACKAGE_VERSION}-${CPACK_SYSTEM_NAME}-${_qt_processor}")

if(APPLE)
    set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_BINARY_DIR}/LICENSE.rtf")
else()
    set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_BINARY_DIR}/LICENSE.txt")
endif()
set(CPACK_RESOURCE_FILE_README "${CMAKE_SOURCE_DIR}/../README.md")

if(WIN32)
    set(CPACK_GENERATOR "ZIP")
elseif(APPLE)
    set(CPACK_GENERATOR "DragNDrop")
else()
    set(CPACK_GENERATOR "STGZ;DEB;RPM")
    #set(CPACK_GENERATOR "IFW;ZIP;TGZ;STGZ;DEB;RPM")
endif()

# DEB
set(CPACK_DEBIAN_PACKAGE_SECTION "utils")
set(CPACK_DEBIAN_PACKAGE_DEPENDS "openssl, ca-certificates, libbrotli1, libdbus-1-3, libegl-mesa0, libegl1, libexpat1, libffi8, libfontconfig1, libfreetype6, libglib2.0-0, libglx0, libglx-mesa0, libgl1, libgl1-mesa-dri, libopengl0, libpcre2-8-0, libuuid1, libx11-6, libx11-xcb1, libxcb-cursor0, libxcb-icccm4, libxcb-image0, libxcb-keysyms1, libxcb-randr0, libxcb-render-util0, libxcb-render0, libxcb-shape0, libxcb-shm0, libxcb-sync1, libxcb-xfixes0, libxcb-xinerama0, libxcb-xkb1, libxcb1, libxi6, libxkbcommon-x11-0, libxkbcommon0, libxrender1, zlib1g, libgomp1, libpulse0, libva2, libva-drm2")
#set(CPACK_DEBIAN_PACKAGE_DEPENDS "libc6 (>= 2.27)")

# RPM
set(CPACK_RPM_PACKAGE_LICENSE "GPLv3")
set(CPACK_RPM_PACKAGE_GROUP "Applications/Internet")
set(CPACK_RPM_PACKAGE_REQUIRES "openssl, ca-certificates, brotli-libs, dbus-libs, mesa-libEGL, expat, libffi, fontconfig, freetype, glib2, libglvnd-glx, mesa-libGL, mesa-dri-drivers, libglvnd-opengl, pcre2, libuuid, libX11, libX11-xcb, xcb-util-cursor, xcb-util-wm, xcb-util-image, xcb-util-keysyms, xcb-util-renderutil, libxcb, libXi, libxkbcommon-x11, libxkbcommon, libXrender, zlib, libgomp, pulseaudio-libs")
#set(CPACK_RPM_PACKAGE_REQUIRES "glibc >= 2.27")

# Generate scripts from templates (so you can @ONLY-substitute project vars)
configure_file(${CMAKE_SOURCE_DIR}/range-build-tools/packaging/debian/postinst.in
               ${CMAKE_BINARY_DIR}/packaging/debian/postinst
               @ONLY)
configure_file(${CMAKE_SOURCE_DIR}/range-build-tools/packaging/debian/prerm.in
               ${CMAKE_BINARY_DIR}/packaging/debian/prerm
               @ONLY)

# Debian control scripts MUST be executable
file(CHMOD ${CMAKE_BINARY_DIR}/packaging/debian/postinst PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ WORLD_READ)
file(CHMOD ${CMAKE_BINARY_DIR}/packaging/debian/prerm    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ WORLD_READ)

# Tell CPack-DEB to include them
# (generic for whole package)
set(CPACK_DEBIAN_PACKAGE_CONTROL_EXTRA "${CMAKE_BINARY_DIR}/packaging/debian/postinst;${CMAKE_BINARY_DIR}/packaging/debian/prerm")

# If you package by component, use the component-scoped var instead:
# set(CPACK_DEBIAN_APPLICATION_PACKAGE_CONTROL_EXTRA
#     "${CMAKE_BINARY_DIR}/packaging/debian/postinst;${CMAKE_BINARY_DIR}/packaging/debian/prerm")


# RPM scripts (don’t need +x; CPack embeds their contents)
configure_file(${CMAKE_SOURCE_DIR}/range-build-tools/packaging/rpm/post.in
               ${CMAKE_BINARY_DIR}/packaging/rpm/post
               @ONLY)
configure_file(${CMAKE_SOURCE_DIR}/range-build-tools/packaging/rpm/preun.in
               ${CMAKE_BINARY_DIR}/packaging/rpm/preun
               @ONLY)

# Tell CPack-RPM where they are
set(CPACK_RPM_POST_INSTALL_SCRIPT_FILE "${CMAKE_BINARY_DIR}/packaging/rpm/post")
set(CPACK_RPM_PRE_UNINSTALL_SCRIPT_FILE "${CMAKE_BINARY_DIR}/packaging/rpm/preun")

# If packaging by component "Application", use component-scoped variants:
# set(CPACK_RPM_APPLICATION_POST_INSTALL_SCRIPT_FILE  "${CMAKE_BINARY_DIR}/packaging/rpm/post")
# set(CPACK_RPM_APPLICATION_PRE_UNINSTALL_SCRIPT_FILE "${CMAKE_BINARY_DIR}/packaging/rpm/preun")

# DMG
if(APPLE)
    set(DMG_ICON "${CMAKE_SOURCE_DIR}/${PROJECT_TARGET_NAME}/pixmaps/${PROJECT_PACKAGE_NAME}.icns")

    set(CPACK_BUNDLE_ICON "${DMG_ICON}")
    set(CPACK_PACKAGE_ICON "${DMG_ICON}")
    set(CPACK_DMG_VOLUME_NAME "${PROJECT_HUMAN_REL_NAME} Installer")
    set(CPACK_DMG_VOLUME_ICON "${DMG_ICON}")
    set(CPACK_DMG_FORMAT "UDZO")
    set(CPACK_DMG_CREATE_APPLICATIONS_LINK "ON")
    set(CPACK_DMG_DS_STORE "${DSSTORE_FILE}")

    # Sign DMG after creation
    if(DEFINED CODESIGN_ID)
        configure_file(
            ${CMAKE_SOURCE_DIR}/range-build-tools/packaging/macos/sign_dmg.cmake.in
            ${CMAKE_BINARY_DIR}/packaging/macos/sign_dmg.cmake
            @ONLY
        )
        set(CPACK_POST_BUILD_SCRIPTS "${CMAKE_BINARY_DIR}/packaging/macos/sign_dmg.cmake")
    endif()
endif()

# Convert files ---------------------------------------------------------------

file(READ "${CMAKE_SOURCE_DIR}/../LICENSE" LICENSE_TEXT)

configure_file(
    ${CMAKE_SOURCE_DIR}/range-build-tools/LICENSE.txt.in
    ${CMAKE_BINARY_DIR}/LICENSE.txt
    @ONLY
)

configure_file(
    ${CMAKE_SOURCE_DIR}/range-build-tools/PRIVACY_POLICY.txt.in
    ${CMAKE_BINARY_DIR}/PRIVACY_POLICY.txt
    @ONLY
)

if(WIN32)
    file(TO_NATIVE_PATH "${CMAKE_BINARY_DIR}/staging" ISS_STAGING_DIR)
    file(TO_NATIVE_PATH "${CMAKE_BINARY_DIR}" ISS_OUTPUT_DIR)
    file(TO_NATIVE_PATH "${CMAKE_SOURCE_DIR}/${PROJECT_TARGET_NAME}/pixmaps/${PROJECT_PACKAGE_NAME}.ico" ISS_ICON_FILE)
    configure_file(
        ${CMAKE_SOURCE_DIR}/packaging/windows/setup.iss.in
        ${CMAKE_BINARY_DIR}/setup.iss
        @ONLY
    )

    find_program(ISCC_EXECUTABLE
        NAMES iscc ISCC
        PATHS
            "$ENV{ProgramFiles\(x86\)}/Inno Setup 6"
            "$ENV{ProgramFiles}/Inno Setup 6"
        DOC "Inno Setup Compiler (iscc.exe)"
    )

    if(ISCC_EXECUTABLE)
        configure_file(
            ${CMAKE_SOURCE_DIR}/packaging/windows/run_iscc.cmake.in
            ${CMAKE_BINARY_DIR}/run_iscc.cmake
            @ONLY
        )
        set(CPACK_POST_BUILD_SCRIPTS "${CMAKE_BINARY_DIR}/run_iscc.cmake")
        message(STATUS "Inno Setup found: ${ISCC_EXECUTABLE} — installer .exe will be created by the 'package' target")
    else()
        message(STATUS "Inno Setup (iscc.exe) not found; installer .exe will not be created. Install from https://jrsoftware.org/isinfo.php")
    endif()
endif()

# Store packaging -------------------------------------------------------------
# Neither store takes the artifacts the `package` target produces: the Apple App
# Store wants a sandboxed bundle wrapped in a signed .pkg, the Microsoft Store an
# MSIX package. Both are built by their own target, so an ordinary release build
# is left untouched.

if(RANGE_STORE_BUILD AND APPLE)
    set(_mac_store_dir "${CMAKE_BINARY_DIR}/packaging/macos")

    configure_file(
        ${CMAKE_SOURCE_DIR}/range-build-tools/packaging/macos/app.entitlements.in
        ${_mac_store_dir}/app.entitlements
        @ONLY
    )
    configure_file(
        ${CMAKE_SOURCE_DIR}/range-build-tools/packaging/macos/helper.entitlements.in
        ${_mac_store_dir}/helper.entitlements
        COPYONLY
    )

    set(_mac_store_args
        --app-bundle=${APP_DIR_NEW}
        --app-entitlements=${_mac_store_dir}/app.entitlements
        --helper-entitlements=${_mac_store_dir}/helper.entitlements
        --app-cert=${MACOS_APP_STORE_APP_CERT}
    )
    if(MACOS_PROVISION_PROFILE)
        list(APPEND _mac_store_args --provision-profile=${MACOS_PROVISION_PROFILE})
    endif()
    if(MACOS_APP_STORE_INSTALLER_CERT)
        list(APPEND _mac_store_args
            --installer-cert=${MACOS_APP_STORE_INSTALLER_CERT}
            --pkg=${CMAKE_BINARY_DIR}/${CPACK_PACKAGE_FILE_NAME}.pkg
        )
    endif()

    if(MACOS_APP_STORE_APP_CERT AND NOT MACOS_TEAM_ID)
        message(WARNING "RANGE_STORE_BUILD is ON but MACOS_TEAM_ID is empty; the 'mac-app-store' target is not available")
    elseif(MACOS_APP_STORE_APP_CERT)
        # Deliberately not part of ALL: signing needs the store certificates,
        # which a plain developer build does not have.
        add_custom_target(mac-app-store
            # See the 'codesign' target: extended attributes break signing.
            COMMAND /usr/bin/xattr -cr "${APP_DIR_NEW}"
            COMMAND ${CMAKE_SOURCE_DIR}/range-build-tools/mac_app_store.sh ${_mac_store_args}
            DEPENDS gen-dsstore
            COMMENT "Signing the bundle for the Apple App Store"
            VERBATIM
        )
        message(STATUS "Apple App Store packaging enabled — build the 'mac-app-store' target")
    else()
        message(WARNING "RANGE_STORE_BUILD is ON but MACOS_APP_STORE_APP_CERT is empty; the 'mac-app-store' target is not available")
    endif()
endif()

if(RANGE_STORE_BUILD AND WIN32)
    # The Windows SDK installs its tools into versioned folders such as
    # bin/10.0.22621.0/x64, so search those too, newest version first.
    set(_windows_sdk_bin_dirs)
    foreach(_sdk_root "$ENV{ProgramFiles\(x86\)}/Windows Kits/10/bin" "$ENV{ProgramFiles}/Windows Kits/10/bin")
        file(GLOB _sdk_version_dirs LIST_DIRECTORIES true "${_sdk_root}/10.*")
        list(SORT _sdk_version_dirs COMPARE NATURAL ORDER DESCENDING)
        list(APPEND _windows_sdk_bin_dirs ${_sdk_version_dirs} "${_sdk_root}")
    endforeach()

    find_program(MAKEAPPX_EXECUTABLE
        NAMES makeappx
        PATHS
            ${_windows_sdk_bin_dirs}
        PATH_SUFFIXES
            x64 arm64
        DOC "MSIX packaging tool (makeappx.exe) from the Windows SDK"
    )

    # MSIX versions are always four components and the Store reserves the last
    # one, which has to stay zero in an uploaded package. With a build number
    # it takes the place of the patch number, so that every upload is higher
    # than the one before even within one release.
    if(RANGE_BUILD_NUMBER GREATER 0)
        string(REGEX MATCH "^[0-9]+\\.[0-9]+" _msix_major_minor "${PROJECT_VERSION}")
        set(MSIX_PACKAGE_VERSION "${_msix_major_minor}.${RANGE_BUILD_NUMBER}.0")
    else()
        set(MSIX_PACKAGE_VERSION "${PROJECT_VERSION}.0")
    endif()
    set(MSIX_EXECUTABLE_NAME "${PROJECT_TARGET_NAME}${DEBUG_EXT}")
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(ARM64|arm64|aarch64)$")
        set(MSIX_ARCHITECTURE "arm64")
    else()
        set(MSIX_ARCHITECTURE "x64")
    endif()

    set(_msix_staging_dir "${CMAKE_BINARY_DIR}/msix-staging")
    set(_msix_package "${CMAKE_BINARY_DIR}/${CPACK_PACKAGE_FILE_NAME}.msix")

    configure_file(
        ${CMAKE_SOURCE_DIR}/range-build-tools/packaging/windows/AppxManifest.xml.in
        ${CMAKE_BINARY_DIR}/packaging/windows/AppxManifest.xml
        @ONLY
    )

    if(MAKEAPPX_EXECUTABLE)
        add_custom_target(msix
            COMMAND ${CMAKE_COMMAND} -E rm -rf ${_msix_staging_dir}
            COMMAND ${CMAKE_COMMAND} --install ${CMAKE_BINARY_DIR} --prefix ${_msix_staging_dir}
            COMMAND ${CMAKE_COMMAND} -E copy
                    ${CMAKE_BINARY_DIR}/packaging/windows/AppxManifest.xml
                    ${_msix_staging_dir}/AppxManifest.xml
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                    ${CMAKE_SOURCE_DIR}/${PROJECT_TARGET_NAME}/pixmaps/msix
                    ${_msix_staging_dir}/assets
            COMMAND ${MAKEAPPX_EXECUTABLE} pack /o /d ${_msix_staging_dir} /p ${_msix_package}
            DEPENDS deploy-qt
            COMMENT "Packing MSIX for the Microsoft Store"
            VERBATIM
        )
        message(STATUS "Microsoft Store packaging enabled — build the 'msix' target")
    else()
        message(WARNING "RANGE_STORE_BUILD is ON but makeappx.exe was not found; install the Windows SDK. The 'msix' target is not available")
    endif()
endif()

if(APPLE)
    execute_process(
        COMMAND textutil -convert rtf -encoding UTF-8 ${CMAKE_BINARY_DIR}/LICENSE.txt -output ${CMAKE_BINARY_DIR}/LICENSE.rtf
        RESULT_VARIABLE result
    )
    if(NOT result EQUAL 0)
        message(FATAL_ERROR "Failed to generate LICENSE.rtf")
    endif()
endif()

include(InstallRequiredSystemLibraries)
include(CPack)
