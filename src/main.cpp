#include "torrent/metainfo.h"

#include <iostream>

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cerr << "Usage: torrent-client <file.torrent>\n";
    return 1;
  }

  auto path     = argv[1];
  auto metainfo = metainfo::from_file(path);

  std::cout << "Announce: " << metainfo.announce << "\n";
  std::cout << "Name:     " << metainfo.name << "\n";
  std::cout << "Length:   " << metainfo.length << "\n";
  std::cout << "Pieces:   " << metainfo.pieces.size()
            << "\n";
}
