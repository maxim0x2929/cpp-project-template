# C++ Projetc Template
Simple and minimalistic C++ project templet to kickstart a project.

## Style guide
https://google.github.io/styleguide/cppguide.html

### files 
hello.cpp
hello.hpp
hello_world.hpp

### Classes

### Functions

### Vriables

## Prerequisite
```
sudo apt-get install -y astyle
sudo apt-get install -y cppcheck
```

## Initiate project
```
make init
```

## Compile code
```
make build
```

## Run code
```
make run
```

## Clean
```
make clean
```


## Unit tests
Create a hpp unit test file starting with Test_<>.
Include the TestBase.hpp in your test file.
define the unit test file with the macro UNIT_TEST(<>)
Creat as many tests as youd like with macro TEST(<>), note that the name must be a valid function name and be unique
include you file in the main.cpp file at the top #inlcude "Test_<>.hpp"
Run the tests using the make command unit-test

## Format
```
make format
```

## Analyse
```
make analyse
```

## Git workflow

### How to commit changes
```
git add <>
git commit -m "<commit message>"
git push
```

### How to update
```
git pull
```

### Create branch
```
git checkout -b "<branch name>"
or
git branch <branch name>
git checkout <branch name>
```

### How to merge branch
```
git checkout main
git pull
git merge -m "<merge message>" <branch name>
git push
```

## Naming convention

Branches should be named dev/\<branch name\> \
cpp and hpp