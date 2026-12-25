#include <dbus/dbus.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define CALL_TIMEOUT_MS 500
#define NAME_CAPACITY 256
#define MAX_DEPTH 2

typedef struct {
    uint8_t *bytes;
    size_t capacity;
    size_t length;
} Writer;

/* A pair that does not fit is dropped whole, so the reader never sees a torn field. */
static void put_pair(Writer *out, const char *key, const char *value) {
    size_t key_size = strlen(key) + 1;
    size_t value_size = strlen(value) + 1;
    size_t room = out->capacity - out->length;
    if (key_size > room || value_size > room - key_size) return;
    memcpy(out->bytes + out->length, key, key_size);
    memcpy(out->bytes + out->length + key_size, value, value_size);
    out->length += key_size + value_size;
}

static void put_number(Writer *out, const char *key, int negative, uint64_t magnitude) {
    char digits[24];
    char *at = digits + sizeof digits;
    *--at = '\0';
    do {
        *--at = (char)('0' + magnitude % 10);
        magnitude /= 10;
    } while (magnitude > 0);
    if (negative) *--at = '-';
    put_pair(out, key, at);
}

static void put_dictionary(Writer *out, DBusMessageIter *array, int depth);

static void put_value(Writer *out, const char *key, DBusMessageIter *value, int depth) {
    DBusBasicValue basic;
    switch (dbus_message_iter_get_arg_type(value)) {
    case DBUS_TYPE_STRING:
    case DBUS_TYPE_OBJECT_PATH:
        dbus_message_iter_get_basic(value, &basic);
        put_pair(out, key, basic.str);
        break;
    case DBUS_TYPE_BOOLEAN:
        dbus_message_iter_get_basic(value, &basic);
        put_pair(out, key, basic.bool_val ? "1" : "0");
        break;
    case DBUS_TYPE_INT32:
        dbus_message_iter_get_basic(value, &basic);
        put_number(out, key, basic.i32 < 0, basic.i32 < 0 ? -(uint64_t)basic.i32 : (uint64_t)basic.i32);
        break;
    case DBUS_TYPE_UINT32:
        dbus_message_iter_get_basic(value, &basic);
        put_number(out, key, 0, basic.u32);
        break;
    case DBUS_TYPE_INT64:
        dbus_message_iter_get_basic(value, &basic);
        put_number(out, key, basic.i64 < 0, basic.i64 < 0 ? -(uint64_t)basic.i64 : (uint64_t)basic.i64);
        break;
    case DBUS_TYPE_UINT64:
        dbus_message_iter_get_basic(value, &basic);
        put_number(out, key, 0, basic.u64);
        break;
    case DBUS_TYPE_VARIANT:
    case DBUS_TYPE_ARRAY: {
        if (depth >= MAX_DEPTH * 2) break;
        DBusMessageIter inner;
        dbus_message_iter_recurse(value, &inner);
        if (dbus_message_iter_get_arg_type(value) == DBUS_TYPE_VARIANT) {
            put_value(out, key, &inner, depth + 1);
        } else if (dbus_message_iter_get_element_type(value) == DBUS_TYPE_DICT_ENTRY) {
            put_dictionary(out, &inner, depth + 1);
        } else {
            while (dbus_message_iter_get_arg_type(&inner) != DBUS_TYPE_INVALID) {
                put_value(out, key, &inner, depth + 1);
                dbus_message_iter_next(&inner);
            }
        }
        break;
    }
    default:
        break;
    }
}

static void put_dictionary(Writer *out, DBusMessageIter *array, int depth) {
    while (dbus_message_iter_get_arg_type(array) == DBUS_TYPE_DICT_ENTRY) {
        DBusMessageIter entry;
        dbus_message_iter_recurse(array, &entry);
        if (dbus_message_iter_get_arg_type(&entry) == DBUS_TYPE_STRING) {
            const char *key;
            dbus_message_iter_get_basic(&entry, &key);
            if (dbus_message_iter_next(&entry)) put_value(out, key, &entry, depth);
        }
        dbus_message_iter_next(array);
    }
}

static DBusMessage *call(DBusConnection *bus, DBusMessage *request) {
    DBusError error;
    dbus_error_init(&error);
    DBusMessage *reply = dbus_connection_send_with_reply_and_block(bus, request, CALL_TIMEOUT_MS, &error);
    dbus_message_unref(request);
    dbus_error_free(&error);
    return reply;
}

uint64_t flipclock_bus_open(void) {
    if (!dbus_threads_init_default()) return 0;
    DBusError error;
    dbus_error_init(&error);
    DBusConnection *bus = dbus_bus_get_private(DBUS_BUS_SESSION, &error);
    dbus_error_free(&error);
    if (!bus) return 0;
    dbus_connection_set_exit_on_disconnect(bus, FALSE);
    dbus_bus_add_match(bus,
        "type='signal',interface='org.freedesktop.DBus.Properties',member='PropertiesChanged',"
        "path='/org/mpris/MediaPlayer2',arg0='org.mpris.MediaPlayer2.Player'", NULL);
    dbus_bus_add_match(bus,
        "type='signal',sender='org.freedesktop.DBus',member='NameOwnerChanged',"
        "arg0namespace='org.mpris.MediaPlayer2'", NULL);
    dbus_connection_flush(bus);
    return (uint64_t)(uintptr_t)bus;
}

void flipclock_bus_close(uint64_t handle) {
    DBusConnection *bus = (DBusConnection *)(uintptr_t)handle;
    if (!bus) return;
    dbus_connection_close(bus);
    dbus_connection_unref(bus);
}

int64_t flipclock_bus_names(uint64_t handle, uint8_t *out, size_t capacity) {
    DBusConnection *bus = (DBusConnection *)(uintptr_t)handle;
    DBusMessage *request = dbus_message_new_method_call(
        "org.freedesktop.DBus", "/org/freedesktop/DBus", "org.freedesktop.DBus", "ListNames");
    if (!request) return -1;
    DBusMessage *reply = call(bus, request);
    if (!reply) return -1;
    size_t length = 0;
    DBusMessageIter top, names;
    if (dbus_message_iter_init(reply, &top) && dbus_message_iter_get_arg_type(&top) == DBUS_TYPE_ARRAY) {
        dbus_message_iter_recurse(&top, &names);
        while (dbus_message_iter_get_arg_type(&names) == DBUS_TYPE_STRING) {
            const char *name;
            dbus_message_iter_get_basic(&names, &name);
            size_t size = strlen(name) + 1;
            if (name[0] != ':' && size <= capacity - length) {
                memcpy(out + length, name, size);
                length += size;
            }
            dbus_message_iter_next(&names);
        }
    }
    dbus_message_unref(reply);
    return (int64_t)length;
}

static int copy_name(char *into, const uint8_t *bytes, size_t length) {
    if (length >= NAME_CAPACITY) return 0;
    memcpy(into, bytes, length);
    into[length] = '\0';
    return 1;
}

int64_t flipclock_bus_properties(uint64_t handle, const uint8_t *name, size_t name_length,
                                 const uint8_t *interface, size_t interface_length,
                                 uint8_t *out, size_t capacity) {
    DBusConnection *bus = (DBusConnection *)(uintptr_t)handle;
    char player[NAME_CAPACITY];
    char wanted[NAME_CAPACITY];
    if (!copy_name(player, name, name_length) || !copy_name(wanted, interface, interface_length)) return -1;
    if (!dbus_validate_bus_name(player, NULL) || !dbus_validate_interface(wanted, NULL)) return -1;
    DBusMessage *request = dbus_message_new_method_call(
        player, "/org/mpris/MediaPlayer2", "org.freedesktop.DBus.Properties", "GetAll");
    if (!request) return -1;
    const char *argument = wanted;
    if (!dbus_message_append_args(request, DBUS_TYPE_STRING, &argument, DBUS_TYPE_INVALID)) {
        dbus_message_unref(request);
        return -1;
    }
    DBusMessage *reply = call(bus, request);
    if (!reply) return -1;
    Writer writer = {out, capacity, 0};
    DBusMessageIter top, properties;
    if (dbus_message_iter_init(reply, &top) && dbus_message_iter_get_arg_type(&top) == DBUS_TYPE_ARRAY) {
        dbus_message_iter_recurse(&top, &properties);
        put_dictionary(&writer, &properties, 0);
    }
    dbus_message_unref(reply);
    return (int64_t)writer.length;
}

int32_t flipclock_bus_call(uint64_t handle, const uint8_t *name, size_t name_length,
                           const uint8_t *member, size_t member_length) {
    DBusConnection *bus = (DBusConnection *)(uintptr_t)handle;
    char player[NAME_CAPACITY];
    char command[NAME_CAPACITY];
    if (!copy_name(player, name, name_length) || !copy_name(command, member, member_length)) return -1;
    if (!dbus_validate_bus_name(player, NULL) || !dbus_validate_member(command, NULL)) return -1;
    DBusMessage *request = dbus_message_new_method_call(
        player, "/org/mpris/MediaPlayer2", "org.mpris.MediaPlayer2.Player", command);
    if (!request) return -1;
    DBusMessage *reply = call(bus, request);
    if (!reply) return -1;
    dbus_message_unref(reply);
    return 0;
}

static int drain(DBusConnection *bus) {
    int changed = 0;
    DBusMessage *message;
    while ((message = dbus_connection_pop_message(bus))) {
        if (dbus_message_is_signal(message, "org.freedesktop.DBus.Properties", "PropertiesChanged") ||
            dbus_message_is_signal(message, "org.freedesktop.DBus", "NameOwnerChanged")) {
            changed = 1;
        }
        dbus_message_unref(message);
    }
    return changed;
}

/* 1: a player changed; 0: nothing to report; -1: the connection is gone. */
int32_t flipclock_bus_wait(uint64_t handle, uint64_t millis) {
    DBusConnection *bus = (DBusConnection *)(uintptr_t)handle;
    if (drain(bus)) return 1;
    if (!dbus_connection_read_write(bus, (int)millis)) return -1;
    return drain(bus);
}
