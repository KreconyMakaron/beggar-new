#pragma once
#include <cstdint>
#include <ostream>
#include <vector>

/*
* Stupidly simple BigInt implementation
* because the amount of permutations of cards
* doesn't fit in 64 bits
*/
struct BigInt {
  std::vector<uint32_t> num;
  static const uint32_t BASE = 1e9;

  BigInt(uint64_t v);
  BigInt& operator=(uint64_t v);
  bool is_zero() const;
  void norm();

  bool operator<(BigInt& o);
  bool operator>(BigInt& o);
  bool operator<=(BigInt& o);
  bool operator>=(BigInt& o);

  BigInt& operator+=(BigInt& o);
  BigInt& operator-=(BigInt& o);
  BigInt& operator*=(uint32_t v);

  BigInt operator++(int);
  BigInt operator--(int);

  bool operator==(BigInt o);
  bool operator!=(BigInt o);

  uint64_t convert();
};

std::ostream& operator<<(std::ostream& os, const BigInt& b);
