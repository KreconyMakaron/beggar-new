#pragma once
#include"bigint.hpp"
#include<vector>

namespace permutations {
const int primes[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47};
const int primeCount = 15;

/**
  * Gives the vector of prime factors of a factorial
  * @param n the base of the factorial
  * @return the vector of factors
  */
std::vector<int> add_factorial_factors(int n);

/**
  * Subtracts the counts of factors of one vector from another
  * @param factors the factors to subtract from
  * @param sub the factor getting subtracted
  */
void sub_factors(std::vector<int>& factors, std::vector<int>& sub);

/**
  * calculates the number of permutations of a multiset
  * @param counts the vector of counts
  * @return the number of permutations
  */
BigInt calculate_permutations_multiset(std::vector<int>& counts);

/**
  * Unrank a multiset combination, i.e. get the index-th
  * permutation in lexicographic order
  * @param index the index
  * @param counts the amounts per group in the multiset
  * @return the index-th permutation
  */
std::vector<int> unrank_multiset(BigInt index, std::vector<int> counts);

/**
* Returns a string of cards corresponding to the permutation
* @param the permutatino
* @return the card string
*/
std::string permutation_to_string(std::vector<int> permutation);
}
