#include <libserialport.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "utils.h"

/* Helper function for error handling. */
int check(enum sp_return result)
{
	/* For this example we'll just exit on any error by calling abort(). */
	char *error_message;

	switch (result) {
	case SP_ERR_ARG:
		printf("Error: Invalid argument.\n");
		abort();
	case SP_ERR_FAIL:
		error_message = sp_last_error_message();
		printf("Error: Failed: %s\n", error_message);
		sp_free_error_message(error_message);
		abort();
	case SP_ERR_SUPP:
		printf("Error: Not supported.\n");
		abort();
	case SP_ERR_MEM:
		printf("Error: Couldn't allocate memory.\n");
		abort();
	case SP_OK:
	default:
		return result;
	}
}

int port_list(Port **port_names){
    struct sp_port **port_list;
    Port *head = NULL;

    enum sp_return result = sp_list_ports(&port_list);

    if (result != SP_OK) {
        printf("sp_list_ports() failed!\n");
        return -1;
    }

    int i;
    for(i=0; port_list[i] != NULL; i++){
        struct sp_port *port = port_list[i];
        Port *tmp = malloc(sizeof(Port));
        int usb_vid, usb_pid;
        char pid[128], vid[128];
        sp_get_port_usb_vid_pid(port, &usb_vid, &usb_pid);
        sprintf(pid, "%x",usb_pid);
        sprintf(vid, "%x",usb_vid);
        if(strcmp(pid,"ea60") == 0 && strcmp(vid,"10c4") == 0){
            strncpy(tmp->port_name,sp_get_port_name(port),sizeof(tmp->port_name)-1);
            strncpy(tmp->product_id, pid,sizeof(tmp->product_id)-1);
            strncpy(tmp->vendor_id, vid,sizeof(tmp->vendor_id)-1);
            tmp->Next = head;
            head = tmp;
        }
    }
    *port_names = head;
    sp_free_port_list(port_list);
    return 0;
}

char *sensor_get_send_command(int pin, char *port_name, char data[256]){
    struct sp_port *port;
    check(sp_get_port_by_name(port_name, &port));
    check(sp_open(port, SP_MODE_READ_WRITE));
    check(sp_set_baudrate(port, 9600));
    check(sp_set_bits(port, 8));
    check(sp_set_parity(port, SP_PARITY_NONE));
    check(sp_set_stopbits(port, 1));
    check(sp_set_flowcontrol(port, SP_FLOWCONTROL_NONE));
    check(sp_blocking_write(port, data, strlen(data), 1000));

    char *buf = malloc(512);
    check(sp_blocking_read(port, buf, 512, 2000));

    check(sp_close(port));
    sp_free_port(port);
    return buf;
}