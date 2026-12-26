cmake_minimum_required(VERSION 3.21)

project(MyLogger VERSION 1.2.0 LANGUAGES CXX RC)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# CMP0091: выбор runtime MSVC через CMAKE_MSVC_RUNTIME_LIBRARY.
if(POLICY CMP0091)
    cmake_policy(SET CMP0091 NEW)
endif()

# Статический runtime (/MT для Release, /MTd для Debug) — exe не зависит от vcruntime.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

option(MYLOGGER_BUILD_TESTS "Build unit tests" ON)

add_library(MyLoggerCore STATIC
    src/BlockBuffer.cpp
    src/ClipboardMonitor.cpp
    src/KeyConverter.cpp
    src/KeyboardHook.cpp
    src/LogFile.cpp
    src/LogFormatter.cpp
    src/LogOpener.cpp
    src/LogPath.cpp
    src/LogWriter.cpp
    src/MouseHook.cpp
    src/PasswordGuard.cpp
    src/SingleInstance.cpp
    src/Utf8.cpp
    src/WriterCore.cpp
)

target_include_directories(MyLoggerCore PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(MyLoggerCore PUBLIC
    shell32
    ole32
    advapi32
    shlwapi
)

if(MSVC)
    target_compile_options(MyLoggerCore PRIVATE /W4 /utf-8 /EHsc)
endif()

add_executable(MyLogger WIN32
    src/mylogger.cpp
    src/App.cpp
    src/StartupDialog.cpp
    src/TrayIcon.cpp
    resources/app.rc
)

target_include_directories(MyLogger PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/resources
)

target_link_libraries(MyLogger PRIVATE MyLoggerCore comctl32)

target_compile_definitions(MyLogger PRIVATE
    MYLOGGER_VERSION="${PROJECT_VERSION}"
    _WIN32_WINNT=0x0601
    WINVER=0x0601
    UNICODE
    _UNICODE
)

if(MSVC)
    # /WX пока не включаем: текущий код ещё не очищен от предупреждений /W4.
    target_compile_options(MyLogger PRIVATE /W4 /utf-8 /EHsc)
    # Манифест встраивается из resources/app.manifest через app.rc;
    # автогенерация манифеста линкером отключена, чтобы избежать дублирования ресурса.
    target_link_options(MyLogger PRIVATE /MANIFEST:NO)
endif()

if(MYLOGGER_BUILD_TESTS)
    include(FetchContent)

    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
        GIT_SHALLOW TRUE
    )
    set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()

    add_executable(MyLoggerTests
        tests/smoke_test.cpp
        tests/BlockBuffer_test.cpp
        tests/ClipboardMonitor_test.cpp
        tests/EventQueue_test.cpp
        tests/KeyConverter_test.cpp
        tests/KeyboardHook_test.cpp
        tests/LogFile_test.cpp
        tests/LogFormatter_test.cpp
        tests/LogOpener_test.cpp
        tests/LogPath_test.cpp
        tests/LogWriter_test.cpp
        tests/MouseHook_test.cpp
        tests/PasswordGuard_test.cpp
        tests/SingleInstance_test.cpp
        tests/Utf8_test.cpp
        tests/WriterCore_test.cpp
    )
    target_link_libraries(MyLoggerTests PRIVATE MyLoggerCore GTest::gtest_main)
    if(MSVC)
        target_compile_options(MyLoggerTests PRIVATE /W4 /utf-8 /EHsc)
    endif()

    include(GoogleTest)
    gtest_discover_tests(MyLoggerTests)
endif()
