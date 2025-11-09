#include"src/beggar.hpp"

int main() {
  beggar::spawn_workers(4, BigInt(0), BigInt(1000));
}
