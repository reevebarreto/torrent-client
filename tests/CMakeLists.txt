add_executable(torrent-client-tests
  bencode/decoder_test.cpp
  torrent/metainfo_test.cpp
  tracker/http_tracker_test.cpp
)

target_link_libraries(torrent-client-tests
  GTest::gtest_main
  torrent-lib
)

include(GoogleTest)
gtest_discover_tests(torrent-client-tests)
