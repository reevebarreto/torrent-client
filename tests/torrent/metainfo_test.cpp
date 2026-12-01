#include "bencode/decoder.h"
#include "torrent/metainfo.h"

#include <exception>
#include <format>
#include <fstream>
#include <gtest/gtest.h>
#include <stdexcept>
#include <string_view>

TEST(MetainfoParser, ParsesAnnounce) {
  std::string_view data = "d"
                          "8:announce"
                          "26:http://tracker.example.com"
                          "4:info"
                          "d"
                          "4:name"
                          "7:foo.iso"
                          "12:piece length"
                          "i262144e"
                          "6:pieces"
                          "20:AAAABBBBCCCCDDDDEEEE"
                          "6:length"
                          "i1048576e"
                          "e"
                          "e";

  auto root = bencode::decode(data);
  auto info = metainfo::parse(root);

  EXPECT_EQ(info.announce, "http://tracker.example.com");
}

TEST(MetainfoParser, ParsesName) {
  std::string_view data = "d"
                          "8:announce"
                          "26:http://tracker.example.com"
                          "4:info"
                          "d"
                          "4:name"
                          "7:foo.iso"
                          "12:piece length"
                          "i262144e"
                          "6:pieces"
                          "20:AAAABBBBCCCCDDDDEEEE"
                          "6:length"
                          "i1048576e"
                          "e"
                          "e";

  auto root = bencode::decode(data);
  auto info = metainfo::parse(root);

  EXPECT_EQ(info.name, "foo.iso");
}

TEST(MetainfoParser, ParsesPieceLength) {
  std::string_view data = "d"
                          "8:announce"
                          "26:http://tracker.example.com"
                          "4:info"
                          "d"
                          "4:name"
                          "7:foo.iso"
                          "12:piece length"
                          "i262144e"
                          "6:pieces"
                          "20:AAAABBBBCCCCDDDDEEEE"
                          "6:length"
                          "i1048576e"
                          "e"
                          "e";

  auto root = bencode::decode(data);
  auto info = metainfo::parse(root);

  EXPECT_EQ(info.piece_length, 262144);
}

TEST(MetainfoParser, ParsesLength) {
  std::string_view data = "d"
                          "8:announce"
                          "26:http://tracker.example.com"
                          "4:info"
                          "d"
                          "4:name"
                          "7:foo.iso"
                          "12:piece length"
                          "i262144e"
                          "6:pieces"
                          "20:AAAABBBBCCCCDDDDEEEE"
                          "6:length"
                          "i1048576e"
                          "e"
                          "e";

  auto root = bencode::decode(data);
  auto info = metainfo::parse(root);

  EXPECT_EQ(info.length, 1048576);
}

TEST(MetainfoParser, ParsesPieceCount) {
  std::string_view data = "d"
                          "8:announce"
                          "26:http://tracker.example.com"
                          "4:info"
                          "d"
                          "4:name"
                          "7:foo.iso"
                          "12:piece length"
                          "i262144e"
                          "6:pieces"
                          "20:AAAABBBBCCCCDDDDEEEE"
                          "6:length"
                          "i1048576e"
                          "e"
                          "e";

  auto root = bencode::decode(data);
  auto info = metainfo::parse(root);

  EXPECT_EQ(info.pieces.size(), 1);
}

TEST(MetainfoParser, ParsesPiecesContent) {
  std::string_view data = "d"
                          "8:announce"
                          "26:http://tracker.example.com"
                          "4:info"
                          "d"
                          "4:name"
                          "7:foo.iso"
                          "12:piece length"
                          "i262144e"
                          "6:pieces"
                          "20:AAAABBBBCCCCDDDDEEEE"
                          "6:length"
                          "i1048576e"
                          "e"
                          "e";

  auto root = bencode::decode(data);
  auto info = metainfo::parse(root);

  EXPECT_EQ(info.pieces[0].size(), 20);
  EXPECT_EQ(info.pieces[0], "AAAABBBBCCCCDDDDEEEE");
}

TEST(MetainfoParser, ParsesMultiplePieces) {
  std::string_view data =
    "d"
    "8:announce"
    "26:http://tracker.example.com"
    "4:info"
    "d"
    "4:name"
    "7:foo.iso"
    "12:piece length"
    "i262144e"
    "6:pieces"
    "40:AAAABBBBCCCCDDDDEEEEFFFFGGGGHHHHIIIIJJJJ"
    "6:length"
    "i1048576e"
    "e"
    "e";

  auto root = bencode::decode(data);
  auto info = metainfo::parse(root);

  EXPECT_EQ(info.pieces.size(), 2);
  EXPECT_EQ(info.pieces[0].size(), 20);
  EXPECT_EQ(info.pieces[1].size(), 20);
}

TEST(MetainfoParser, ThrowMissingAnnounce) {
  std::string_view data =
    "d"
    "4:info"
    "d"
    "4:name"
    "7:foo.iso"
    "12:piece length"
    "i262144e"
    "6:pieces"
    "40:AAAABBBBCCCCDDDDEEEEFFFFGGGGHHHHIIIIJJJJ"
    "6:length"
    "i1048576e"
    "e"
    "e";

  auto root = bencode::decode(data);
  EXPECT_THROW(metainfo::parse(root), std::exception);
}

TEST(MetainfoParser, ThrowMissingInfo) {
  std::string_view data = "d"
                          "8:announce"
                          "26:http://tracker.example.com"
                          "e";

  auto root = bencode::decode(data);
  EXPECT_THROW(metainfo::parse(root), std::exception);
}

TEST(MetainfoParser, ThrowMissingInfoName) {
  std::string_view data =
    "d"
    "8:announce"
    "26:http://tracker.example.com"
    "4:info"
    "d"
    "12:piece length"
    "i262144e"
    "6:pieces"
    "40:AAAABBBBCCCCDDDDEEEEFFFFGGGGHHHHIIIIJJJJ"
    "6:length"
    "i1048576e"
    "e"
    "e";

  auto root = bencode::decode(data);
  EXPECT_THROW(metainfo::parse(root), std::exception);
}

TEST(MetainfoParser, ThrowMissingInfoPieceLength) {
  std::string_view data =
    "d"
    "8:announce"
    "26:http://tracker.example.com"
    "4:info"
    "d"
    "4:name"
    "7:foo.iso"
    "6:pieces"
    "40:AAAABBBBCCCCDDDDEEEEFFFFGGGGHHHHIIIIJJJJ"
    "6:length"
    "i1048576e"
    "e"
    "e";

  auto root = bencode::decode(data);
  EXPECT_THROW(metainfo::parse(root), std::exception);
}

TEST(MetainfoParser, ThrowMissingInfoLength) {
  std::string_view data =
    "d"
    "8:announce"
    "26:http://tracker.example.com"
    "4:info"
    "d"
    "4:name"
    "7:foo.iso"
    "12:piece length"
    "i262144e"
    "6:pieces"
    "40:AAAABBBBCCCCDDDDEEEEFFFFGGGGHHHHIIIIJJJJ"
    "e"
    "e";

  auto root = bencode::decode(data);
  EXPECT_THROW(metainfo::parse(root), std::exception);
}

TEST(MetainfoParser, ThrowMissingInfoPieces) {
  std::string_view data = "d"
                          "8:announce"
                          "26:http://tracker.example.com"
                          "4:info"
                          "d"
                          "4:name"
                          "7:foo.iso"
                          "12:piece length"
                          "i262144e"
                          "6:length"
                          "i1048576e"
                          "e"
                          "e";

  auto root = bencode::decode(data);
  EXPECT_THROW(metainfo::parse(root), std::exception);
}

TEST(MetainfoParser, ThrowWrongAnnounceFieldType) {
  std::string_view data =
    "d"
    "8:announce"
    "i42e"
    "4:info"
    "d"
    "4:name"
    "7:foo.iso"
    "12:piece length"
    "i262144e"
    "6:pieces"
    "40:AAAABBBBCCCCDDDDEEEEFFFFGGGGHHHHIIIIJJJJ"
    "6:length"
    "i1048576e"
    "e"
    "e";

  auto root = bencode::decode(data);
  EXPECT_THROW(metainfo::parse(root), std::exception);
}

TEST(MetainfoParser, ParsesValidFile) {
  // write a known bencoded torrent to a temp file
  std::string bencode = "d"
                        "8:announce"
                        "26:http://tracker.example.com"
                        "4:info"
                        "d"
                        "4:name"
                        "7:foo.iso"
                        "12:piece length"
                        "i262144e"
                        "6:pieces"
                        "20:AAAABBBBCCCCDDDDEEEE"
                        "6:length"
                        "i1048576e"
                        "e"
                        "e";

  // write to a temp file
  auto path = std::string("/tmp/test_valid.torrent");
  {
    std::ofstream f(path, std::ios::binary);
    f << bencode;
  } // file closes here

  auto info = metainfo::from_file(path);

  EXPECT_EQ(info.announce, "http://tracker.example.com");
  EXPECT_EQ(info.name, "foo.iso");
  EXPECT_EQ(info.pieces.size(), 1);
}

TEST(MetainfoFromFile, ThrowsOnMissingFile) {
  EXPECT_THROW(
    metainfo::from_file("/tmp/does_not_exist_xyz.torrent"),
    std::runtime_error);
}

TEST(MetainfoFromFile, ThrowsOnEmptyPath) {
  EXPECT_THROW(metainfo::from_file(""), std::runtime_error);
}

TEST(MetainfoParser, ThrowOnMalformedPiecesLength) {
  std::string_view data = "d"
                          "8:announce"
                          "26:http://tracker.example.com"
                          "4:info"
                          "d"
                          "4:name"
                          "7:foo.iso"
                          "12:piece length"
                          "i262144e"
                          "6:pieces"
                          "19:AAAABBBBCCCCDDDDEEE"
                          "6:length"
                          "i1048576e"
                          "e"
                          "e";

  auto root = bencode::decode(data);
  EXPECT_THROW(metainfo::parse(root), std::runtime_error);
}

static std::string to_hex(const std::string &bytes) {
  std::string out;
  for (unsigned char c : bytes) {
    out += std::format("{:02x}", c);
  }
  return out;
}

TEST(MetainfoFromFile, ComputesCorrectInfoHash) {
  std::string bencode = "d"
                        "8:announce"
                        "26:http://tracker.example.com"
                        "4:info"
                        "d"
                        "4:name"
                        "7:foo.iso"
                        "12:piece length"
                        "i262144e"
                        "6:pieces"
                        "20:AAAABBBBCCCCDDDDEEEE"
                        "6:length"
                        "i1048576e"
                        "e"
                        "e";

  auto path = std::string("/tmp/test_infohash.torrent");
  {
    std::ofstream f(path, std::ios::binary);
    f << bencode;
  }

  auto info = metainfo::from_file(path);

  EXPECT_EQ(info.info_hash.size(), 20);
  EXPECT_EQ(to_hex(info.info_hash),
            "93f2172106a658dbd489108dce634456d1049412");
}

TEST(
  MetainfoFromFile,
  ComputesCorrectInfoHashWhenAnnounceContainsInfoSequence) {
  // "announce" value contains "4:info" as a substring — the
  // old find() approach would match here instead of the
  // top-level key, producing the wrong hash.
  std::string bencode = "d"
                        "8:announce"
                        "31:http://t.example.com/4:info/ann"
                        "4:info"
                        "d"
                        "4:name"
                        "7:foo.iso"
                        "12:piece length"
                        "i262144e"
                        "6:pieces"
                        "20:AAAABBBBCCCCDDDDEEEE"
                        "6:length"
                        "i1048576e"
                        "e"
                        "e";

  auto path =
    std::string("/tmp/test_infohash_ambiguous.torrent");
  {
    std::ofstream f(path, std::ios::binary);
    f << bencode;
  }

  auto info = metainfo::from_file(path);

  // the info dict bytes are the same as the standard
  // fixture — hash must match
  EXPECT_EQ(to_hex(info.info_hash),
            "93f2172106a658dbd489108dce634456d1049412");
}
