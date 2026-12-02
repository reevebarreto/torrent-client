cmake_minimum_required(VERSION 3.20)
project(torrent-client CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- GoogleTest ---
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

# --- OpenSSL ---
find_package(OpenSSL REQUIRED)

# --- torrent-lib (must be defined before add_subdirectory) ---
add_library(torrent-lib
  src/bencode/decoder.cpp
  src/torrent/metainfo.cpp
  src/tracker/http_tracker.cpp
)
target_include_directories(torrent-lib PUBLIC src)
target_link_libraries(torrent-lib PUBLIC OpenSSL::Crypto)

# --- Main executable ---
add_executable(torrent-client
  src/main.cpp
)
target_link_libraries(torrent-client PRIVATE torrent-lib)

# --- Tests ---
enable_testing()
add_subdirectory(tests)