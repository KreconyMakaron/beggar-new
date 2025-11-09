#include"src/beggar.hpp"

int main() {
  BigInt start = 1'000'000'000;
  BigInt end = 2'000'000'000;
  beggar::spawn_workers(8, start, end);
}
