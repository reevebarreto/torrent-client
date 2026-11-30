add_executable(torrent-client-tests
  bencode/decoder_test.cpp
)

target_link_libraries(torrent-client-tests
  GTest::gtest_main
  bencode
)

include(GoogleTest)
gtest_discover_tests(torrent-client-tests)
