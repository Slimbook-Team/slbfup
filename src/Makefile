OUT := fup

CC := g++$(SRC_FILES)

SRC_FILES := cli.cpp cmd.cpp comp.cpp dl.cpp file.cpp dev.cpp

DEBUG :=

CC_FLAGS := -O2
LIBS := -lcurl -larchive -lslimbook

ifeq ($(DEBUG), 1)
	CC_FLAGS += -DDEBUG -g3
endif

all: compile

compile:
	@echo "Compiling"
	@$(CC) $(CC_LIB) $(CC_FLAGS) $(SRC_FILES) -o $(OUT) $(LIBS)

clean:
	@rm $(OUT)

.PHONY := all
