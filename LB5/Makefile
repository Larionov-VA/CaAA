FLAGS = -O2 -Wall -Wextra
MAIN = Aho-Korasick.cpp
TARGET = Aho-Korasick
SOURCEDIR = src
BUILDDIR = build

all: run

run: compile
	@./$(BUILDDIR)/$(TARGET)

build_dir:
	@mkdir -p $(BUILDDIR)

compile: build_dir
	@g++ $(SOURCEDIR)/$(MAIN) -o $(BUILDDIR)/$(TARGET) $(FLAGS)

clean:
	@rm -rf $(BUILDDIR)

.PHONY: all clean run compile build_dir