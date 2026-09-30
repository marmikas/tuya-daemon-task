CFLAGS = -Wall -Wextra -Werror -Iinclude -Ituya-sdk/include

LDFLAGS = -Ltuya-sdk/lib -Wl,-rpath,'$$ORIGIN/tuya-sdk/lib'

LDLIBS = -llink_core -lutils_modules -lmiddleware_implementation -lplatform_port

TARGET = tuya-daemon

SRC = $(wildcard src/*.c)
OBJ = $(SRC:src/%.c=build/%.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LDFLAGS) $(LDLIBS)

build/%.o: src/%.c
	@mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build $(TARGET)