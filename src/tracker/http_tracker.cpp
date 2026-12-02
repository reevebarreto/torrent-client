#include "tracker/http_tracker.h"

#include <cctype>
#include <format>
#include <string>

namespace http_tracker {
  std::string percent_encode(const std::string &bytes) {
    std::string result;
    for (unsigned char b : bytes) {
      if (std::isalnum(b) || b == '-' || b == '_' ||
          b == '.' || b == '~') {
        result += b;
      } else {
        result += std::format("%{:02X}", b);
      }
    }

    return result;
  }
} // namespace http_tracker