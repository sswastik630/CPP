CXX := g++-15
CXXFLAGS := -std=c++17 -O2

# Select source at invocation: make FILE=foo.cpp
# If FILE is not provided or doesn't exist, auto-pick the first *.cpp
FILES := $(wildcard *.cpp)
FILE ?= main.cpp
ifeq ($(wildcard $(FILE)),)
  ifneq ($(FILES),)
    FILE := $(firstword $(FILES))
  else
    $(error No .cpp files found. Provide one with FILE=yourfile.cpp)
  endif
endif
SRC := $(FILE)
TARGET := $(basename $(notdir $(SRC)))

# Defaults for I/O convenience
IN ?= input.txt
OUT ?= output.txt

.PHONY: run clean debug

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	@if [ "$(O)" = "1" ] || [ "$(SAVE)" = "1" ]; then \
		echo "[run] $(TARGET) | Using $(IN) -> $(OUT)"; \
		./$(TARGET) < "$(IN)" > "$(OUT)"; \
	else \
		echo "[run] $(TARGET) | Using $(IN)"; \
		./$(TARGET) < "$(IN)"; \
	fi

.PHONY: run-save
run-save: O=1
run-save: run

debug: CXXFLAGS += -g -O0
debug: clean $(TARGET)

clean:
	rm -f $(TARGET)
