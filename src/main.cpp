#include "torrent/metainfo.h"

#include <iostream>

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cerr << "Usage: torrent-client <file.torrent>\n";
    return 1;
  }

  auto path     = argv[1];
  auto info = metainfo::from_file(path);

  std::cout << "Announce: " << info.announce << "\n";
  std::cout << "Name:     " << info.name << "\n";
  std::cout << "Length:   " << info.length << "\n";
  std::cout << "Pieces:   " << info.pieces.size()
            << "\n";
}
