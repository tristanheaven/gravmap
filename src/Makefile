CFLAGS ?= -O2 -march=native
CFLAGS += -Wall
SRC = $(wildcard *.c)
HEADERS = $(wildcard *.h)
LIBS = -lm
STATIC = 0

ifeq ($(STATIC), 1)
	CFLAGS += -static $(shell pkg-config --static --cflags libpng)
	LIBS += $(shell pkg-config --static --libs libpng)
else
	CFLAGS += $(shell pkg-config --cflags libpng)
	LIBS += $(shell pkg-config --libs libpng)
endif

EMCC = emcc
EMCFLAGS = -O3 -Wall \
	-s ALLOW_MEMORY_GROWTH=1 \
	-s DYNAMIC_EXECUTION=0 \
	-s ENVIRONMENT=web \
	-s EXPORTED_FUNCTIONS=[_pngtile,_tilefree] \
	-s EXPORTED_RUNTIME_METHODS=[cwrap,HEAPU8,HEAPU32] \
	-s EXPORT_NAME=emscripten \
	-s MALLOC=emmalloc \
	-s MODULARIZE=1 \
	-s SINGLE_FILE=1 \
	-s STRICT=1 \
	-s USE_LIBPNG=1

all: gravmap gravmap.js

gravmap: $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRC) -o gravmap $(LIBS)

gravmap.js: $(SRC) $(HEADERS)
	$(EMCC) $(EMCFLAGS) $(SRC) -o gravmap.js

clean:
	rm -f gravmap
	rm -f gravmap.js
	rm -f gravmap.wasm
