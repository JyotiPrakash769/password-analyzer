cmake_minimum_required(VERSION 3.15)
project(PasswordAnalyzer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  Crow
  GIT_REPOSITORY https://github.com/CrowCpp/Crow.git
  GIT_TAG        v1.2.0
)
FetchContent_MakeAvailable(Crow)

find_package(OpenSSL)

add_executable(password_analyzer
    src/main.cpp
    src/analyzer/entropy.cpp
    src/analyzer/cracktime.cpp
    src/analyzer/patterns.cpp
    src/analyzer/dictionary.cpp
    src/analyzer/generator.cpp
)

target_include_directories(password_analyzer PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(password_analyzer PRIVATE Crow::Crow)

if(OpenSSL_FOUND)
    target_link_libraries(password_analyzer PRIVATE OpenSSL::SSL OpenSSL::Crypto)
    target_compile_definitions(password_analyzer PRIVATE HAS_OPENSSL)
else()
    message(WARNING "OpenSSL not found. Hashing features might be limited or disabled.")
endif()
