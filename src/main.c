#include "dbus.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define CHARGING     0
#define DISCHARGING  1

typedef struct {
	int power;
	int status;
} Battery;

static inline Battery get_battery() {
	int status = -1;
	FILE *stream = fopen("/sys/class/power_supply/BAT1/status", "r");
	if (stream != NULL) {
		char data = '\0';
		fread(&data, 1, 1, stream);
		fclose(stream);
		status = data == 'C' ? CHARGING : DISCHARGING;
	}

	int power = 101;
	stream = fopen("/sys/class/power_supply/BAT1/capacity", "r");
	if (stream != NULL) {
		char data[4] = {0};
		fread(data, 1, 4, stream);
		fclose(stream);
		power = atoi(data);
		power = power > 100 ? 100 : power;
	}

	Battery battery = { power, status };
	return battery;
}

static inline void console() {
	Battery battery = get_battery();
	printf("power: ");
	if (battery.power > 100) {
		puts("N/A");
	} else {
		printf("%d%%\n", battery.power);
	}
	printf("status: ");
	if (battery.status == CHARGING) {
		puts("charging");
	} else if (battery.status == DISCHARGING) {
		puts("discharging");
	} else {
		puts("N/A");
	}
}

static inline void notification() {
	Battery battery = get_battery();
	if (battery.status == DISCHARGING && battery.power < 15) {
		if (DBUS_connect() < 0) {
			fprintf(stderr, "Error: failed to open D-Bus connection\n");
			return;
		}
		if (DBUS_notification(battery.power) < 0) {
			fprintf(stderr, "Error: failed to send notification\n");
		}
		DBUS_disconnect();
	}
}

int main(int size, char **arguments) {
	if (size == 2 && strcmp(arguments[1], "--daemon") == 0) {
		while (1) {
			notification();
			sleep(60);
		}
	} else if (size == 1) {
		console();
	} else {
		puts("Usage: battery [--daemon]");
	}
}
