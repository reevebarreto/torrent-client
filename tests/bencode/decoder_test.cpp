#include <gtest/gtest.h>
#include <stdexcept>
#include <string_view>
#include <variant>
#include "bencode/decoder.h"  

TEST(BencodeDecoderInteger, DecodesPositiveInteger) {
    std::string_view data = "i42e";
    auto result = bencode::decode(data);
    ASSERT_TRUE(std::holds_alternative<bencode::Integer>(result));
    EXPECT_EQ(std::get<bencode::Integer>(result), 42);
}

TEST(BencodeDecoderInteger, DecodesNegativeInteger) {
    std::string_view data = "i-7e";
    auto result = bencode::decode(data);
    ASSERT_TRUE(std::holds_alternative<bencode::Integer>(result));
    EXPECT_EQ(std::get<bencode::Integer>(result), -7);
}

TEST(BencodeDecoderInteger, DecodesZero) {
    std::string_view data = "i0e";
    auto result = bencode::decode(data);
    ASSERT_TRUE(std::holds_alternative<bencode::Integer>(result));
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

TEST(BencodeDecoderInteger, ThrowsInvalidNegativeInteger) {
    std::string_view data = "i-043e";
    EXPECT_THROW(bencode::decode(data), std::runtime_error);
}

TEST(BencodeDecoderInteger, DataIsConsumedAfterDecoding) {
    std::string_view data = "i56e";
    auto result = bencode::decode(data);
    EXPECT_EQ(data, std::string_view(""));
}

TEST(BencodeDecoderInteger, DataHasNoDigits) {
    std::string_view data = "iee";
    EXPECT_THROW(bencode::decode(data), std::runtime_error);
}

TEST(BencodeDecoderString, DecodesString) {
    std::string_view data = "4:spam";
    auto result = bencode::decode(data);
    ASSERT_TRUE(std::holds_alternative<bencode::String>(result));
    EXPECT_EQ(std::get<bencode::String>(result), "spam");
}


TEST(BencodeDecoderString, DecodesEmptyString) {
    std::string_view data = "0:";
    auto result = bencode::decode(data);
    ASSERT_TRUE(std::holds_alternative<bencode::String>(result));
    EXPECT_EQ(std::get<bencode::String>(result), "");
}


TEST(BencodeDecoderString, DataIsEmptyAfterDecode) {
    std::string_view data = "4:spam";
    auto result = bencode::decode(data);
    ASSERT_TRUE(std::holds_alternative<bencode::String>(result));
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