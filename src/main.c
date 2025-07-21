#include <libubus.h>
#include <libubox/blobmsg_json.h>
#include <libserialport.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <cjson/cJSON.h>

#include "utils.h"
#include "serial.h"
#include "ubus.h"


int main(int argc, char **argv){
    struct ubus_context *ctx;

    uloop_init();

    ctx = ubus_connect(NULL);
    if(!ctx){
        fprintf(stderr, "Failed to connect to ubus\n");
        return -1;
    }
    strt_ubus(ctx);
    ubus_free(ctx);
    uloop_done();

    return 0;
}