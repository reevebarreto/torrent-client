#include "torrent/metainfo.h"

#include "bencode/decoder.h"

#include <cstddef>
#include <fstream>
#include <ios>
#include <iterator>
#include <memory>
#include <openssl/sha.h>
#include <stdexcept>
#include <string>
#include <string_view>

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
      info->items_.at("piece length"));
    result.length =
      std::get<bencode::Integer>(info->items_.at("length"));

    // split pieces into 20-byte SHA-1 hashes
    const auto &raw =
      std::get<bencode::String>(info->items_.at("pieces"));
    if (raw.size() % 20 != 0) {
      throw std::runtime_error(
        "malformed torrent: pieces length is not a "
        "multiple of 20");
    }
    for (size_t i = 0; i < raw.size(); i += 20) {
      result.pieces.push_back(raw.substr(i, 20));
    }

    return result;
  }

  auto from_file(const std::string &path) -> Metainfo {
    if (path.empty()) {
      throw std::runtime_error(
        "malformed path: no path provided");
    }

    auto file =
      std::ifstream(path, std::ios::binary | std::ios::in);

    if (!file.is_open()) {
      throw std::runtime_error("could not open file: " +
                               path);
    }

    auto data =
      std::string(std::istreambuf_iterator<char>(file), {});

    auto key_pos = data.find("4:info");
    if (key_pos == std::string::npos) {
      throw std::runtime_error(
        "malformed torrent: missing info key");
    }
    auto info_start = key_pos + 6;
    auto info_view =
      std::string_view(data).substr(info_start);
    bencode::decode(info_view);
    auto info_end = data.size() - info_view.size();
    auto info_bytes =
      data.substr(info_start, info_end - info_start);

    auto view = std::string_view(data);
    auto root = bencode::decode(view);
    if (!view.empty()) {
      throw std::runtime_error(
        "malformed torrent: trailing data");
    }
    auto result = parse(root);

    result.info_hash.resize(20);
    SHA1(reinterpret_cast<const unsigned char *>(
           info_bytes.data()),
         info_bytes.size(),
         reinterpret_cast<unsigned char *>(
           result.info_hash.data()));

    return result;
  }
} // namespace metainfo