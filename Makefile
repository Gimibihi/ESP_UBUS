CC := gcc
CFLAGS := -Wall -Wextra -O2

LIBS := -lubus -lubox -lserialport -lblobmsg_json -lcjson

SRC := src

SRC_FILES := $(wildcard $(SRC)/*.c)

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
	rm -f $(SRC)/*.o $(OUT)
