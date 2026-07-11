# MAKE FLAGS
# MAKEFLAGS += --jobs=4

# COMPILER
#  -Wall	- This flag is used to turn on most compiler warnings
#  -Werror	- Every warning is treated as an error
#  -Ox		- These options control various sorts of optimizations like -O0, -Os etc...
#			  https://gcc.gnu.org/onlinedocs/gcc/Optimize-Options.html
#  -pipe	- Use pipes rather than temporary files for communication between the various 
#			  stages of compilation (compile speed optimization).
CXX = g++
STD = std=c++20
CXXFLAGS = -$(STD) -Wall -Werror -O0 -pipe

#############
#### APP ####
#############
APP = app.exe
DIR = src
OBJDIR = build/source_obj
SRC := $(shell find $(DIR) -type f -name "*.cpp")
OBJ := $(subst $(DIR),$(OBJDIR),$(SRC:.cpp=.o))

# App object files usable by tests (everything except main.o, which defines its
# own main() and would clash with the test runner's main()).
APP_LIB_OBJ := $(filter-out $(OBJDIR)/main.o,$(OBJ))

$(OBJDIR)/%.o: $(DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(APP): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

####################
#### UNIT TESTS ####
####################
UTEST = unit-tests.out
TESTDIR = tests
TESTOBJDIR = build/test_obj
TEST := $(shell find $(TESTDIR) -type f -name "*.cpp")
TESTOBJ := $(subst $(TESTDIR),$(TESTOBJDIR),$(TEST:.cpp=.o))

$(TESTOBJDIR)/%.o: $(TESTDIR)/%.cpp
	@$(CXX) $(CXXFLAGS) -I$(DIR) -c $< -o $@

$(UTEST): $(TESTOBJ) $(APP_LIB_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

###################
#### DEP CHECKS ###
###################
check-cppcheck:
	@command -v cppcheck >/dev/null 2>&1 || echo "Warning: cppcheck not found"

check-astyle:
	@command -v astyle >/dev/null 2>&1 || echo "Warning: astyle not found"

check-deps: check-cppcheck check-astyle

###################
#### FUNCTIONS ####
###################
init: check-deps
	mkdir -p build build/source_obj build/test_obj

build: $(APP)

run: $(APP)
	@./$(APP)

clean:
	rm -rf $(OBJDIR)/*.o $(TESTOBJDIR)/*.o
	rm -f $(APP) $(UTEST)

unit-tests: $(UTEST)
	@./$(UTEST)

analyse: check-cppcheck
	@cppcheck --enable=all --inconclusive --$(STD) --quiet \
	--suppress=unusedFunction --suppress=missingInclude \
	--suppress=missingIncludeSystem --suppress=checkersReport \
	$(DIR)/*.cpp $(DIR)/*.hpp \
	$(TESTDIR)/*.cpp $(TESTDIR)/*.hpp

format: check-astyle
	@astyle --style=google --indent=spaces=4 --suffix=none \
	$(DIR)/*.cpp $(DIR)/*.hpp \
	$(TESTDIR)/*.cpp $(TESTDIR)/*.hpp
