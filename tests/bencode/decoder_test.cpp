#include <gtest/gtest.h>
#include <stdexcept>
#include <string_view>
#include <variant>
#include "bencode/decoder.h"  

TEST(BencodeDecoder, DecodesPositiveInteger) {
    std::string_view data = "i42e";
    auto result = bencode::decode(data);
    ASSERT_TRUE(std::holds_alternative<bencode::Integer>(result));
    EXPECT_EQ(std::get<bencode::Integer>(result), 42);
}

TEST(BencodeDecoder, DecodesNegativeInteger) {
    std::string_view data = "i-7e";
    auto result = bencode::decode(data);
    ASSERT_TRUE(std::holds_alternative<bencode::Integer>(result));
    EXPECT_EQ(std::get<bencode::Integer>(result), -7);
}

TEST(BencodeDecoder, DecodesZero) {
    std::string_view data = "i0e";
    auto result = bencode::decode(data);
    ASSERT_TRUE(std::holds_alternative<bencode::Integer>(result));
    EXPECT_EQ(std::get<bencode::Integer>(result), 0);
}

TEST(BencodeDecoder, ThrowsMalformedInput) {
    std::string_view data = "i43";
    EXPECT_THROW(bencode::decode(data), std::runtime_error);
}


TEST(BencodeDecoder, ThrowsInvalidInteger) {
    std::string_view data = "i043e";
    EXPECT_THROW(bencode::decode(data), std::runtime_error);
}

TEST(BencodeDecoder, ThrowsInvalidNegativeInteger) {
    std::string_view data = "i-043e";
    EXPECT_THROW(bencode::decode(data), std::runtime_error);
}

TEST(BencodeDecoder, DataIsConsumedAfterDecoding) {
    std::string_view data = "i56e";
    auto result = bencode::decode(data);
    EXPECT_EQ(data, std::string_view(""));
}

TEST(BencodeDecoder, DataHasNoDigits) {
    std::string_view data = "iee";
    EXPECT_THROW(bencode::decode(data), std::runtime_error);
}