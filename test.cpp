#include<exception>
#include<string>
#include<functional>
#include<iostream>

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

#define TEST(name) \
  void name(); \
  struct name##_registrar { \
      name##_registrar() { getTests().push_back({#name, name}); } \
  } name##_registrar_instance; \
  void name()

#define ASSERT_EQ(expected, actual) \
    if ((expected) != (actual)) { \
        throw AssertionFailed("Assertion failed: " #expected " == " #actual \
                              ", " + std::to_string(expected) + " != " + std::to_string(actual)); \
    }

#define ASSERT(e) \
  if(!e) { \
    throw AssertionFailed(e "is false"); \
  } \

// --- tests ---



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
    }
  }
  return 0;
}
