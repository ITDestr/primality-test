TARGET = prime_utils.out
CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -O3 -ffast-math
INCLUDES = -I/opt/homebrew/include
LIBS = -L/opt/homebrew/lib -lgmp -lgmpxx -lm
SOURCES = main.cpp
HEADERS = cli_parser.hpp config.hpp logger.hpp prime_utils.hpp

.PHONY: all clean help

all: $(TARGET)

run: $(TARGET)
	./$(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SOURCES) $(LIBS) -o $(TARGET)

clean:
	rm -f $(TARGET) *.o

# Optional: help target
help:
	@echo "Available targets:"
	@echo "  all     - Build the program"
	@echo "  clean   - Remove built files"
	@echo "  help    - Show this help message"
