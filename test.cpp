#include<exception>
#include<ostream>
#include<sstream>
#include<string>
#include<functional>
#include<iostream>
#include"src/bigint.hpp"
#include"src/permutations.hpp"

struct AssertionFailed : public std::exception {
  std::string message;
  AssertionFailed(const std::string& msg) : message(msg) {}
  const char* what() const noexcept override { return message.c_str(); }
};

struct Test {
  std::string name;
  std::function<void()> func;
};

std::vector<Test>& getTests() {
  static std::vector<Test> tests;
  return tests;
}

#define TEST(name)                                                      \
  void name();                                                          \
  struct name##_registrar {                                             \
      name##_registrar() { getTests().push_back({#name, name}); }       \
  } name##_registrar_instance;                                          \
  void name()

#define UNEQUAL(expected, actual)                                       \
        std::ostringstream oss;                                         \
        oss << "Assertion failed: " << #expected << " == " << #actual;  \
        oss << ", expected: " << expected << ", but was: " << actual;   \
        throw AssertionFailed(oss.str());                               

#define ASSERT_EQ(expected, actual)                                     \
    if ((expected) != (actual)) {                                       \
        UNEQUAL(expected, actual)                                       \
    }

#define ASSERT(e)                                                       \
  if(!(e)) {                                                            \
    throw AssertionFailed(#e " is false");                              \
  }

template<typename T>
std::ostream& operator<<(std::ostream &os, const std::vector<T>& v) {
  os << "{";
  for(size_t i = 0; i < v.size(); ++i) {
    os << v[i];
    if(i != v.size()-1) os << ", ";
  }
  os << "}";
  return os;
}

template<typename T>
std::string vectors_are_unequal_string(std::vector<T>& a, std::vector<T>& b) {
  std::ostringstream os;
  os << a << " != " << b;
  return os.str();
}

#define ASSERT_VECTORS_PREFIX_EQ(expected, actual)                          \
  for(size_t i = 0; i < std::min(expected.size(), actual.size()); ++i) {    \
    if(expected[i] != actual[i]) {                                          \
      UNEQUAL(expected, actual)                                             \
    }                                                                       \
  }

#define ASSERT_VECTORS_EQ(expected, actual)                                 \
  if(expected.size() != actual.size()) {                                    \
    UNEQUAL(expected, actual)                                               \
  }                                                                         \
  ASSERT_VECTORS_PREFIX_EQ(expected, actual);

// --- tests ---

TEST(bigint_add) {
  BigInt x = 3, y = 4, z = 7;
  x += y;
  ASSERT_EQ(z, x);
}

TEST(bigint_sub) {
  BigInt x = 3, y = 4, z = 1;
  y -= x;
  ASSERT_EQ(z, y);
}

TEST(bigint_mul) {
  BigInt x = 3, y = 4, z = 9;
  x *= 3;
  ASSERT_EQ(z, x);
}

TEST(bigint_constructor) {
  BigInt x = 10, z = 3;
  BigInt y = x;
  y -= z;
  ASSERT_EQ(BigInt(10), x);
  ASSERT_EQ(BigInt(7), y);
}

TEST(add_factorial_factors) {
  std::vector<int> x = permutations::add_factorial_factors(6);
  std::vector<int> y = {4, 2, 1};
  ASSERT_VECTORS_PREFIX_EQ(y, x);
}

TEST(sub_factors) {
  std::vector<int> a = {1, 2, 3}, b = {0, 2, 1};
  std::vector<int> c = {1, 0, 2};
  permutations::sub_factors(a, b);

  ASSERT_VECTORS_PREFIX_EQ(c, a);
}

TEST(calculate_permutations) {
  std::vector<int> c = {2, 2};
  std::vector<int> c2 = {3, 3, 4};
  ASSERT_EQ(BigInt(6), permutations::calculate_permutations_multiset(c));
  ASSERT_EQ(BigInt(4200), permutations::calculate_permutations_multiset(c2))
}

TEST(unrank_multiset) {
  std::vector<int> a1 = {1, 0, 0, 1};
  std::vector<int> v1 = permutations::unrank_multiset(BigInt(3), {2, 2});
  ASSERT_VECTORS_EQ(a1, v1);

  std::vector<int> a2 = {1, 1, 0, 0};
  std::vector<int> v2 = permutations::unrank_multiset(BigInt(5), {2, 2});
  ASSERT_VECTORS_EQ(a2, v2);

  std::vector<int> a3 = {1, 0, 1, 0};
  std::vector<int> v3 = permutations::unrank_multiset(BigInt(4), {2, 2});
  ASSERT_VECTORS_EQ(a3, v3);

  std::vector<int> a4 = {3, 2, 1, 0};
  std::vector<int> v4 = permutations::unrank_multiset(BigInt(23), {1, 1, 1, 1});
  ASSERT_VECTORS_EQ(a4, v4);
}

// ---

int main() {
  for(auto& test : getTests()) {
    std::cout << "Running " + test.name + "... ";
    try {
      test.func();
      std::cout << "\e[0;32m[OK]\e[0m\n";
    } catch(const AssertionFailed& e) {
      std::cout << "\e[0;31m[FAIL]\n";
      std::cout << e.what() << "\e[0m\n";
    } catch(const std::exception& e) {
      std::cout << "\e[0;31m[FAIL]\n";
      std::cout << e.what() << "\e[0m\n";
    }
  }
  return 0;
}
