#pragma once

#include "bencode/decoder.h"

#include <cstdint>
#include <string>
#include <vector>

namespace metainfo {
  struct Metainfo {
      std::string              announce;
      std::string              name;
      int64_t                  piece_length;
      std::vector<std::string> pieces;
      int64_t                  length;
  };

  Metainfo parse(const bencode::Value &root);

  Metainfo from_file(const std::string &path);
} // namespace metainfo
