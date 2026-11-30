#pragma once

#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace bencode {
  using String  = std::string;
  using Integer = int64_t;
  struct List;
  struct Dict;

  using Value =
    std::variant<String, Integer, std::unique_ptr<List>,
                 std::unique_ptr<Dict>>;

  struct List {
      std::vector<Value> items_;
  };

  struct Dict {
      std::map<String, Value> items_;
  };

  Value decode(std::string_view &data);
} // namespace bencode