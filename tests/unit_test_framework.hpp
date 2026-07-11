#pragma once
#include <utility>
#include <vector>
#include <string>
#include <iostream>
#include <map>
#include <sstream>

// Colors for pretty printing
#define RED "\e[10;31m"
#define GREEN "\e[0;32m"
#define BOLD "\e[1;37m"
#define RESET "\e[0m"

// Macros that will be used in the unit tests
#define UNIT_TEST(name)                                                       \
    static TestBase register_##name(#name, __FILE__)

#define TEST(name)                                                            \
    static void name();                                                       \
    static TestRegisterer register_##name(#name, name);                       \
    static void name()

#define ASSERT_EQUAL(first, second)                                           \
    assert_equal((first), (second), __LINE__,                                 \
                 "ASSERT_EQUAL(" #first ", " #second ")");

#define ASSERT_NOT_EQUAL(first, second)                                       \
    assert_not_equal((first), (second), __LINE__,                             \
                     "ASSERT_NOT_EQUAL(" #first ", " #second ")");

#define ASSERT_TRUE(value)                                                    \
    assert_true((value), __LINE__, "ASSERT_TRUE(" #value ")");

#define ASSERT_FALSE(value)                                                   \
    assert_false((value), __LINE__, "ASSERT_FALSE(" #value ")");


using Test_func_t = void (*)();

class TestFailure {
  public:
    TestFailure(std::string reason, int line_number, const char* assertion_text)
        : reason_m(std::move(reason)), line_number_m(line_number),
          assertion_text_m(assertion_text) {}

    std::string pretty_print() const {
        std::ostringstream test_failure;
        test_failure << "        └─ line " << line_number_m
                     << ": " << assertion_text_m
                     << "; " << reason_m << std::endl;
        return  test_failure.str();
    }

  private:
    std::string reason_m;
    int line_number_m;
    const char* assertion_text_m;
};

class TestObject {
  public:
    TestObject(const std::string& name, const std::string& file)
        : class_name(name), file_name(file), NrPassedTests(0),
          NrFailedTests(0), NrSkippedTests(0) {}

    void add(const std::string& test_name, Test_func_t test) {
        unit_tests.insert(std::make_pair(test_name, test));
    }

    bool run() {
        bool allTestsPassed = true;
        std::ostringstream start;
        start << "---------- start of "
              << BOLD << file_name << RESET
              << " ----------" << std::endl;
        std::cout << start.str();
        for (auto test : unit_tests) {
            std::string tmp = test.first;
            tmp.erase(0, 5);
            tmp = class_name + "::" + tmp;
            try {
                test.second();
                ++NrPassedTests;
                std::cout << GREEN << "PASS" << RESET << " : "
                          << tmp << std::endl;
            } catch (TestFailure& e) {
                ++NrFailedTests;
                std::cout << RED << "FAIL" << RESET << " : "
                          << tmp << std::endl;
                std::cout << e.pretty_print();
                allTestsPassed = false;
            }
        }
        std::cout << "Totals: " << NrPassedTests << " passed, "
                  << NrFailedTests << " failed, "
                  << NrSkippedTests << " skipped" << std::endl << std::endl;
        return allTestsPassed;
    }

  private:
    std::string class_name;
    std::string file_name;
    std::map<std::string,Test_func_t> unit_tests;

    int NrPassedTests;
    int NrFailedTests;
    int NrSkippedTests;
};

class TestManager {
    friend class TestManagerDestroyer;
  public:
    TestManager() : current_class(""), exitCode(0) {}
    ~TestManager() { }

    static TestManager& get() {
        if (not instance) {
            instance = new TestManager;
        }
        return *instance;
    }

    void set(const std::string& class_name, const std::string& file_name) {
        if (!test_objects.contains(class_name)) {
            test_objects.insert(std::make_pair(class_name, TestObject(class_name, file_name)));
        }
        current_class = class_name;
    }

    void add_test(const std::string& test_name, Test_func_t test) {
        if (!test_objects.contains(current_class)) {
            std::cout << "No class" << std::endl;
            return;
        }
        test_objects.at(current_class).add(test_name, test);
    }

    int run_tests() {
        bool allTestsPassed = true;
        for (auto object : test_objects) {
            if (!object.second.run()) {
                allTestsPassed = false;
            }
        }
        return allTestsPassed == false ? 1 : 0;
    }

  private:
    static TestManager* instance;
    std::string current_class;
    std::map<std::string, TestObject> test_objects;

    int exitCode;
};

class TestManagerDestroyer {
  public:
    ~TestManagerDestroyer() {
        delete TestManager::instance;
    }
};

class TestRegisterer {
  public:
    TestRegisterer(const std::string& test_name, Test_func_t test) {
        TestManager::get().add_test(test_name, test);
    }
};

class TestBase {
  public:
    TestBase(const std::string& class_name, const std::string& file_name) {
        TestManager::get().set(class_name, file_name);
    }
};


/* ************************************************************************** */
/* *********************** ASSERT HELPER FUNCTIONS ************************** */
/* ************************************************************************** */

// Template logic to produce a static assertion failure when comparing
// incomparable types.
template <typename First, typename Second, typename = void>
struct is_equality_comparable : std::false_type {};

template <typename First, typename Second>
using enable_if_equality_comparable = std::enable_if_t<
                                      // First and Second must support both == and != and yield bool.
                                      std::is_same_v<bool, decltype(std::declval<First>() == std::declval<Second>())> and
                                      std::is_same_v<bool, decltype(std::declval<First>() != std::declval<Second>())> and
                                      // ...and at least one is not a raw array (arrays decay misleadingly).
                                      (not std::is_array_v<std::remove_reference_t<First>> or
                                       not std::is_array_v<std::remove_reference_t<Second>>),
                                      void>;

template <typename First, typename Second>
struct is_equality_comparable<First, Second,
           enable_if_equality_comparable<First, Second>>
           : std::true_type {};

// Overloads for equality comparisons.
template <typename First, typename Second>
bool safe_equals_helper(const First& first, const Second& second) {
    return first == second;
}

template <typename First, typename Second>
bool safe_not_equals_helper(const First& first, const Second& second) {
    return first != second;
}

// Allow size_t to correctly be compared to int.
inline bool safe_equals_helper(std::size_t first, int second) {
    return std::cmp_equal(first, second);;
}
inline bool safe_equals_helper(int first, std::size_t second) {
    return std::cmp_equal(first, second);;
}
inline bool safe_not_equals_helper(std::size_t first, int second) {
    return std::cmp_not_equal(first, second);
}
inline bool safe_not_equals_helper(int first, std::size_t second) {
    return std::cmp_not_equal(first, second);
}

// Allow unsigned int to correctly be compared to int.
inline bool safe_equals_helper(unsigned int first, int second) {
    return std::cmp_equal(first, second);
}
inline bool safe_equals_helper(int first, unsigned int second) {
    return std::cmp_equal(first,second);
}
inline bool safe_not_equals_helper(unsigned int first, int second) {
    return std::cmp_not_equal(first, second);
}
inline bool safe_not_equals_helper(int first, unsigned int second) {
    return std::cmp_not_equal(first, second);
}

template <typename First, typename Second, typename = void>
struct safe_equals {
    static_assert(is_equality_comparable<First, Second>::value,
                  "types cannot be compared with == and !=");
    static bool equals(const First& first, const Second& second) {
        return safe_equals_helper(first, second);
    }
    static bool not_equals(const First& first, const Second& second) {
        return safe_not_equals_helper(first, second);
    }
};

/* ************************************************************************** */
/* **************************** ASSERT FUNCTIONS **************************** */
/* ************************************************************************** */

template <typename First, typename Second>
void assert_equal(First&& first, Second&& second, int line_number,
                  const char* assertion_text) {
    if (safe_equals<First, Second>::equals(first, second)) {
        return;
    }
    std::ostringstream reason;
    reason << "Expected " << second << ", but was " << first;
    throw TestFailure(reason.str(), line_number, assertion_text);
}

template <typename First, typename Second>
void assert_not_equal(First&& first, Second&& second, int line_number,
                      const char* assertion_text) {
    if (safe_equals<First, Second>::not_equals(first, second)) {
        return;
    }
    std::ostringstream reason;
    reason << "Values unexpectedly equal";
    throw TestFailure(reason.str(), line_number, assertion_text);
}

inline void assert_true(bool value, int line_number, const char* assertion_text) {
    if (value) {
        return;
    }
    std::ostringstream reason;
    reason << "Expected true, but was false";
    throw TestFailure(reason.str(), line_number, assertion_text);
}

inline void assert_false(bool value, int line_number, const char* assertion_text) {
    if (not value) {
        return;
    }
    std::ostringstream reason;
    reason << "Expected false, but was true";
    throw TestFailure(reason.str(), line_number, assertion_text);
}
