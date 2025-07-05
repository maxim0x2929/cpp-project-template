#include "test_app.hpp"

int main(int argc, char** argv) {
    return TestManager::get().run_tests();
}

static TestManagerDestroyer destroyer;
TestManager* TestManager::instance = &TestManager::get();