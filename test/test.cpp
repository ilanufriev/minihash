#include "minihash.hpp"
#include <cstring>
#include <iostream>

int main(int ac, char **av) {
  MiniHash64 h64;

  if (ac < 2) {
    std::cerr << "Not enough arguments\n";
    return 1;
  }

  h64.Init();
  h64.Update(av[1], std::strlen(av[1]) + 1, true);
  h64.Finalize();

  std::printf("%016lx\n", h64.GetHash());
  return 0;
}
