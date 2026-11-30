#include "bencode/decoder.h"
#include <stdexcept>
#include <string>
#include <string_view>

namespace bencode {
    auto decode(std::string_view &data) -> Value {
        // if string
        if (data[0] >= '0' && data[0] <= '9') {}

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
        else if (data[0] == 'l') {}
        
        // if dict
        else if (data[0] == 'd') {}
        
        // bad input
        else {
            throw std::runtime_error("unexpected character");
        }
    }
}