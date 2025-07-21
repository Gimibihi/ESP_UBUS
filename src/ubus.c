#include <libubus.h>
#include <libubox/blobmsg_json.h>
#include <libserialport.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <cjson/cJSON.h>

#include "utils.h"
#include "serial.h"

static int on(struct ubus_context *ctx, struct ubus_object *obj, struct ubus_request_data *req,
            const char *method, struct blob_attr *msg);
static int off(struct ubus_context *ctx, struct ubus_object *obj, struct ubus_request_data *req,
            const char *method, struct blob_attr *msg);
static int devices_get(struct ubus_context *ctx, struct ubus_object *obj, struct ubus_request_data *req,
            const char *method, struct blob_attr *msg);
static int sensor_data_get(struct ubus_context *ctx, struct ubus_object *obj, struct ubus_request_data *req,
            const char *method, struct blob_attr *msg);

enum {
    PORT_VALUE,
    PIN_VALUE,
    __MAX
};

static const struct blobmsg_policy on_off_policy[] = {
    [PORT_VALUE] = { .name = "port", .type = BLOBMSG_TYPE_STRING},
    [PIN_VALUE] = { .name = "pin", .type = BLOBMSG_TYPE_INT32}
};

enum {
    SENSOR_PORT_VALUE,
    SENSOR_PIN_VALUE,
    SENSOR_MODEL,
    SENSOR,
    __SENSOR_MAX
};

static const struct blobmsg_policy sensor_get_policy[__SENSOR_MAX] = {
    [SENSOR_PORT_VALUE] = { .name = "port", .type = BLOBMSG_TYPE_STRING},
    [SENSOR_PIN_VALUE] = { .name = "pin", .type = BLOBMSG_TYPE_INT32},
    [SENSOR_MODEL] = { .name = "model", .type = BLOBMSG_TYPE_STRING},
    [SENSOR] = { .name = "sensor", .type = BLOBMSG_TYPE_STRING}
};

static const struct ubus_method esp_methods[] = {
    UBUS_METHOD_NOARG("get_devices", devices_get),
    UBUS_METHOD("on", on, on_off_policy),
    UBUS_METHOD("off", off, on_off_policy),
    UBUS_METHOD("get_sensor", sensor_data_get, sensor_get_policy)
};

static struct ubus_object_type esp_object_type = 
    UBUS_OBJECT_TYPE("ESP", esp_methods);

static struct ubus_object esp_object = {
    .name = "ESP",
    .type = &esp_object_type,
    .methods = esp_methods,
    .n_methods = ARRAY_SIZE(esp_methods)
};

static int on(struct ubus_context *ctx, struct ubus_object *obj, struct ubus_request_data *req,
            const char *method, struct blob_attr *msg){
    struct blob_attr *tb[__MAX];
    blobmsg_parse(on_off_policy, __MAX, tb, blob_data(msg), blob_len(msg));
    int pin = blobmsg_get_u32(tb[PIN_VALUE]);
    char *port = blobmsg_get_string(tb[PORT_VALUE]);
    char data[256];
    sprintf(data,"{\"action\": \"%s\", \"pin\": %d}", "on", pin);
    char *buf = sensor_get_send_command(pin, port, data);
    free(buf);
    return 0;
}

static int off(struct ubus_context *ctx, struct ubus_object *obj, struct ubus_request_data *req,
            const char *method, struct blob_attr *msg){
    struct blob_attr *tb[__MAX];
    blobmsg_parse(on_off_policy, __MAX, tb, blob_data(msg), blob_len(msg));
    int pin = blobmsg_get_u32(tb[PIN_VALUE]);
    char *port = blobmsg_get_string(tb[PORT_VALUE]);
    char data[256];
    sprintf(data,"{\"action\": \"%s\", \"pin\": %d}", "off", pin);
    sensor_get_send_command(pin, port, data);

    return 0;    
}

static int devices_get(struct ubus_context *ctx, struct ubus_object *obj, struct ubus_request_data *req,
            const char *method, struct blob_attr *msg){
    Port *port_names;
    
    if(port_list(&port_names) < 0){
        printf("couldn't retrieve list");
        return -1;
    }
    struct blob_buf b = {};
    blob_buf_init(&b,0);
    void * cookie = blobmsg_open_array(&b, "ports");
    while(port_names){
        void *tbl = blobmsg_open_table(&b, NULL);
        blobmsg_add_string(&b, "name", port_names->port_name);
        blobmsg_add_string(&b, "vendor", port_names->vendor_id);
        blobmsg_add_string(&b, "product", port_names->product_id);
        blobmsg_close_table(&b,tbl);
        port_names = port_names->Next;
    }
    blobmsg_close_array(&b, cookie);
    free(port_names);
    return ubus_send_reply(ctx, req, b.head);
}



static int sensor_data_get(struct ubus_context *ctx, struct ubus_object *obj, struct ubus_request_data *req,
            const char *method, struct blob_attr *msg){
    struct blob_attr *tb[__SENSOR_MAX];
    blobmsg_parse(sensor_get_policy, __SENSOR_MAX, tb, blob_data(msg), blob_len(msg));
    int pin = blobmsg_get_u32(tb[SENSOR_PIN_VALUE]);
    char *port = blobmsg_get_string(tb[SENSOR_PORT_VALUE]);
    char *model = blobmsg_get_string(tb[SENSOR_MODEL]);
    char *sensor = blobmsg_get_string(tb[SENSOR]);
    char data[256];
    sprintf(data,"{\"action\": \"get\", \"sensor\": \"%s\", \"pin\": %d, \"model\": \"%s\"}", sensor, pin, model);
    char *sensorJSON = sensor_get_send_command(pin, port, data);
    double humid = 0, temp = 0;
    parse_json(sensorJSON, &humid, &temp);
    struct blob_buf b = {};
    if(humid >= 0 && temp >= 0){
        blob_buf_init(&b,0);
        char hum[6], tmp[6];
        sprintf(hum,"%.2f",humid);
        sprintf(tmp,"%.2f",temp);
        void *tbl = blobmsg_open_table(&b, "sensor_data");
        blobmsg_add_string(&b, "temperature",tmp);
        blobmsg_add_string(&b, "humidity", hum);
        blobmsg_close_table(&b, tbl);
    }
    else{
        free(sensorJSON);
        return -1;
    }
    free(sensorJSON);
    return ubus_send_reply(ctx, req, b.head);
}

void strt_ubus(struct ubus_context *ctx){
    ubus_add_uloop(ctx);
    ubus_add_object(ctx, &esp_object);
    uloop_run();
}