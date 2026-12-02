OUT := slbfup

CC := g++$(SRC_FILES)

SRC_FILES := cli.cpp cmd.cpp comp.cpp dl.cpp file.cpp dev.cpp json.cpp util.cpp slbfup.cpp

DEBUG := 1

CC_FLAGS := -O2
LIBS := -lcurl -larchive -lslimbook -ljson-c

ifeq ($(DEBUG), 1)
	CC_FLAGS := -DDEBUG -g

endif

LIBS_HEADERS := -I/usr/include/json-c

all: compile strip

compile:
	@echo "Compiling"
	@$(CC) $(CC_LIB) $(CC_FLAGS) $(SRC_FILES) $(LIBS_HEADERS) -o $(OUT) $(LIBS)

clean:
	@rm -rf $(OUT)
	
install: compile
	install -d $(DESTDIR)/usr/sbin/
	install -m 755 $(OUT) $(DESTDIR)/usr/sbin/

strip:
	@echo "Stripping"
	@strip --strip-unneeded $(OUT)

.PHONY := all
