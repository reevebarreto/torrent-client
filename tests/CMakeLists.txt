add_executable(torrent-client-tests
  bencode/decoder_test.cpp
)

target_include_directories(torrent-client-tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(torrent-client-tests
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(torrent-client-tests)
