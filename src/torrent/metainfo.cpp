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
  namespace {
    auto find_info_bytes(std::string_view data)
      -> std::string_view {
      if (data.empty() || data.front() != 'd') {
        throw std::runtime_error(
          "malformed torrent: missing info key");
      }

      data.remove_prefix(1);
      auto info_bytes = std::string_view{};
      auto found_info = false;
      while (!data.empty() && data.front() != 'e') {
        auto key = bencode::decode(data);
        if (!std::holds_alternative<bencode::String>(key)) {
          throw std::runtime_error(
            "malformed dict: key is not a string");
        }

        auto value = data;
        bencode::decode(data);
        if (std::get<bencode::String>(key) == "info") {
          info_bytes =
            value.substr(0, value.size() - data.size());
          found_info = true;
        }
      }

      if (!found_info) {
        throw std::runtime_error(
          "malformed torrent: missing info key");
      }
      return info_bytes;
    }
  } // namespace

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

    auto info_bytes = find_info_bytes(data);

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