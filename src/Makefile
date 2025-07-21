CFLAGS := -Wall -Wextra -O2 -fPIC

LIBS := -lubus -lubox -lserialport -lblobmsg_json -lcjson

SRC_FILES := $(wildcard *.c)

SRC_OBJS := $(SRC_FILES:.c=.o)

OBJS := $(UTILS_OBJS) $(SRC_OBJS)

OUT := ESP-UBUS

.PHONY: all clean

all:$(OUT)

$(OUT): $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^ $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(OUT)
