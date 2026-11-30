#include "bencode/decoder.h"
#include <algorithm>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <variant>

namespace bencode {
    auto decode(std::string_view &data) -> Value {
        if (data.empty()) {
           throw std::runtime_error("unexpected end of input");
        }

        // if string
        if (data[0] >= '0' && data[0] <= '9') {
            auto colon_pos = data.find(':');
            if (colon_pos == std::string_view::npos) {
                throw std::runtime_error("malformed string: missing ':'");
            }
            auto string_length = std::stoull(std::string(data.substr(0, colon_pos)));
            data.remove_prefix(colon_pos+1);
            if (data.length() < string_length) {
                throw std::runtime_error("malformed string: missing characters");
            }
            auto string_value = std::string(data.substr(0, string_length));
            data.remove_prefix(string_length);
            return string_value;
        }

        // if integer
        else if (data[0] == 'i') {
            data.remove_prefix(1);
            auto pos = data.find('e');
            if (pos == std::string_view::npos) {
                throw std::runtime_error("malformed integer: missing 'e'");
            }
            auto integer_string = data.substr(0, pos);
            if (integer_string.empty()) {
                throw std::runtime_error("malformed integer: no digits");
            }
            if (integer_string.length() > 1 && (integer_string[0] == '0' || (integer_string[0] == '-' && integer_string[1] == '0'))) {
                throw std::runtime_error("malformed integer: leading zeros are not allowed");
            }
            auto integer_value = std::stoll(std::string(integer_string));
            data.remove_prefix(pos + 1);
            return Value(integer_value);
        }

        // if list
        else if (data[0] == 'l') {
            data.remove_prefix(1);
            List result;
            while (!data.empty() && data[0] != 'e') {
                auto value = decode(data);
                result.items_.push_back(std::move(value));
            }
            if (data.empty()) {
                throw std::runtime_error("malformed list: missing 'e'");
            }
            data.remove_prefix(1);
            return Value(std::make_unique<List>(std::move(result)));
        }
        
        // if dict
        else if (data[0] == 'd') {
            data.remove_prefix(1);
            Dict result;
            while (!data.empty() && data[0] != 'e') {
                auto key = decode(data);
                if (!std::holds_alternative<String>(key)) {
                    throw std::runtime_error("malformed dict: key is not a string");
                }
                auto value = decode(data);
                result.items_[std::get<String>(key)] = std::move(value);
            }   
            if (data.empty()) {
                throw std::runtime_error("malformed dict: missing 'e'");
            }
            data.remove_prefix(1);
            return Value(std::make_unique<Dict>(std::move(result)));
        }
        
        // bad input
        else {
            throw std::runtime_error("unexpected character");
        }
    }
}