CC := gcc

INCLUDES := -I./include

CFLAGS := -Wall -O2
CFLAGS += $(INCLUDES)
LDFLAGS := -L./
LDLIBS := -ladd

TARGET = rss_client

SRCS = main.c
OBJS = main.o lib_add.o

.PHONY: all clean

all: $(TARGET)
	
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ $(LDLIBS) -o $@

%

clean:
	rm -rf $(TARGET) *.o
