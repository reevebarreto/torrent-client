#include "bencode/decoder.h"

#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>
#include <string_view>
#include <variant>

TEST(BencodeDecoderInteger, DecodesPositiveInteger) {
  std::string_view data   = "i42e";
  auto             result = bencode::decode(data);
  ASSERT_TRUE(
    std::holds_alternative<bencode::Integer>(result));
  EXPECT_EQ(std::get<bencode::Integer>(result), 42);
}

TEST(BencodeDecoderInteger, DecodesNegativeInteger) {
  std::string_view data   = "i-7e";
  auto             result = bencode::decode(data);
  ASSERT_TRUE(
    std::holds_alternative<bencode::Integer>(result));
  EXPECT_EQ(std::get<bencode::Integer>(result), -7);
}

TEST(BencodeDecoderInteger, DecodesZero) {
  std::string_view data   = "i0e";
  auto             result = bencode::decode(data);
  ASSERT_TRUE(
    std::holds_alternative<bencode::Integer>(result));
  EXPECT_EQ(std::get<bencode::Integer>(result), 0);
}

TEST(BencodeDecoderInteger, ThrowsMalformedInput) {
  std::string_view data = "i43";
  EXPECT_THROW(bencode::decode(data), std::runtime_error);
}

TEST(BencodeDecoderInteger, ThrowsInvalidInteger) {
  std::string_view data = "i043e";
  EXPECT_THROW(bencode::decode(data), std::runtime_error);
}

TEST(BencodeDecoderInteger, ThrowsInvalidInteger2) {
  std::string_view data = "i12xe";
  EXPECT_THROW(bencode::decode(data), std::runtime_error);
}

TEST(BencodeDecoderInteger, ThrowsInvalidNegativeInteger) {
  std::string_view data = "i-043e";
  EXPECT_THROW(bencode::decode(data), std::runtime_error);
}

TEST(BencodeDecoderInteger, DataIsConsumedAfterDecoding) {
  std::string_view data   = "i56e";
  auto             result = bencode::decode(data);
  EXPECT_EQ(data, std::string_view(""));
}

TEST(BencodeDecoderInteger, DataHasNoDigits) {
  std::string_view data = "iee";
  EXPECT_THROW(bencode::decode(data), std::runtime_error);
}

TEST(BencodeDecoderString, DecodesString) {
  std::string_view data   = "4:spam";
  auto             result = bencode::decode(data);
  ASSERT_TRUE(
    std::holds_alternative<bencode::String>(result));
  EXPECT_EQ(std::get<bencode::String>(result), "spam");
}

TEST(BencodeDecoderString, DecodesEmptyString) {
  std::string_view data   = "0:";
  auto             result = bencode::decode(data);
  ASSERT_TRUE(
    std::holds_alternative<bencode::String>(result));
  EXPECT_EQ(std::get<bencode::String>(result), "");
}

TEST(BencodeDecoderString, DataIsEmptyAfterDecode) {
  std::string_view data   = "4:spam";
  auto             result = bencode::decode(data);
  ASSERT_TRUE(
    std::holds_alternative<bencode::String>(result));
  EXPECT_EQ(data, std::string_view(""));
}

TEST(BencodeDecoderString, ThrowOnIncompleteInput) {
  std::string_view data = "4:spa";
  EXPECT_THROW(bencode::decode(data), std::runtime_error);
}

TEST(BencodeDecoderString, ThrowOnNoColonInString) {
  std::string_view data = "4spam";
  EXPECT_THROW(bencode::decode(data), std::runtime_error);
}

TEST(BencodeDecoderString, ThrowOnMalformedInput) {
  std::string_view data = "4x:spam";
  EXPECT_THROW(bencode::decode(data), std::runtime_error);
}

TEST(BencodeDecoderList, DecodeList) {
  std::string_view data   = "li42e4:spami7ee";
  auto             result = bencode::decode(data);
  ASSERT_TRUE(
    std::holds_alternative<std::unique_ptr<bencode::List>>(
      result));
  auto &list =
    std::get<std::unique_ptr<bencode::List>>(result);

  ASSERT_EQ(list->items_.size(), 3);
  EXPECT_EQ(std::get<bencode::Integer>(list->items_[0]),
            42);
  EXPECT_EQ(std::get<bencode::String>(list->items_[1]),
            "spam");
  EXPECT_EQ(std::get<bencode::Integer>(list->items_[2]), 7);
}

TEST(BencodeDecoderList, DecodeEmptyList) {
  std::string_view data   = "lee";
  auto             result = bencode::decode(data);
  ASSERT_TRUE(
    std::holds_alternative<std::unique_ptr<bencode::List>>(
      result));
  auto &list =
    std::get<std::unique_ptr<bencode::List>>(result);

  ASSERT_EQ(list->items_.size(), 0);
}

TEST(BencodeDecoderList, DecodeNestedList) {
  std::string_view data   = "lli42eee";
  auto             result = bencode::decode(data);
  ASSERT_TRUE(
    std::holds_alternative<std::unique_ptr<bencode::List>>(
      result));
  auto &list =
    std::get<std::unique_ptr<bencode::List>>(result);

  ASSERT_EQ(list->items_.size(), 1);

  auto &inner_list =
    std::get<std::unique_ptr<bencode::List>>(
      list->items_[0]);

  ASSERT_EQ(inner_list->items_.size(), 1);
  EXPECT_EQ(
    std::get<bencode::Integer>(inner_list->items_[0]), 42);
}

TEST(BencodeDecoderList, ThrowOnIncompleteList) {
  std::string_view data = "li42e";
  EXPECT_THROW(bencode::decode(data), std::runtime_error);
}

TEST(BencodeDecoderDict, DecodesBasicDict) {
  std::string_view data   = "d3:cow3:mooe";
  auto             result = bencode::decode(data);
  ASSERT_TRUE(
    std::holds_alternative<std::unique_ptr<bencode::Dict>>(
      result));
  auto &dict =
    std::get<std::unique_ptr<bencode::Dict>>(result);
  ASSERT_EQ(dict->items_.size(), 1);
  EXPECT_EQ(
    std::get<bencode::String>(dict->items_.at("cow")),
    "moo");
}

TEST(BencodeDecoderDict, DecodesEmptyDict) {
  std::string_view data   = "de";
  auto             result = bencode::decode(data);
  ASSERT_TRUE(
    std::holds_alternative<std::unique_ptr<bencode::Dict>>(
      result));
  auto &dict =
    std::get<std::unique_ptr<bencode::Dict>>(result);
  ASSERT_EQ(dict->items_.size(), 0);
}

TEST(BencodeDecoderDict, DecodesIntegerValue) {
  std::string_view data   = "d3:keyi42ee";
  auto             result = bencode::decode(data);
  ASSERT_TRUE(
    std::holds_alternative<std::unique_ptr<bencode::Dict>>(
      result));
  auto &dict =
    std::get<std::unique_ptr<bencode::Dict>>(result);
  EXPECT_EQ(
    std::get<bencode::Integer>(dict->items_.at("key")), 42);
}

TEST(BencodeDecoderDict, DecodesMultipleKeys) {
  std::string_view data   = "d3:cow3:moo4:spami42ee";
  auto             result = bencode::decode(data);
  ASSERT_TRUE(
    std::holds_alternative<std::unique_ptr<bencode::Dict>>(
      result));
  auto &dict =
    std::get<std::unique_ptr<bencode::Dict>>(result);
  ASSERT_EQ(dict->items_.size(), 2);
  EXPECT_EQ(
    std::get<bencode::String>(dict->items_.at("cow")),
    "moo");
  EXPECT_EQ(
    std::get<bencode::Integer>(dict->items_.at("spam")),
    42);
}

TEST(BencodeDecoderDict, ThrowOnMissingClosingE) {
  std::string_view data = "d3:cow";
  EXPECT_THROW(bencode::decode(data), std::runtime_error);
}
