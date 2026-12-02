#include "tracker/http_tracker.h"

#include <gtest/gtest.h>

TEST(HTTP_TRACKER_PERCENT_ENCODE, EncodeAllSafe) {
  std::string bytes  = "ABC";
  auto        result = http_tracker::percent_encode(bytes);
  EXPECT_EQ(result, "ABC");
}

TEST(HTTP_TRACKER_PERCENT_ENCODE, EncodeHexInput) {
  std::string bytes  = "\x1f";
  auto        result = http_tracker::percent_encode(bytes);
  EXPECT_EQ(result, "%1F");
}

TEST(HTTP_TRACKER_PERCENT_ENCODE, EncodeHexInputNumbers) {
  std::string bytes(1, '\x00');
  auto        result = http_tracker::percent_encode(bytes);
  EXPECT_EQ(result, "%00");
}

TEST(HTTP_TRACKER_PERCENT_ENCODE, EncodeEmptyString) {
  EXPECT_EQ(http_tracker::percent_encode(""), "");
}

TEST(HTTP_TRACKER_PERCENT_ENCODE, EncodeSpace) {
  std::string bytes  = "a b";
  auto        result = http_tracker::percent_encode(bytes);
  EXPECT_EQ(result, "a%20b");
}

TEST(HTTP_TRACKER_PERCENT_ENCODE,
     EncodeAllSafeAlphaNumerics) {
  std::string bytes  = "a-b_c.d~e";
  auto        result = http_tracker::percent_encode(bytes);
  EXPECT_EQ(result, "a-b_c.d~e");
}