#include"beggar.hpp"
#include"permutations.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <mutex>
#include <thread>

namespace beggar {
std::mutex print_mutex;

void worker(size_t id, BigInt index, uint64_t count) {
  std::vector<int> permutation = permutations::unrank_multiset(index, STARTING_DECK);

  for(uint64_t i = 0; i < count; ++i) {
    {
      std::lock_guard<std::mutex> guard(print_mutex);
    std::cout << "Thread#" << id << " " << permutations::permutation_to_string(permutation) << '\n';
    }
    std::next_permutation(permutation.begin(), permutation.end());
  }
}

void spawn_workers(int count, BigInt start_index, BigInt end_index) {
  BigInt N = end_index;
  N -= start_index;

  BigInt base = N;
  {
    // calculate N / count
    uint64_t rem = 0;
    for (int i = (int)base.num.size()-1; i >= 0; --i) {
      unsigned __int128 cur = (unsigned __int128)rem * BigInt::BASE + base.num[i];
      base.num[i] = (uint32_t)(cur / count);
      rem = (uint64_t)(cur % count);
    }
    base.norm();
  }

  BigInt tmp = base;
  tmp *= count;
  BigInt remainder = N;
  remainder -= tmp;

  std::vector<std::thread> threads;
  threads.reserve(count);

  BigInt start = start_index;

  for(int i = 0; i < count; ++i) {
    BigInt seeds = base;

    if(!remainder.is_zero()) {
      remainder--;
      seeds++;
    }

    uint64_t amount = seeds.convert();

    threads.emplace_back(worker, i, start, amount);

    start += seeds;
  }

  for(auto& t : threads) t.join();
}
}
