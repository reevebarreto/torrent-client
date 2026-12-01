#include "torrent/metainfo.h"

#include <format>
#include <iostream>

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cerr << "Usage: torrent-client <file.torrent>\n";
    return 1;
  }

  auto path     = argv[1];
  auto info = metainfo::from_file(path);

  std::string hex;
  for (unsigned char c : info.info_hash)
    hex += std::format("{:02x}", c);

  std::cout << "Announce:  " << info.announce       << "\n";
  std::cout << "Name:      " << info.name           << "\n";
  std::cout << "Length:    " << info.length         << "\n";
  std::cout << "Pieces:    " << info.pieces.size()  << "\n";
  std::cout << "Info hash: " << hex                 << "\n";
}
