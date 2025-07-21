#ifndef UTILS_H
#define UTILS_H
typedef struct Port{
    char port_name[128];
    char vendor_id[128];
    char product_id[128];
    struct Port *Next;
} Port;

void parse_json(char *string, double *humidity, double *temp);
void delete_list(Port **list);
#endif