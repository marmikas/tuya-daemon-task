TARGET = tuya-daemon

SDK_DIR = tuya-sdk
SDK_BUILD_DIR = $(SDK_DIR)/build
SDK_LIB_DIR = $(SDK_BUILD_DIR)/lib

CPPFLAGS = -Iinclude -I$(SDK_DIR)/include  -I$(SDK_DIR)/utils -I$(SDK_DIR)/interface -I$(SDK_DIR)/middleware 
CFLAGS = -Wall -Wextra -Werror $(CPPFLAGS)
LDFLAGS = -L$(SDK_LIB_DIR) -Wl,-rpath,'$$ORIGIN/$(SDK_LIB_DIR)'


LDLIBS = -llink_core -lutils_modules -lmiddleware_implementation -lplatform_port

SRC = $(wildcard src/*.c)
OBJ = $(SRC:src/%.c=build/%.o)

.PHONY: all sdk clean

all: sdk $(TARGET)

sdk:
	cmake -S $(SDK_DIR) -B $(SDK_BUILD_DIR)
	cmake --build $(SDK_BUILD_DIR) -j$$(nproc)


$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LDFLAGS) $(LDLIBS)

build/%.o: src/%.c
	mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build $(TARGET) $(SDK_BUILD_DIR)