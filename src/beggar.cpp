#include"beggar.hpp"
#include"permutations.hpp"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <random>
#include <thread>
#include <iostream>
#include"display.hpp"

namespace beggar {
std::mutex print_mutex;

std::atomic<uint64_t> highest_score;
std::atomic<int*> best_deck;

struct queue {
  int data[DECK_SIZE];
  int size = 0;
  int head = 0;
  int tail = 0;
  
  void resize(int count) {
    size = count;
    tail = count;
  }

  void push(int val) {
    data[tail] = val;
    size++;
    tail++;
    if(tail >= DECK_SIZE) tail -= DECK_SIZE;
  }

  void pop() {
    size--;
    head++;
    if(head >= DECK_SIZE) head -= DECK_SIZE;
  }

  int front() {
    return data[head];
  }

  bool empty() {
    return size == 0;
  }
};

uint64_t simulate(int *deck) {
  uint64_t turn_count = 0;
  int penalty = 0;
  bool turn = 1;

  queue q[3];
  queue& player1 = q[0], player2 = q[1], pile = q[2];
  player1.resize(DECK_SIZE/2);
  player2.resize(DECK_SIZE/2);

  memcpy(player1.data, deck,               sizeof(int) * DECK_SIZE/2);
  memcpy(player2.data, deck + DECK_SIZE/2, sizeof(int) * DECK_SIZE/2);

  while(!player1.empty() && !player2.empty()) {
    turn_count++;
    
    queue& cur = turn ? player1 : player2;
    queue& opp = turn ? player2 : player1;

    int card = cur.front();
    cur.pop();
    pile.push(card);
    turn = !turn;

    if(card) {
      penalty = card;
    }
    else if(penalty > 0) {
      penalty--;
      if(penalty == 0) {
        opp.size += pile.size;
        while(!pile.empty()) {
          opp.data[opp.tail] = pile.data[pile.head];
          opp.tail++;
          if(opp.tail >= DECK_SIZE) opp.tail -= DECK_SIZE;

          pile.size--;
          pile.head++;
          if(pile.head >= DECK_SIZE) pile.head -= DECK_SIZE;
        }
        pile.head = pile.tail = 0;
      }
      else turn = !turn;
    }
  }
  return turn_count;
}

void worker(size_t id, BigInt index, uint64_t count) {
  std::vector<int> permutation = permutations::unrank_multiset(index, STARTING_DECK);
  // std::vector<int> permutation = STARTING_DECK;
  // std::shuffle(permutation.begin(), permutation.end(), std::mt19937());

  for(uint64_t i = 0; i < count; ++i) {
    int* deck = permutation.data();
    uint64_t score = simulate(deck);
    if(score > highest_score) {
      highest_score = score;
      best_deck = deck;
      // std::cout << display::print_cards(deck, 10);
      // std::cout << permutations::permutation_to_string(permutation) << " " << highest_score << '\n';
    }
    std::next_permutation(permutation.begin(), permutation.end());
  }
}

void spawn_workers(int count, BigInt start_index, BigInt end_index) {
  BigInt N = end_index;
  N -= start_index;

  best_deck = (int*)malloc(sizeof(int) * DECK_SIZE);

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
  display::displayer d(start_index.convert(), end_index.convert());

  for(int i = 0; i < count; ++i) {
    BigInt seeds = base;

    if(!remainder.is_zero()) {
      remainder--;
      seeds++;
    }

    uint64_t amount = seeds.convert();

    threads.emplace_back(worker, (size_t)i, start, amount);

    start += seeds;
  }


  for(auto& t : threads) t.join();

  std::cout << "MAX SCORE: " << highest_score;
}
}
