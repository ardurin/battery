#include <dbus/dbus.h>
#include <stdio.h>
#include <stdlib.h>

static DBusConnection *connection;
static DBusError error;

int DBUS_connect() {
	dbus_error_init(&error);
	connection = dbus_bus_get(DBUS_BUS_SESSION, &error);
	if (dbus_error_is_set(&error) || !connection) {
		return -1;
	}
	return 0;
}

int DBUS_disconnect() {
	dbus_connection_unref(connection);
	return 0;
}

int DBUS_notification(int value) {
	DBusMessage *message = dbus_message_new_method_call(
		"org.freedesktop.Notifications",
		"/org/freedesktop/Notifications",
		"org.freedesktop.Notifications",
		"Notify"
	);
	if (!message) {
		return -1;
	}
	DBusMessageIter arguments;
	dbus_message_iter_init_append(message, &arguments);
	const char *application = "";
	dbus_message_iter_append_basic(&arguments, DBUS_TYPE_STRING, &application);
	unsigned int number = 0;
	dbus_message_iter_append_basic(&arguments, DBUS_TYPE_UINT32, &number);
	const char *icon = "gtk-dialog-info";
	dbus_message_iter_append_basic(&arguments, DBUS_TYPE_STRING, &icon);
	const char *summary = "Low battery";
	dbus_message_iter_append_basic(&arguments, DBUS_TYPE_STRING, &summary);
	char *body = malloc(24);
	sprintf(body, "Remaining battery: %u%%", value);
	dbus_message_iter_append_basic(&arguments, DBUS_TYPE_STRING, &body);
	DBusMessageIter actions;
	dbus_message_iter_open_container(&arguments, DBUS_TYPE_ARRAY, DBUS_TYPE_STRING_AS_STRING, &actions);
	dbus_message_iter_close_container(&arguments, &actions);
	DBusMessageIter hints;
	dbus_message_iter_open_container(
		&arguments,
		DBUS_TYPE_ARRAY,
		DBUS_DICT_ENTRY_BEGIN_CHAR_AS_STRING
		DBUS_TYPE_STRING_AS_STRING DBUS_TYPE_VARIANT_AS_STRING
		DBUS_DICT_ENTRY_END_CHAR_AS_STRING,
		&hints
	);
	dbus_message_iter_close_container(&arguments, &hints);
	int expiration = 3000;
	dbus_message_iter_append_basic(&arguments, DBUS_TYPE_INT32, &expiration);
	if (!dbus_connection_send(connection, message, NULL)) {
		return -1;
	}
	dbus_connection_flush(connection);
	dbus_message_unref(message);
	return 0;
}
