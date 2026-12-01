#pragma once

#include "bencode/decoder.h"

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace metainfo {
  struct Metainfo {
      std::string announce; // the URL of the tracker
      std::string name;     // suggested name to save file
      int64_t     piece_length;        // size of each piece
      std::vector<std::string> pieces;
      int64_t                  length; // total file size
      std::string info_hash;           // 20-byte raw SHA-1
  };

  Metainfo parse(const bencode::Value &root);

  Metainfo from_file(const std::string &path);

  std::string_view find_info_bytes(std::string_view data);
} // namespace metainfo
