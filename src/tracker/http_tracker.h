#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace http_tracker {
  struct Peer {
      std::string ip;
      uint16_t    port;
  };

  std::string percent_encode(const std::string &bytes);
  std::vector<Peer>
    announce(const std::string &announce_url,
             const std::string &info_hash, int64_t left);
} // namespace http_tracker