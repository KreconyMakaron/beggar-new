#include"bigint.hpp"
#include <sys/types.h>

BigInt::BigInt(uint64_t v) {
  *this = v;
}

BigInt& BigInt::operator=(uint64_t v) {
  num.clear();
  if(v == 0) return *this;
  while(v) {
    num.push_back(v % BASE);
    v /= BASE;
  }
  return *this;
}

bool BigInt::is_zero() const {
  return num.empty();
}

void BigInt::norm() {
  while(!num.empty() && num.back() == 0) {
    num.pop_back();
  }
}

bool BigInt::operator<(BigInt& o) {
  std::vector<uint32_t> &a = num, &b = o.num;
  if(a.size() != b.size()) return a.size() < b.size();
  for(int i = num.size()-1; i >= 0; --i) {
    if(a[i] != b[i]) return a[i] < b[i];
  }
  return false;
}

bool BigInt::operator>=(BigInt& o) {
  return !(*this < o);
}

bool BigInt::operator>(BigInt& o) {
  return o < *this;
}

bool BigInt::operator<=(BigInt& o) {
  return !(*this > o);
}

BigInt& BigInt::operator+=(BigInt& o) {
  uint64_t carry = 0;
  std::vector<uint32_t> &a = num, &b = o.num;

  size_t n = std::max(a.size(), b.size());
  a.resize(n, 0);

  for (size_t i = 0; i < n; ++i) {
    uint64_t sum = uint64_t(a[i]) + (i<b.size()?b[i]:0) + carry;
    a[i] = sum % BASE;
    carry = sum / BASE;
  }
  if (carry) a.push_back(carry);
  return *this;
}

BigInt& BigInt::operator-=(BigInt& o) {
  uint64_t carry = 0;
  for (size_t i = 0; i < num.size(); ++i) {
    uint64_t sub = uint64_t(num[i]) - (i<o.num.size()?o.num[i]:0) - carry;
    carry = (sub > uint64_t(num[i])) ? 1 : 0;
    num[i] = uint32_t(sub);
  }
  norm();
  return *this;
}

BigInt& BigInt::operator*=(uint32_t v) {
if (v == 0 || is_zero()) { 
    num.clear(); 
    return *this; 
  }
  uint64_t carry = 0;
  for (size_t i = 0; i < num.size(); ++i) {
    uint64_t cur = uint64_t(num[i]) * v + carry;
    num[i] = uint32_t(cur % BASE);
    carry = cur / BASE;
  }
  if (carry) num.push_back(carry);
  return *this;
}

bool BigInt::operator==(BigInt o) {
  if(o.num.size() != num.size()) return false;
  for(size_t i = 0; i < num.size(); ++i) {
    if(num[i] != o.num[i]) return false;
  }
  return true;
}

bool BigInt::operator!=(BigInt o) {
  return !(*this == o);
}

std::ostream& operator<<(std::ostream& os, const BigInt& b) {
  for(int i = b.num.size()-1; i >= 0; --i) {
    os << b.num[i];
    if(i != 0) {
      os << "'";
    }
  }
  return os;
}

BigInt BigInt::operator++(int) {
  BigInt x = 1;
  *this += x;
  return *this;
}


BigInt BigInt::operator--(int) {
  BigInt x = 1;
  *this -= x;
  return *this;
}

uint64_t BigInt::convert() {
  this -> norm();
  uint64_t res = 0;

  if(!this->is_zero()) res = this->num[0];
  if(this->num.size() >= 2) {
    res += (uint64_t)(this->num[1]) * BigInt::BASE;
  }
  return res;
}
