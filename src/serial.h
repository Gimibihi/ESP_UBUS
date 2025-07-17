#include "utils.h"

char *sensor_get_send(int pin, char *port_name, char* model, char* sensor);
int port_list(Port **port_names);
void turn_on_off(int pin, char *port_name, char* cmd);