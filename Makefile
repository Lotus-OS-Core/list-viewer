# Li - Enhanced Directory Listing Tool
# Modern replacement for ls with colors, icons, and advanced features

CXX = g++
CXXFLAGS = -std=c++20 -O2 -Wall -Wextra -Wpedantic
TARGET = li
SRC_DIR = src
OBJ_DIR = obj

# Source files
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SOURCES))

# Directories
DOC_DIR = doc
COMPLETION_DIR = $(DOC_DIR)/completion

.PHONY: all clean install uninstall test man docs

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

install: $(TARGET)
	# Install binary
	install -Dm755 $(TARGET) $(DESTDIR)/usr/local/bin/li
	# Install man page
	install -Dm644 $(DOC_DIR)/li.1 $(DESTDIR)/usr/local/share/man/man1/li.1
	# Install completion scripts
	install -Dm644 $(COMPLETION_DIR)/li.bash $(DESTDIR)/usr/share/bash-completion/completions/li
	install -Dm644 $(COMPLETION_DIR)/li.zsh $(DESTDIR)/usr/share/zsh/site-functions/_li
	# Update man database
	@if command -v mandb >/dev/null 2>&1; then mandb -q 2>/dev/null || true; fi

uninstall:
	rm -f $(DESTDIR)/usr/local/bin/li
	rm -f $(DESTDIR)/usr/local/share/man/man1/li.1
	rm -f $(DESTDIR)/usr/share/bash-completion/completions/li
	rm -f $(DESTDIR)/usr/share/zsh/site-functions/_li
	@if command -v mandb >/dev/null 2>&1; then mandb -q 2>/dev/null || true; fi

test: $(TARGET)
	@echo "Running basic tests..."
	@echo "Test 1: List current directory"
	./li
	@echo ""
	@echo "Test 2: List with long format"
	./li -l
	@echo ""
	@echo "Test 3: List with colors and icons"
	./li --color=always
	@echo ""
	@echo "Tests completed!"

man: $(DOC_DIR)/li.1
	@echo "Man page is ready at $(DOC_DIR)/li.1"
	@echo "View with: man ./$(DOC_DIR)/li.1"

docs: man
	@echo "Documentation generated successfully!"

# Debug build
debug: CXXFLAGS = -std=c++20 -g -O0 -Wall -Wextra -Wpedantic -DDEBUG
debug: clean $(TARGET)

# Release build with maximum optimization
release: CXXFLAGS = -std=c++20 -O3 -Wall -Wextra -Wpedantic -DNDEBUG
release: clean $(TARGET)

# Show help
help:
	@echo "Li - Enhanced Directory Listing Tool"
	@echo ""
	@echo "Targets:"
	@echo "  all         - Build the li binary (default)"
	@echo "  clean       - Remove build artifacts"
	@echo "  install     - Install li system-wide"
	@echo "  uninstall   - Remove li from system"
	@echo "  test        - Run basic functionality tests"
	@echo "  man         - Verify man page"
	@echo "  docs        - Generate documentation"
	@echo "  debug       - Build with debug symbols"
	@echo "  release     - Build with maximum optimization"
	@echo "  help        - Show this help message"
