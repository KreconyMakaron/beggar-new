#include"permutations.hpp"
#include<numeric>

namespace permutations {
std::vector<int> add_factorial_factors(int n) {
  std::vector<int> factors(primeCount, 0);
  for(int i = 2; i <= n; ++i) {
    int x = i;
    for(int j = 0; j < primeCount && x > 1; ++j) {
      int p = primes[j];
      while(x % p == 0) {
        x /= p;
        factors[j]++;
      }
    }
  }
  return factors;
}

void sub_factors(std::vector<int>& factors, std::vector<int>& sub) {
  for(size_t i = 0; i < factors.size(); ++i) {
    factors[i] -= sub[i];
  }
}

BigInt calculate_permutations_multiset(std::vector<int>& counts) {
  int n = std::accumulate(counts.begin(), counts.end(), 0);
  std::vector<int> factors = add_factorial_factors(n);

  for(int f : counts) {
    std::vector<int> f_factors = add_factorial_factors(f);
    sub_factors(factors, f_factors);
  }

  BigInt res = 1;
  for(int i = 0; i < primeCount; ++i) {
    while(factors[i]--) {
      res *= primes[i];
    }
  }
  return res;
}

std::vector<int> unrank_multiset(BigInt index, std::vector<int> counts) {
  int total = std::accumulate(counts.begin(), counts.end(), 0);
  std::vector<int> perm;
  perm.reserve(total);

  for(int i = 0; i < total; ++i) {
    // try to add j-th element
    for(int j = 0; j < counts.size(); ++j) {
      int& cnt = counts[j];
      if(cnt == 0) continue;
      cnt--;
      BigInt perms = calculate_permutations_multiset(counts);

      // this is not the one, it needs to be bigger
      if(perms <= index) {
        index -= perms;
        cnt++;
      }
      else {
        perm.push_back(j);
        break;
      }
    }
  }

  return perm;
}

std::string permutation_to_string(std::vector<int> permutation) {
  std::string out = "";
  for(int x : permutation) {
    out += (x == 0 ? "A" : x == 1 ? "K" : x == 2 ? "Q" : x == 3 ? "J" : "-");
  }
  return out;
}
}
