#include "torrent/metainfo.h"

#include "bencode/decoder.h"

#include <cstddef>
#include <memory>

namespace metainfo {
  auto parse(const bencode::Value &root) -> Metainfo {
    // get the root dict
    auto &root_dict =
      std::get<std::unique_ptr<bencode::Dict>>(root);

    Metainfo result;

    // extract announce
    result.announce = std::get<bencode::String>(
      root_dict->items_.at("announce"));

    // get the info dict
    auto &info = std::get<std::unique_ptr<bencode::Dict>>(
      root_dict->items_.at("info"));

    // extract info fields
    result.name =
      std::get<bencode::String>(info->items_.at("name"));
    result.piece_length = std::get<bencode::Integer>(
      info->items_.at("piece_length"));
    result.length = std::get<bencode::Integer>(
      root_dict->items_.at("length"));

    // split pieces into 20-byte chunks SHA-1 hashes
    const auto &raw =
      std::get<bencode::String>(info->items_.at("pieces"));
    for (size_t i = 0; i + 20 <= raw.size(); i += 20) {
      result.pieces.push_back(raw.substr(i, 20));
    }

    return result;
  }
} // namespace metainfo