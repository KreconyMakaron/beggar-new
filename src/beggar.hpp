#pragma once

#include "bigint.hpp"
#include"display.hpp"

namespace beggar {
const std::vector<int> STARTING_DECK = {4, 4, 4, 4, 36};
const uint64_t DECK_SIZE = 52;
/**
 * Calculates the longest game from index to count+index seeds
 * @param id the id of the worker
 * @param index the first seed to calculate
 * @param count the amount of seeds to go through
 */
void worker(size_t id, BigInt index, uint64_t count);

/**
 * Creates count workers that will evaluate seeds from start_index to end_index
 * @param count amount of workers
 * @param start_index starting index
 * @param end_index ending index
 */
void spawn_workers(int count, BigInt start_index, BigInt end_index);
}
