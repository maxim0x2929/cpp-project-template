#include "unit_test_framework.hpp"
#include "app.hpp"

UNIT_TEST(App);

TEST(test_HelloWorld) {
    ASSERT_EQUAL(App::hello_world(), std::string("Hello, World!"));
}
