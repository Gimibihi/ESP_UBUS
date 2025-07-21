#include "utils.h"

char *sensor_get_send_command(int pin, char *port_name, char data[256]);
int port_list(Port **port_names);