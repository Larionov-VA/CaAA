FLAGS = -O2 -Wall -Wextra -DLOG -DVIZ
MAIN = Aho-Korasick.cpp
TARGET = Aho-Korasick
SOURCEDIR = src
BUILDDIR = build
DOTDIR = dot
PNGDIR = png

all: run

run: compile
	@./$(BUILDDIR)/$(TARGET)

build_dir:
	@mkdir -p $(BUILDDIR)
	@mkdir -p $(DOTDIR)
	@mkdir -p $(PNGDIR)

compile: build_dir
	@g++ $(SOURCEDIR)/$(MAIN) -o $(BUILDDIR)/$(TARGET) $(FLAGS)

clean:
	@rm -rf $(BUILDDIR)
	@rm -rf $(DOTDIR)
	@rm -rf $(PNGDIR)

.PHONY: all clean run compile build_dir