# C++ Project Template

A simple and minimalistic C++ project template to kickstart your C++ development.
Includes a basic structure, style enforcement, static analysis, unit testing, and a convenient `Makefile` workflow.

---

## 📚 Style Guide

This project follows the [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html) to maintain consistent and clean code.

---

## ✅ Prerequisites

Before using this template, install the following tools:

```bash
sudo apt-get install -y astyle
sudo apt-get install -y cppcheck
```

---

## 🚀 Usage

### Initialize the Project

Sets up the initial folder structure (e.g., build directory, etc.)

```bash
make init
```

### Compile the Code

```bash
make build
```

### Run the Executable

```bash
make run
```

### Clean Build Files

```bash
make clean
```

---

## 🧪 Unit Tests

Unit tests are written using a simple macro-based testing framework included in the template.

### Creating a Test File

1. Create a new file named `Test_<YourTestName>.hpp`.

2. Include the base test header:

   ```cpp
   #include "TestBase.hpp"
   ```

3. Define your test suite using the `UNIT_TEST(<TestName>)` macro.

4. Add your test cases using the `TEST(<FunctionName>)` macro.

   * Names must be valid function names and must be unique.

### Example

```cpp
UNIT_TEST(MyMathTest)

TEST(Addition) {
    assert(2 + 2 == 4);
}

TEST(Subtraction) {
    assert(5 - 3 == 2);
}
```

5. Include your test file in `main.cpp` at the top:

```cpp
#include "Test_MyMathTest.hpp"
```

### Run Unit Tests

```bash
make unit-test
```

---

## 🎨 Format Code

Automatically format all source files using AStyle:

```bash
make format
```

---

## 🔍 Analyze Code

Run static analysis with Cppcheck:

```bash
make analyse
```

---

## 🌱 Git Workflow

### Create a Branch

```bash
git checkout -b "dev/<branch-name>"
```

or

```bash
git branch dev/<branch-name>
git checkout dev/<branch-name>
```

### Commit Changes

```bash
git add <file(s)>
git commit -m "<commit message>"
git push
```

### Update Local Repository

```bash
git pull
```

### Merge a Branch

```bash
git checkout main
git pull
git merge -m "<merge message>" dev/<branch-name>
git push
```

---

## 🧾 Naming Conventions

* **Branches**: `dev/<feature-or-topic-name>`
* **Files**: Use lowercase and underscore for filenames (e.g., `hello_world.hpp`)
* **Classes**: PascalCase (e.g., `HelloWorld`)
* **Variables/Functions**: camelCase (e.g., `printMessage`, `messageText`)
* **Constants**: UPPER\_CASE\_WITH\_UNDERSCORES (e.g., `MAX_BUFFER_SIZE`)