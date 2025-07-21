#include <cjson/cJSON.h>
#include <stdio.h>
#include <stdlib.h>
#include "utils.h"

void parse_json(char *string, double *humidity, double *temp){
    const cJSON *data = NULL;
    const cJSON *tmp = NULL;
    const cJSON *humid = NULL;
    cJSON *json = cJSON_Parse(string);
    if (json == NULL){
        printf("Failed to parse json from sensor");
        return;
    }
    data = cJSON_GetObjectItemCaseSensitive(json, "data");
    if (!cJSON_IsObject(data)) {
        printf("No 'data' object found in JSON\n");
        cJSON_Delete(json);
        return;
    }
    humid = cJSON_GetObjectItemCaseSensitive(data, "humidity");
    if(cJSON_IsNumber(humid) && (humid->valuedouble != 0)){
        *humidity = humid->valuedouble;
    }
    tmp = cJSON_GetObjectItemCaseSensitive(data, "temperature");
    if(cJSON_IsNumber(tmp) && (tmp->valuedouble != 0)){
        *temp = tmp->valuedouble;
    }
    cJSON_Delete(json);
}

void delete_list(Port **list){
    Port *toDelete = *list;
    while (toDelete != NULL){
        *list = (*list)->Next;
        free(toDelete);
        toDelete = *list;
    }
    *list = NULL;
}