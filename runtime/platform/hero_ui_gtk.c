/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * platform/hero_ui_gtk.c: the native user interface's arm on every system
 * that is neither Apple's nor Windows, GTK 4's own widgets, one member of the
 * archive the compiler puts on every program's link line
 * (`compiler/cli/layer.hero`), compiled to nothing on macOS and Windows.
 * `hero_ui.c` calls its functions, THE ARM of `platform/hero_ui_arm.h`, on
 * the UI thread with every argument checked; it calls back what `hero_ui.c`
 * keeps for both C arms, through the same header.
 *
 * ITS OWN HEADER FIRST (held by the net's `runtime` suite), so a definition
 * with another signature than the header's is `conflicting types` where it
 * is compiled. So it defines no `_GNU_SOURCE`, which glibc reads at the first
 * header and would come too late after it: the two names this arm takes from
 * glibc's GNU half are declared below, as `hero_ipc.c` declares them. */

#include "hero_ui_gtk.h"

#include <stdatomic.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "hero_layer_alloc.h"

#if !defined(_WIN32) && !defined(__APPLE__)
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <pwd.h>
#include <stdlib.h>
#include <strings.h>
#include <sys/file.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/un.h>
#include <time.h>
#include <unistd.h>
#include "hero_ui_canvas_gtk.h"
#include "hero_ui_parts_gtk.h"
#include "hero_ui_print_gtk.h"
#include "hero_ui_web_gtk.h"

#if defined(__linux__)
/* Linux makes a socket close-on-exec in the call that takes it; glibc
 * declares `accept4` only under `_GNU_SOURCE`, which this member cannot
 * define before its own header. */
int accept4(int fd, struct sockaddr *address, socklen_t *length, int flags);
#endif

/* `SO_PEERCRED`'s answer, `struct ucred` in glibc under `_GNU_SOURCE` alone:
 * three numbers in this order (socket(7)). */
typedef struct {
    pid_t pid;
    uid_t uid;
    gid_t gid;
} hero_ui_gtk_ucred;

/* ==========================================================================
 * THE GTK ARM:GTK 4's own widgets, `GtkButton`, `GtkEntry`, `GtkTextView`,
 * `GtkCheckButton`, `GtkListBox`, `GtkDropDown`, `GtkProgressBar`,
 * `GtkScale`, `GtkPicture`, `GtkLabel`, and GMenu's models in a
 * `GtkPopoverMenuBar`, on every system that is neither Apple's nor Windows;
 * and, from WHAT `hero_ui.c` ADDED AFTER THE WEB VIEW on, `GtkNotebook`,
 * `GtkScrolledWindow`, `GtkPaned`, `GtkColumnView`, a `GtkListView` over a
 * `GtkTreeListModel`, `GtkPasswordEntry`, `GtkPopoverMenu`, `GdkClipboard`,
 * GTK 4.10's folder and alert dialogs, and a window among the screens.
 *
 * WHY `dlopen`, as `hero_keyring.c` says of libsecret: the layer's archive is
 * compiled for every program a machine builds, so a member that included
 * `<gtk/gtk.h>` would stop every build on a machine without GTK's headers,
 * and one linked `-lgtk-4` every program on one without the library. So the
 * member names no header of GTK, GLib or GIO: it declares the functions it
 * calls with their own signatures (GTK 4's ABI is kept under the one
 * `libgtk-4.so.1`, which needs GLib, GObject, GIO and GDK and so loads them)
 * and the two structures it reads, `GError` and `GtkRequisition`, as their
 * headers lay them out; the first call opens the library once, `RTLD_LOCAL`,
 * and finds every function by `dlsym` on its handle, which searches the
 * library and the libraries it needs, Xlib among them where GTK has its X11
 * backend; XTest's `libXtst.so.6` alone is opened beside it, where it is
 * installed. A function GTK 4.0 has missing is the
 * library missing: then `native_here` answers 0 and `open` refuses
 * `HERO_UI_UNSUPPORTED`, naming the library. GTK 4.10's dialogs,
 * `GtkAlertDialog` and `GtkFileDialog`, are used where the library has them
 * and GTK 4.0's `GtkMessageDialog` and `GtkFileChooserNative` where it does
 * not, so the least GTK this arm opens on is 4.0. The library is never
 * closed. Every number below was read from GTK 4.18.6's headers by a program
 * compiled against them, 2026-11-22.
 *
 * WHERE A DISPLAY IS NAMED: `native_here` answers 1 only where `DISPLAY` or
 * `WAYLAND_DISPLAY` names one and the library is there; `open` then asks
 * `gtk_init_check`, which opens it, and refuses `UNSUPPORTED` where it
 * cannot. GTK is told not to set the process's locale first
 * (`gtk_disable_setlocale`), since the runtime prints numbers in C's.
 *
 * EVERY CALL IS ON THE UI THREAD, the process's main thread (THE THREAD),
 * the one GTK's own documentation asks for; `native_here` alone may come from
 * another, and the library is found under a `pthread_once`.
 *
 * A WINDOW is a `GtkWindow` holding a box: the menu bar, shown while a menu
 * is, and the content, an overlay whose child is a drawing area that draws
 * nothing and whose overlay is a `GtkFixed` the widgets stand in at their
 * points. The overlay's own size is its drawing area's, so the widgets'
 * places never keep the person from making the window smaller, and the
 * drawing area's `resize` is the content's new size. GTK 4 sizes a shown
 * window by its default size, which counts the menu bar and a title bar GTK
 * draws itself; each is measured as the window's size less its content's,
 * and a content that took another size than asked while the window took the
 * one asked is given it again.
 *
 * WHAT THE PERSON DOES arrives as each widget's own signal (`clicked`,
 * `toggled`, `changed`, `selected-rows-changed`, `notify::selected`,
 * `value-changed`), a menu item's action's `activate`, a window's
 * `close-request` and its content's `resize`; what the program sets is
 * muted. A signal carries the widget's number, and the widget it came from is
 * asked of the table, so a stale one finds none.
 *
 * WHAT `inject` DOES is what the person's act does: `clicked` emitted on a
 * button, a checkbox's or a radio item's `active` set, an edit's text
 * replaced by the editable's own delete and insert, a list's row selected, a
 * drop-down's item chosen, a scale's value set, a menu item's action
 * activated, `gtk_window_close` (the window manager's close button's own
 * path), and a new default size.
 *
 * A COMBO BOX is a `GtkDropDown`, which always holds a choice while it holds
 * items (its selection chooses its first item itself, measured under Xvfb on
 * GTK 4.18.6). `hero_ui.h` says a combo box may hold none (after `set_items`,
 * and `set_value` of -1), so while it does, its list starts with an empty row,
 * chosen, which is taken away when an item is chosen.
 *
 * MENUS: a window's menus are a GMenu of submenus, each a GMenu of sections
 * between its separators, rebuilt when one of its items changes, with a
 * hidden item left out; each item is an action of the window's group,
 * `hero.item<number>`, disabled where the item, its menu or either's being
 * shown forbids it, and its shortcut a `GtkShortcut` of the window's
 * controller naming that action, shown in the menu by `gtk_accelerator_name`.
 * A label's `_` is written `__`, since a menu reads one `_` as a key's mark.
 *
 * THE LOOP: `pump` runs GLib's default main context until one of its
 * dispatches queues an event or its time passes, waking at its deadline by a
 * timeout source of its own.
 *
 * Written from GTK 4's, GLib's and GIO's documentation and headers; no other
 * library's source.
 * ========================================================================== */

/* GLib's `GError`: a domain, a code and the words. */
typedef struct hero_ui_gerror {
    uint32_t domain;
    int code;
    char *message;
} hero_ui_gerror;

/* GTK's `GtkRequisition`. */
typedef struct hero_ui_gtk_size {
    int width;
    int height;
} hero_ui_gtk_size;

/* GDK's `GdkRGBA`: red, green, blue and alpha, each from 0 to 1. */
typedef struct hero_ui_gtk_rgba {
    float red;
    float green;
    float blue;
    float alpha;
} hero_ui_gtk_rgba;

/* GTK's `GtkTextIter`, 80 bytes on every 64-bit target GTK 4.18.6 builds for;
 * held in more room, aligned as its pointers are. */
typedef union hero_ui_gtk_iter {
    void *align;
    unsigned char bytes[256];
} hero_ui_gtk_iter;

/* GTK's numbers this arm hands it, each read from GTK 4.18.6's headers. */
#define HERO_GTK_ORIENTATION_HORIZONTAL 0
#define HERO_GTK_ORIENTATION_VERTICAL 1
#define HERO_GTK_SELECTION_SINGLE 1
#define HERO_GTK_SELECTION_MULTIPLE 3
#define HERO_GTK_POLICY_AUTOMATIC 1
#define HERO_GTK_POLICY_NEVER 2
#define HERO_GTK_WRAP_WORD_CHAR 3
#define HERO_GDK_SHIFT_MASK 1u
#define HERO_GDK_CONTROL_MASK 4u
#define HERO_GDK_ALT_MASK 8u
#define HERO_GTK_MESSAGE_INFO 0
#define HERO_GTK_MESSAGE_WARNING 1
#define HERO_GTK_MESSAGE_ERROR 3
#define HERO_GTK_BUTTONS_NONE 0
#define HERO_GTK_RESPONSE_ACCEPT (-3)
#define HERO_GTK_RESPONSE_OK (-5)
#define HERO_GTK_RESPONSE_CANCEL (-6)
#define HERO_GTK_RESPONSE_YES (-8)
#define HERO_GTK_RESPONSE_NO (-9)
#define HERO_GTK_FILE_CHOOSER_ACTION_OPEN 0
#define HERO_GTK_FILE_CHOOSER_ACTION_SAVE 1
#define HERO_GTK_DIALOG_MODAL 1
#define HERO_GTK_DIALOG_DESTROY_WITH_PARENT 2
#define HERO_GTK_DIALOG_ERROR_CANCELLED 1
#define HERO_GTK_DIALOG_ERROR_DISMISSED 2
#define HERO_GDK_MEMORY_R8G8B8A8 5
#define HERO_GTK_INVALID_LIST_POSITION 0xFFFFFFFFu
#define HERO_GTK_FILE_CHOOSER_ACTION_SELECT_FOLDER 2
#define HERO_GTK_RESPONSE_DELETE_EVENT (-4)
#define HERO_GTK_OVERFLOW_HIDDEN 1
#define HERO_GTK_SORT_ASCENDING 0
#define HERO_GTK_SORT_DESCENDING 1
#define HERO_GTK_ALIGN_START 1
#define HERO_GTK_PHASE_CAPTURE 1
#define HERO_GTK_PHASE_BUBBLE 2
#define HERO_GTK_EVENT_SEQUENCE_CLAIMED 1
#define HERO_GTK_SHORTCUT_SCOPE_GLOBAL 2
#define HERO_GDK_BUTTON_SECONDARY 3u
#define HERO_GDK_TOPLEVEL_STATE_MINIMIZED 1u
#define HERO_GDK_TOPLEVEL_STATE_MAXIMIZED 2u
#define HERO_GDK_TOPLEVEL_STATE_FULLSCREEN 8u
#define HERO_GDK_TOPLEVEL_STATE_ABOVE 16u
#define HERO_G_TYPE_STRING 64u
#define HERO_G_SIGNAL_MATCH_FUNC_DATA 24
#define HERO_G_IO_ERROR_NOT_FOUND 1
#define HERO_G_BUS_TYPE_SESSION 2
#define HERO_GTK_ACCESSIBLE_PROPERTY_LABEL 4
#define HERO_GTK_ACCESSIBLE_RELATION_LABELLED_BY 10
/* GTK 4.20's `GtkInterfaceColorScheme`, from its documentation (unread on a
 * GTK that has it: GTK 4.18.6 has no such setting). */
#define HERO_GTK_INTERFACE_COLOR_SCHEME_DARK 2
#define HERO_GTK_INTERFACE_COLOR_SCHEME_LIGHT 3
#define HERO_G_IO_ERROR_NOT_SUPPORTED 15
/* A radio item's target, and its action's state when it is checked. */
#define HERO_UI_GTK_RADIO_ON "on"
#define HERO_UI_GTK_RADIO_OFF "off"
/* GDK's key values of the keys `hero_ui.h` names, which are X11's keysyms. */
#define HERO_GDK_KEY_F1 0xFFBEu
#define HERO_GDK_KEY_F10 0xFFC7u
#define HERO_GDK_KEY_ESCAPE 0xFF1Bu
#define HERO_GDK_KEY_MENU 0xFF67u
#define HERO_GDK_KEY_SHIFT_L 0xFFE1u
#define HERO_GDK_KEY_CONTROL_L 0xFFE3u
#define HERO_GDK_KEY_ALT_L 0xFFE9u
#define HERO_GDK_KEY_DOWN 0xFF54u
#define HERO_GDK_KEY_KP_DOWN 0xFF99u
/* Xlib's numbers, read from libX11 1.8.12's headers (Debian 13, arm64). */
#define HERO_X_CLIENT_MESSAGE 33
#define HERO_X_CONFIGURE_NOTIFY 22
#define HERO_X_PROPERTY_NOTIFY 28
#define HERO_X_SUBSTRUCTURE_MASKS ((1L << 20) | (1L << 19))
#define HERO_XA_CARDINAL 6ul
#define HERO_XA_ATOM 4ul
#define HERO_XA_WINDOW 33ul

/* The most a slider or a progress bar is told apart by, where its range is
 * wider than a double holds every integer of: 2^53. */
#define HERO_UI_GTK_EXACT (INT64_C(1) << 53)

/* The functions, found once by `hero_ui_gtk_load` under `hero_ui_gtk_once`,
 * and read only after it. Each pointer is written with the C types GTK's
 * header gives its function: a pointer of GTK's or GLib's as `void *`,
 * `gboolean` and `gint` as `int`, `guint` as `unsigned`, `gsize` and `GType`
 * as `size_t`, `gdouble` as `double`, `gfloat` as `float`. */
typedef void (*hero_ui_gtk_callback)(void);
typedef int (*hero_ui_gtk_source)(void *data);
typedef void (*hero_ui_gtk_ready)(void *source, void *result, void *data);
/* GDBus's `GDBusSignalCallback`, and its `GDBusInterfaceVTable`: a method's
 * handler, a property's reader and writer, and the eight pointers GIO keeps
 * for itself, as `gio/gdbusconnection.h` lays them out. */
typedef void (*hero_ui_gtk_dbus_signal)(void *connection, const char *sender, const char *path, const char *interface, const char *signal, void *parameters, void *data);
typedef struct hero_ui_gtk_dbus_vtable {
    void (*method_call)(void *connection, const char *sender, const char *path, const char *interface, const char *method, void *parameters, void *invocation, void *data);
    void *(*get_property)(void *connection, const char *sender, const char *path, const char *interface, const char *property, hero_ui_gerror **error, void *data);
    int (*set_property)(void *connection, const char *sender, const char *path, const char *interface, const char *property, void *value, hero_ui_gerror **error, void *data);
    void *padding[8];
} hero_ui_gtk_dbus_vtable;
/* GObject's `GValue`: its type and two words of its value, zeroed before
 * `g_value_init`. */
typedef struct hero_ui_gtk_value {
    size_t type;
    uint64_t data[2];
} hero_ui_gtk_value;

typedef struct hero_ui_gtk_functions {
    int (*init_check)(void);
    void (*disable_setlocale)(void);
    void *(*window_new)(void);
    void (*window_set_title)(void *window, const char *title);
    void (*window_set_child)(void *window, void *child);
    void (*window_set_default_size)(void *window, int width, int height);
    void (*window_set_resizable)(void *window, int resizable);
    void (*window_present)(void *window);
    void (*window_close)(void *window);
    void (*window_destroy)(void *window);
    void (*widget_set_visible)(void *widget, int visible);
    int (*widget_get_visible)(void *widget);
    void (*widget_set_sensitive)(void *widget, int sensitive);
    int (*widget_is_sensitive)(void *widget);
    void (*widget_set_size_request)(void *widget, int width, int height);
    void (*widget_get_size_request)(void *widget, int *width, int *height);
    void (*widget_get_preferred_size)(void *widget, hero_ui_gtk_size *least, hero_ui_gtk_size *natural);
    void (*widget_set_hexpand)(void *widget, int expand);
    void (*widget_set_vexpand)(void *widget, int expand);
    int (*widget_get_width)(void *widget);
    int (*widget_get_height)(void *widget);
    void (*widget_realize)(void *widget);
    int (*widget_get_realized)(void *widget);
    void (*widget_add_controller)(void *widget, void *controller);
    void (*widget_insert_action_group)(void *widget, const char *prefix, void *group);
    void *(*box_new)(int orientation, int spacing);
    void (*box_append)(void *box, void *child);
    void *(*overlay_new)(void);
    void (*overlay_set_child)(void *overlay, void *child);
    void (*overlay_add_overlay)(void *overlay, void *child);
    void (*overlay_set_clip_overlay)(void *overlay, void *child, int clip);
    void *(*drawing_area_new)(void);
    void *(*fixed_new)(void);
    void (*fixed_put)(void *fixed, void *child, double x, double y);
    void (*fixed_move)(void *fixed, void *child, double x, double y);
    void (*fixed_remove)(void *fixed, void *child);
    void *(*label_new)(const char *text);
    void (*label_set_text)(void *label, const char *text);
    void (*label_set_xalign)(void *label, float align);
    void (*label_set_yalign)(void *label, float align);
    void *(*button_new_with_label)(const char *text);
    void (*button_set_label)(void *button, const char *text);
    void *(*entry_new)(void);
    void (*editable_set_text)(void *editable, const char *text);
    const char *(*editable_get_text)(void *editable);
    void (*editable_set_position)(void *editable, int position);
    void (*editable_delete_text)(void *editable, int start, int end);
    void (*editable_insert_text)(void *editable, const char *text, int length, int *position);
    int (*editable_get_editable)(void *editable);
    void *(*scrolled_window_new)(void);
    void (*scrolled_window_set_child)(void *scrolled, void *child);
    void (*scrolled_window_set_policy)(void *scrolled, int across, int down);
    void (*scrolled_window_set_has_frame)(void *scrolled, int frame);
    void *(*frame_new)(const char *label);
    void (*frame_set_child)(void *frame, void *child);
    void (*frame_set_label)(void *frame, const char *label);
    const char *(*frame_get_label)(void *frame);
    void *(*text_view_new)(void);
    void *(*text_view_get_buffer)(void *view);
    void (*text_view_set_wrap_mode)(void *view, int mode);
    int (*text_view_get_editable)(void *view);
    void (*text_buffer_set_text)(void *buffer, const char *text, int length);
    void (*text_buffer_get_start_iter)(void *buffer, hero_ui_gtk_iter *iter);
    void (*text_buffer_get_end_iter)(void *buffer, hero_ui_gtk_iter *iter);
    char *(*text_buffer_get_text)(void *buffer, const hero_ui_gtk_iter *start, const hero_ui_gtk_iter *end, int hidden);
    void (*text_buffer_place_cursor)(void *buffer, const hero_ui_gtk_iter *where);
    void (*text_buffer_begin_user_action)(void *buffer);
    void (*text_buffer_end_user_action)(void *buffer);
    int (*text_buffer_delete_interactive)(void *buffer, hero_ui_gtk_iter *start, hero_ui_gtk_iter *end, int editable);
    int (*text_buffer_insert_interactive_at_cursor)(void *buffer, const char *text, int length, int editable);
    void *(*check_button_new_with_label)(const char *text);
    void (*check_button_set_label)(void *button, const char *text);
    void (*check_button_set_active)(void *button, int active);
    int (*check_button_get_active)(void *button);
    void (*check_button_set_group)(void *button, void *group);
    void *(*list_box_new)(void);
    void (*list_box_set_selection_mode)(void *box, int mode);
    void *(*popover_new)(void);
    void (*popover_set_child)(void *popover, void *child);
    void *(*menu_button_new)(void);
    void (*menu_button_set_popover)(void *button, void *popover);
    void (*menu_button_popdown)(void *button);
    void (*menu_button_popup)(void *button);
    void (*widget_set_focusable)(void *widget, int focusable);
    int (*widget_is_ancestor)(void *widget, void *ancestor);
    void (*scrolled_window_set_max_content_height)(void *scrolled, int height);
    void (*scrolled_window_set_propagate_natural_height)(void *scrolled, int propagate);
    void (*list_box_append)(void *box, void *child);
    void (*list_box_remove)(void *box, void *child);
    void *(*list_box_get_row_at_index)(void *box, int index);
    void (*list_box_select_row)(void *box, void *row);
    void (*list_box_unselect_all)(void *box);
    int (*list_box_row_is_selected)(void *row);
    void *(*string_list_new)(const char *const *strings);
    void (*string_list_append)(void *list, const char *text);
    void (*string_list_remove)(void *list, unsigned position);
    void (*string_list_splice)(void *list, unsigned position, unsigned removals, const char *const *additions);
    void *(*drop_down_new)(void *model, void *expression);
    void (*drop_down_set_model)(void *drop, void *model);
    void (*drop_down_set_selected)(void *drop, unsigned position);
    unsigned (*drop_down_get_selected)(void *drop);
    void *(*progress_bar_new)(void);
    void (*progress_bar_set_fraction)(void *bar, double fraction);
    void *(*scale_new_with_range)(int orientation, double least, double most, double step);
    void (*scale_set_draw_value)(void *scale, int draw);
    void (*range_set_range)(void *range, double least, double most);
    void (*range_set_value)(void *range, double value);
    double (*range_get_value)(void *range);
    void *(*spin_button_new_with_range)(double least, double most, double step);
    void (*spin_button_set_range)(void *spin, double least, double most);
    void (*spin_button_set_value)(void *spin, double value);
    double (*spin_button_get_value)(void *spin);
    void (*spin_button_set_digits)(void *spin, unsigned digits);
    void (*spin_button_set_numeric)(void *spin, int numeric);
    void (*spin_button_update)(void *spin);
    void (*range_set_increments)(void *range, double step, double page);
    void *(*picture_new)(void);
    void (*picture_set_paintable)(void *picture, void *paintable);
    void *(*popover_menu_bar_new_from_model)(void *model);
    void *(*shortcut_controller_new)(void);
    void (*shortcut_controller_add_shortcut)(void *controller, void *shortcut);
    void (*shortcut_controller_remove_shortcut)(void *controller, void *shortcut);
    void *(*shortcut_new)(void *trigger, void *action);
    void *(*keyval_trigger_new)(unsigned keyval, unsigned modifiers);
    void *(*named_action_new)(const char *name);
    char *(*accelerator_name)(unsigned keyval, unsigned modifiers);
    void *(*message_dialog_new)(void *parent, int flags, int type, int buttons, const char *format, ...);
    void (*message_dialog_format_secondary_text)(void *dialog, const char *format, ...);
    void *(*dialog_add_button)(void *dialog, const char *text, int response);
    void (*dialog_set_default_response)(void *dialog, int response);
    void *(*file_chooser_native_new)(const char *title, void *parent, int action, const char *accept, const char *cancel);
    void (*native_dialog_show)(void *dialog);
    void (*native_dialog_set_modal)(void *dialog, int modal);
    void (*file_chooser_set_select_multiple)(void *chooser, int multiple);
    void (*file_chooser_set_current_name)(void *chooser, const char *name);
    void (*file_chooser_add_filter)(void *chooser, void *filter);
    void *(*file_chooser_get_files)(void *chooser);
    void *(*file_filter_new)(void);
    void (*file_filter_set_name)(void *filter, const char *name);
    void (*file_filter_add_pattern)(void *filter, const char *pattern);
    size_t (*file_filter_get_type)(void);
    uint32_t (*dialog_error_quark)(void);
    void *(*memory_texture_new)(int width, int height, int format, void *bytes, size_t stride);
    int (*main_context_iteration)(void *context, int may_block);
    unsigned (*timeout_add)(unsigned interval, hero_ui_gtk_source function, void *data);
    unsigned (*idle_add)(hero_ui_gtk_source function, void *data);
    int (*source_remove)(unsigned tag);
    /* GLib's `g_free`, under the library's own name: a release of GLib's
     * memory, never C's `free` (the net's `runtime` suite reads a call to
     * `free` anywhere outside `parts/alloc.c` as a second allocation point). */
    void (*g_free)(void *memory);
    void *(*bytes_new)(const void *data, size_t size);
    void (*bytes_unref)(void *bytes);
    const char *(*dgettext)(const char *domain, const char *words);
    void (*error_free)(hero_ui_gerror *error);
    void *(*variant_new_string)(const char *text);
    unsigned long (*signal_connect_data)(void *instance, const char *signal, hero_ui_gtk_callback handler, void *data, void *destroy, int flags);
    void (*signal_emit_by_name)(void *instance, const char *signal, ...);
    void (*object_unref)(void *object);
    void *(*object_ref_sink)(void *object);
    /* A picker's calendar and the date it is shown at, and the label of the
     * button that opens it. */
    void *(*calendar_new)(void);
    void (*calendar_select_day)(void *calendar, void *date);
    void *(*date_time_new_utc)(int year, int month, int day, int hour, int minute, double seconds);
    void (*date_time_unref)(void *date);
    void (*menu_button_set_label)(void *button, const char *label);
    /* GTK 4.10's colour dialog and the button that opens it, found where the
     * library has them (A COLOUR PICKED). */
    void *(*color_dialog_new)(void);
    void (*color_dialog_set_with_alpha)(void *dialog, int with);
    void *(*color_dialog_button_new)(void *dialog);
    void (*color_dialog_button_set_rgba)(void *button, const hero_ui_gtk_rgba *color);
    const hero_ui_gtk_rgba *(*color_dialog_button_get_rgba)(void *button);
    /* GTK 4.10's font dialog and the button that opens it, found where the
     * library has them, and Pango's font descriptions and the families and
     * faces of the font map a widget draws with (A FONT PICKED). */
    void *(*font_dialog_new)(void);
    void *(*font_dialog_button_new)(void *dialog);
    void (*font_dialog_button_set_font_desc)(void *button, const void *description);
    const void *(*font_dialog_button_get_font_desc)(void *button);
    void *(*font_description_new)(void);
    void *(*font_description_from_string)(const char *text);
    void (*font_description_free)(void *description);
    void (*font_description_set_family)(void *description, const char *family);
    void (*font_description_set_size)(void *description, int size);
    void (*font_description_set_weight)(void *description, int weight);
    void (*font_description_set_style)(void *description, int style);
    const char *(*font_description_get_family)(const void *description);
    int (*font_description_get_size)(const void *description);
    int (*font_description_get_weight)(const void *description);
    int (*font_description_get_style)(const void *description);
    void *(*widget_get_pango_context)(void *widget);
    void *(*pango_context_get_font_map)(void *context);
    void (*font_map_list_families)(void *map, void ***families, int *count);
    const char *(*font_family_get_name)(void *family);
    void (*font_family_list_faces)(void *family, void ***faces, int *count);
    void *(*font_face_describe)(void *face);
    void *(*menu_new)(void);
    void (*menu_remove_all)(void *menu);
    void (*menu_append_section)(void *menu, const char *label, void *section);
    void (*menu_append_submenu)(void *menu, const char *label, void *submenu);
    void (*menu_append_item)(void *menu, void *item);
    void *(*menu_item_new)(const char *label, const char *action);
    void (*menu_item_set_attribute_value)(void *item, const char *attribute, void *value);
    void *(*simple_action_new)(const char *name, void *parameter_type);
    void (*simple_action_set_enabled)(void *action, int enabled);
    void *(*simple_action_group_new)(void);
    void (*action_map_add_action)(void *map, void *action);
    void (*action_map_remove_action)(void *map, const char *name);
    void (*action_activate)(void *action, void *parameter);
    unsigned (*list_model_get_n_items)(void *list);
    void *(*list_model_get_item)(void *list, unsigned position);
    char *(*file_get_path)(void *file);
    void *(*list_store_new)(size_t type);
    void (*list_store_append)(void *store, void *item);
    /* GTK 4.10's dialogs, NULL where the library is older. */
    void *(*alert_dialog_new)(const char *format, ...);
    void (*alert_dialog_set_detail)(void *dialog, const char *detail);
    void (*alert_dialog_set_buttons)(void *dialog, const char *const *labels);
    void (*alert_dialog_set_cancel_button)(void *dialog, int button);
    void (*alert_dialog_set_default_button)(void *dialog, int button);
    void (*alert_dialog_set_modal)(void *dialog, int modal);
    void (*alert_dialog_choose)(void *dialog, void *parent, void *cancellable, hero_ui_gtk_ready callback, void *data);
    int (*alert_dialog_choose_finish)(void *dialog, void *result, hero_ui_gerror **error);
    void *(*file_dialog_new)(void);
    void (*file_dialog_set_title)(void *dialog, const char *title);
    void (*file_dialog_set_modal)(void *dialog, int modal);
    void (*file_dialog_set_initial_name)(void *dialog, const char *name);
    void (*file_dialog_set_filters)(void *dialog, void *filters);
    void (*file_dialog_open)(void *dialog, void *parent, void *cancellable, hero_ui_gtk_ready callback, void *data);
    void *(*file_dialog_open_finish)(void *dialog, void *result, hero_ui_gerror **error);
    void (*file_dialog_open_multiple)(void *dialog, void *parent, void *cancellable, hero_ui_gtk_ready callback, void *data);
    void *(*file_dialog_open_multiple_finish)(void *dialog, void *result, hero_ui_gerror **error);
    void (*file_dialog_save)(void *dialog, void *parent, void *cancellable, hero_ui_gtk_ready callback, void *data);
    void *(*file_dialog_save_finish)(void *dialog, void *result, hero_ui_gerror **error);
    /* GTK 4.4's suffix filter, which matches its letters in either case. */
    void (*file_filter_add_suffix)(void *filter, const char *suffix);
    /* Boxes the system draws: tabs, a scrolled box, two panes (GTK 4.0). */
    void *(*notebook_new)(void);
    int (*notebook_append_page)(void *notebook, void *child, void *label);
    void (*notebook_remove_page)(void *notebook, int page);
    int (*notebook_page_num)(void *notebook, void *child);
    void (*notebook_set_current_page)(void *notebook, int page);
    int (*notebook_get_current_page)(void *notebook);
    void (*notebook_set_tab_label_text)(void *notebook, void *child, const char *text);
    void (*notebook_set_scrollable)(void *notebook, int scrollable);
    int (*notebook_get_n_pages)(void *notebook);
    void (*widget_remove_controller)(void *widget, void *controller);
    void *(*settings_get_default)(void);
    void (*object_get)(void *object, const char *first, ...);
    int (*surface_get_mapped)(void *surface);
    void (*column_view_column_set_expand)(void *column, int expand);
    void *(*paned_new)(int orientation);
    void (*paned_set_start_child)(void *paned, void *child);
    void (*paned_set_end_child)(void *paned, void *child);
    void (*paned_set_position)(void *paned, int position);
    int (*paned_get_position)(void *paned);
    void (*paned_set_shrink_start_child)(void *paned, int shrink);
    void (*paned_set_shrink_end_child)(void *paned, int shrink);
    void (*paned_set_resize_start_child)(void *paned, int resize);
    void (*paned_set_resize_end_child)(void *paned, int resize);
    void (*widget_set_overflow)(void *widget, int overflow);
    int (*widget_compute_point)(void *widget, void *target, const float *point, float *out);
    int (*scrolled_window_get_overlay_scrolling)(void *scrolled);
    void *(*scrolled_window_get_vscrollbar)(void *scrolled);
    /* Rows opened, Return, the keys (GTK 4.0). */
    void (*list_box_set_activate_on_single_click)(void *box, int single);
    int (*list_box_row_get_index)(void *row);
    int (*widget_activate)(void *widget);
    void *(*editable_get_delegate)(void *editable);
    int (*widget_grab_focus)(void *widget);
    void *(*root_get_focus)(void *root);
    void *(*widget_get_parent)(void *widget);
    void (*window_set_default_widget)(void *window, void *widget);
    void (*shortcut_controller_set_scope)(void *controller, int scope);
    void *(*activate_action_get)(void);
    void *(*callback_action_new)(hero_ui_gtk_callback callback, void *data, void *destroy);
    void (*shortcut_set_arguments)(void *shortcut, void *arguments);
    void (*text_buffer_begin_irreversible_action)(void *buffer);
    void (*text_buffer_end_irreversible_action)(void *buffer);
    /* A masked field, a progress bar with no value (GTK 4.0). */
    void *(*password_entry_new)(void);
    void (*progress_bar_pulse)(void *bar);
    void (*progress_bar_set_pulse_step)(void *bar, double step);
    /* Menus inside menus, check and radio items, context menus (GTK 4.0,
     * GLib 2.28). */
    void *(*simple_action_new_stateful)(const char *name, void *parameter_type, void *state);
    void (*simple_action_set_state)(void *action, void *state);
    void *(*variant_new_boolean)(int value);
    void *(*variant_type_new)(const char *type);
    void (*variant_type_free)(void *type);
    void (*menu_item_set_action_and_target_value)(void *item, const char *action, void *target);
    void *(*popover_menu_new_from_model)(void *model);
    void (*widget_set_parent)(void *widget, void *parent);
    void (*widget_unparent)(void *widget);
    void (*popover_set_pointing_to)(void *popover, const int *rectangle);
    void (*popover_set_has_arrow)(void *popover, int arrow);
    void (*popover_popup)(void *popover);
    void (*widget_set_halign)(void *widget, int align);
    void *(*gesture_click_new)(void);
    void (*gesture_single_set_button)(void *gesture, unsigned button);
    int (*gesture_set_state)(void *gesture, int state);
    void (*entry_set_extra_menu)(void *entry, void *model);
    void (*password_entry_set_extra_menu)(void *entry, void *model);
    void (*text_view_set_extra_menu)(void *view, void *model);
    /* The clipboard (GTK 4.0, GLib 2.16). */
    void *(*widget_get_display)(void *widget);
    void *(*display_get_default)(void);
    void *(*display_get_clipboard)(void *display);
    void (*clipboard_set_text)(void *clipboard, const char *text);
    void (*clipboard_set_texture)(void *clipboard, void *texture);
    int (*clipboard_set_content)(void *clipboard, void *provider);
    void *(*content_provider_new_for_bytes)(const char *mime_type, void *bytes);
    void *(*content_provider_new_union)(void **providers, size_t count);
    void (*clipboard_read_text_async)(void *clipboard, void *cancellable, hero_ui_gtk_ready callback, void *data);
    char *(*clipboard_read_text_finish)(void *clipboard, void *result, hero_ui_gerror **error);
    void (*clipboard_read_value_async)(void *clipboard, size_t type, int priority, void *cancellable, hero_ui_gtk_ready callback, void *data);
    const void *(*clipboard_read_value_finish)(void *clipboard, void *result, hero_ui_gerror **error);
    void (*clipboard_read_texture_async)(void *clipboard, void *cancellable, hero_ui_gtk_ready callback, void *data);
    void *(*clipboard_read_texture_finish)(void *clipboard, void *result, hero_ui_gerror **error);
    void *(*clipboard_get_formats)(void *clipboard);
    void *(*content_formats_builder_new)(void);
    void (*content_formats_builder_add_gtype)(void *builder, size_t type);
    void *(*content_formats_builder_free_to_formats)(void *builder);
    void *(*content_formats_union_deserialize_mime_types)(void *formats);
    int (*content_formats_match)(const void *first, const void *second);
    void (*content_formats_unref)(void *formats);
    size_t (*texture_get_type)(void);
    size_t (*file_list_get_type)(void);
    void *(*file_list_get_files)(void *list);
    void (*slist_free)(void *list);
    void *(*value_get_boxed)(const void *value);
    char *(*filename_to_uri)(const char *path, const char *hostname, hero_ui_gerror **error);
    int (*texture_get_width)(void *texture);
    int (*texture_get_height)(void *texture);
    void (*texture_download)(void *texture, uint8_t *data, size_t stride);
    uint32_t (*io_error_quark)(void);
    void *(*cancellable_new)(void);
    void (*cancellable_cancel)(void *cancellable);
    /* A table and a tree (GTK 4.0). */
    void *(*column_view_new)(void *model);
    void (*column_view_append_column)(void *view, void *column);
    void (*column_view_remove_column)(void *view, void *column);
    void *(*column_view_get_sorter)(void *view);
    void (*column_view_sort_by_column)(void *view, void *column, int direction);
    void (*column_view_set_reorderable)(void *view, int reorderable);
    void *(*column_view_column_new)(const char *title, void *factory);
    void (*column_view_column_set_sorter)(void *column, void *sorter);
    void (*column_view_column_set_resizable)(void *column, int resizable);
    void *(*custom_sorter_new)(void *function, void *data, void *destroy);
    void *(*signal_list_item_factory_new)(void);
    void (*list_item_set_child)(void *item, void *child);
    void *(*list_item_get_child)(void *item);
    void *(*list_item_get_item)(void *item);
    void *(*multi_selection_new)(void *model);
    void *(*single_selection_new)(void *model);
    void (*single_selection_set_autoselect)(void *selection, int autoselect);
    void (*single_selection_set_can_unselect)(void *selection, int can);
    unsigned (*single_selection_get_selected)(void *selection);
    void (*single_selection_set_selected)(void *selection, unsigned position);
    int (*selection_model_select_item)(void *model, unsigned position, int unselect_rest);
    int (*selection_model_unselect_all)(void *model);
    int (*selection_model_is_selected)(void *model, unsigned position);
    const char *(*string_object_get_string)(void *object);
    const char *(*string_list_get_string)(void *list, unsigned position);
    void *(*tree_list_model_new)(void *root, int passthrough, int autoexpand, void *(*create)(void *item, void *data), void *data, void *destroy);
    void *(*tree_list_model_get_row)(void *model, unsigned position);
    void *(*tree_list_model_get_child_row)(void *model, unsigned position);
    void *(*tree_list_row_get_child_row)(void *row, unsigned position);
    void *(*tree_list_row_get_item)(void *row);
    int (*tree_list_row_get_expanded)(void *row);
    void (*tree_list_row_set_expanded)(void *row, int expanded);
    unsigned (*tree_list_row_get_position)(void *row);
    void *(*tree_expander_new)(void);
    void (*tree_expander_set_list_row)(void *expander, void *row);
    void (*tree_expander_set_child)(void *expander, void *child);
    void *(*list_view_new)(void *model, void *factory);
    void *(*object_ref)(void *object);
    void (*object_set_data)(void *object, const char *key, void *data);
    void *(*object_get_data)(void *object, const char *key);
    unsigned (*signal_handlers_disconnect_matched)(void *instance, int mask, unsigned signal, uint32_t detail, void *closure, hero_ui_gtk_callback function, void *data);
    /* Windows on the screen (GTK 4.0). */
    void *(*native_get_surface)(void *native);
    void *(*display_get_monitors)(void *display);
    void (*monitor_get_geometry)(void *monitor, int *rectangle);
    int (*monitor_get_scale_factor)(void *monitor);
    int (*surface_get_scale_factor)(void *surface);
    int (*surface_get_width)(void *surface);
    int (*surface_get_height)(void *surface);
    void (*window_maximize)(void *window);
    void (*window_unmaximize)(void *window);
    void (*window_minimize)(void *window);
    void (*window_unminimize)(void *window);
    void (*window_fullscreen)(void *window);
    void (*window_unfullscreen)(void *window);
    unsigned (*toplevel_get_state)(void *toplevel);
    void (*toplevel_set_icon_list)(void *toplevel, void *list);
    void (*window_set_decorated)(void *window, int decorated);
    void (*widget_set_opacity)(void *widget, double opacity);
    void (*window_set_modal)(void *window, int modal);
    void (*window_set_transient_for)(void *window, void *parent);
    int (*widget_get_mapped)(void *widget);
    int (*window_is_active)(void *window);
    int (*text_grab_focus_without_selecting)(void *text);
    void *(*window_get_toplevels)(void);
    void *(*widget_get_first_child)(void *widget);
    void *(*widget_get_next_sibling)(void *widget);
    size_t (*button_get_type)(void);
    const char *(*button_get_label)(void *button);
    void (*native_dialog_hide)(void *dialog);
    void *(*bus_get_sync)(int type, void *cancellable, hero_ui_gerror **error);
    void *(*dbus_connection_call_sync)(void *connection, const char *name, const char *path, const char *interface, const char *method, void *parameters, const void *reply_type, int flags, int timeout, void *cancellable, hero_ui_gerror **error);
    void *(*variant_new)(const char *format, ...);
    void *(*variant_new_strv)(const char *const *strings, long length);
    void *(*variant_new_array)(const char *type, void *const *children, size_t count);
    void (*variant_unref)(void *variant);
    const char *(*get_prgname)(void);
    void *(*object_class_find_property)(void *klass, const char *name);
    void (*object_set)(void *object, const char *first, ...);
    void (*accessible_update_property)(void *accessible, int first, ...);
    void (*accessible_reset_property)(void *accessible, int property);
    void (*accessible_update_relation)(void *accessible, int first, ...);
    void (*accessible_reset_relation)(void *accessible, int relation);
    unsigned (*get_minor_version)(void);
    void *(*list_append)(void *list, void *data);
    void (*list_free)(void *list);
    int (*type_check_instance_is_a)(void *instance, size_t type);
    /* GIO's D-Bus, for the tray (AN ICON IN THE TRAY) and the session's end
     * (THE SESSION'S END ASKING THE PROGRAM). */
    char *(*dbus_address_get_for_bus_sync)(int type, void *cancellable, hero_ui_gerror **error);
    void *(*dbus_connection_new_for_address_sync)(const char *address, int flags, void *observer, void *cancellable, hero_ui_gerror **error);
    int (*dbus_connection_close_sync)(void *connection, void *cancellable, hero_ui_gerror **error);
    const char *(*dbus_connection_get_unique_name)(void *connection);
    void *(*dbus_node_info_new_for_xml)(const char *xml, hero_ui_gerror **error);
    void *(*dbus_node_info_lookup_interface)(void *info, const char *name);
    void (*dbus_node_info_unref)(void *info);
    unsigned (*dbus_connection_register_object)(void *connection, const char *path, void *interface, const hero_ui_gtk_dbus_vtable *vtable, void *data, void (*free_data)(void *data), hero_ui_gerror **error);
    int (*dbus_connection_unregister_object)(void *connection, unsigned id);
    int (*dbus_connection_emit_signal)(void *connection, const char *destination, const char *path, const char *interface, const char *signal, void *parameters, hero_ui_gerror **error);
    void (*dbus_connection_call)(void *connection, const char *name, const char *path, const char *interface, const char *method, void *parameters, const void *reply_type, int flags, int timeout, void *cancellable, hero_ui_gtk_ready callback, void *data);
    void *(*dbus_connection_call_finish)(void *connection, void *result, hero_ui_gerror **error);
    unsigned (*dbus_connection_signal_subscribe)(void *connection, const char *sender, const char *interface, const char *member, const char *path, const char *arg0, int flags, hero_ui_gtk_dbus_signal callback, void *data, void (*free_data)(void *data));
    void (*dbus_connection_signal_unsubscribe)(void *connection, unsigned id);
    void (*dbus_method_invocation_return_value)(void *invocation, void *parameters);
    void (*dbus_method_invocation_return_dbus_error)(void *invocation, const char *name, const char *message);
    void *(*variant_builder_new)(const char *type);
    void (*variant_builder_add_value)(void *builder, void *value);
    void *(*variant_builder_end)(void *builder);
    void (*variant_builder_unref)(void *builder);
    void *(*variant_new_fixed_array)(const char *type, const void *elements, size_t count, size_t size);
    void *(*variant_new_variant)(void *value);
    void *(*variant_get_child_value)(void *value, size_t index);
    size_t (*variant_n_children)(void *value);
    int32_t (*variant_get_int32)(void *value);
    uint32_t (*variant_get_uint32)(void *value);
    int (*variant_get_boolean)(void *value);
    int (*variant_is_of_type)(void *value, const char *type);
    void *(*variant_ref_sink)(void *value);
    const char *(*variant_get_string)(void *value, size_t *length);
    const char **(*variant_get_strv)(void *value, size_t *length);
    const void *(*variant_get_fixed_array)(void *value, size_t *count, size_t size);
    const char *(*keyval_name)(unsigned keyval);
    /* GTK's drop target, GIO's files and GObject's values, for files dropped
     * on a window (FILES DROPPED ON A WINDOW). */
    void *(*drop_target_new)(size_t type, int actions);
    void (*event_controller_set_propagation_phase)(void *controller, int phase);
    void *(*widget_pick)(void *widget, double x, double y, int flags);
    void *(*file_new_for_path)(const char *path);
    void *(*value_init)(hero_ui_gtk_value *value, size_t type);
    void (*value_take_boxed)(hero_ui_gtk_value *value, void *boxed);
    void (*value_unset)(hero_ui_gtk_value *value);
    /* GTK 4.8's, NULL where the library has none. */
    void *(*file_list_new_from_array)(void *const *files, size_t count);
    /* GTK 4.10's, GTK 4.14's and the X11 backend's, NULL where the library
     * has none of them. */
    void (*file_dialog_select_folder)(void *dialog, void *parent, void *cancellable, hero_ui_gtk_ready callback, void *data);
    void *(*file_dialog_select_folder_finish)(void *dialog, void *result, hero_ui_gerror **error);
    void (*file_dialog_select_multiple_folders)(void *dialog, void *parent, void *cancellable, hero_ui_gtk_ready callback, void *data);
    void *(*file_dialog_select_multiple_folders_finish)(void *dialog, void *result, hero_ui_gerror **error);
    void *(*texture_downloader_new)(void *texture);
    void (*texture_downloader_set_format)(void *downloader, int format);
    void (*texture_downloader_download_into)(void *downloader, uint8_t *data, size_t stride);
    void (*texture_downloader_free)(void *downloader);
    void *(*column_view_sorter_get_primary_sort_column)(void *sorter);
    int (*column_view_sorter_get_primary_sort_order)(void *sorter);
    void *(*separator_new)(int orientation);
    void (*widget_set_tooltip_text)(void *widget, const char *text);
    const char *(*widget_get_tooltip_text)(void *widget);
    void *(*notebook_get_tab_label)(void *notebook, void *child);
    void (*set_prgname)(const char *name);
    char *(*filename_from_uri)(const char *uri, char **hostname, hero_ui_gerror **error);
    void (*set_application_name)(const char *name);
    const char *(*get_application_name)(void);
    void (*set_program_class)(const char *program_class);
    unsigned (*unix_fd_add)(int fd, unsigned condition, int (*function)(int fd, unsigned condition, void *data), void *data);
    void (*text_buffer_undo)(void *buffer);
    void (*text_buffer_redo)(void *buffer);
    int (*text_buffer_get_can_undo)(void *buffer);
    int (*text_buffer_get_can_redo)(void *buffer);
    void (*text_buffer_select_range)(void *buffer, const hero_ui_gtk_iter *insert, const hero_ui_gtk_iter *bound);
    int (*text_buffer_get_selection_bounds)(void *buffer, hero_ui_gtk_iter *start, hero_ui_gtk_iter *end);
    void (*text_buffer_get_iter_at_offset)(void *buffer, hero_ui_gtk_iter *iter, int offset);
    int (*text_iter_get_offset)(const hero_ui_gtk_iter *iter);
    int (*text_view_scroll_to_iter)(void *view, hero_ui_gtk_iter *iter, double margin, int use_align, double xalign, double yalign);
    int (*widget_activate_action_variant)(void *widget, const char *name, void *args);
    void (*editable_select_region)(void *editable, int start, int end);
    int (*editable_get_selection_bounds)(void *editable, int *start, int *end);
    void (*orientable_set_orientation)(void *orientable, int orientation);
    double (*monitor_get_scale)(void *monitor);
    size_t (*x11_display_get_type)(void);
    void *(*x11_display_get_xdisplay)(void *display);
    unsigned long (*x11_display_get_xrootwindow)(void *display);
    unsigned long (*x11_surface_get_xid)(void *surface);
    unsigned long (*x11_get_xatom_by_name_for_display)(void *display, const char *name);
    void (*x11_monitor_get_workarea)(void *monitor, int *rectangle);
    /* Xlib's, which GTK's X11 backend loads, and the XTest extension's. */
    int (*x_move_window)(void *display, unsigned long window, int x, int y);
    int (*x_translate_coordinates)(void *display, unsigned long from, unsigned long to, int x, int y, int *to_x, int *to_y, unsigned long *child);
    int (*x_get_window_property)(void *display, unsigned long window, unsigned long property, long offset, long length, int remove, unsigned long type, unsigned long *actual_type, int *actual_format, unsigned long *items, unsigned long *after, unsigned char **data);
    int (*x_free)(void *data);
    int (*x_sync)(void *display, int discard);
    int (*x_send_event)(void *display, unsigned long window, int propagate, long mask, void *event);
    int (*x_get_window_attributes)(void *display, unsigned long window, void *attributes);
    int (*x_get_input_focus)(void *display, unsigned long *focus, int *revert);
    int (*x_set_input_focus)(void *display, unsigned long focus, int revert, unsigned long time);
    int (*x_query_tree)(void *display, unsigned long window, unsigned long *root, unsigned long *parent, unsigned long **children, unsigned *count);
    unsigned long (*x_get_selection_owner)(void *display, unsigned long selection);
    void *(*x11_display_get_primary_monitor)(void *display);
    size_t (*wayland_display_get_type)(void);
    unsigned char (*x_keysym_to_keycode)(void *display, unsigned long keysym);
    int (*x_test_query_extension)(void *display, int *event, int *error, int *major, int *minor);
    int (*x_test_fake_key_event)(void *display, unsigned keycode, int press, unsigned long delay);
} hero_ui_gtk_functions;

static hero_ui_gtk_functions hero_ui_gtk;
static bool hero_ui_gtk_found;
static pthread_once_t hero_ui_gtk_once = PTHREAD_ONCE_INIT;

#define HERO_UI_GTK_LIBRARY "libgtk-4.so.1"
#define HERO_UI_GTK_XTEST_LIBRARY "libXtst.so.6"

/* One function by name into `*slot`; false where the library has none. C11
 * has no conversion between an object pointer and a function pointer, so the
 * address is copied by its bytes, which POSIX makes the same for both
 * (`dlsym`'s own page). */
static bool hero_ui_gtk_find(void *library, const char *name, void *slot, size_t slot_size) {
    void *found = dlsym(library, name);

    if (found == NULL || slot_size != sizeof found) {
        return false;
    }
    memcpy(slot, &found, sizeof found);
    return true;
}

#define HERO_UI_GTK_NEED(field, name) ok = hero_ui_gtk_find(library, name, &hero_ui_gtk.field, sizeof hero_ui_gtk.field) && ok
#define HERO_UI_GTK_MAY(field, name) (void)hero_ui_gtk_find(library, name, &hero_ui_gtk.field, sizeof hero_ui_gtk.field)

static void hero_ui_gtk_load(void) {
    bool ok = true;
    void *library = dlopen(HERO_UI_GTK_LIBRARY, RTLD_NOW | RTLD_LOCAL);

    if (library == NULL) {
        return;
    }
    HERO_UI_GTK_NEED(init_check, "gtk_init_check");
    HERO_UI_GTK_NEED(disable_setlocale, "gtk_disable_setlocale");
    HERO_UI_GTK_NEED(window_new, "gtk_window_new");
    HERO_UI_GTK_NEED(window_set_title, "gtk_window_set_title");
    HERO_UI_GTK_NEED(window_set_child, "gtk_window_set_child");
    HERO_UI_GTK_NEED(window_set_default_size, "gtk_window_set_default_size");
    HERO_UI_GTK_NEED(window_set_resizable, "gtk_window_set_resizable");
    HERO_UI_GTK_NEED(window_present, "gtk_window_present");
    HERO_UI_GTK_NEED(window_close, "gtk_window_close");
    HERO_UI_GTK_NEED(window_destroy, "gtk_window_destroy");
    HERO_UI_GTK_NEED(widget_set_visible, "gtk_widget_set_visible");
    HERO_UI_GTK_NEED(widget_get_visible, "gtk_widget_get_visible");
    HERO_UI_GTK_NEED(widget_set_sensitive, "gtk_widget_set_sensitive");
    HERO_UI_GTK_NEED(widget_is_sensitive, "gtk_widget_is_sensitive");
    HERO_UI_GTK_NEED(widget_set_size_request, "gtk_widget_set_size_request");
    HERO_UI_GTK_NEED(widget_get_size_request, "gtk_widget_get_size_request");
    HERO_UI_GTK_NEED(widget_get_preferred_size, "gtk_widget_get_preferred_size");
    HERO_UI_GTK_NEED(widget_set_hexpand, "gtk_widget_set_hexpand");
    HERO_UI_GTK_NEED(widget_set_vexpand, "gtk_widget_set_vexpand");
    HERO_UI_GTK_NEED(widget_get_width, "gtk_widget_get_width");
    HERO_UI_GTK_NEED(widget_get_height, "gtk_widget_get_height");
    HERO_UI_GTK_NEED(widget_realize, "gtk_widget_realize");
    HERO_UI_GTK_NEED(widget_get_realized, "gtk_widget_get_realized");
    HERO_UI_GTK_NEED(widget_add_controller, "gtk_widget_add_controller");
    HERO_UI_GTK_NEED(widget_insert_action_group, "gtk_widget_insert_action_group");
    HERO_UI_GTK_NEED(box_new, "gtk_box_new");
    HERO_UI_GTK_NEED(box_append, "gtk_box_append");
    HERO_UI_GTK_NEED(overlay_new, "gtk_overlay_new");
    HERO_UI_GTK_NEED(overlay_set_child, "gtk_overlay_set_child");
    HERO_UI_GTK_NEED(overlay_add_overlay, "gtk_overlay_add_overlay");
    HERO_UI_GTK_NEED(overlay_set_clip_overlay, "gtk_overlay_set_clip_overlay");
    HERO_UI_GTK_NEED(drawing_area_new, "gtk_drawing_area_new");
    HERO_UI_GTK_NEED(fixed_new, "gtk_fixed_new");
    HERO_UI_GTK_NEED(fixed_put, "gtk_fixed_put");
    HERO_UI_GTK_NEED(fixed_move, "gtk_fixed_move");
    HERO_UI_GTK_NEED(fixed_remove, "gtk_fixed_remove");
    HERO_UI_GTK_NEED(label_new, "gtk_label_new");
    HERO_UI_GTK_NEED(label_set_text, "gtk_label_set_text");
    HERO_UI_GTK_NEED(label_set_xalign, "gtk_label_set_xalign");
    HERO_UI_GTK_NEED(label_set_yalign, "gtk_label_set_yalign");
    HERO_UI_GTK_NEED(button_new_with_label, "gtk_button_new_with_label");
    HERO_UI_GTK_NEED(button_set_label, "gtk_button_set_label");
    HERO_UI_GTK_NEED(entry_new, "gtk_entry_new");
    HERO_UI_GTK_NEED(editable_set_text, "gtk_editable_set_text");
    HERO_UI_GTK_NEED(editable_get_text, "gtk_editable_get_text");
    HERO_UI_GTK_NEED(editable_set_position, "gtk_editable_set_position");
    HERO_UI_GTK_NEED(editable_delete_text, "gtk_editable_delete_text");
    HERO_UI_GTK_NEED(editable_insert_text, "gtk_editable_insert_text");
    HERO_UI_GTK_NEED(editable_get_editable, "gtk_editable_get_editable");
    HERO_UI_GTK_NEED(scrolled_window_new, "gtk_scrolled_window_new");
    HERO_UI_GTK_NEED(scrolled_window_set_child, "gtk_scrolled_window_set_child");
    HERO_UI_GTK_NEED(scrolled_window_set_policy, "gtk_scrolled_window_set_policy");
    HERO_UI_GTK_NEED(scrolled_window_set_has_frame, "gtk_scrolled_window_set_has_frame");
    HERO_UI_GTK_NEED(popover_new, "gtk_popover_new");
    HERO_UI_GTK_NEED(popover_set_child, "gtk_popover_set_child");
    HERO_UI_GTK_NEED(menu_button_new, "gtk_menu_button_new");
    HERO_UI_GTK_NEED(menu_button_set_popover, "gtk_menu_button_set_popover");
    HERO_UI_GTK_NEED(menu_button_popdown, "gtk_menu_button_popdown");
    HERO_UI_GTK_NEED(menu_button_popup, "gtk_menu_button_popup");
    HERO_UI_GTK_NEED(widget_set_focusable, "gtk_widget_set_focusable");
    HERO_UI_GTK_NEED(widget_is_ancestor, "gtk_widget_is_ancestor");
    HERO_UI_GTK_NEED(scrolled_window_set_max_content_height, "gtk_scrolled_window_set_max_content_height");
    HERO_UI_GTK_NEED(scrolled_window_set_propagate_natural_height, "gtk_scrolled_window_set_propagate_natural_height");
    HERO_UI_GTK_NEED(frame_new, "gtk_frame_new");
    HERO_UI_GTK_NEED(frame_set_child, "gtk_frame_set_child");
    HERO_UI_GTK_NEED(frame_set_label, "gtk_frame_set_label");
    HERO_UI_GTK_NEED(frame_get_label, "gtk_frame_get_label");
    HERO_UI_GTK_NEED(text_view_new, "gtk_text_view_new");
    HERO_UI_GTK_NEED(text_view_get_buffer, "gtk_text_view_get_buffer");
    HERO_UI_GTK_NEED(text_view_set_wrap_mode, "gtk_text_view_set_wrap_mode");
    HERO_UI_GTK_NEED(text_view_get_editable, "gtk_text_view_get_editable");
    HERO_UI_GTK_NEED(text_buffer_set_text, "gtk_text_buffer_set_text");
    HERO_UI_GTK_NEED(text_buffer_get_start_iter, "gtk_text_buffer_get_start_iter");
    HERO_UI_GTK_NEED(text_buffer_get_end_iter, "gtk_text_buffer_get_end_iter");
    HERO_UI_GTK_NEED(text_buffer_get_text, "gtk_text_buffer_get_text");
    HERO_UI_GTK_NEED(text_buffer_place_cursor, "gtk_text_buffer_place_cursor");
    HERO_UI_GTK_NEED(text_buffer_begin_user_action, "gtk_text_buffer_begin_user_action");
    HERO_UI_GTK_NEED(text_buffer_end_user_action, "gtk_text_buffer_end_user_action");
    HERO_UI_GTK_NEED(text_buffer_delete_interactive, "gtk_text_buffer_delete_interactive");
    HERO_UI_GTK_NEED(text_buffer_insert_interactive_at_cursor, "gtk_text_buffer_insert_interactive_at_cursor");
    HERO_UI_GTK_NEED(check_button_new_with_label, "gtk_check_button_new_with_label");
    HERO_UI_GTK_NEED(check_button_set_label, "gtk_check_button_set_label");
    HERO_UI_GTK_NEED(check_button_set_active, "gtk_check_button_set_active");
    HERO_UI_GTK_NEED(check_button_get_active, "gtk_check_button_get_active");
    HERO_UI_GTK_NEED(check_button_set_group, "gtk_check_button_set_group");
    HERO_UI_GTK_NEED(list_box_new, "gtk_list_box_new");
    HERO_UI_GTK_NEED(list_box_set_selection_mode, "gtk_list_box_set_selection_mode");
    HERO_UI_GTK_NEED(list_box_append, "gtk_list_box_append");
    HERO_UI_GTK_NEED(list_box_remove, "gtk_list_box_remove");
    HERO_UI_GTK_NEED(list_box_get_row_at_index, "gtk_list_box_get_row_at_index");
    HERO_UI_GTK_NEED(list_box_select_row, "gtk_list_box_select_row");
    HERO_UI_GTK_NEED(list_box_unselect_all, "gtk_list_box_unselect_all");
    HERO_UI_GTK_NEED(list_box_row_is_selected, "gtk_list_box_row_is_selected");
    HERO_UI_GTK_NEED(string_list_new, "gtk_string_list_new");
    HERO_UI_GTK_NEED(string_list_append, "gtk_string_list_append");
    HERO_UI_GTK_NEED(string_list_remove, "gtk_string_list_remove");
    HERO_UI_GTK_NEED(string_list_splice, "gtk_string_list_splice");
    HERO_UI_GTK_NEED(drop_down_new, "gtk_drop_down_new");
    HERO_UI_GTK_NEED(drop_down_set_model, "gtk_drop_down_set_model");
    HERO_UI_GTK_NEED(drop_down_set_selected, "gtk_drop_down_set_selected");
    HERO_UI_GTK_NEED(drop_down_get_selected, "gtk_drop_down_get_selected");
    HERO_UI_GTK_NEED(progress_bar_new, "gtk_progress_bar_new");
    HERO_UI_GTK_NEED(progress_bar_set_fraction, "gtk_progress_bar_set_fraction");
    HERO_UI_GTK_NEED(scale_new_with_range, "gtk_scale_new_with_range");
    HERO_UI_GTK_NEED(scale_set_draw_value, "gtk_scale_set_draw_value");
    HERO_UI_GTK_NEED(range_set_range, "gtk_range_set_range");
    HERO_UI_GTK_NEED(range_set_value, "gtk_range_set_value");
    HERO_UI_GTK_NEED(range_get_value, "gtk_range_get_value");
    HERO_UI_GTK_NEED(spin_button_new_with_range, "gtk_spin_button_new_with_range");
    HERO_UI_GTK_NEED(spin_button_set_range, "gtk_spin_button_set_range");
    HERO_UI_GTK_NEED(spin_button_set_value, "gtk_spin_button_set_value");
    HERO_UI_GTK_NEED(spin_button_get_value, "gtk_spin_button_get_value");
    HERO_UI_GTK_NEED(spin_button_set_digits, "gtk_spin_button_set_digits");
    HERO_UI_GTK_NEED(spin_button_set_numeric, "gtk_spin_button_set_numeric");
    HERO_UI_GTK_NEED(spin_button_update, "gtk_spin_button_update");
    HERO_UI_GTK_NEED(range_set_increments, "gtk_range_set_increments");
    HERO_UI_GTK_NEED(picture_new, "gtk_picture_new");
    HERO_UI_GTK_NEED(picture_set_paintable, "gtk_picture_set_paintable");
    HERO_UI_GTK_NEED(popover_menu_bar_new_from_model, "gtk_popover_menu_bar_new_from_model");
    HERO_UI_GTK_NEED(shortcut_controller_new, "gtk_shortcut_controller_new");
    HERO_UI_GTK_NEED(shortcut_controller_add_shortcut, "gtk_shortcut_controller_add_shortcut");
    HERO_UI_GTK_NEED(shortcut_controller_remove_shortcut, "gtk_shortcut_controller_remove_shortcut");
    HERO_UI_GTK_NEED(shortcut_new, "gtk_shortcut_new");
    HERO_UI_GTK_NEED(keyval_trigger_new, "gtk_keyval_trigger_new");
    HERO_UI_GTK_NEED(named_action_new, "gtk_named_action_new");
    HERO_UI_GTK_NEED(accelerator_name, "gtk_accelerator_name");
    HERO_UI_GTK_NEED(message_dialog_new, "gtk_message_dialog_new");
    HERO_UI_GTK_NEED(message_dialog_format_secondary_text, "gtk_message_dialog_format_secondary_text");
    HERO_UI_GTK_NEED(dialog_add_button, "gtk_dialog_add_button");
    HERO_UI_GTK_NEED(dialog_set_default_response, "gtk_dialog_set_default_response");
    HERO_UI_GTK_NEED(file_chooser_native_new, "gtk_file_chooser_native_new");
    HERO_UI_GTK_NEED(native_dialog_show, "gtk_native_dialog_show");
    HERO_UI_GTK_NEED(native_dialog_set_modal, "gtk_native_dialog_set_modal");
    HERO_UI_GTK_NEED(file_chooser_set_select_multiple, "gtk_file_chooser_set_select_multiple");
    HERO_UI_GTK_NEED(file_chooser_set_current_name, "gtk_file_chooser_set_current_name");
    HERO_UI_GTK_NEED(file_chooser_add_filter, "gtk_file_chooser_add_filter");
    HERO_UI_GTK_NEED(file_chooser_get_files, "gtk_file_chooser_get_files");
    HERO_UI_GTK_NEED(file_filter_new, "gtk_file_filter_new");
    HERO_UI_GTK_NEED(file_filter_set_name, "gtk_file_filter_set_name");
    HERO_UI_GTK_NEED(file_filter_add_pattern, "gtk_file_filter_add_pattern");
    HERO_UI_GTK_NEED(file_filter_get_type, "gtk_file_filter_get_type");
    HERO_UI_GTK_NEED(dialog_error_quark, "gtk_dialog_error_quark");
    HERO_UI_GTK_NEED(memory_texture_new, "gdk_memory_texture_new");
    HERO_UI_GTK_NEED(main_context_iteration, "g_main_context_iteration");
    HERO_UI_GTK_NEED(timeout_add, "g_timeout_add");
    HERO_UI_GTK_NEED(idle_add, "g_idle_add");
    HERO_UI_GTK_NEED(source_remove, "g_source_remove");
    HERO_UI_GTK_NEED(g_free, "g_free");
    HERO_UI_GTK_NEED(bytes_new, "g_bytes_new");
    HERO_UI_GTK_NEED(bytes_unref, "g_bytes_unref");
    HERO_UI_GTK_NEED(dgettext, "g_dgettext");
    HERO_UI_GTK_NEED(error_free, "g_error_free");
    HERO_UI_GTK_NEED(variant_new_string, "g_variant_new_string");
    HERO_UI_GTK_NEED(signal_connect_data, "g_signal_connect_data");
    HERO_UI_GTK_NEED(signal_emit_by_name, "g_signal_emit_by_name");
    HERO_UI_GTK_NEED(object_unref, "g_object_unref");
    HERO_UI_GTK_NEED(object_ref_sink, "g_object_ref_sink");
    HERO_UI_GTK_NEED(calendar_new, "gtk_calendar_new");
    HERO_UI_GTK_NEED(calendar_select_day, "gtk_calendar_select_day");
    HERO_UI_GTK_NEED(date_time_new_utc, "g_date_time_new_utc");
    HERO_UI_GTK_NEED(date_time_unref, "g_date_time_unref");
    HERO_UI_GTK_NEED(menu_button_set_label, "gtk_menu_button_set_label");
    HERO_UI_GTK_MAY(color_dialog_new, "gtk_color_dialog_new");
    HERO_UI_GTK_MAY(color_dialog_set_with_alpha, "gtk_color_dialog_set_with_alpha");
    HERO_UI_GTK_MAY(color_dialog_button_new, "gtk_color_dialog_button_new");
    HERO_UI_GTK_MAY(color_dialog_button_set_rgba, "gtk_color_dialog_button_set_rgba");
    HERO_UI_GTK_MAY(color_dialog_button_get_rgba, "gtk_color_dialog_button_get_rgba");
    HERO_UI_GTK_MAY(font_dialog_new, "gtk_font_dialog_new");
    HERO_UI_GTK_MAY(font_dialog_button_new, "gtk_font_dialog_button_new");
    HERO_UI_GTK_MAY(font_dialog_button_set_font_desc, "gtk_font_dialog_button_set_font_desc");
    HERO_UI_GTK_MAY(font_dialog_button_get_font_desc, "gtk_font_dialog_button_get_font_desc");
    HERO_UI_GTK_NEED(font_description_new, "pango_font_description_new");
    HERO_UI_GTK_NEED(font_description_from_string, "pango_font_description_from_string");
    HERO_UI_GTK_NEED(font_description_free, "pango_font_description_free");
    HERO_UI_GTK_NEED(font_description_set_family, "pango_font_description_set_family");
    HERO_UI_GTK_NEED(font_description_set_size, "pango_font_description_set_size");
    HERO_UI_GTK_NEED(font_description_set_weight, "pango_font_description_set_weight");
    HERO_UI_GTK_NEED(font_description_set_style, "pango_font_description_set_style");
    HERO_UI_GTK_NEED(font_description_get_family, "pango_font_description_get_family");
    HERO_UI_GTK_NEED(font_description_get_size, "pango_font_description_get_size");
    HERO_UI_GTK_NEED(font_description_get_weight, "pango_font_description_get_weight");
    HERO_UI_GTK_NEED(font_description_get_style, "pango_font_description_get_style");
    HERO_UI_GTK_NEED(widget_get_pango_context, "gtk_widget_get_pango_context");
    HERO_UI_GTK_NEED(pango_context_get_font_map, "pango_context_get_font_map");
    HERO_UI_GTK_NEED(font_map_list_families, "pango_font_map_list_families");
    HERO_UI_GTK_NEED(font_family_get_name, "pango_font_family_get_name");
    HERO_UI_GTK_NEED(font_family_list_faces, "pango_font_family_list_faces");
    HERO_UI_GTK_NEED(font_face_describe, "pango_font_face_describe");
    HERO_UI_GTK_NEED(menu_new, "g_menu_new");
    HERO_UI_GTK_NEED(menu_remove_all, "g_menu_remove_all");
    HERO_UI_GTK_NEED(menu_append_section, "g_menu_append_section");
    HERO_UI_GTK_NEED(menu_append_submenu, "g_menu_append_submenu");
    HERO_UI_GTK_NEED(menu_append_item, "g_menu_append_item");
    HERO_UI_GTK_NEED(menu_item_new, "g_menu_item_new");
    HERO_UI_GTK_NEED(menu_item_set_attribute_value, "g_menu_item_set_attribute_value");
    HERO_UI_GTK_NEED(simple_action_new, "g_simple_action_new");
    HERO_UI_GTK_NEED(simple_action_set_enabled, "g_simple_action_set_enabled");
    HERO_UI_GTK_NEED(simple_action_group_new, "g_simple_action_group_new");
    HERO_UI_GTK_NEED(action_map_add_action, "g_action_map_add_action");
    HERO_UI_GTK_NEED(action_map_remove_action, "g_action_map_remove_action");
    HERO_UI_GTK_NEED(action_activate, "g_action_activate");
    HERO_UI_GTK_NEED(list_model_get_n_items, "g_list_model_get_n_items");
    HERO_UI_GTK_NEED(list_model_get_item, "g_list_model_get_item");
    HERO_UI_GTK_NEED(file_get_path, "g_file_get_path");
    HERO_UI_GTK_NEED(list_store_new, "g_list_store_new");
    HERO_UI_GTK_NEED(list_store_append, "g_list_store_append");
    HERO_UI_GTK_MAY(alert_dialog_new, "gtk_alert_dialog_new");
    HERO_UI_GTK_MAY(alert_dialog_set_detail, "gtk_alert_dialog_set_detail");
    HERO_UI_GTK_MAY(alert_dialog_set_buttons, "gtk_alert_dialog_set_buttons");
    HERO_UI_GTK_MAY(alert_dialog_set_cancel_button, "gtk_alert_dialog_set_cancel_button");
    HERO_UI_GTK_MAY(alert_dialog_set_default_button, "gtk_alert_dialog_set_default_button");
    HERO_UI_GTK_MAY(alert_dialog_set_modal, "gtk_alert_dialog_set_modal");
    HERO_UI_GTK_MAY(alert_dialog_choose, "gtk_alert_dialog_choose");
    HERO_UI_GTK_MAY(alert_dialog_choose_finish, "gtk_alert_dialog_choose_finish");
    HERO_UI_GTK_MAY(file_dialog_new, "gtk_file_dialog_new");
    HERO_UI_GTK_MAY(file_dialog_set_title, "gtk_file_dialog_set_title");
    HERO_UI_GTK_MAY(file_dialog_set_modal, "gtk_file_dialog_set_modal");
    HERO_UI_GTK_MAY(file_dialog_set_initial_name, "gtk_file_dialog_set_initial_name");
    HERO_UI_GTK_MAY(file_dialog_set_filters, "gtk_file_dialog_set_filters");
    HERO_UI_GTK_MAY(file_dialog_open, "gtk_file_dialog_open");
    HERO_UI_GTK_MAY(file_dialog_open_finish, "gtk_file_dialog_open_finish");
    HERO_UI_GTK_MAY(file_dialog_open_multiple, "gtk_file_dialog_open_multiple");
    HERO_UI_GTK_MAY(file_dialog_open_multiple_finish, "gtk_file_dialog_open_multiple_finish");
    HERO_UI_GTK_MAY(file_dialog_save, "gtk_file_dialog_save");
    HERO_UI_GTK_MAY(file_dialog_save_finish, "gtk_file_dialog_save_finish");
    HERO_UI_GTK_MAY(file_filter_add_suffix, "gtk_file_filter_add_suffix");
    HERO_UI_GTK_NEED(notebook_new, "gtk_notebook_new");
    HERO_UI_GTK_NEED(notebook_append_page, "gtk_notebook_append_page");
    HERO_UI_GTK_NEED(notebook_remove_page, "gtk_notebook_remove_page");
    HERO_UI_GTK_NEED(notebook_page_num, "gtk_notebook_page_num");
    HERO_UI_GTK_NEED(notebook_set_current_page, "gtk_notebook_set_current_page");
    HERO_UI_GTK_NEED(notebook_get_current_page, "gtk_notebook_get_current_page");
    HERO_UI_GTK_NEED(notebook_set_tab_label_text, "gtk_notebook_set_tab_label_text");
    HERO_UI_GTK_NEED(notebook_set_scrollable, "gtk_notebook_set_scrollable");
    HERO_UI_GTK_NEED(notebook_get_n_pages, "gtk_notebook_get_n_pages");
    HERO_UI_GTK_NEED(widget_remove_controller, "gtk_widget_remove_controller");
    HERO_UI_GTK_NEED(settings_get_default, "gtk_settings_get_default");
    HERO_UI_GTK_NEED(object_get, "g_object_get");
    HERO_UI_GTK_NEED(surface_get_mapped, "gdk_surface_get_mapped");
    HERO_UI_GTK_NEED(column_view_column_set_expand, "gtk_column_view_column_set_expand");
    HERO_UI_GTK_NEED(paned_new, "gtk_paned_new");
    HERO_UI_GTK_NEED(paned_set_start_child, "gtk_paned_set_start_child");
    HERO_UI_GTK_NEED(paned_set_end_child, "gtk_paned_set_end_child");
    HERO_UI_GTK_NEED(paned_set_position, "gtk_paned_set_position");
    HERO_UI_GTK_NEED(paned_get_position, "gtk_paned_get_position");
    HERO_UI_GTK_NEED(paned_set_shrink_start_child, "gtk_paned_set_shrink_start_child");
    HERO_UI_GTK_NEED(paned_set_shrink_end_child, "gtk_paned_set_shrink_end_child");
    HERO_UI_GTK_NEED(paned_set_resize_start_child, "gtk_paned_set_resize_start_child");
    HERO_UI_GTK_NEED(paned_set_resize_end_child, "gtk_paned_set_resize_end_child");
    HERO_UI_GTK_NEED(widget_set_overflow, "gtk_widget_set_overflow");
    HERO_UI_GTK_NEED(widget_compute_point, "gtk_widget_compute_point");
    HERO_UI_GTK_NEED(scrolled_window_get_overlay_scrolling, "gtk_scrolled_window_get_overlay_scrolling");
    HERO_UI_GTK_NEED(scrolled_window_get_vscrollbar, "gtk_scrolled_window_get_vscrollbar");
    HERO_UI_GTK_NEED(list_box_set_activate_on_single_click, "gtk_list_box_set_activate_on_single_click");
    HERO_UI_GTK_NEED(list_box_row_get_index, "gtk_list_box_row_get_index");
    HERO_UI_GTK_NEED(widget_activate, "gtk_widget_activate");
    HERO_UI_GTK_NEED(editable_get_delegate, "gtk_editable_get_delegate");
    HERO_UI_GTK_NEED(widget_grab_focus, "gtk_widget_grab_focus");
    HERO_UI_GTK_NEED(root_get_focus, "gtk_root_get_focus");
    HERO_UI_GTK_NEED(widget_get_parent, "gtk_widget_get_parent");
    HERO_UI_GTK_NEED(window_set_default_widget, "gtk_window_set_default_widget");
    HERO_UI_GTK_NEED(shortcut_controller_set_scope, "gtk_shortcut_controller_set_scope");
    HERO_UI_GTK_NEED(activate_action_get, "gtk_activate_action_get");
    HERO_UI_GTK_NEED(callback_action_new, "gtk_callback_action_new");
    HERO_UI_GTK_NEED(shortcut_set_arguments, "gtk_shortcut_set_arguments");
    HERO_UI_GTK_NEED(text_buffer_begin_irreversible_action, "gtk_text_buffer_begin_irreversible_action");
    HERO_UI_GTK_NEED(text_buffer_end_irreversible_action, "gtk_text_buffer_end_irreversible_action");
    HERO_UI_GTK_NEED(password_entry_new, "gtk_password_entry_new");
    HERO_UI_GTK_NEED(progress_bar_pulse, "gtk_progress_bar_pulse");
    HERO_UI_GTK_NEED(progress_bar_set_pulse_step, "gtk_progress_bar_set_pulse_step");
    HERO_UI_GTK_NEED(simple_action_new_stateful, "g_simple_action_new_stateful");
    HERO_UI_GTK_NEED(simple_action_set_state, "g_simple_action_set_state");
    HERO_UI_GTK_NEED(variant_new_boolean, "g_variant_new_boolean");
    HERO_UI_GTK_NEED(variant_type_new, "g_variant_type_new");
    HERO_UI_GTK_NEED(variant_type_free, "g_variant_type_free");
    HERO_UI_GTK_NEED(menu_item_set_action_and_target_value, "g_menu_item_set_action_and_target_value");
    HERO_UI_GTK_NEED(popover_menu_new_from_model, "gtk_popover_menu_new_from_model");
    HERO_UI_GTK_NEED(widget_set_parent, "gtk_widget_set_parent");
    HERO_UI_GTK_NEED(widget_unparent, "gtk_widget_unparent");
    HERO_UI_GTK_NEED(popover_set_pointing_to, "gtk_popover_set_pointing_to");
    HERO_UI_GTK_NEED(popover_set_has_arrow, "gtk_popover_set_has_arrow");
    HERO_UI_GTK_NEED(popover_popup, "gtk_popover_popup");
    HERO_UI_GTK_NEED(widget_set_halign, "gtk_widget_set_halign");
    HERO_UI_GTK_NEED(gesture_click_new, "gtk_gesture_click_new");
    HERO_UI_GTK_NEED(gesture_single_set_button, "gtk_gesture_single_set_button");
    HERO_UI_GTK_NEED(gesture_set_state, "gtk_gesture_set_state");
    HERO_UI_GTK_NEED(entry_set_extra_menu, "gtk_entry_set_extra_menu");
    HERO_UI_GTK_NEED(password_entry_set_extra_menu, "gtk_password_entry_set_extra_menu");
    HERO_UI_GTK_NEED(text_view_set_extra_menu, "gtk_text_view_set_extra_menu");
    HERO_UI_GTK_NEED(widget_get_display, "gtk_widget_get_display");
    HERO_UI_GTK_NEED(display_get_default, "gdk_display_get_default");
    HERO_UI_GTK_NEED(display_get_clipboard, "gdk_display_get_clipboard");
    HERO_UI_GTK_NEED(clipboard_set_text, "gdk_clipboard_set_text");
    HERO_UI_GTK_NEED(clipboard_set_texture, "gdk_clipboard_set_texture");
    HERO_UI_GTK_NEED(clipboard_set_content, "gdk_clipboard_set_content");
    HERO_UI_GTK_NEED(content_provider_new_for_bytes, "gdk_content_provider_new_for_bytes");
    HERO_UI_GTK_NEED(content_provider_new_union, "gdk_content_provider_new_union");
    HERO_UI_GTK_NEED(clipboard_read_text_async, "gdk_clipboard_read_text_async");
    HERO_UI_GTK_NEED(clipboard_read_text_finish, "gdk_clipboard_read_text_finish");
    HERO_UI_GTK_NEED(clipboard_read_value_async, "gdk_clipboard_read_value_async");
    HERO_UI_GTK_NEED(clipboard_read_value_finish, "gdk_clipboard_read_value_finish");
    HERO_UI_GTK_NEED(clipboard_read_texture_async, "gdk_clipboard_read_texture_async");
    HERO_UI_GTK_NEED(clipboard_read_texture_finish, "gdk_clipboard_read_texture_finish");
    HERO_UI_GTK_NEED(clipboard_get_formats, "gdk_clipboard_get_formats");
    HERO_UI_GTK_NEED(content_formats_builder_new, "gdk_content_formats_builder_new");
    HERO_UI_GTK_NEED(content_formats_builder_add_gtype, "gdk_content_formats_builder_add_gtype");
    HERO_UI_GTK_NEED(content_formats_builder_free_to_formats, "gdk_content_formats_builder_free_to_formats");
    HERO_UI_GTK_NEED(content_formats_union_deserialize_mime_types, "gdk_content_formats_union_deserialize_mime_types");
    HERO_UI_GTK_NEED(content_formats_match, "gdk_content_formats_match");
    HERO_UI_GTK_NEED(content_formats_unref, "gdk_content_formats_unref");
    HERO_UI_GTK_NEED(texture_get_type, "gdk_texture_get_type");
    HERO_UI_GTK_NEED(file_list_get_type, "gdk_file_list_get_type");
    HERO_UI_GTK_NEED(slist_free, "g_slist_free");
    HERO_UI_GTK_NEED(value_get_boxed, "g_value_get_boxed");
    HERO_UI_GTK_NEED(filename_to_uri, "g_filename_to_uri");
    HERO_UI_GTK_NEED(texture_get_width, "gdk_texture_get_width");
    HERO_UI_GTK_NEED(texture_get_height, "gdk_texture_get_height");
    HERO_UI_GTK_NEED(texture_download, "gdk_texture_download");
    HERO_UI_GTK_NEED(io_error_quark, "g_io_error_quark");
    HERO_UI_GTK_NEED(cancellable_new, "g_cancellable_new");
    HERO_UI_GTK_NEED(cancellable_cancel, "g_cancellable_cancel");
    HERO_UI_GTK_NEED(column_view_new, "gtk_column_view_new");
    HERO_UI_GTK_NEED(column_view_append_column, "gtk_column_view_append_column");
    HERO_UI_GTK_NEED(column_view_remove_column, "gtk_column_view_remove_column");
    HERO_UI_GTK_NEED(column_view_get_sorter, "gtk_column_view_get_sorter");
    HERO_UI_GTK_NEED(column_view_sort_by_column, "gtk_column_view_sort_by_column");
    HERO_UI_GTK_NEED(column_view_set_reorderable, "gtk_column_view_set_reorderable");
    HERO_UI_GTK_NEED(column_view_column_new, "gtk_column_view_column_new");
    HERO_UI_GTK_NEED(column_view_column_set_sorter, "gtk_column_view_column_set_sorter");
    HERO_UI_GTK_NEED(column_view_column_set_resizable, "gtk_column_view_column_set_resizable");
    HERO_UI_GTK_NEED(custom_sorter_new, "gtk_custom_sorter_new");
    HERO_UI_GTK_NEED(signal_list_item_factory_new, "gtk_signal_list_item_factory_new");
    HERO_UI_GTK_NEED(list_item_set_child, "gtk_list_item_set_child");
    HERO_UI_GTK_NEED(list_item_get_child, "gtk_list_item_get_child");
    HERO_UI_GTK_NEED(list_item_get_item, "gtk_list_item_get_item");
    HERO_UI_GTK_NEED(multi_selection_new, "gtk_multi_selection_new");
    HERO_UI_GTK_NEED(single_selection_new, "gtk_single_selection_new");
    HERO_UI_GTK_NEED(single_selection_set_autoselect, "gtk_single_selection_set_autoselect");
    HERO_UI_GTK_NEED(single_selection_set_can_unselect, "gtk_single_selection_set_can_unselect");
    HERO_UI_GTK_NEED(single_selection_get_selected, "gtk_single_selection_get_selected");
    HERO_UI_GTK_NEED(single_selection_set_selected, "gtk_single_selection_set_selected");
    HERO_UI_GTK_NEED(selection_model_select_item, "gtk_selection_model_select_item");
    HERO_UI_GTK_NEED(selection_model_unselect_all, "gtk_selection_model_unselect_all");
    HERO_UI_GTK_NEED(selection_model_is_selected, "gtk_selection_model_is_selected");
    HERO_UI_GTK_NEED(string_object_get_string, "gtk_string_object_get_string");
    HERO_UI_GTK_NEED(string_list_get_string, "gtk_string_list_get_string");
    HERO_UI_GTK_NEED(tree_list_model_new, "gtk_tree_list_model_new");
    HERO_UI_GTK_NEED(tree_list_model_get_row, "gtk_tree_list_model_get_row");
    HERO_UI_GTK_NEED(tree_list_model_get_child_row, "gtk_tree_list_model_get_child_row");
    HERO_UI_GTK_NEED(tree_list_row_get_child_row, "gtk_tree_list_row_get_child_row");
    HERO_UI_GTK_NEED(tree_list_row_get_item, "gtk_tree_list_row_get_item");
    HERO_UI_GTK_NEED(tree_list_row_get_expanded, "gtk_tree_list_row_get_expanded");
    HERO_UI_GTK_NEED(tree_list_row_set_expanded, "gtk_tree_list_row_set_expanded");
    HERO_UI_GTK_NEED(tree_list_row_get_position, "gtk_tree_list_row_get_position");
    HERO_UI_GTK_NEED(tree_expander_new, "gtk_tree_expander_new");
    HERO_UI_GTK_NEED(tree_expander_set_list_row, "gtk_tree_expander_set_list_row");
    HERO_UI_GTK_NEED(tree_expander_set_child, "gtk_tree_expander_set_child");
    HERO_UI_GTK_NEED(list_view_new, "gtk_list_view_new");
    HERO_UI_GTK_NEED(object_ref, "g_object_ref");
    HERO_UI_GTK_NEED(object_set_data, "g_object_set_data");
    HERO_UI_GTK_NEED(object_get_data, "g_object_get_data");
    HERO_UI_GTK_NEED(signal_handlers_disconnect_matched, "g_signal_handlers_disconnect_matched");
    HERO_UI_GTK_NEED(native_get_surface, "gtk_native_get_surface");
    HERO_UI_GTK_NEED(display_get_monitors, "gdk_display_get_monitors");
    HERO_UI_GTK_NEED(monitor_get_geometry, "gdk_monitor_get_geometry");
    HERO_UI_GTK_NEED(monitor_get_scale_factor, "gdk_monitor_get_scale_factor");
    HERO_UI_GTK_NEED(surface_get_scale_factor, "gdk_surface_get_scale_factor");
    HERO_UI_GTK_NEED(surface_get_width, "gdk_surface_get_width");
    HERO_UI_GTK_NEED(surface_get_height, "gdk_surface_get_height");
    HERO_UI_GTK_NEED(window_maximize, "gtk_window_maximize");
    HERO_UI_GTK_NEED(window_unmaximize, "gtk_window_unmaximize");
    HERO_UI_GTK_NEED(window_minimize, "gtk_window_minimize");
    HERO_UI_GTK_NEED(window_unminimize, "gtk_window_unminimize");
    HERO_UI_GTK_NEED(window_fullscreen, "gtk_window_fullscreen");
    HERO_UI_GTK_NEED(window_unfullscreen, "gtk_window_unfullscreen");
    HERO_UI_GTK_NEED(toplevel_get_state, "gdk_toplevel_get_state");
    HERO_UI_GTK_NEED(toplevel_set_icon_list, "gdk_toplevel_set_icon_list");
    HERO_UI_GTK_NEED(window_set_decorated, "gtk_window_set_decorated");
    HERO_UI_GTK_NEED(widget_set_opacity, "gtk_widget_set_opacity");
    HERO_UI_GTK_NEED(window_set_modal, "gtk_window_set_modal");
    HERO_UI_GTK_NEED(window_set_transient_for, "gtk_window_set_transient_for");
    HERO_UI_GTK_NEED(widget_get_mapped, "gtk_widget_get_mapped");
    HERO_UI_GTK_NEED(window_is_active, "gtk_window_is_active");
    HERO_UI_GTK_NEED(text_grab_focus_without_selecting, "gtk_text_grab_focus_without_selecting");
    HERO_UI_GTK_NEED(window_get_toplevels, "gtk_window_get_toplevels");
    HERO_UI_GTK_NEED(widget_get_first_child, "gtk_widget_get_first_child");
    HERO_UI_GTK_NEED(widget_get_next_sibling, "gtk_widget_get_next_sibling");
    HERO_UI_GTK_NEED(button_get_type, "gtk_button_get_type");
    HERO_UI_GTK_NEED(button_get_label, "gtk_button_get_label");
    HERO_UI_GTK_NEED(native_dialog_hide, "gtk_native_dialog_hide");
    HERO_UI_GTK_NEED(bus_get_sync, "g_bus_get_sync");
    HERO_UI_GTK_NEED(dbus_connection_call_sync, "g_dbus_connection_call_sync");
    HERO_UI_GTK_NEED(variant_new, "g_variant_new");
    HERO_UI_GTK_NEED(variant_new_strv, "g_variant_new_strv");
    HERO_UI_GTK_NEED(variant_new_array, "g_variant_new_array");
    HERO_UI_GTK_NEED(variant_unref, "g_variant_unref");
    HERO_UI_GTK_NEED(get_prgname, "g_get_prgname");
    HERO_UI_GTK_NEED(object_class_find_property, "g_object_class_find_property");
    HERO_UI_GTK_NEED(object_set, "g_object_set");
    HERO_UI_GTK_NEED(accessible_update_property, "gtk_accessible_update_property");
    HERO_UI_GTK_NEED(accessible_reset_property, "gtk_accessible_reset_property");
    HERO_UI_GTK_NEED(accessible_update_relation, "gtk_accessible_update_relation");
    HERO_UI_GTK_NEED(accessible_reset_relation, "gtk_accessible_reset_relation");
    HERO_UI_GTK_NEED(get_minor_version, "gtk_get_minor_version");
    HERO_UI_GTK_NEED(list_append, "g_list_append");
    HERO_UI_GTK_NEED(list_free, "g_list_free");
    HERO_UI_GTK_NEED(type_check_instance_is_a, "g_type_check_instance_is_a");
    HERO_UI_GTK_NEED(dbus_address_get_for_bus_sync, "g_dbus_address_get_for_bus_sync");
    HERO_UI_GTK_NEED(dbus_connection_new_for_address_sync, "g_dbus_connection_new_for_address_sync");
    HERO_UI_GTK_NEED(dbus_connection_close_sync, "g_dbus_connection_close_sync");
    HERO_UI_GTK_NEED(dbus_connection_get_unique_name, "g_dbus_connection_get_unique_name");
    HERO_UI_GTK_NEED(dbus_node_info_new_for_xml, "g_dbus_node_info_new_for_xml");
    HERO_UI_GTK_NEED(dbus_node_info_lookup_interface, "g_dbus_node_info_lookup_interface");
    HERO_UI_GTK_NEED(dbus_node_info_unref, "g_dbus_node_info_unref");
    HERO_UI_GTK_NEED(dbus_connection_register_object, "g_dbus_connection_register_object");
    HERO_UI_GTK_NEED(dbus_connection_unregister_object, "g_dbus_connection_unregister_object");
    HERO_UI_GTK_NEED(dbus_connection_emit_signal, "g_dbus_connection_emit_signal");
    HERO_UI_GTK_NEED(dbus_connection_call, "g_dbus_connection_call");
    HERO_UI_GTK_NEED(dbus_connection_call_finish, "g_dbus_connection_call_finish");
    HERO_UI_GTK_NEED(dbus_connection_signal_subscribe, "g_dbus_connection_signal_subscribe");
    HERO_UI_GTK_NEED(dbus_connection_signal_unsubscribe, "g_dbus_connection_signal_unsubscribe");
    HERO_UI_GTK_NEED(dbus_method_invocation_return_value, "g_dbus_method_invocation_return_value");
    HERO_UI_GTK_NEED(dbus_method_invocation_return_dbus_error, "g_dbus_method_invocation_return_dbus_error");
    HERO_UI_GTK_NEED(variant_builder_new, "g_variant_builder_new");
    HERO_UI_GTK_NEED(variant_builder_add_value, "g_variant_builder_add_value");
    HERO_UI_GTK_NEED(variant_builder_end, "g_variant_builder_end");
    HERO_UI_GTK_NEED(variant_builder_unref, "g_variant_builder_unref");
    HERO_UI_GTK_NEED(variant_new_fixed_array, "g_variant_new_fixed_array");
    HERO_UI_GTK_NEED(variant_new_variant, "g_variant_new_variant");
    HERO_UI_GTK_NEED(variant_get_child_value, "g_variant_get_child_value");
    HERO_UI_GTK_NEED(variant_n_children, "g_variant_n_children");
    HERO_UI_GTK_NEED(variant_get_int32, "g_variant_get_int32");
    HERO_UI_GTK_NEED(variant_get_uint32, "g_variant_get_uint32");
    HERO_UI_GTK_NEED(variant_get_boolean, "g_variant_get_boolean");
    HERO_UI_GTK_NEED(variant_is_of_type, "g_variant_is_of_type");
    HERO_UI_GTK_NEED(variant_ref_sink, "g_variant_ref_sink");
    HERO_UI_GTK_NEED(variant_get_string, "g_variant_get_string");
    HERO_UI_GTK_NEED(variant_get_strv, "g_variant_get_strv");
    HERO_UI_GTK_NEED(variant_get_fixed_array, "g_variant_get_fixed_array");
    HERO_UI_GTK_NEED(keyval_name, "gdk_keyval_name");
    HERO_UI_GTK_NEED(drop_target_new, "gtk_drop_target_new");
    HERO_UI_GTK_NEED(event_controller_set_propagation_phase, "gtk_event_controller_set_propagation_phase");
    HERO_UI_GTK_NEED(widget_pick, "gtk_widget_pick");
    HERO_UI_GTK_NEED(file_new_for_path, "g_file_new_for_path");
    HERO_UI_GTK_NEED(value_init, "g_value_init");
    HERO_UI_GTK_NEED(value_take_boxed, "g_value_take_boxed");
    HERO_UI_GTK_NEED(value_unset, "g_value_unset");
    HERO_UI_GTK_MAY(file_list_new_from_array, "gdk_file_list_new_from_array");
    HERO_UI_GTK_MAY(file_list_get_files, "gdk_file_list_get_files");
    HERO_UI_GTK_MAY(file_dialog_select_folder, "gtk_file_dialog_select_folder");
    HERO_UI_GTK_MAY(file_dialog_select_folder_finish, "gtk_file_dialog_select_folder_finish");
    HERO_UI_GTK_MAY(file_dialog_select_multiple_folders, "gtk_file_dialog_select_multiple_folders");
    HERO_UI_GTK_MAY(file_dialog_select_multiple_folders_finish, "gtk_file_dialog_select_multiple_folders_finish");
    HERO_UI_GTK_MAY(texture_downloader_new, "gdk_texture_downloader_new");
    HERO_UI_GTK_MAY(texture_downloader_set_format, "gdk_texture_downloader_set_format");
    HERO_UI_GTK_MAY(texture_downloader_download_into, "gdk_texture_downloader_download_into");
    HERO_UI_GTK_MAY(texture_downloader_free, "gdk_texture_downloader_free");
    HERO_UI_GTK_MAY(column_view_sorter_get_primary_sort_column, "gtk_column_view_sorter_get_primary_sort_column");
    HERO_UI_GTK_MAY(column_view_sorter_get_primary_sort_order, "gtk_column_view_sorter_get_primary_sort_order");
    HERO_UI_GTK_NEED(separator_new, "gtk_separator_new");
    HERO_UI_GTK_NEED(widget_set_tooltip_text, "gtk_widget_set_tooltip_text");
    HERO_UI_GTK_NEED(widget_get_tooltip_text, "gtk_widget_get_tooltip_text");
    HERO_UI_GTK_NEED(notebook_get_tab_label, "gtk_notebook_get_tab_label");
    HERO_UI_GTK_NEED(set_prgname, "g_set_prgname");
    HERO_UI_GTK_NEED(filename_from_uri, "g_filename_from_uri");
    HERO_UI_GTK_NEED(set_application_name, "g_set_application_name");
    HERO_UI_GTK_NEED(get_application_name, "g_get_application_name");
    HERO_UI_GTK_MAY(set_program_class, "gdk_set_program_class");
    HERO_UI_GTK_NEED(unix_fd_add, "g_unix_fd_add");
    HERO_UI_GTK_NEED(text_buffer_undo, "gtk_text_buffer_undo");
    HERO_UI_GTK_NEED(text_buffer_redo, "gtk_text_buffer_redo");
    HERO_UI_GTK_NEED(text_buffer_get_can_undo, "gtk_text_buffer_get_can_undo");
    HERO_UI_GTK_NEED(text_buffer_get_can_redo, "gtk_text_buffer_get_can_redo");
    HERO_UI_GTK_NEED(text_buffer_select_range, "gtk_text_buffer_select_range");
    HERO_UI_GTK_NEED(text_buffer_get_selection_bounds, "gtk_text_buffer_get_selection_bounds");
    HERO_UI_GTK_NEED(text_buffer_get_iter_at_offset, "gtk_text_buffer_get_iter_at_offset");
    HERO_UI_GTK_NEED(text_iter_get_offset, "gtk_text_iter_get_offset");
    HERO_UI_GTK_NEED(text_view_scroll_to_iter, "gtk_text_view_scroll_to_iter");
    HERO_UI_GTK_NEED(widget_activate_action_variant, "gtk_widget_activate_action_variant");
    HERO_UI_GTK_NEED(editable_select_region, "gtk_editable_select_region");
    HERO_UI_GTK_NEED(editable_get_selection_bounds, "gtk_editable_get_selection_bounds");
    HERO_UI_GTK_NEED(orientable_set_orientation, "gtk_orientable_set_orientation");
    HERO_UI_GTK_MAY(monitor_get_scale, "gdk_monitor_get_scale");
    HERO_UI_GTK_MAY(x11_display_get_type, "gdk_x11_display_get_type");
    HERO_UI_GTK_MAY(x11_display_get_xdisplay, "gdk_x11_display_get_xdisplay");
    HERO_UI_GTK_MAY(x11_display_get_xrootwindow, "gdk_x11_display_get_xrootwindow");
    HERO_UI_GTK_MAY(x11_surface_get_xid, "gdk_x11_surface_get_xid");
    HERO_UI_GTK_MAY(x11_get_xatom_by_name_for_display, "gdk_x11_get_xatom_by_name_for_display");
    HERO_UI_GTK_MAY(x11_monitor_get_workarea, "gdk_x11_monitor_get_workarea");
    HERO_UI_GTK_MAY(x_move_window, "XMoveWindow");
    HERO_UI_GTK_MAY(x_translate_coordinates, "XTranslateCoordinates");
    HERO_UI_GTK_MAY(x_get_window_property, "XGetWindowProperty");
    HERO_UI_GTK_MAY(x_free, "XFree");
    HERO_UI_GTK_MAY(x_sync, "XSync");
    HERO_UI_GTK_MAY(x_send_event, "XSendEvent");
    HERO_UI_GTK_MAY(x_keysym_to_keycode, "XKeysymToKeycode");
    HERO_UI_GTK_MAY(x_get_window_attributes, "XGetWindowAttributes");
    HERO_UI_GTK_MAY(x_get_input_focus, "XGetInputFocus");
    HERO_UI_GTK_MAY(x_set_input_focus, "XSetInputFocus");
    HERO_UI_GTK_MAY(x_query_tree, "XQueryTree");
    HERO_UI_GTK_MAY(x_get_selection_owner, "XGetSelectionOwner");
    HERO_UI_GTK_MAY(x11_display_get_primary_monitor, "gdk_x11_display_get_primary_monitor");
    HERO_UI_GTK_MAY(wayland_display_get_type, "gdk_wayland_display_get_type");
    {
        /* X11's XTest extension, the one way X11 lets a client press a key
         * as the keyboard does; GTK needs none, so it may be missing. */
        void *xtest = dlopen(HERO_UI_GTK_XTEST_LIBRARY, RTLD_NOW | RTLD_LOCAL);

        if (xtest != NULL) {
            (void)hero_ui_gtk_find(xtest, "XTestQueryExtension", &hero_ui_gtk.x_test_query_extension, sizeof hero_ui_gtk.x_test_query_extension);
            (void)hero_ui_gtk_find(xtest, "XTestFakeKeyEvent", &hero_ui_gtk.x_test_fake_key_event, sizeof hero_ui_gtk.x_test_fake_key_event);
        }
    }
    hero_ui_gtk_found = ok;
}

/* Whether the library and every function of GTK 4.0 this arm calls are
 * there, found once. */
static bool hero_ui_gtk_loaded(void) {
    (void)pthread_once(&hero_ui_gtk_once, hero_ui_gtk_load);
    return hero_ui_gtk_found;
}

/* GTK IS LOADED BEFORE `main` (defect 3070). GDK's own library constructor,
 * `stash_and_unset_environment` (GTK 4.18.6's `gdk/gdk.c`), takes
 * `DESKTOP_STARTUP_ID` and `XDG_ACTIVATION_TOKEN` out of the process's
 * environment the moment the library is loaded: the write `hero_sys.h`'s NO
 * DOOR WRITES THE ENVIRONMENT keeps out, made by GTK's code and not the arm's,
 * so no edit of the arm's calls takes it away. Loaded by the first question a
 * program asked of `ui`, from whichever thread asked it, the write met
 * whatever another thread read with `os.env` at that moment, which C leaves
 * undefined. Loaded by this constructor, it is made before `main`, while the
 * process runs no thread of the program's (a C library's own constructor may
 * have started one, which nothing here can see), and the first question
 * finds the load made. The layer is an archive, so this member, and this
 * constructor with it, is linked only into a program that calls the arm: a
 * program with no `ui` loads nothing.
 *
 * What it costs, measured in Linux arm64 (Debian 13, GTK 4.18.6) on
 * 2026-12-08: the load, 7 ms (75 ms the first time after the image started)
 * and 2,476 resident pages, at the start of every program that calls the arm,
 * which paid them at its first question until then; and the two variables
 * are gone from the start, so a child started before the first window no
 * longer inherits them, as GTK means them to be taken. */
__attribute__((constructor)) static void hero_ui_gtk_load_first(void) {
    (void)hero_ui_gtk_loaded();
}

struct hero_ui_native {
    int64_t id;
    int64_t kind;
    int64_t parent;
    /* The window it stands in; a window's own number, a menu item's its
     * menu's window. */
    int64_t window;
    /* What stands in the window's content: the control, the scrolled window
     * around a list or a text area, a radio group's own `GtkFixed`; a
     * window's `GtkWindow`. */
    void *widget;
    /* The list box, the text view, the drop-down and its strings, a text
     * area's buffer. */
    void *inner;
    void *buffer;
    void *strings;
    /* Shown as the program asks; a placed widget shows once placed too. */
    bool visible;
    bool enabled;
    bool placed;
    int64_t x;
    int64_t y;
    int64_t width;
    int64_t height;
    /* A radio group's items and where each was placed, four numbers an item,
     * a width below 0 where it was not. */
    void **radios;
    int64_t *radio_places;
    int64_t radio_count;
    /* A list's or a combo box's items, and whether a combo box's list starts
     * with the empty row of no choice (A COMBO BOX). */
    int64_t items;
    bool placeholder;
    /* A slider's or a progress bar's range and value, exact. */
    int64_t least;
    int64_t most;
    int64_t value;
    /* A picture's size in pixels. */
    int64_t image_width;
    int64_t image_height;
    /* A window's content, its drawing area, its menu bar and its model, its
     * actions and its shortcuts. */
    void *fixed;
    void *area;
    void *bar;
    void *bar_model;
    void *actions;
    void *shortcuts;
    /* A window's content size and least size in points, the default size it
     * was given last, and whether a new size of the content is the person's
     * act `inject` gave. */
    int64_t content_width;
    int64_t content_height;
    int64_t least_width;
    int64_t least_height;
    int asked_width;
    int asked_height;
    bool resize_injected;
    /* A menu's model; a window's menus, a menu's items and separators, in
     * the order made. */
    void *menu_model;
    hero_ui_ids order;
    /* A menu's or an item's text as given. */
    char *label;
    /* An item's action and shortcut, its key value and the keys held. */
    void *action;
    void *shortcut;
    unsigned keyval;
    unsigned held;
    /* A menu item's check mode (`HERO_UI_CHECK_*`), whether it is checked,
     * and its role. */
    int64_t check;
    bool checked;
    int64_t role;
    /* The widget's context menu, 0 for none; a context menu's popover, its
     * click and its keys, on the widget `inner` names. */
    int64_t context;
    void *popover;
    void *gesture;
    void *keys;
    /* A button's key (`HERO_UI_BUTTON_KEY_*`) and the controller holding its
     * Escape; a window's buttons for Return and Escape, 0 for none. */
    int64_t button_key;
    void *key_controller;
    int64_t enter_button;
    int64_t escape_button;
    /* A text field drawn masked; a progress bar's pulse, 0 while it stands. */
    bool masked;
    unsigned pulse;
    /* A split's divider: its size along the split's axis when its place was
     * last told, and whether a pane is its first or its second. */
    int split_extent;
    int pane_slot;
    /* A table's or a tree's selection model, a table's columns and cells, a
     * tree's items (A TABLE, A TREE). */
    void *selection;
    void **columns;
    int64_t column_count;
    char **cells;
    int64_t rows;
    struct hero_ui_gtk_tree *tree;
    /* A window among the screens (WINDOWS ON THE SCREEN): the place the
     * program asked while it was not shown, whether it is watched, what was
     * told of it last, and whether the program's own call is moving it. */
    bool want_placed;
    int64_t want_screen;
    int64_t want_x;
    int64_t want_y;
    bool watched;
    bool quiet;
    int64_t told_state;
    int64_t told_screen;
    int64_t told_x;
    int64_t told_y;
    bool on_top;
    int64_t asked_state;
    bool placed_known;
    bool focus_given;
    bool want_framed;
    /* What a move asks beyond the frame's place to land it there: learned
     * from the window manager's last move, the gravity it reads. */
    bool move_known;
    int64_t move_dx;
    int64_t move_dy;
    /* Whether the content size is the program's, not yet given by GTK, so
     * that a content of another size in a window of the size asked is GTK
     * still laying the window out rather than the person's resize. */
    bool content_asked;
    /* A table's sorter; a split's panes. */
    void *sorter;
    int64_t panes;
    /* The accessible name the program gave, NULL for none. */
    char *accessible;
    /* A tray icon (AN ICON IN THE TRAY): its own connection to the session
     * bus while it is shown, NULL while it is not, the two objects it serves
     * there and its watch of the watcher's name; its menu's layout's
     * revision and whether a change waits to be told; its icon, ARGB32 in
     * the network's byte order, `image_width` by `image_height`. */
    void *bus;
    unsigned item_object;
    unsigned menu_object;
    unsigned watcher_watch;
    uint32_t revision;
    bool layout_due;
    uint8_t *argb;
    /* A window's drop target while it takes dropped files, else NULL. */
    void *drop_target;
    /* A tray icon's tip, NULL for none: the host draws it, so it is kept
     * here; every other widget's is GTK's own. */
    char *tip;
    /* A group box's insets (left, top, right, bottom), measured once as it
     * was made. */
    int64_t insets[4];
    /* An editable combo box: its menu button, the list box in the button's
     * popover, the text its entry held when it last changed, and whether the
     * combo itself is setting the entry (an item chosen, a completion). */
    void *drop;
    void *choices;
    char *seen;
    char *completing;
    bool setting;
    /* A picker's calendar and its hours, minutes and seconds (A DATE AND A
     * TIME PICKED), NULL for a part its kind has not; its drop is the button
     * that opens the calendar. */
    void *parts[4];
    /* A drawing area's record in its member, `hero_ui_canvas_gtk.c`, which
     * holds the area and its drawing (A DRAWING AREA). */
    struct hero_ui_canvas_gtk *canvas;
};

/* What the calls below `hero_ui_arm_create` define and it calls. */
static bool hero_ui_gtk_make_box(hero_ui_native *made, hero_ui_native *owner);
static bool hero_ui_gtk_make_table(hero_ui_native *made);
static bool hero_ui_gtk_make_tree(hero_ui_native *made);
static void hero_ui_gtk_free_view(hero_ui_native *widget);
static int64_t hero_ui_gtk_hang(hero_ui_native *made, hero_ui_native *owner);
static int64_t hero_ui_gtk_attach_context(hero_ui_native *menu, hero_ui_native *owner);
static void hero_ui_gtk_detach_context(hero_ui_native *menu);
static void hero_ui_gtk_returned(void *entry, void *data);
static void hero_ui_gtk_row_opened(void *box, void *row, void *data);
static void hero_ui_gtk_realized(void *window, void *data);
static void hero_ui_gtk_mapped(void *window, void *data);
static void hero_ui_gtk_unhang(hero_ui_native *widget, hero_ui_native *owner);
static void hero_ui_gtk_forget_keys(hero_ui_native *button);
static bool hero_ui_gtk_takes_keys(int64_t kind);
static int64_t hero_ui_gtk_tree_select(hero_ui_native *tree, int64_t item);
static int64_t hero_ui_gtk_tree_chosen(const hero_ui_native *tree);
static int64_t hero_ui_gtk_context_refill(hero_ui_native *owner);
static int hero_ui_gtk_divider(hero_ui_native *split);
static int64_t hero_ui_gtk_act(int64_t kind, hero_ui_native *widget, int64_t value, int64_t second, bool usable);
static int64_t hero_ui_gtk_table_rows(hero_ui_native *table, const uint8_t *items, int64_t count);
static void hero_ui_gtk_close_more(void);
static int64_t hero_ui_gtk_said_so(int64_t kind, const char *words);
static size_t hero_ui_gtk_key_name(unsigned keyval, char *name, size_t room);
static hero_ui_gtk_size hero_ui_gtk_natural(void *widget);
static bool hero_ui_gtk_make_picker(hero_ui_native *made);
static void hero_ui_gtk_picker_show(hero_ui_native *widget);
static int64_t hero_ui_gtk_picker_check(const hero_ui_native *widget, int64_t value);
static int64_t hero_ui_gtk_picker_set(hero_ui_native *widget, int64_t value, bool told);
static int64_t hero_ui_gtk_picker_range(hero_ui_native *widget, int64_t least, int64_t most);
static bool hero_ui_gtk_is_picker(int64_t kind);
static bool hero_ui_gtk_make_color(hero_ui_native *made);
static bool hero_ui_gtk_make_font(hero_ui_native *made);
static int64_t hero_ui_gtk_font_text(hero_ui_native *widget, const char *text, bool told);
static int64_t hero_ui_gtk_color_set(hero_ui_native *widget, int64_t value, bool told);
static bool hero_ui_gtk_make_bar(hero_ui_native *made);
static int64_t hero_ui_gtk_bar_height(const hero_ui_native *bar);
static void hero_ui_gtk_bar_rule(const hero_ui_native *bar, int64_t width, int64_t height);
static void hero_ui_gtk_send_docked(hero_ui_native *window);
static void hero_ui_gtk_watch_appearance(void);
static void hero_ui_gtk_unwatch_appearance(void);
static bool hero_ui_gtk_keep_path(void *file, uint8_t **paths, int64_t *count, int64_t *room);
static void *hero_ui_gtk_filters(const uint8_t *filters, int64_t count, int64_t *made);
static int64_t hero_ui_gtk_tray_make(hero_ui_native *made);
static void hero_ui_gtk_tray_drop(hero_ui_native *tray);
static void hero_ui_gtk_tray_changed(const hero_ui_native *node);
static void hero_ui_gtk_tray_words(hero_ui_native *tray);
static int64_t hero_ui_gtk_tray_image(hero_ui_native *tray, const uint8_t *rgba, int64_t width, int64_t height);
static int64_t hero_ui_gtk_tray_shown(hero_ui_native *tray, bool shown);
static int64_t hero_ui_gtk_tray_named(hero_ui_native *tray, const uint8_t *name, int64_t count);
static hero_ui_native *hero_ui_gtk_tray_of_node(const hero_ui_native *node);
static int64_t hero_ui_gtk_tray_click(hero_ui_native *tray, const hero_ui_native *item);
static void hero_ui_gtk_session_watch(void);
static void hero_ui_gtk_session_unwatch(void);
static bool hero_ui_gtk_bus_named(void);

/* Above 0 while `inject` acts, so a slider moved to where it stands is told. */
static _Thread_local int64_t hero_ui_gtk_injecting;

/* -- Words, numbers and text ------------------------------------------------ */

/* `count` bytes of checked UTF-8 at `text` with a zero after them, in a
 * block of `hero_layer_alloc`, or NULL; each `_` doubled where `marks`. */
static char *hero_ui_gtk_text(const uint8_t *text, int64_t count, bool marks) {
    int64_t more = 0;
    char *made;
    int64_t at = 0;

    for (int64_t i = 0; marks && i < count; i += 1) {
        more += text[i] == '_' ? 1 : 0;
    }
    made = hero_layer_alloc((size_t)(count + more) + 1);
    if (made == NULL) {
        return NULL;
    }
    for (int64_t i = 0; i < count; i += 1) {
        if (marks && text[i] == '_') {
            made[at++] = '_';
        }
        made[at++] = (char)text[i];
    }
    made[at] = '\0';
    return made;
}

/* The C text `text` with each `_` doubled, as a menu shows a label. */
static char *hero_ui_gtk_marked(const char *text) {
    const char *given = text != NULL ? text : "";

    return hero_ui_gtk_text((const uint8_t *)given, (int64_t)strlen(given), true);
}

/* GTK's own words for a button, in the person's language, `_` taken out. */
static void hero_ui_gtk_words_of(const char *msgid, char *into, size_t room) {
    const char *said = hero_ui_gtk.dgettext("gtk40", msgid);
    size_t at = 0;

    for (size_t i = 0; said != NULL && said[i] != '\0' && at + 1 < room; i += 1) {
        if (said[i] != '_') {
            into[at++] = said[i];
        }
    }
    into[at] = '\0';
}

/* The WebKitGTK member's answer `answer`, its words kept where it refused
 * `HERO_UI_OTHER` or `HERO_UI_UNSUPPORTED`, so the failure names what is
 * missing. */
static int64_t hero_ui_gtk_web(int64_t answer) {
    char words[HERO_UI_WORDS_MOST];

    if (answer != HERO_UI_OTHER && answer != HERO_UI_UNSUPPORTED) {
        return answer;
    }
    if (hero_ui_web_gtk_words(words, (int64_t)sizeof words) <= 0) {
        (void)snprintf(words, sizeof words, "WebKitGTK refused, giving no words");
    }
    return hero_ui_refused(answer, words);
}

/* Connects `handler` to `signal` of `instance`, carrying widget number `id`. */
static void hero_ui_gtk_connect(void *instance, const char *signal, hero_ui_gtk_callback handler, int64_t id) {
    (void)hero_ui_gtk.signal_connect_data(instance, signal, handler, (void *)(intptr_t)id, NULL, 0);
}

_Static_assert(sizeof(void *) == sizeof(int64_t), "a signal's data carries a widget's 64-bit number");

/* The widget whose signal carried `data`, where `instance` is still its own
 * (or one of a radio group's items), else NULL. */
static hero_ui_native *hero_ui_gtk_of(void *data, void *instance) {
    hero_ui_native *widget = hero_ui_find((int64_t)(intptr_t)data);

    if (widget == NULL) {
        return NULL;
    }
    if (widget->widget == instance || widget->inner == instance || widget->buffer == instance || widget->action == instance || widget->area == instance || widget->selection == instance || widget->sorter == instance ||
        widget->gesture == instance || widget->choices == instance) {
        return widget;
    }
    for (int i = 0; i < 4; i += 1) {
        if (widget->parts[i] != NULL && widget->parts[i] == instance) {
            return widget;
        }
    }
    for (int64_t i = 0; i < widget->radio_count; i += 1) {
        if (widget->radios[i] == instance) {
            return widget;
        }
    }
    return NULL;
}

/* The window of number `id`, or NULL. */
static hero_ui_native *hero_ui_gtk_window(int64_t id) {
    hero_ui_native *window = hero_ui_find(id);

    return window != NULL && window->kind == HERO_UI_WINDOW ? window : NULL;
}

/* The window or the tray icon of number `id`, whose action group holds the
 * actions of the menu items standing in it, or NULL. */
static hero_ui_native *hero_ui_gtk_holder(int64_t id) {
    hero_ui_native *top = hero_ui_find(id);

    return top != NULL && (top->kind == HERO_UI_WINDOW || top->kind == HERO_UI_TRAY) ? top : NULL;
}

/* `value` as GTK's `int` of a size or a place. */
static int hero_ui_gtk_int(int64_t value) {
    return (int)hero_ui_between(value, -(INT64_C(1) << 24), INT64_C(1) << 24);
}

/* A slider's or a progress bar's value as a double, and back, exact while
 * the range is within 2^53 of 0, its share of the range past that. */
static double hero_ui_gtk_double(const hero_ui_native *widget, int64_t value) {
    if (widget->least >= -HERO_UI_GTK_EXACT && widget->most <= HERO_UI_GTK_EXACT) {
        return (double)value;
    }
    return hero_ui_fraction(value, widget->least, widget->most) * (double)HERO_UI_GTK_EXACT;
}

static int64_t hero_ui_gtk_integer(const hero_ui_native *widget, double value) {
    if (widget->least >= -HERO_UI_GTK_EXACT && widget->most <= HERO_UI_GTK_EXACT) {
        /* Inside 2^53 of 0 a double holds the value, and its rounding fits. */
        double held = value < (double)widget->least ? (double)widget->least : (value > (double)widget->most ? (double)widget->most : value);

        return hero_ui_between(held >= 0 ? (int64_t)(held + 0.5) : -(int64_t)(-held + 0.5), widget->least, widget->most);
    }
    return hero_ui_at_fraction(value / (double)HERO_UI_GTK_EXACT, widget->least, widget->most);
}

/* -- Windows: their size, their menus ---------------------------------------- */

/* Gives window `window` the default size whose content is the content size
 * it keeps: the window's size less its content's, the menu bar and a title
 * bar GTK draws, measured where the window was laid out, else the menu bar's
 * own height. */
static void hero_ui_gtk_size_content(hero_ui_native *window) {
    int outer_width = hero_ui_gtk.widget_get_width(window->widget);
    int outer_height = hero_ui_gtk.widget_get_height(window->widget);
    int inner_width = hero_ui_gtk.widget_get_width(window->area);
    int inner_height = hero_ui_gtk.widget_get_height(window->area);
    int extra_width = 0;
    int extra_height = 0;

    if (outer_width > 0 && inner_width > 0 && outer_height > 0 && inner_height > 0) {
        extra_width = outer_width - inner_width;
        extra_height = outer_height - inner_height;
    } else if (window->bar != NULL && window->order.count > 0) {
        hero_ui_gtk_size least;
        hero_ui_gtk_size natural;

        hero_ui_gtk.widget_get_preferred_size(window->bar, &least, &natural);
        extra_height = natural.height;
    }
    window->asked_width = hero_ui_gtk_int(window->content_width) + extra_width;
    window->asked_height = hero_ui_gtk_int(window->content_height) + extra_height;
    window->content_asked = true;
    hero_ui_gtk.window_set_default_size(window->widget, window->asked_width, window->asked_height);
}

/* Gives window `data` its content size again, from an idle source: what the
 * content's `resize` asks where the window's size was right and its
 * content's not, since a size given while GTK lays a window out is lost. */
static int hero_ui_gtk_resize_again(void *data) {
    hero_ui_native *window = hero_ui_gtk_window((int64_t)(intptr_t)data);

    if (window != NULL) {
        hero_ui_gtk_size_content(window);
    }
    return 0;
}

/* Window content `area` took the size `width` by `height`. */
static void hero_ui_gtk_resized(void *area, int width, int height, void *data) {
    hero_ui_native *window = hero_ui_gtk_of(data, area);

    if (window == NULL || window->kind != HERO_UI_WINDOW) {
        return;
    }
    if (width == hero_ui_gtk_int(window->content_width) && height == hero_ui_gtk_int(window->content_height)) {
        window->resize_injected = false;
        window->content_asked = false;
        return;
    }
    if (window->content_asked && !window->resize_injected && hero_ui_gtk.widget_get_width(window->widget) == window->asked_width && hero_ui_gtk.widget_get_height(window->widget) == window->asked_height) {
        /* The window took the size asked and its content another: the room
         * the menu bar and the title bar take was not yet known. */
        (void)hero_ui_gtk.idle_add(hero_ui_gtk_resize_again, data);
        return;
    }
    window->resize_injected = false;
    window->content_asked = false;
    window->content_width = width;
    window->content_height = height;
    hero_ui_tell(HERO_UI_EVENT_RESIZE, window->id, width, height);
}

/* The modal window (`hero_ui_set_modal`), 0 while none is. */
static _Thread_local int64_t hero_ui_gtk_modal;

/* The person asked window `instance` to close: told, and nothing closed;
 * while another window is modal, the others take no act of the person's. */
static int hero_ui_gtk_close_asked(void *instance, void *data) {
    hero_ui_native *window = hero_ui_gtk_of(data, instance);

    if (window != NULL && window->kind == HERO_UI_WINDOW && (hero_ui_gtk_modal == 0 || hero_ui_gtk_modal == window->id)) {
        hero_ui_tell(HERO_UI_EVENT_CLOSE, window->id, 0, 0);
    }
    return 1;
}

/* Whether menu item `item`, each menu it stands in and the showing of each
 * let the person choose it, and, in a context menu, whether the widget the
 * menu belongs to takes the person's acts. */
static bool hero_ui_gtk_usable(const hero_ui_native *item) {
    const hero_ui_native *at = item;

    if (item->kind != HERO_UI_MENU_ITEM) {
        return false;
    }
    while (at != NULL && (at->kind == HERO_UI_MENU_ITEM || at->kind == HERO_UI_MENU || at->kind == HERO_UI_CONTEXT_MENU)) {
        if (!at->enabled || !at->visible) {
            return false;
        }
        if (at->kind == HERO_UI_CONTEXT_MENU) {
            const hero_ui_native *owner = hero_ui_find(at->parent);

            return owner != NULL && owner->enabled;
        }
        at = hero_ui_find(at->parent);
    }
    return at != NULL && at->kind == HERO_UI_WINDOW;
}

/* Whether menu item `item` stands in a context menu, at any depth: its
 * shortcut is shown there and takes no key. */
static bool hero_ui_gtk_in_context(const hero_ui_native *item) {
    for (const hero_ui_native *at = hero_ui_find(item->parent); at != NULL; at = hero_ui_find(at->parent)) {
        if (at->kind == HERO_UI_CONTEXT_MENU) {
            return true;
        }
        if (at->kind != HERO_UI_MENU) {
            return false;
        }
    }
    return false;
}

/* The action's name of item `id`, `item<id>`, into `into`. */
static void hero_ui_gtk_action_name(int64_t id, bool prefixed, char *into, size_t room) {
    (void)snprintf(into, room, "%sitem%lld", prefixed ? "hero." : "", (long long)id);
}

/* Builds menu `menu`'s model again: its items shown, in their order, in
 * sections between its separators; and sets each item's action enabled as
 * `hero_ui_gtk_usable` says. */
static int64_t hero_ui_gtk_fill_menu(hero_ui_native *menu) {
    void *section = NULL;
    int64_t in_section = 0;
    int64_t answer = HERO_UI_OK;

    hero_ui_gtk.menu_remove_all(menu->menu_model);
    for (int64_t i = 0; i < menu->order.count; i += 1) {
        hero_ui_native *item = hero_ui_find(menu->order.at[i]);

        if (item == NULL) {
            continue;
        }
        if (item->action != NULL) {
            hero_ui_gtk.simple_action_set_enabled(item->action, hero_ui_gtk_usable(item) ? 1 : 0);
        }
        if (item->kind == HERO_UI_MENU && hero_ui_gtk_fill_menu(item) != HERO_UI_OK) {
            answer = HERO_UI_LIMIT;
        }
        if (!item->visible) {
            continue;
        }
        if (item->kind == HERO_UI_MENU_SEPARATOR) {
            if (section != NULL && in_section > 0) {
                hero_ui_gtk.menu_append_section(menu->menu_model, NULL, section);
                hero_ui_gtk.object_unref(section);
                section = NULL;
                in_section = 0;
            }
            continue;
        }
        if (section == NULL) {
            section = hero_ui_gtk.menu_new();
        }
        {
            char action[64];
            char *label = hero_ui_gtk_marked(item->label);
            void *entry;

            if (label == NULL) {
                answer = HERO_UI_LIMIT;
                continue;
            }
            hero_ui_gtk_action_name(item->id, true, action, sizeof action);
            if (item->kind == HERO_UI_MENU) {
                /* A menu inside this one: its own model, filled above. */
                hero_ui_gtk.menu_append_submenu(section, label, item->menu_model);
                hero_layer_free(label);
                in_section += 1;
                continue;
            }
            if (item->check == HERO_UI_CHECK_RADIO) {
                /* A radio item is drawn so where its action's state is a
                 * string and the item names one, its target. */
                entry = hero_ui_gtk.menu_item_new(label, NULL);
                hero_ui_gtk.menu_item_set_action_and_target_value(entry, action, hero_ui_gtk.variant_new_string(HERO_UI_GTK_RADIO_ON));
            } else {
                entry = hero_ui_gtk.menu_item_new(label, action);
            }
            hero_layer_free(label);
            if (item->keyval != 0) {
                char *accel = hero_ui_gtk.accelerator_name(item->keyval, item->held);

                if (accel != NULL) {
                    hero_ui_gtk.menu_item_set_attribute_value(entry, "accel", hero_ui_gtk.variant_new_string(accel));
                    hero_ui_gtk.g_free(accel);
                }
            }
            hero_ui_gtk.menu_append_item(section, entry);
            hero_ui_gtk.object_unref(entry);
            in_section += 1;
        }
    }
    if (section != NULL) {
        if (in_section > 0) {
            hero_ui_gtk.menu_append_section(menu->menu_model, NULL, section);
        }
        hero_ui_gtk.object_unref(section);
    }
    /* A tray icon's menu is read from the records by the desktop's tray,
     * which is told it changed. */
    hero_ui_gtk_tray_changed(menu);
    return answer;
}

/* Builds window `window`'s menu bar's model again: its menus shown, in their
 * order; the bar is shown while it holds one, and the content keeps its
 * size. */
static int64_t hero_ui_gtk_fill_bar(hero_ui_native *window) {
    int64_t shown = 0;
    int64_t answer = HERO_UI_OK;

    hero_ui_gtk.menu_remove_all(window->bar_model);
    for (int64_t i = 0; i < window->order.count; i += 1) {
        hero_ui_native *menu = hero_ui_find(window->order.at[i]);
        char *label;

        if (menu == NULL) {
            continue;
        }
        (void)hero_ui_gtk_fill_menu(menu);
        if (!menu->visible) {
            continue;
        }
        label = hero_ui_gtk_marked(menu->label);
        if (label == NULL) {
            answer = HERO_UI_LIMIT;
            continue;
        }
        hero_ui_gtk.menu_append_submenu(window->bar_model, label, menu->menu_model);
        hero_layer_free(label);
        shown += 1;
    }
    hero_ui_gtk.widget_set_visible(window->bar, shown > 0 ? 1 : 0);
    hero_ui_gtk_size_content(window);
    return answer;
}

/* Shows menu item `item`'s check as its action's state. */
static void hero_ui_gtk_show_check(hero_ui_native *item) {
    if (item->action == NULL || item->check == HERO_UI_CHECK_NONE) {
        return;
    }
    if (item->check == HERO_UI_CHECK_BOX) {
        hero_ui_gtk.simple_action_set_state(item->action, hero_ui_gtk.variant_new_boolean(item->checked ? 1 : 0));
    } else {
        hero_ui_gtk.simple_action_set_state(item->action, hero_ui_gtk.variant_new_string(item->checked ? HERO_UI_GTK_RADIO_ON : HERO_UI_GTK_RADIO_OFF));
    }
    hero_ui_gtk_tray_changed(item);
}

/* Checks radio item `item` and unchecks the other radio items of its group:
 * the radio items of its menu no other item or separator stands between. */
static void hero_ui_gtk_check_radio(hero_ui_native *item) {
    hero_ui_native *menu = hero_ui_find(item->parent);
    int64_t at = -1;

    item->checked = true;
    hero_ui_gtk_show_check(item);
    for (int64_t i = 0; menu != NULL && i < menu->order.count; i += 1) {
        at = menu->order.at[i] == item->id ? i : at;
    }
    for (int64_t step = -1; at >= 0 && step <= 1; step += 2) {
        for (int64_t i = at + step; i >= 0 && i < menu->order.count; i += step) {
            hero_ui_native *other = hero_ui_find(menu->order.at[i]);

            if (other == NULL || other->kind != HERO_UI_MENU_ITEM || other->check != HERO_UI_CHECK_RADIO) {
                break;
            }
            other->checked = false;
            hero_ui_gtk_show_check(other);
        }
    }
}

/* An item's action was activated: by its menu, its shortcut, or `inject`.
 * A check item turns over and a radio item is checked alone in its group
 * before the choice is told, its `value` the state after. */
static void hero_ui_gtk_chosen(void *action, void *parameter, void *data) {
    hero_ui_native *item = hero_ui_gtk_of(data, action);

    (void)parameter;
    if (item == NULL || !hero_ui_gtk_usable(item)) {
        return;
    }
    if (item->check == HERO_UI_CHECK_BOX) {
        item->checked = !item->checked;
        hero_ui_gtk_show_check(item);
    } else if (item->check == HERO_UI_CHECK_RADIO) {
        hero_ui_gtk_check_radio(item);
    }
    hero_ui_tell(HERO_UI_EVENT_MENU, item->id, item->check != HERO_UI_CHECK_NONE && item->checked ? 1 : 0, 0);
}

/* -- What the person does ---------------------------------------------------- */

static void hero_ui_gtk_clicked(void *button, void *data) {
    hero_ui_native *widget = hero_ui_gtk_of(data, button);

    if (widget != NULL && widget->kind == HERO_UI_BUTTON) {
        hero_ui_tell(HERO_UI_EVENT_CLICK, widget->id, 0, 0);
    }
}

static void hero_ui_gtk_toggled(void *button, void *data) {
    hero_ui_native *widget = hero_ui_gtk_of(data, button);

    if (widget == NULL) {
        return;
    }
    if (widget->kind == HERO_UI_CHECKBOX) {
        hero_ui_tell(HERO_UI_EVENT_TOGGLE, widget->id, hero_ui_gtk.check_button_get_active(button) ? 1 : 0, 0);
        return;
    }
    for (int64_t i = 0; widget->kind == HERO_UI_RADIO_GROUP && i < widget->radio_count; i += 1) {
        if (widget->radios[i] == button && hero_ui_gtk.check_button_get_active(button)) {
            hero_ui_tell(HERO_UI_EVENT_SELECT, widget->id, i, 0);
        }
    }
}

static void hero_ui_gtk_edited(void *instance, void *data) {
    hero_ui_native *widget = hero_ui_gtk_of(data, instance);

    if (widget != NULL && (widget->kind == HERO_UI_TEXT_FIELD || widget->kind == HERO_UI_TEXT_AREA)) {
        hero_ui_tell(HERO_UI_EVENT_TEXT, widget->id, 0, 0);
    }
}

static void hero_ui_gtk_rows_chosen(void *box, void *data) {
    hero_ui_native *widget = hero_ui_gtk_of(data, box);

    if (widget != NULL && (widget->kind == HERO_UI_LIST || widget->kind == HERO_UI_LIST_MULTIPLE)) {
        hero_ui_tell(HERO_UI_EVENT_SELECT, widget->id, 0, 0);
    }
}

/* Takes the empty row of no choice out of combo box `data`'s list, from an
 * idle source, once an item was chosen: never inside the drop-down's own
 * notification. */
static int hero_ui_gtk_drop_placeholder(void *data) {
    hero_ui_native *combo = hero_ui_find((int64_t)(intptr_t)data);

    if (combo != NULL && combo->kind == HERO_UI_COMBO && combo->placeholder && hero_ui_gtk.drop_down_get_selected(combo->inner) != 0) {
        hero_ui_mute(1);
        combo->placeholder = false;
        hero_ui_gtk.string_list_remove(combo->strings, 0);
        hero_ui_mute(-1);
    }
    return 0;
}

/* The item combo box `combo` has chosen, -1 for none. */
static int64_t hero_ui_gtk_combo_choice(const hero_ui_native *combo) {
    unsigned chosen = hero_ui_gtk.drop_down_get_selected(combo->inner);
    int64_t item;

    if (chosen == HERO_GTK_INVALID_LIST_POSITION) {
        return -1;
    }
    item = (int64_t)chosen - (combo->placeholder ? 1 : 0);
    return item >= 0 && item < combo->items ? item : -1;
}

static void hero_ui_gtk_combo_chosen(void *drop, void *spec, void *data) {
    hero_ui_native *widget = hero_ui_gtk_of(data, drop);

    (void)spec;
    if (widget == NULL || widget->kind != HERO_UI_COMBO || hero_ui_is_muted()) {
        return;
    }
    if (widget->placeholder && hero_ui_gtk.drop_down_get_selected(drop) != 0) {
        (void)hero_ui_gtk.idle_add(hero_ui_gtk_drop_placeholder, data);
    }
    hero_ui_tell(HERO_UI_EVENT_SELECT, widget->id, hero_ui_gtk_combo_choice(widget), 0);
}

static void hero_ui_gtk_slid(void *range, void *data) {
    hero_ui_native *widget = hero_ui_gtk_of(data, range);
    int64_t value;

    if (widget == NULL || widget->kind != HERO_UI_SLIDER) {
        return;
    }
    value = hero_ui_gtk_integer(widget, hero_ui_gtk.range_get_value(range));
    if (value != widget->value || hero_ui_gtk_injecting > 0) {
        widget->value = value;
        hero_ui_tell(HERO_UI_EVENT_VALUE, widget->id, value, 0);
    }
}

/* The entry of `widget`: the field of a text field, the entry an editable
 * combo box holds. */
static void *hero_ui_gtk_entry_of(const hero_ui_native *widget) {
    return widget->kind == HERO_UI_EDITABLE_COMBO ? widget->inner : widget->widget;
}

/* The characters of UTF-8 `text`, which a GTK editable counts a place in. */
static int hero_ui_gtk_characters(const char *text) {
    int characters = 0;

    for (const char *at = text; *at != '\0'; at += 1) {
        if (((unsigned char)*at & 0xC0u) != 0x80u) {
            characters += 1;
        }
    }
    return characters;
}

/* The first item of editable combo box `combo` that begins with `text`,
 * letters of the ASCII's alphabet compared whatever their case, and is
 * longer than it; else NULL. */
static const char *hero_ui_gtk_combo_completing(const hero_ui_native *combo, const char *text) {
    size_t bytes = strlen(text);

    for (int64_t i = 0; i < combo->items; i += 1) {
        const char *item = hero_ui_gtk.string_list_get_string(combo->strings, (unsigned)i);

        if (item != NULL && strlen(item) > bytes && strncasecmp(item, text, bytes) == 0) {
            return item;
        }
    }
    return NULL;
}

/* Completes what the person typed into editable combo box `data`, from an
 * idle source (GTK refuses to set an entry's text inside the edit that
 * typed it): the text becomes the first item that begins with it, the rest
 * left selected so that the next key replaces it, and the change is told
 * once, as the completed text. Nothing is done where the text is no longer
 * the one that was to be completed. */
static int hero_ui_gtk_combo_complete(void *data) {
    hero_ui_native *combo = hero_ui_find((int64_t)(intptr_t)data);
    const char *text;
    const char *item;

    if (combo == NULL || combo->kind != HERO_UI_EDITABLE_COMBO || combo->completing == NULL) {
        return 0;
    }
    text = hero_ui_gtk.editable_get_text(combo->inner);
    item = text != NULL && strcmp(text, combo->completing) == 0 ? hero_ui_gtk_combo_completing(combo, text) : NULL;
    if (item != NULL) {
        int typed = hero_ui_gtk_characters(text);

        hero_layer_free(combo->completing);
        combo->completing = NULL;
        combo->setting = true;
        hero_ui_gtk.editable_set_text(combo->inner, item);
        hero_ui_gtk.editable_select_region(combo->inner, typed, -1);
        combo->setting = false;
        hero_layer_free(combo->seen);
        combo->seen = hero_ui_gtk_text((const uint8_t *)item, (int64_t)strlen(item), false);
        hero_ui_tell(HERO_UI_EVENT_TEXT, combo->id, 0, 0);
    }
    return 0;
}

/* The combo's entry changed: typed by the person, set by the program
 * (muted), by `inject` or by the combo's own choice. What the person types
 * at the end of the text is completed from the first item it begins (the
 * combo "completes what the person types", as AppKit's does), which is told
 * once the completion is made; a deletion, an injection and the program's
 * own set are never completed. */
static void hero_ui_gtk_combo_typed(void *entry, void *data) {
    hero_ui_native *combo = hero_ui_gtk_of(data, entry);
    const char *text;
    size_t seen;
    bool completing = false;

    if (combo == NULL || combo->kind != HERO_UI_EDITABLE_COMBO || combo->setting) {
        return;
    }
    text = hero_ui_gtk.editable_get_text(entry);
    seen = combo->seen != NULL ? strlen(combo->seen) : 0;
    hero_layer_free(combo->completing);
    combo->completing = NULL;
    if (text != NULL && !hero_ui_is_muted() && hero_ui_gtk_injecting == 0 && strlen(text) > seen && strncmp(text, combo->seen != NULL ? combo->seen : "", seen) == 0 && hero_ui_gtk_combo_completing(combo, text) != NULL) {
        combo->completing = hero_ui_gtk_text((const uint8_t *)text, (int64_t)strlen(text), false);
        completing = combo->completing != NULL && hero_ui_gtk.idle_add(hero_ui_gtk_combo_complete, data) != 0;
    }
    hero_layer_free(combo->seen);
    combo->seen = text != NULL ? hero_ui_gtk_text((const uint8_t *)text, (int64_t)strlen(text), false) : NULL;
    if (!completing) {
        hero_ui_tell(HERO_UI_EVENT_TEXT, combo->id, 0, 0);
    }
}

/* Chooses item `item` of editable combo box `combo` as the person does:
 * its choice told, the text become the item's and told, the list closed. */
static void hero_ui_gtk_combo_pick(hero_ui_native *combo, int64_t item) {
    const char *text = item >= 0 && item < combo->items ? hero_ui_gtk.string_list_get_string(combo->strings, (unsigned)item) : NULL;
    const char *held;
    bool same;

    if (text == NULL) {
        return;
    }
    held = hero_ui_gtk.editable_get_text(combo->inner);
    same = held != NULL && strcmp(held, text) == 0;
    hero_layer_free(combo->completing);
    combo->completing = NULL;
    hero_ui_tell(HERO_UI_EVENT_SELECT, combo->id, item, 0);
    hero_ui_gtk.menu_button_popdown(combo->drop);
    if (same) {
        hero_ui_tell(HERO_UI_EVENT_TEXT, combo->id, 0, 0);
        return;
    }
    combo->setting = true;
    hero_ui_gtk.editable_set_text(combo->inner, text);
    hero_ui_gtk.editable_set_position(combo->inner, -1);
    combo->setting = false;
    hero_layer_free(combo->seen);
    combo->seen = hero_ui_gtk_text((const uint8_t *)text, (int64_t)strlen(text), false);
    hero_ui_tell(HERO_UI_EVENT_TEXT, combo->id, 0, 0);
}

static void hero_ui_gtk_combo_picked(void *list, void *row, void *data) {
    hero_ui_native *combo = hero_ui_gtk_of(data, list);

    if (combo != NULL && combo->kind == HERO_UI_EDITABLE_COMBO && row != NULL) {
        hero_ui_gtk_combo_pick(combo, hero_ui_gtk.list_box_row_get_index(row));
    }
}

/* The item editable combo box `combo` has chosen: the first equal to its
 * text, -1 for none. */
static int64_t hero_ui_gtk_combo_text_choice(const hero_ui_native *combo) {
    const char *text = hero_ui_gtk.editable_get_text(combo->inner);

    for (int64_t i = 0; text != NULL && i < combo->items; i += 1) {
        const char *item = hero_ui_gtk.string_list_get_string(combo->strings, (unsigned)i);

        if (item != NULL && strcmp(item, text) == 0) {
            return i;
        }
    }
    return -1;
}

/* Alt+Down in editable combo box `data`'s entry: its list opened, the keys
 * given to its first item, as GTK 3's combo box with an entry opened it. */
static int hero_ui_gtk_combo_keyed(void *widget, void *arguments, void *data) {
    hero_ui_native *combo = hero_ui_find((int64_t)(intptr_t)data);

    (void)widget;
    (void)arguments;
    if (combo == NULL || combo->kind != HERO_UI_EDITABLE_COMBO || combo->drop == NULL || !combo->enabled) {
        return 0;
    }
    hero_ui_gtk.menu_button_popup(combo->drop);
    return 1;
}

/* Editable combo box `data`'s list closed: where the keys were in the list,
 * or nowhere, they go back to its entry. GTK gives them to the drop-down
 * button, which takes none here, and would otherwise move them on to the
 * next widget once the list is gone. */
static void hero_ui_gtk_combo_closed(void *popover, void *data) {
    hero_ui_native *combo = hero_ui_find((int64_t)(intptr_t)data);
    hero_ui_native *window = combo != NULL ? hero_ui_find(combo->window) : NULL;
    void *focus;

    if (combo == NULL || combo->kind != HERO_UI_EDITABLE_COMBO || combo->drop == NULL || hero_ui_gtk.widget_get_parent(popover) != combo->drop || window == NULL || window->widget == NULL) {
        return;
    }
    focus = hero_ui_gtk.root_get_focus(window->widget);
    if (focus == NULL || focus == popover || hero_ui_gtk.widget_is_ancestor(focus, popover)) {
        (void)hero_ui_gtk.widget_grab_focus(combo->inner);
    }
}

/* Makes editable combo box `made`: a `GtkBox` of a `GtkEntry` and a
 * `GtkMenuButton`, whose popover holds the items as a `GtkListBox` of
 * labels; GTK 4 has no widget that is both (`GtkDropDown` only searches its
 * items, and `GtkComboBox` with an entry and `GtkEntryCompletion` are
 * deprecated since 4.10). Its items' texts stand in a `GtkStringList`.
 *
 * ONE STOP OF THE TAB ORDER, its entry's, as an editable combo box is on
 * macOS, on Windows and on the headless side (defect 2790): the menu
 * button's own button, its first child (`menubutton` holds `button.toggle`,
 * its documented nodes), takes no keys, while the list it opens does, so a
 * person on the keyboard opens it by Alt+Down in the entry, moves through
 * the items by the arrows and chooses one by Return, and Escape closes it;
 * the keys go back to the entry when the list closes. `can-focus` false on
 * the menu button would shut the list out too: GTK asks it of every
 * ancestor of the widget given the keys (`gtk/gtkwidget.c`,
 * `get_effective_can_focus`, 4.18.6), and the popover's parent is the menu
 * button. */
static bool hero_ui_gtk_make_combo(hero_ui_native *made) {
    static const unsigned opening[] = {HERO_GDK_KEY_DOWN, HERO_GDK_KEY_KP_DOWN};
    void *popover = hero_ui_gtk.popover_new();
    void *scroll = hero_ui_gtk.scrolled_window_new();
    void *button;
    void *keys;

    made->widget = hero_ui_gtk.box_new(HERO_GTK_ORIENTATION_HORIZONTAL, 0);
    made->inner = hero_ui_gtk.entry_new();
    made->drop = hero_ui_gtk.menu_button_new();
    made->choices = hero_ui_gtk.list_box_new();
    made->strings = hero_ui_gtk.string_list_new(NULL);
    if (popover == NULL || scroll == NULL || made->widget == NULL || made->inner == NULL || made->drop == NULL || made->choices == NULL || made->strings == NULL) {
        return false;
    }
    button = hero_ui_gtk.widget_get_first_child(made->drop);
    keys = button != NULL ? hero_ui_gtk.shortcut_controller_new() : NULL;
    if (keys == NULL) {
        return false;
    }
    hero_ui_gtk.widget_set_focusable(button, 0);
    /* Ahead of the entry's own keys, which see them first otherwise; the
     * box owns the controller from here on. */
    hero_ui_gtk.event_controller_set_propagation_phase(keys, HERO_GTK_PHASE_CAPTURE);
    hero_ui_gtk.widget_add_controller(made->widget, keys);
    for (size_t i = 0; i < sizeof opening / sizeof opening[0]; i += 1) {
        void *trigger = hero_ui_gtk.keyval_trigger_new(opening[i], HERO_GDK_ALT_MASK);
        void *action = hero_ui_gtk.callback_action_new((hero_ui_gtk_callback)hero_ui_gtk_combo_keyed, (void *)(intptr_t)made->id, NULL);
        void *shortcut = trigger != NULL && action != NULL ? hero_ui_gtk.shortcut_new(trigger, action) : NULL;

        if (shortcut == NULL) {
            return false;
        }
        hero_ui_gtk.shortcut_controller_add_shortcut(keys, shortcut);
    }
    hero_ui_gtk_connect(popover, "closed", (hero_ui_gtk_callback)hero_ui_gtk_combo_closed, made->id);
    hero_ui_gtk.widget_set_hexpand(made->inner, 1);
    hero_ui_gtk.list_box_set_selection_mode(made->choices, 0);
    hero_ui_gtk.scrolled_window_set_policy(scroll, HERO_GTK_POLICY_NEVER, HERO_GTK_POLICY_AUTOMATIC);
    hero_ui_gtk.scrolled_window_set_propagate_natural_height(scroll, 1);
    hero_ui_gtk.scrolled_window_set_max_content_height(scroll, 240);
    hero_ui_gtk.scrolled_window_set_child(scroll, made->choices);
    hero_ui_gtk.popover_set_child(popover, scroll);
    hero_ui_gtk.menu_button_set_popover(made->drop, popover);
    hero_ui_gtk.box_append(made->widget, made->inner);
    hero_ui_gtk.box_append(made->widget, made->drop);
    hero_ui_gtk_connect(made->inner, "changed", (hero_ui_gtk_callback)hero_ui_gtk_combo_typed, made->id);
    hero_ui_gtk_connect(made->choices, "row-activated", (hero_ui_gtk_callback)hero_ui_gtk_combo_picked, made->id);
    return true;
}

/* Gives editable combo box `combo` the items of the packed list `items`,
 * its text kept. */
static int64_t hero_ui_gtk_combo_items(hero_ui_native *combo, const uint8_t *items, int64_t count, int64_t texts) {
    void *row;

    hero_ui_gtk.string_list_splice(combo->strings, 0, (unsigned)combo->items, NULL);
    while ((row = hero_ui_gtk.list_box_get_row_at_index(combo->choices, 0)) != NULL) {
        hero_ui_gtk.list_box_remove(combo->choices, row);
    }
    combo->items = 0;
    for (int64_t i = 0; i < texts; i += 1) {
        int64_t length = 0;
        const uint8_t *text = hero_ui_text_at(items, count, i, &length);
        char *made = hero_ui_gtk_text(text, length, false);
        void *label = made != NULL ? hero_ui_gtk.label_new(made) : NULL;

        if (label == NULL) {
            hero_layer_free(made);
            return HERO_UI_LIMIT;
        }
        hero_ui_gtk.string_list_append(combo->strings, made);
        hero_layer_free(made);
        hero_ui_gtk.label_set_xalign(label, 0.0f);
        hero_ui_gtk.list_box_append(combo->choices, label);
        combo->items += 1;
    }
    return HERO_UI_OK;
}

/* A spin's number as GTK holds it, as a whole number: the adjustment is a
 * double, and a whole number within 2^53 of 0 is exact in one. */
static int64_t hero_ui_gtk_spin_number(const hero_ui_native *spin) {
    double held = hero_ui_gtk.spin_button_get_value(spin->widget);

    return hero_ui_between(held >= 0 ? (int64_t)(held + 0.5) : -(int64_t)(-held + 0.5), spin->least, spin->most);
}

/* The number the spin's text names, read as the person typed it: spaces
 * around it trimmed, an optional sign and digits, so "1.5" and "abc" name
 * none (false); a number past what a double holds is saturated, for the
 * range to clamp. */
static bool hero_ui_gtk_spin_parse(const char *text, double *number) {
    const char *at = text != NULL ? text : "";
    bool negative = false;
    double held = 0;
    size_t digits = 0;

    while (*at == ' ' || *at == '\t') {
        at += 1;
    }
    if (*at == '+' || *at == '-') {
        negative = *at == '-';
        at += 1;
    }
    for (; *at >= '0' && *at <= '9'; at += 1) {
        held = held < 1e18 ? held * 10 + (double)(*at - '0') : held;
        digits += 1;
    }
    while (*at == ' ' || *at == '\t') {
        at += 1;
    }
    if (digits == 0 || *at != '\0') {
        return false;
    }
    *number = negative ? -held : held;
    return true;
}

/* GTK asks the spin for the number its text names (`input`, when the typing
 * is committed): the text read as a whole number, or, where it names none,
 * the value held, so that the field shows it again. The range clamps. */
static int hero_ui_gtk_spin_input(void *spin, double *number, void *data) {
    hero_ui_native *widget = hero_ui_gtk_of(data, spin);

    if (widget == NULL || widget->kind != HERO_UI_SPIN) {
        return 0;
    }
    if (!hero_ui_gtk_spin_parse(hero_ui_gtk.editable_get_text(spin), number)) {
        *number = (double)widget->value;
    }
    return 1;
}

/* The spin's number changed: by an arrow, by a number committed, or by the
 * program (muted); told where it is not the number held. */
static void hero_ui_gtk_spun(void *spin, void *data) {
    hero_ui_native *widget = hero_ui_gtk_of(data, spin);
    int64_t value;

    if (widget == NULL || widget->kind != HERO_UI_SPIN) {
        return;
    }
    value = hero_ui_gtk_spin_number(widget);
    if (value != widget->value) {
        widget->value = value;
        hero_ui_tell(HERO_UI_EVENT_VALUE, widget->id, value, 0);
    }
}

/* -- A DATE AND A TIME PICKED ------------------------------------------------
 *
 * GTK 4 has no date or time picker widget, so a picker is a `GtkBox` of the
 * parts its kind shows: a date's is a menu button, labelled with the day as
 * year-month-day, whose popover holds a `GtkCalendar`; a time's is three spin
 * buttons (hours 0 to 23, minutes and seconds 0 to 59, two digits each)
 * between colons; a date and time picker has both. THE VALUE is the
 * calendar's fields read as UTC, in seconds (`hero_ui.h`): the day's days
 * since 1970 counted in the proleptic Gregorian calendar by plain arithmetic,
 * so no `GDateTime` is read and no zone is involved; GLib's `GDateTime` is
 * made in UTC only to give the calendar a day to show. `least` and `most`
 * are the bounds, which the arm enforces for the person, since neither the
 * calendar nor a spin takes bounds across a whole moment: a pick outside
 * them is put back, muted, the value held and shown again.
 *
 * A MONTH'S CALENDAR (`HERO_UI_CALENDAR`) is a date picker shown open: the
 * `GtkCalendar` itself is the widget, in place of the button and its
 * popover, and every rule above holds for it as for the date picker. */

#define HERO_UI_GTK_DAY 86400
#define HERO_UI_GTK_PICKER_DATE_LEAST (-62135596800LL)
#define HERO_UI_GTK_PICKER_DATE_MOST 253402214400LL
#define HERO_UI_GTK_PICKER_MOMENT_MOST 253402300799LL

static bool hero_ui_gtk_is_picker(int64_t kind) {
    return kind == HERO_UI_DATE_PICKER || kind == HERO_UI_TIME_PICKER || kind == HERO_UI_DATE_TIME_PICKER || kind == HERO_UI_CALENDAR;
}

/* Whether a picker of `kind` holds a whole day alone: a date picker's and a
 * month calendar's value. */
static bool hero_ui_gtk_picker_days(int64_t kind) {
    return kind == HERO_UI_DATE_PICKER || kind == HERO_UI_CALENDAR;
}

/* The whole days from `seconds`' day back to 1970-01-01, rounded down: the
 * day a moment of seconds before 1970 is in. */
static int64_t hero_ui_gtk_days_of(int64_t seconds) {
    return seconds >= 0 ? seconds / HERO_UI_GTK_DAY : -((-seconds + HERO_UI_GTK_DAY - 1) / HERO_UI_GTK_DAY);
}

/* Days from 1970-01-01 to the day `year`-`month`-`day` (month 1 to 12), in
 * the proleptic Gregorian calendar. */
static int64_t hero_ui_gtk_days_from(int64_t year, int64_t month, int64_t day) {
    int64_t y = month <= 2 ? year - 1 : year;
    int64_t era = (y >= 0 ? y : y - 399) / 400;
    int64_t of_era = y - era * 400;
    int64_t of_year = (153 * (month > 2 ? month - 3 : month + 9) + 2) / 5 + day - 1;
    int64_t of_days = of_era * 365 + of_era / 4 - of_era / 100 + of_year;

    return era * 146097 + of_days - 719468;
}

/* The year, month (1 to 12) and day of the day `days` from 1970-01-01. */
static void hero_ui_gtk_civil_of(int64_t days, int64_t *year, int64_t *month, int64_t *day) {
    int64_t z = days + 719468;
    int64_t era = (z >= 0 ? z : z - 146096) / 146097;
    int64_t of_era = z - era * 146097;
    int64_t of_year_era = (of_era - of_era / 1460 + of_era / 36524 - of_era / 146096) / 365;
    int64_t of_year = of_era - (365 * of_year_era + of_year_era / 4 - of_year_era / 100);
    int64_t shifted = (5 * of_year + 2) / 153;

    *day = of_year - (153 * shifted + 2) / 5 + 1;
    *month = shifted < 10 ? shifted + 3 : shifted - 9;
    *year = of_year_era + era * 400 + (*month <= 2 ? 1 : 0);
}

/* The hours, minutes or seconds spin `which` (1 to 3) of picker `widget`. */
static int64_t hero_ui_gtk_clock_part(const hero_ui_native *widget, int which) {
    double held = hero_ui_gtk.spin_button_get_value(widget->parts[which]);

    return (int64_t)(held + 0.5);
}

/* The moment picker `widget` shows, false for one GTK's calendar shows that
 * no moment of the layer is (a year past 9999). */
static bool hero_ui_gtk_picker_read(const hero_ui_native *widget, int64_t *moment) {
    int64_t days = 0;
    int64_t seconds = 0;

    if (widget->kind != HERO_UI_TIME_PICKER) {
        int year = 0;
        int month = 0;
        int day = 0;

        hero_ui_gtk.object_get(widget->parts[0], "year", &year, "month", &month, "day", &day, NULL);
        if (year < 1 || year > 9999 || month < 0 || month > 11) {
            return false;
        }
        days = hero_ui_gtk_days_from(year, month + 1, day < 1 ? 1 : day);
    }
    if (!hero_ui_gtk_picker_days(widget->kind)) {
        seconds = hero_ui_gtk_clock_part(widget, 1) * 3600 + hero_ui_gtk_clock_part(widget, 2) * 60 + hero_ui_gtk_clock_part(widget, 3);
    }
    *moment = days * HERO_UI_GTK_DAY + seconds;
    return true;
}

/* Shows the day of picker `widget`'s value on its button, as year-month-day. */
static void hero_ui_gtk_picker_label(const hero_ui_native *widget) {
    int64_t year;
    int64_t month;
    int64_t day;
    char label[32];

    if (widget->kind == HERO_UI_TIME_PICKER || widget->kind == HERO_UI_CALENDAR) {
        return;
    }
    hero_ui_gtk_civil_of(hero_ui_gtk_days_of(widget->value), &year, &month, &day);
    (void)snprintf(label, sizeof label, "%04lld-%02lld-%02lld", (long long)year, (long long)month, (long long)day);
    hero_ui_gtk.menu_button_set_label(widget->drop, label);
}

/* Shows picker `widget`'s value in its calendar, its spins and its button,
 * muted, as the program's own set and a pick put back are. */
static void hero_ui_gtk_picker_show(hero_ui_native *widget) {
    int64_t day = hero_ui_gtk_days_of(widget->value);
    int64_t seconds = widget->value - day * HERO_UI_GTK_DAY;

    widget->setting = true;
    hero_ui_mute(1);
    if (widget->kind != HERO_UI_TIME_PICKER) {
        int64_t year;
        int64_t month;
        int64_t of_month;
        void *when;

        hero_ui_gtk_civil_of(day, &year, &month, &of_month);
        when = hero_ui_gtk.date_time_new_utc((int)year, (int)month, (int)of_month, 0, 0, 0);
        if (when != NULL) {
            hero_ui_gtk.calendar_select_day(widget->parts[0], when);
            hero_ui_gtk.date_time_unref(when);
        }
        hero_ui_gtk_picker_label(widget);
    }
    if (!hero_ui_gtk_picker_days(widget->kind)) {
        hero_ui_gtk.spin_button_set_value(widget->parts[1], (double)(seconds / 3600));
        hero_ui_gtk.spin_button_set_value(widget->parts[2], (double)(seconds / 60 % 60));
        hero_ui_gtk.spin_button_set_value(widget->parts[3], (double)(seconds % 60));
    }
    hero_ui_mute(-1);
    widget->setting = false;
}

/* The person picked: a day in the calendar, or a number in a spin. Told once
 * where the moment is not the one held; a moment outside the bounds is put
 * back, and one the layer has no number for. */
static void hero_ui_gtk_picked(void *instance, void *data) {
    hero_ui_native *widget = hero_ui_gtk_of(data, instance);
    int64_t moment = 0;

    if (widget == NULL || !hero_ui_gtk_is_picker(widget->kind) || widget->setting) {
        return;
    }
    if (!hero_ui_gtk_picker_read(widget, &moment) || moment < widget->least || moment > widget->most) {
        hero_ui_gtk_picker_show(widget);
        return;
    }
    if (moment != widget->value) {
        widget->value = moment;
        hero_ui_gtk_picker_label(widget);
        hero_ui_tell(HERO_UI_EVENT_VALUE, widget->id, moment, 0);
    }
}

/* A spin of a time shows its number in two digits. */
static int hero_ui_gtk_clock_output(void *spin, void *data) {
    char text[16];

    (void)data;
    (void)snprintf(text, sizeof text, "%02d", (int)(hero_ui_gtk.spin_button_get_value(spin) + 0.5));
    hero_ui_gtk.editable_set_text(spin, text);
    return 1;
}

/* Connects the person's pick in calendar `calendar` of picker `made`: a day
 * chosen, and a month or a year turned, which moves GTK 4's chosen day with
 * it (gtkcalendar.c's `calendar_set_month_next` and the rest select the day
 * of the month turned to), so each is read and told only where the day held
 * changes. */
static void hero_ui_gtk_picker_watch(hero_ui_native *made, void *calendar) {
    for (const char *signal = "day-selected"; signal != NULL;) {
        hero_ui_gtk_connect(calendar, signal, (hero_ui_gtk_callback)hero_ui_gtk_picked, made->id);
        signal = strcmp(signal, "day-selected") == 0 ? "next-month" : strcmp(signal, "next-month") == 0 ? "prev-month" : strcmp(signal, "prev-month") == 0 ? "next-year" : strcmp(signal, "next-year") == 0 ? "prev-year" : NULL;
    }
}

static bool hero_ui_gtk_make_picker(hero_ui_native *made) {
    made->least = made->kind == HERO_UI_TIME_PICKER ? 0 : HERO_UI_GTK_PICKER_DATE_LEAST;
    made->most = hero_ui_gtk_picker_days(made->kind) ? HERO_UI_GTK_PICKER_DATE_MOST : made->kind == HERO_UI_TIME_PICKER ? HERO_UI_GTK_DAY - 1 : HERO_UI_GTK_PICKER_MOMENT_MOST;
    made->value = 0;
    if (made->kind == HERO_UI_CALENDAR) {
        /* Shown open: the calendar is the widget, its month always seen. */
        made->widget = hero_ui_gtk.calendar_new();
        if (made->widget == NULL) {
            return false;
        }
        made->parts[0] = made->widget;
        hero_ui_gtk_picker_watch(made, made->parts[0]);
        hero_ui_gtk_picker_show(made);
        return true;
    }
    made->widget = hero_ui_gtk.box_new(HERO_GTK_ORIENTATION_HORIZONTAL, 6);
    if (made->widget == NULL) {
        return false;
    }
    if (made->kind != HERO_UI_TIME_PICKER) {
        void *popover = hero_ui_gtk.popover_new();

        made->drop = hero_ui_gtk.menu_button_new();
        made->parts[0] = hero_ui_gtk.calendar_new();
        if (popover == NULL || made->drop == NULL || made->parts[0] == NULL) {
            return false;
        }
        hero_ui_gtk.popover_set_child(popover, made->parts[0]);
        hero_ui_gtk.menu_button_set_popover(made->drop, popover);
        hero_ui_gtk.box_append(made->widget, made->drop);
        hero_ui_gtk_picker_watch(made, made->parts[0]);
    }
    if (made->kind != HERO_UI_DATE_PICKER) {
        for (int which = 1; which <= 3; which += 1) {
            made->parts[which] = hero_ui_gtk.spin_button_new_with_range(0, which == 1 ? 23 : 59, 1);
            if (made->parts[which] == NULL) {
                return false;
            }
            hero_ui_gtk.spin_button_set_digits(made->parts[which], 0);
            hero_ui_gtk.spin_button_set_numeric(made->parts[which], 1);
            hero_ui_gtk_connect(made->parts[which], "output", (hero_ui_gtk_callback)hero_ui_gtk_clock_output, made->id);
            hero_ui_gtk_connect(made->parts[which], "value-changed", (hero_ui_gtk_callback)hero_ui_gtk_picked, made->id);
            hero_ui_gtk.box_append(made->widget, made->parts[which]);
            if (which < 3) {
                hero_ui_gtk.box_append(made->widget, hero_ui_gtk.label_new(":"));
            }
        }
    }
    hero_ui_gtk_picker_show(made);
    return true;
}

/* Whether a picker of `kind` holds `value` at all, apart from its bounds. */
static bool hero_ui_gtk_picker_holds(int64_t kind, int64_t value) {
    switch (kind) {
    case HERO_UI_DATE_PICKER:
    case HERO_UI_CALENDAR:
        return value % HERO_UI_GTK_DAY == 0 && value >= HERO_UI_GTK_PICKER_DATE_LEAST && value <= HERO_UI_GTK_PICKER_DATE_MOST;
    case HERO_UI_TIME_PICKER:
        return value >= 0 && value < HERO_UI_GTK_DAY;
    default:
        return value >= HERO_UI_GTK_PICKER_DATE_LEAST && value <= HERO_UI_GTK_PICKER_MOMENT_MOST;
    }
}

/* `invalid` with words where picker `widget` does not hold `value`: its kind
 * does not, or its bounds do not. */
static int64_t hero_ui_gtk_picker_check(const hero_ui_native *widget, int64_t value) {
    if (!hero_ui_gtk_picker_holds(widget->kind, value)) {
        return hero_ui_refused(HERO_UI_INVALID, widget->kind == HERO_UI_DATE_PICKER ? "a date picker holds a whole day: a multiple of 86400 seconds, from year 1 to year 9999" : widget->kind == HERO_UI_CALENDAR ? "a month calendar holds a whole day: a multiple of 86400 seconds, from year 1 to year 9999" : widget->kind == HERO_UI_TIME_PICKER ? "a time picker holds the seconds since midnight: 0 to 86399" : "a date and time picker holds a moment from year 1 to year 9999");
    }
    if (value < widget->least || value > widget->most) {
        return hero_ui_refused(HERO_UI_INVALID, "the value is outside the bounds the picker was given");
    }
    return HERO_UI_OK;
}

/* Gives picker `widget` the moment `value`, told where `told` and it is not
 * the one held, as the person's pick is; `invalid` with words for one the
 * picker does not hold. */
static int64_t hero_ui_gtk_picker_set(hero_ui_native *widget, int64_t value, bool told) {
    int64_t answer = hero_ui_gtk_picker_check(widget, value);

    if (answer != HERO_UI_OK) {
        return answer;
    }
    if (told && value == widget->value) {
        return HERO_UI_OK;
    }
    widget->value = value;
    hero_ui_gtk_picker_show(widget);
    if (told) {
        hero_ui_tell(HERO_UI_EVENT_VALUE, widget->id, value, 0);
    }
    return HERO_UI_OK;
}

/* Bounds picker `widget` to `least` and `most`: each a value of its kind,
 * the first below the second; the value held moved to the nearest end where
 * it lies outside, silently. */
static int64_t hero_ui_gtk_picker_range(hero_ui_native *widget, int64_t least, int64_t most) {
    int64_t kept;

    if (!hero_ui_gtk_picker_holds(widget->kind, least) || !hero_ui_gtk_picker_holds(widget->kind, most) || least >= most) {
        return hero_ui_refused(HERO_UI_INVALID, "a picker's bounds are two values of its kind, the first below the second");
    }
    widget->least = least;
    widget->most = most;
    kept = widget->value < least ? least : widget->value > most ? most : widget->value;
    if (kept != widget->value) {
        widget->value = kept;
        hero_ui_gtk_picker_show(widget);
    }
    return HERO_UI_OK;
}

/* -- A COLOUR PICKED ------------------------------------------------------------
 *
 * `GtkColorDialogButton` (GTK 4.10), over a `GtkColorDialog` that lets the
 * person pick the alpha too. Its `rgba` is a `GdkRGBA` of floats from 0 to 1;
 * the layer's value is the four sRGB bytes `0xRRGGBBAA`, a byte `b` given as
 * `b / 255` and read as `(int)(c * 255 + 0.5)`, which is exact for every byte
 * (a float keeps the quotient to 6e-8 of itself, and the rounding is 0.5
 * away). The value is held as the program or the person gave it, so reading
 * it asks GTK nothing. A GTK older than 4.10 is refused by name where the
 * kind is made. */

/* The value of `color`: four bytes, red the highest. */
static int64_t hero_ui_gtk_color_value(const hero_ui_gtk_rgba *color) {
    const float parts[4] = {color->red, color->green, color->blue, color->alpha};
    int64_t value = 0;

    for (int i = 0; i < 4; i += 1) {
        float scaled = parts[i] * 255.0f + 0.5f;
        int64_t byte = scaled < 0.0f ? 0 : scaled > 255.0f ? 255 : (int64_t)scaled;

        value = value * 256 + byte;
    }
    return value;
}

/* Puts colour `value` in `button`, which tells its own change. */
static void hero_ui_gtk_color_put(void *button, int64_t value) {
    hero_ui_gtk_rgba color;

    color.red = (float)((value >> 24) & 255) / 255.0f;
    color.green = (float)((value >> 16) & 255) / 255.0f;
    color.blue = (float)((value >> 8) & 255) / 255.0f;
    color.alpha = (float)(value & 255) / 255.0f;
    hero_ui_gtk.color_dialog_button_set_rgba(button, &color);
}

/* The colour well `widget` holds, in its button, muted. */
static void hero_ui_gtk_color_show(hero_ui_native *widget) {
    widget->setting = true;
    hero_ui_mute(1);
    hero_ui_gtk_color_put(widget->widget, widget->value);
    hero_ui_mute(-1);
    widget->setting = false;
}

/* The person picked a colour in the chooser: told once, where it is not the
 * colour held. */
static void hero_ui_gtk_colored(void *button, void *spec, void *data) {
    hero_ui_native *widget = hero_ui_gtk_of(data, button);
    const hero_ui_gtk_rgba *color;
    int64_t value;

    (void)spec;
    if (widget == NULL || widget->kind != HERO_UI_COLOR_WELL || widget->setting) {
        return;
    }
    color = hero_ui_gtk.color_dialog_button_get_rgba(button);
    value = color != NULL ? hero_ui_gtk_color_value(color) : widget->value;
    if (value != widget->value) {
        widget->value = value;
        hero_ui_tell(HERO_UI_EVENT_VALUE, widget->id, value, 0);
    }
}

static bool hero_ui_gtk_make_color(hero_ui_native *made) {
    void *dialog = hero_ui_gtk.color_dialog_new();

    if (dialog == NULL) {
        return false;
    }
    hero_ui_gtk.color_dialog_set_with_alpha(dialog, 1);
    /* The button takes the dialog's reference. */
    made->widget = hero_ui_gtk.color_dialog_button_new(dialog);
    if (made->widget == NULL) {
        return false;
    }
    made->value = 0;
    hero_ui_gtk_color_show(made);
    hero_ui_gtk_connect(made->widget, "notify::rgba", (hero_ui_gtk_callback)hero_ui_gtk_colored, made->id);
    return true;
}

/* Gives colour well `widget` the colour `value`, told where `told` and it is
 * not the one held, as the person's pick is: the button's own change tells
 * it, and `hero_ui_gtk_colored` keeps it. */
static int64_t hero_ui_gtk_color_set(hero_ui_native *widget, int64_t value, bool told) {
    if (value < 0 || value > 0xFFFFFFFFLL) {
        return hero_ui_refused(HERO_UI_INVALID, "a colour is four sRGB bytes 0xRRGGBBAA, a number from 0 to 4294967295");
    }
    if (told) {
        hero_ui_gtk_color_put(widget->widget, value);
        return HERO_UI_OK;
    }
    widget->value = value;
    hero_ui_gtk_color_show(widget);
    return HERO_UI_OK;
}

/* -- A FONT PICKED ---------------------------------------------------------------
 *
 * `GtkFontDialogButton` (GTK 4.10), whose `font-desc` is a Pango font
 * description. The layer's text is the font as `<size>|<style>|<family>`
 * (`hero_ui.h`): the size in whole points from 1 to 1024 (Pango's size is
 * points times 1024, rounded back), the style `-`, `b`, `i` or `bi` (bold is
 * a weight of 700 or more, italic a style that is not normal), and the
 * family as the font map the button draws with lists it, a name matching
 * whatever its case and read back as the map spells it. A family the map
 * lacks is refused, and a style the family has no face for is dropped, so
 * that the text read back is the font as the system holds it. The text held
 * is `widget->label`, the program's or the person's last. A GTK older than
 * 4.10 is refused by name where the kind is made. */

#define HERO_UI_GTK_PANGO_SCALE 1024
#define HERO_UI_GTK_WEIGHT_NORMAL 400
#define HERO_UI_GTK_WEIGHT_BOLD 700
#define HERO_UI_GTK_STYLE_ITALIC 2
#define HERO_UI_GTK_FONT_LEAST 1
#define HERO_UI_GTK_FONT_MOST 1024

/* A font taken apart: its size, its two styles and its family, in a block of
 * `hero_layer_alloc`. */
typedef struct hero_ui_gtk_font {
    int64_t size;
    bool bold;
    bool italic;
    char *family;
} hero_ui_gtk_font;

/* The family of `widget`'s font map that is called `name` (letters of the
 * ASCII's alphabet compared whatever their case), as a copy of the map's
 * spelling, with whether it has a bold face and an italic one; NULL where it
 * has none. `*failed` is set where the copy could not be made. */
static char *hero_ui_gtk_font_family(void *widget, const char *name, bool *bold, bool *italic, bool *failed) {
    void *map = hero_ui_gtk.pango_context_get_font_map(hero_ui_gtk.widget_get_pango_context(widget));
    void **families = NULL;
    int count = 0;
    char *found = NULL;

    *failed = false;
    if (map == NULL) {
        return NULL;
    }
    hero_ui_gtk.font_map_list_families(map, &families, &count);
    for (int i = 0; i < count && found == NULL; i += 1) {
        const char *spelling = hero_ui_gtk.font_family_get_name(families[i]);
        void **faces = NULL;
        int kinds = 0;

        if (spelling == NULL || strcasecmp(spelling, name) != 0) {
            continue;
        }
        found = hero_layer_alloc(strlen(spelling) + 1);
        if (found == NULL) {
            *failed = true;
            break;
        }
        memcpy(found, spelling, strlen(spelling) + 1);
        hero_ui_gtk.font_family_list_faces(families[i], &faces, &kinds);
        *bold = false;
        *italic = false;
        for (int face = 0; face < kinds; face += 1) {
            void *description = hero_ui_gtk.font_face_describe(faces[face]);

            if (description != NULL) {
                *bold = *bold || hero_ui_gtk.font_description_get_weight(description) >= HERO_UI_GTK_WEIGHT_BOLD;
                *italic = *italic || hero_ui_gtk.font_description_get_style(description) != 0;
                hero_ui_gtk.font_description_free(description);
            }
        }
        hero_ui_gtk.g_free(faces);
    }
    hero_ui_gtk.g_free(families);
    return found;
}

/* `text` taken apart as a descriptor and checked against the system:
 * `invalid` with words for another shape, a size outside 1 to 1024 and a
 * family the system lacks, `limit` where memory ran out. */
static int64_t hero_ui_gtk_font_check(void *widget, const char *text, hero_ui_gtk_font *font) {
    const char *at = text;
    const char *name;
    bool has_bold = false;
    bool has_italic = false;
    bool failed = false;
    bool bold;
    bool italic;
    int64_t size = 0;
    size_t digits = 0;

    for (; *at >= '0' && *at <= '9' && digits < 6; at += 1) {
        size = size * 10 + (*at - '0');
        digits += 1;
    }
    if (digits == 0 || *at != '|' || size < HERO_UI_GTK_FONT_LEAST || size > HERO_UI_GTK_FONT_MOST) {
        return hero_ui_refused(HERO_UI_INVALID, "a font is `<size>|<style>|<family>`: the size in points, a whole number from 1 to 1024");
    }
    at += 1;
    if (strncmp(at, "bi|", 3) == 0) {
        bold = true;
        italic = true;
        at += 3;
    } else if ((at[0] == 'b' || at[0] == 'i' || at[0] == '-') && at[1] == '|') {
        bold = at[0] == 'b';
        italic = at[0] == 'i';
        at += 2;
    } else {
        return hero_ui_refused(HERO_UI_INVALID, "a font's style is `-`, `b` (bold), `i` (italic) or `bi`, between two `|`");
    }
    name = at;
    if (name[0] == '\0' || (strpbrk)(name, "\r\n") != NULL) {
        return hero_ui_refused(HERO_UI_INVALID, "a font's family is a name, any bytes but a zero or a line break, after the second `|`");
    }
    font->family = hero_ui_gtk_font_family(widget, name, &has_bold, &has_italic, &failed);
    if (font->family == NULL) {
        return failed ? HERO_UI_LIMIT : hero_ui_refused(HERO_UI_INVALID, "the system has no font family of that name");
    }
    font->size = size;
    font->bold = bold && has_bold;
    font->italic = italic && has_italic;
    return HERO_UI_OK;
}

/* The descriptor of `font`, in a block of `hero_layer_alloc`. */
static char *hero_ui_gtk_font_describe(const hero_ui_gtk_font *font) {
    size_t room = strlen(font->family) + 16;
    char *text = hero_layer_alloc(room);

    if (text != NULL) {
        (void)snprintf(text, room, "%lld|%s|%s", (long long)font->size, font->bold && font->italic ? "bi" : font->bold ? "b" : font->italic ? "i" : "-", font->family);
    }
    return text;
}

/* Puts `font` in `widget`'s button, muted, and keeps its descriptor as the
 * text held; `limit` where memory ran out. */
static int64_t hero_ui_gtk_font_apply(hero_ui_native *widget, const hero_ui_gtk_font *font) {
    char *text = hero_ui_gtk_font_describe(font);
    void *description = text != NULL ? hero_ui_gtk.font_description_new() : NULL;

    if (description == NULL) {
        hero_layer_free(text);
        return HERO_UI_LIMIT;
    }
    hero_ui_gtk.font_description_set_family(description, font->family);
    hero_ui_gtk.font_description_set_size(description, (int)(font->size * HERO_UI_GTK_PANGO_SCALE));
    hero_ui_gtk.font_description_set_weight(description, font->bold ? HERO_UI_GTK_WEIGHT_BOLD : HERO_UI_GTK_WEIGHT_NORMAL);
    hero_ui_gtk.font_description_set_style(description, font->italic ? HERO_UI_GTK_STYLE_ITALIC : 0);
    widget->setting = true;
    hero_ui_mute(1);
    hero_ui_gtk.font_dialog_button_set_font_desc(widget->widget, description);
    hero_ui_mute(-1);
    widget->setting = false;
    hero_ui_gtk.font_description_free(description);
    hero_layer_free(widget->label);
    widget->label = text;
    return HERO_UI_OK;
}

/* Gives font button `widget` the font `text` names. Told where `told` and
 * the font is not the one held, as the person's pick is. */
static int64_t hero_ui_gtk_font_text(hero_ui_native *widget, const char *text, bool told) {
    hero_ui_gtk_font font = {0, false, false, NULL};
    int64_t answer = hero_ui_gtk_font_check(widget->widget, text, &font);
    char *described;
    bool changed;

    if (answer != HERO_UI_OK) {
        return answer;
    }
    described = hero_ui_gtk_font_describe(&font);
    changed = described != NULL && (widget->label == NULL || strcmp(described, widget->label) != 0);
    hero_layer_free(described);
    answer = hero_ui_gtk_font_apply(widget, &font);
    hero_layer_free(font.family);
    if (answer == HERO_UI_OK && told && changed) {
        hero_ui_tell(HERO_UI_EVENT_TEXT, widget->id, 0, 0);
    }
    return answer;
}

/* The person picked a font in the chooser: told once, where it is not the
 * font held. */
static void hero_ui_gtk_fonted(void *button, void *spec, void *data) {
    hero_ui_native *widget = hero_ui_gtk_of(data, button);
    const void *description;
    hero_ui_gtk_font font;
    const char *family;
    int64_t size;
    char *text;

    (void)spec;
    if (widget == NULL || widget->kind != HERO_UI_FONT_BUTTON || widget->setting) {
        return;
    }
    description = hero_ui_gtk.font_dialog_button_get_font_desc(button);
    family = description != NULL ? hero_ui_gtk.font_description_get_family(description) : NULL;
    if (family == NULL) {
        return;
    }
    size = (hero_ui_gtk.font_description_get_size(description) + HERO_UI_GTK_PANGO_SCALE / 2) / HERO_UI_GTK_PANGO_SCALE;
    font.size = size < HERO_UI_GTK_FONT_LEAST ? HERO_UI_GTK_FONT_LEAST : size > HERO_UI_GTK_FONT_MOST ? HERO_UI_GTK_FONT_MOST : size;
    font.bold = hero_ui_gtk.font_description_get_weight(description) >= HERO_UI_GTK_WEIGHT_BOLD;
    font.italic = hero_ui_gtk.font_description_get_style(description) != 0;
    font.family = (char *)(uintptr_t)family;
    text = hero_ui_gtk_font_describe(&font);
    if (text != NULL && (widget->label == NULL || strcmp(text, widget->label) != 0)) {
        hero_layer_free(widget->label);
        widget->label = text;
        hero_ui_tell(HERO_UI_EVENT_TEXT, widget->id, 0, 0);
        return;
    }
    hero_layer_free(text);
}

/* The family of the system's own font (`gtk-font-name`'s first), as the font
 * map lists it, else the map's own "Sans"; in a block of `hero_layer_alloc`. */
static char *hero_ui_gtk_font_system(void *widget) {
    void *settings = hero_ui_gtk.settings_get_default();
    char *name = NULL;
    char *found = NULL;
    bool bold;
    bool italic;
    bool failed;

    if (settings != NULL) {
        hero_ui_gtk.object_get(settings, "gtk-font-name", &name, NULL);
    }
    if (name != NULL) {
        void *description = hero_ui_gtk.font_description_from_string(name);
        const char *family = description != NULL ? hero_ui_gtk.font_description_get_family(description) : NULL;
        char first[256];
        size_t length = 0;

        while (family != NULL && family[length] != '\0' && family[length] != ',' && length + 1 < sizeof first) {
            first[length] = family[length];
            length += 1;
        }
        first[length] = '\0';
        if (length > 0) {
            found = hero_ui_gtk_font_family(widget, first, &bold, &italic, &failed);
        }
        if (description != NULL) {
            hero_ui_gtk.font_description_free(description);
        }
        hero_ui_gtk.g_free(name);
    }
    return found != NULL ? found : hero_ui_gtk_font_family(widget, "Sans", &bold, &italic, &failed);
}

static bool hero_ui_gtk_make_font(hero_ui_native *made) {
    void *dialog = hero_ui_gtk.font_dialog_new();
    hero_ui_gtk_font font = {13, false, false, NULL};

    if (dialog == NULL) {
        return false;
    }
    /* The button takes the dialog's reference. */
    made->widget = hero_ui_gtk.font_dialog_button_new(dialog);
    if (made->widget == NULL) {
        return false;
    }
    font.family = hero_ui_gtk_font_system(made->widget);
    if (font.family == NULL) {
        return false;
    }
    if (hero_ui_gtk_font_apply(made, &font) != HERO_UI_OK) {
        hero_layer_free(font.family);
        return false;
    }
    hero_layer_free(font.family);
    hero_ui_gtk_connect(made->widget, "notify::font-desc", (hero_ui_gtk_callback)hero_ui_gtk_fonted, made->id);
    return true;
}

/* -- The arm ------------------------------------------------------------------ */

/* Whether `name` names something in the environment. */
static bool hero_ui_gtk_named(const char *name) {
    const char *value = getenv(name);

    return value != NULL && value[0] != '\0';
}

int64_t hero_ui_arm_here(void) {
    if (!hero_ui_gtk_named("DISPLAY") && !hero_ui_gtk_named("WAYLAND_DISPLAY")) {
        return 0;
    }
    return hero_ui_gtk_loaded() ? 1 : 0;
}

void hero_ui_arm_absent(char *words, size_t count) {
    if (!hero_ui_gtk_named("DISPLAY") && !hero_ui_gtk_named("WAYLAND_DISPLAY")) {
        (void)hero_ui_copy_text(words, count, "no display is named, neither DISPLAY nor WAYLAND_DISPLAY");
        return;
    }
    (void)hero_ui_copy_text(words, count, "GTK 4 is not here: " HERO_UI_GTK_LIBRARY " is not installed, or lacks a function of GTK 4.0");
}

int64_t hero_ui_arm_open(void) {
    if (!hero_ui_gtk_loaded()) {
        return hero_ui_refused(HERO_UI_UNSUPPORTED, "GTK 4 is not here: " HERO_UI_GTK_LIBRARY " is not installed, or lacks a function of GTK 4.0");
    }
    hero_ui_gtk.disable_setlocale();
    if (!hero_ui_gtk.init_check()) {
        return hero_ui_refused(HERO_UI_UNSUPPORTED, "GTK 4 could not open the display DISPLAY or WAYLAND_DISPLAY names");
    }
    hero_ui_unmute();
    hero_ui_gtk_injecting = 0;
    hero_ui_make_host();
    hero_ui_gtk_watch_appearance();
    hero_ui_gtk_session_watch();
    return HERO_UI_OK;
}

/* Whether a frame, a window or one of the boxes the system draws whose
 * content holds widgets: a page, a scrolled box, a pane, a group box, a
 * toolbar, a status bar. */
static bool hero_ui_gtk_is_frame(int64_t kind) {
    return kind == HERO_UI_WINDOW || kind == HERO_UI_PAGE || kind == HERO_UI_SCROLL || kind == HERO_UI_PANE || kind == HERO_UI_GROUP || kind == HERO_UI_TOOLBAR || kind == HERO_UI_STATUS_BAR;
}

/* The `GtkFixed` `widget` stands in: the content of the window, page,
 * scrolled box or pane that is its parent; NULL for what stands in none (a
 * page in its tabs, a pane in its split, a menu and its items). */
static void *hero_ui_gtk_container(const hero_ui_native *widget) {
    hero_ui_native *owner = hero_ui_find(widget->parent);

    return owner != NULL && hero_ui_gtk_is_frame(owner->kind) ? owner->fixed : NULL;
}

/* Whether window `window` holds a bar of `kind` already, the most it holds. */
static bool hero_ui_gtk_holds_bar(const hero_ui_native *window, int64_t kind) {
    for (size_t at = 0; at < hero_ui_map_room(); at += 1) {
        const hero_ui_native *each = hero_ui_at(at);

        if (each != NULL && each->parent == window->id && each->kind == kind) {
            return true;
        }
    }
    return false;
}

/* Whether `owner` may hold a widget of `kind`: a menu's items in a menu or a
 * context menu, a menu in a window's bar, a menu or a context menu, a page
 * in tabs, a pane in a split holding fewer than two, one context menu on a
 * widget that is none of the menus' and holds none, a toolbar or a status
 * bar in a window holding none of its kind, the kinds a toolbar and a status
 * bar hold in each, and every other kind in a frame. */
static bool hero_ui_gtk_takes(const hero_ui_native *owner, int64_t kind) {
    if (owner->kind == HERO_UI_TOOLBAR) {
        return kind == HERO_UI_BUTTON || kind == HERO_UI_CHECKBOX || kind == HERO_UI_TEXT_FIELD || kind == HERO_UI_COMBO || kind == HERO_UI_SEPARATOR;
    }
    if (owner->kind == HERO_UI_STATUS_BAR) {
        return kind == HERO_UI_LABEL || kind == HERO_UI_PROGRESS || kind == HERO_UI_BUTTON || kind == HERO_UI_IMAGE || kind == HERO_UI_SEPARATOR;
    }
    switch (kind) {
    case HERO_UI_TOOLBAR:
    case HERO_UI_STATUS_BAR:
        return owner->kind == HERO_UI_WINDOW && !hero_ui_gtk_holds_bar(owner, kind);
    case HERO_UI_MENU_ITEM:
    case HERO_UI_MENU_SEPARATOR:
        return owner->kind == HERO_UI_MENU || owner->kind == HERO_UI_CONTEXT_MENU;
    case HERO_UI_MENU:
        return owner->kind == HERO_UI_WINDOW || owner->kind == HERO_UI_MENU || owner->kind == HERO_UI_CONTEXT_MENU;
    case HERO_UI_PAGE:
        return owner->kind == HERO_UI_TABS;
    case HERO_UI_PANE:
        return (owner->kind == HERO_UI_SPLIT_ROW || owner->kind == HERO_UI_SPLIT_COLUMN) && owner->panes < 2;
    case HERO_UI_CONTEXT_MENU:
        return owner->context == 0 && owner->kind != HERO_UI_MENU && owner->kind != HERO_UI_MENU_ITEM && owner->kind != HERO_UI_MENU_SEPARATOR && owner->kind != HERO_UI_CONTEXT_MENU && owner->kind != HERO_UI_PAGE &&
               owner->kind != HERO_UI_PANE;
    default:
        return hero_ui_gtk_is_frame(owner->kind);
    }
}

/* Destroys `widget`'s GTK objects and gives back its record; its children
 * are gone already. */
static void hero_ui_gtk_drop(hero_ui_native *widget) {
    hero_ui_native *owner = hero_ui_find(widget->parent);

    switch (widget->kind) {
    case HERO_UI_WINDOW:
        if (hero_ui_gtk_modal == widget->id) {
            hero_ui_gtk_modal = 0;
        }
        if (widget->widget != NULL) {
            hero_ui_gtk.window_destroy(widget->widget);
        }
        if (widget->bar_model != NULL) {
            hero_ui_gtk.object_unref(widget->bar_model);
        }
        if (widget->actions != NULL) {
            hero_ui_gtk.object_unref(widget->actions);
        }
        break;
    case HERO_UI_MENU:
    case HERO_UI_CONTEXT_MENU:
        if (widget->kind == HERO_UI_CONTEXT_MENU) {
            hero_ui_gtk_detach_context(widget);
        } else if (owner != NULL) {
            hero_ui_ids_drop(&owner->order, widget->id);
            (void)(owner->kind == HERO_UI_WINDOW ? hero_ui_gtk_fill_bar(owner) : hero_ui_gtk_fill_menu(owner));
        }
        if (widget->menu_model != NULL) {
            hero_ui_gtk.object_unref(widget->menu_model);
        }
        break;
    case HERO_UI_TRAY:
        hero_ui_gtk_tray_drop(widget);
        break;
    case HERO_UI_MENU_ITEM:
    case HERO_UI_MENU_SEPARATOR: {
        hero_ui_native *window = hero_ui_gtk_holder(widget->window);

        if (owner != NULL) {
            hero_ui_ids_drop(&owner->order, widget->id);
            (void)hero_ui_gtk_fill_menu(owner);
        }
        if (window != NULL && window->shortcuts != NULL && widget->shortcut != NULL) {
            hero_ui_gtk.shortcut_controller_remove_shortcut(window->shortcuts, widget->shortcut);
        }
        if (window != NULL && widget->action != NULL) {
            char name[64];

            hero_ui_gtk_action_name(widget->id, false, name, sizeof name);
            hero_ui_gtk.action_map_remove_action(window->actions, name);
        }
        if (widget->action != NULL) {
            hero_ui_gtk.object_unref(widget->action);
        }
        break;
    }
    case HERO_UI_PAGE:
    case HERO_UI_PANE:
        hero_ui_gtk_unhang(widget, owner);
        break;
    default: {
        void *container = hero_ui_gtk_container(widget);

        if (widget->kind == HERO_UI_WEBVIEW) {
            /* The member lets go of its page and handlers and calls the
             * host's `gone`, and then its widget goes as any other. */
            (void)hero_ui_web_gtk_destroy(widget->id);
        }
        if (widget->kind == HERO_UI_BUTTON) {
            hero_ui_gtk_forget_keys(widget);
        }
        if (widget->pulse != 0) {
            (void)hero_ui_gtk.source_remove(widget->pulse);
            widget->pulse = 0;
        }
        if (widget->kind == HERO_UI_EDITABLE_COMBO && widget->strings != NULL) {
            /* The combo made its list of texts, which no drop-down holds. */
            hero_ui_gtk.object_unref(widget->strings);
            widget->strings = NULL;
        }
        if (container != NULL && widget->widget != NULL) {
            hero_ui_gtk.fixed_remove(container, widget->widget);
        }
        if (widget->canvas != NULL) {
            /* Nothing is told for the area after, and the member gives back
             * its reference: GTK frees the member's record as it finalises
             * the area. */
            hero_ui_canvas_gtk_forget(widget->canvas);
            widget->canvas = NULL;
        }
        hero_ui_gtk_free_view(widget);
        break;
    }
    }
    hero_layer_free(widget->radios);
    hero_layer_free(widget->radio_places);
    hero_layer_free(widget->label);
    hero_layer_free(widget->accessible);
    hero_layer_free(widget->tip);
    hero_layer_free(widget->seen);
    hero_layer_free(widget->completing);
    hero_ui_ids_free(&widget->order);
    hero_ui_forget(widget->id);
    hero_layer_free(widget);
}

/* Destroys widget `id` and every widget whose parent it is, children first. */
static void hero_ui_gtk_destroy_tree(int64_t id) {
    hero_ui_native *widget = hero_ui_find(id);

    if (widget == NULL) {
        return;
    }
    for (;;) {
        int64_t child = 0;

        for (size_t at = 0; at < hero_ui_map_room() && child == 0; at += 1) {
            hero_ui_native *each = hero_ui_at(at);

            if (each != NULL && each->parent == id && each->id != id) {
                child = each->id;
            }
        }
        if (child == 0) {
            break;
        }
        hero_ui_gtk_destroy_tree(child);
    }
    hero_ui_gtk_drop(widget);
}

void hero_ui_arm_close(void) {
    for (;;) {
        int64_t first = 0;

        for (size_t at = 0; at < hero_ui_map_room() && first == 0; at += 1) {
            hero_ui_native *widget = hero_ui_at(at);

            if (widget != NULL) {
                first = widget->kind == HERO_UI_WINDOW || hero_ui_find(widget->parent) == NULL ? widget->id : widget->parent;
            }
        }
        if (first == 0) {
            break;
        }
        hero_ui_gtk_destroy_tree(first);
    }
    hero_ui_free_map();
    hero_ui_gtk_close_more();
    /* GTK finishes a window's destruction in its own loop's turns: they are
     * given those turns before the app is gone, a bounded number, so a source
     * that is always ready cannot hold `close`. */
    for (int turns = 0; turns < 1000 && hero_ui_gtk.main_context_iteration(NULL, 0); turns += 1) {
    }
}

/* Makes window `made`: its box, its menu bar, its content, its actions and
 * its shortcuts. */
static bool hero_ui_gtk_make_window(hero_ui_native *made) {
    void *box;
    void *overlay;

    made->widget = hero_ui_gtk.window_new();
    made->bar_model = hero_ui_gtk.menu_new();
    made->actions = hero_ui_gtk.simple_action_group_new();
    made->shortcuts = hero_ui_gtk.shortcut_controller_new();
    if (made->widget == NULL || made->bar_model == NULL || made->actions == NULL || made->shortcuts == NULL) {
        return false;
    }
    box = hero_ui_gtk.box_new(HERO_GTK_ORIENTATION_VERTICAL, 0);
    made->bar = hero_ui_gtk.popover_menu_bar_new_from_model(made->bar_model);
    overlay = hero_ui_gtk.overlay_new();
    made->area = hero_ui_gtk.drawing_area_new();
    made->fixed = hero_ui_gtk.fixed_new();
    hero_ui_gtk.widget_set_hexpand(made->area, 1);
    hero_ui_gtk.widget_set_vexpand(made->area, 1);
    hero_ui_gtk.widget_set_vexpand(overlay, 1);
    hero_ui_gtk.overlay_set_child(overlay, made->area);
    hero_ui_gtk.overlay_add_overlay(overlay, made->fixed);
    hero_ui_gtk.overlay_set_clip_overlay(overlay, made->fixed, 1);
    hero_ui_gtk.widget_set_visible(made->bar, 0);
    hero_ui_gtk.box_append(box, made->bar);
    hero_ui_gtk.box_append(box, overlay);
    hero_ui_gtk.window_set_child(made->widget, box);
    hero_ui_gtk.widget_insert_action_group(made->widget, "hero", made->actions);
    hero_ui_gtk.widget_add_controller(made->widget, made->shortcuts);
    hero_ui_gtk_connect(made->widget, "close-request", (hero_ui_gtk_callback)hero_ui_gtk_close_asked, made->id);
    hero_ui_gtk_connect(made->area, "resize", (hero_ui_gtk_callback)hero_ui_gtk_resized, made->id);
    made->content_width = 100;
    made->content_height = 100;
    return true;
}

/* Puts `made`'s widget in the content of the frame it was made in, at no
 * place and hidden. */
static void hero_ui_gtk_stand(hero_ui_native *made) {
    hero_ui_gtk.widget_set_visible(made->widget, 0);
    hero_ui_gtk.fixed_put(hero_ui_gtk_container(made), made->widget, 0, 0);
}

/* Makes web view `id` in window `window`: THE WEB VIEW, kind 17, is
 * `hero_ui_web_gtk.c`'s, which answers WebKitGTK's widget; this arm stands
 * it in the window's content as any widget, hidden until placed. */
static int64_t hero_ui_gtk_make_web(int64_t id, hero_ui_native *owner, hero_ui_native *window) {
    hero_ui_native *made = hero_layer_alloc_zero(1, sizeof *made);
    int64_t answer;

    if (made == NULL) {
        return HERO_UI_LIMIT;
    }
    made->id = id;
    made->kind = HERO_UI_WEBVIEW;
    made->parent = owner->id;
    made->window = window->id;
    made->visible = true;
    made->enabled = true;
    if (!hero_ui_keep(id, made)) {
        hero_layer_free(made);
        return HERO_UI_LIMIT;
    }
    answer = hero_ui_gtk_web(hero_ui_web_gtk_create(id, hero_ui_web_host_of(), &made->widget));
    if (answer == HERO_UI_OK && made->widget == NULL) {
        (void)hero_ui_web_gtk_destroy(id);
        answer = hero_ui_refused(HERO_UI_OTHER, "WebKitGTK made no widget");
    }
    if (answer != HERO_UI_OK) {
        hero_ui_forget(id);
        hero_layer_free(made);
        return answer;
    }
    hero_ui_gtk_stand(made);
    return HERO_UI_OK;
}

int64_t hero_ui_arm_create(int64_t id, int64_t kind, int64_t parent) {
    hero_ui_native *owner = NULL;
    hero_ui_native *window = NULL;
    hero_ui_native *made;
    bool ok = true;

    if (hero_ui_find(id) != NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (kind == HERO_UI_TABLE && (hero_ui_gtk.column_view_sorter_get_primary_sort_column == NULL || hero_ui_gtk.column_view_sorter_get_primary_sort_order == NULL)) {
        return hero_ui_refused(HERO_UI_UNSUPPORTED, "a table's sort is read from GTK 4.10's gtk_column_view_sorter_get_primary_sort_column, which this GTK lacks");
    }
    if (kind == HERO_UI_COLOR_WELL && (hero_ui_gtk.color_dialog_new == NULL || hero_ui_gtk.color_dialog_set_with_alpha == NULL || hero_ui_gtk.color_dialog_button_new == NULL || hero_ui_gtk.color_dialog_button_set_rgba == NULL ||
                                       hero_ui_gtk.color_dialog_button_get_rgba == NULL)) {
        return hero_ui_refused(HERO_UI_UNSUPPORTED, "a colour well is GTK 4.10's GtkColorDialogButton, which this GTK lacks");
    }
    if (kind == HERO_UI_FONT_BUTTON && (hero_ui_gtk.font_dialog_new == NULL || hero_ui_gtk.font_dialog_button_new == NULL || hero_ui_gtk.font_dialog_button_set_font_desc == NULL || hero_ui_gtk.font_dialog_button_get_font_desc == NULL)) {
        return hero_ui_refused(HERO_UI_UNSUPPORTED, "a font button is GTK 4.10's GtkFontDialogButton, which this GTK lacks");
    }
    if (kind != HERO_UI_WINDOW && kind != HERO_UI_TRAY) {
        owner = hero_ui_find(parent);
        if (owner == NULL) {
            return HERO_UI_NOT_FOUND;
        }
        if (!hero_ui_gtk_takes(owner, kind)) {
            return HERO_UI_INVALID;
        }
        /* A tray icon holds its menu's items as a window holds its own. */
        window = hero_ui_gtk_holder(owner->window);
        if (window == NULL) {
            return HERO_UI_NOT_FOUND;
        }
        if (window->kind == HERO_UI_TRAY && id > INT32_MAX) {
            return hero_ui_refused(HERO_UI_LIMIT, "a tray icon's menu names its items to the desktop by 32-bit numbers (com.canonical.dbusmenu), and this widget's number is past them");
        }
    }
    if (kind == HERO_UI_WEBVIEW) {
        return hero_ui_gtk_make_web(id, owner, window);
    }
    made = hero_layer_alloc_zero(1, sizeof *made);
    if (made == NULL) {
        return HERO_UI_LIMIT;
    }
    made->id = id;
    made->kind = kind;
    made->parent = parent;
    made->window = window != NULL ? window->id : id;
    made->visible = true;
    made->enabled = true;
    made->least = 0;
    made->most = 100;
    switch (kind) {
    case HERO_UI_WINDOW:
        ok = hero_ui_gtk_make_window(made);
        break;
    case HERO_UI_LABEL:
        made->widget = hero_ui_gtk.label_new("");
        hero_ui_gtk.label_set_xalign(made->widget, 0.0f);
        hero_ui_gtk.label_set_yalign(made->widget, 0.0f);
        break;
    case HERO_UI_BUTTON:
        made->widget = hero_ui_gtk.button_new_with_label("");
        hero_ui_gtk_connect(made->widget, "clicked", (hero_ui_gtk_callback)hero_ui_gtk_clicked, id);
        break;
    case HERO_UI_TEXT_FIELD:
        made->widget = hero_ui_gtk.entry_new();
        hero_ui_gtk_connect(made->widget, "changed", (hero_ui_gtk_callback)hero_ui_gtk_edited, id);
        hero_ui_gtk_connect(made->widget, "activate", (hero_ui_gtk_callback)hero_ui_gtk_returned, id);
        break;
    case HERO_UI_TEXT_AREA:
        made->widget = hero_ui_gtk.scrolled_window_new();
        made->inner = hero_ui_gtk.text_view_new();
        made->buffer = hero_ui_gtk.text_view_get_buffer(made->inner);
        hero_ui_gtk.text_view_set_wrap_mode(made->inner, HERO_GTK_WRAP_WORD_CHAR);
        hero_ui_gtk.scrolled_window_set_policy(made->widget, HERO_GTK_POLICY_NEVER, HERO_GTK_POLICY_AUTOMATIC);
        hero_ui_gtk.scrolled_window_set_has_frame(made->widget, 1);
        hero_ui_gtk.scrolled_window_set_child(made->widget, made->inner);
        hero_ui_gtk_connect(made->buffer, "changed", (hero_ui_gtk_callback)hero_ui_gtk_edited, id);
        break;
    case HERO_UI_CHECKBOX:
        made->widget = hero_ui_gtk.check_button_new_with_label("");
        hero_ui_gtk_connect(made->widget, "toggled", (hero_ui_gtk_callback)hero_ui_gtk_toggled, id);
        break;
    case HERO_UI_RADIO_GROUP:
        made->widget = hero_ui_gtk.fixed_new();
        break;
    case HERO_UI_LIST:
    case HERO_UI_LIST_MULTIPLE:
        made->widget = hero_ui_gtk.scrolled_window_new();
        made->inner = hero_ui_gtk.list_box_new();
        hero_ui_gtk.list_box_set_selection_mode(made->inner, kind == HERO_UI_LIST_MULTIPLE ? HERO_GTK_SELECTION_MULTIPLE : HERO_GTK_SELECTION_SINGLE);
        hero_ui_gtk.scrolled_window_set_policy(made->widget, HERO_GTK_POLICY_NEVER, HERO_GTK_POLICY_AUTOMATIC);
        hero_ui_gtk.scrolled_window_set_has_frame(made->widget, 1);
        hero_ui_gtk.scrolled_window_set_child(made->widget, made->inner);
        hero_ui_gtk.list_box_set_activate_on_single_click(made->inner, 0);
        hero_ui_gtk_connect(made->inner, "selected-rows-changed", (hero_ui_gtk_callback)hero_ui_gtk_rows_chosen, id);
        hero_ui_gtk_connect(made->inner, "row-activated", (hero_ui_gtk_callback)hero_ui_gtk_row_opened, id);
        break;
    case HERO_UI_COMBO:
        made->strings = hero_ui_gtk.string_list_new(NULL);
        made->widget = made->strings != NULL ? hero_ui_gtk.drop_down_new(made->strings, NULL) : NULL;
        made->inner = made->widget;
        if (made->widget != NULL) {
            hero_ui_gtk_connect(made->widget, "notify::selected", (hero_ui_gtk_callback)hero_ui_gtk_combo_chosen, id);
        }
        break;
    case HERO_UI_PROGRESS:
        made->widget = hero_ui_gtk.progress_bar_new();
        break;
    case HERO_UI_SLIDER:
        made->widget = hero_ui_gtk.scale_new_with_range(HERO_GTK_ORIENTATION_HORIZONTAL, 0, 100, 1);
        if (made->widget != NULL) {
            hero_ui_gtk.scale_set_draw_value(made->widget, 0);
            hero_ui_gtk.range_set_increments(made->widget, 1, 10);
            hero_ui_gtk_connect(made->widget, "value-changed", (hero_ui_gtk_callback)hero_ui_gtk_slid, id);
        }
        break;
    case HERO_UI_IMAGE:
        made->widget = hero_ui_gtk.picture_new();
        break;
    case HERO_UI_EDITABLE_COMBO:
        ok = hero_ui_gtk_make_combo(made);
        break;
    case HERO_UI_SPIN:
        made->widget = hero_ui_gtk.spin_button_new_with_range(0, 100, 1);
        if (made->widget != NULL) {
            hero_ui_gtk.spin_button_set_digits(made->widget, 0);
            hero_ui_gtk.spin_button_set_numeric(made->widget, 1);
            hero_ui_gtk_connect(made->widget, "input", (hero_ui_gtk_callback)hero_ui_gtk_spin_input, id);
            hero_ui_gtk_connect(made->widget, "value-changed", (hero_ui_gtk_callback)hero_ui_gtk_spun, id);
        }
        break;
    case HERO_UI_SEPARATOR:
        made->widget = hero_ui_gtk.separator_new(HERO_GTK_ORIENTATION_HORIZONTAL);
        break;
    case HERO_UI_TOOLBAR:
    case HERO_UI_STATUS_BAR:
        ok = hero_ui_gtk_make_bar(made);
        break;
    case HERO_UI_DATE_PICKER:
    case HERO_UI_TIME_PICKER:
    case HERO_UI_DATE_TIME_PICKER:
    case HERO_UI_CALENDAR:
        ok = hero_ui_gtk_make_picker(made);
        break;
    case HERO_UI_COLOR_WELL:
        ok = hero_ui_gtk_make_color(made);
        break;
    case HERO_UI_FONT_BUTTON:
        ok = hero_ui_gtk_make_font(made);
        break;
    case HERO_UI_CANVAS: {
        /* The member makes the area and keeps its drawing (A DRAWING AREA). */
        char words[HERO_UI_WORDS_MOST];
        int64_t answer = hero_ui_canvas_gtk_make(id, hero_ui_gtk_key_name, &made->widget, &made->canvas, words, sizeof words);

        if (answer != HERO_UI_OK) {
            hero_layer_free(made);
            return hero_ui_refused(answer, words);
        }
        break;
    }
    case HERO_UI_MENU:
        made->menu_model = hero_ui_gtk.menu_new();
        ok = made->menu_model != NULL;
        break;
    case HERO_UI_MENU_ITEM: {
        char name[64];

        hero_ui_gtk_action_name(id, false, name, sizeof name);
        made->action = hero_ui_gtk.simple_action_new(name, NULL);
        ok = made->action != NULL;
        if (ok) {
            hero_ui_gtk_connect(made->action, "activate", (hero_ui_gtk_callback)hero_ui_gtk_chosen, id);
        }
        break;
    }
    case HERO_UI_MENU_SEPARATOR:
        break;
    case HERO_UI_TABS:
    case HERO_UI_PAGE:
    case HERO_UI_SCROLL:
    case HERO_UI_GROUP:
    case HERO_UI_SPLIT_ROW:
    case HERO_UI_SPLIT_COLUMN:
    case HERO_UI_PANE:
        ok = hero_ui_gtk_make_box(made, owner);
        break;
    case HERO_UI_TABLE:
        ok = hero_ui_gtk_make_table(made);
        break;
    case HERO_UI_TREE:
        ok = hero_ui_gtk_make_tree(made);
        break;
    case HERO_UI_CONTEXT_MENU:
        made->menu_model = hero_ui_gtk.menu_new();
        ok = made->menu_model != NULL;
        break;
    case HERO_UI_TRAY:
        /* Its menu's items' actions, which no widget holds: the desktop's
         * tray chooses them through the menu it serves. */
        made->actions = hero_ui_gtk.simple_action_group_new();
        ok = made->actions != NULL;
        break;
    default:
        hero_layer_free(made);
        return HERO_UI_INVALID;
    }
    if (!ok || (made->widget == NULL && kind != HERO_UI_WINDOW && kind != HERO_UI_MENU && kind != HERO_UI_MENU_ITEM && kind != HERO_UI_MENU_SEPARATOR && kind != HERO_UI_CONTEXT_MENU && kind != HERO_UI_TRAY) ||
        !hero_ui_keep(id, made)) {
        if (made->tree != NULL || made->selection != NULL) {
            hero_ui_gtk_free_view(made);
        }
        if (kind == HERO_UI_WINDOW && made->widget != NULL) {
            hero_ui_gtk.window_destroy(made->widget);
        }
        if (made->bar_model != NULL) {
            hero_ui_gtk.object_unref(made->bar_model);
        }
        if (made->actions != NULL) {
            hero_ui_gtk.object_unref(made->actions);
        }
        if (made->menu_model != NULL) {
            hero_ui_gtk.object_unref(made->menu_model);
        }
        if (made->action != NULL) {
            hero_ui_gtk.object_unref(made->action);
        }
        hero_ui_canvas_gtk_forget(made->canvas);
        hero_layer_free(made);
        return ok ? HERO_UI_LIMIT : hero_ui_refused(HERO_UI_OTHER, "GTK made no widget of that kind");
    }
    switch (kind) {
    case HERO_UI_WINDOW:
        hero_ui_gtk_size_content(made);
        hero_ui_gtk_connect(made->widget, "realize", (hero_ui_gtk_callback)hero_ui_gtk_realized, id);
        hero_ui_gtk_connect(made->widget, "map", (hero_ui_gtk_callback)hero_ui_gtk_mapped, id);
        return HERO_UI_OK;
    case HERO_UI_MENU:
        if (!hero_ui_ids_add(&owner->order, id)) {
            hero_ui_gtk_drop(made);
            return HERO_UI_LIMIT;
        }
        return owner->kind == HERO_UI_WINDOW ? hero_ui_gtk_fill_bar(owner) : hero_ui_gtk_fill_menu(owner);
    case HERO_UI_MENU_ITEM:
    case HERO_UI_MENU_SEPARATOR:
        if (!hero_ui_ids_add(&owner->order, id)) {
            hero_ui_gtk_drop(made);
            return HERO_UI_LIMIT;
        }
        if (made->action != NULL) {
            hero_ui_gtk.action_map_add_action(window->actions, made->action);
        }
        return hero_ui_gtk_fill_menu(owner);
    case HERO_UI_PAGE:
    case HERO_UI_PANE:
        return hero_ui_gtk_hang(made, owner);
    case HERO_UI_CONTEXT_MENU:
        return hero_ui_gtk_attach_context(made, owner);
    case HERO_UI_TRAY:
        return hero_ui_gtk_tray_make(made);
    default:
        hero_ui_gtk_stand(made);
        return HERO_UI_OK;
    }
}

int64_t hero_ui_arm_destroy(int64_t id) {
    if (hero_ui_find(id) == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    hero_ui_gtk_destroy_tree(id);
    return HERO_UI_OK;
}

/* Sets text area `widget`'s whole text, the caret put at its end. */
static void hero_ui_gtk_area_text(hero_ui_native *widget, const char *text) {
    hero_ui_gtk_iter end;

    /* The program's text is no step the person's Undo takes back. */
    hero_ui_gtk.text_buffer_begin_irreversible_action(widget->buffer);
    hero_ui_gtk.text_buffer_set_text(widget->buffer, text, -1);
    hero_ui_gtk.text_buffer_end_irreversible_action(widget->buffer);
    hero_ui_gtk.text_buffer_get_end_iter(widget->buffer, &end);
    hero_ui_gtk.text_buffer_place_cursor(widget->buffer, &end);
}

int64_t hero_ui_arm_set_text(int64_t id, const uint8_t *text, int64_t count) {
    hero_ui_native *widget = hero_ui_find(id);
    char *made;

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    switch (widget->kind) {
    case HERO_UI_WINDOW:
    case HERO_UI_LABEL:
    case HERO_UI_BUTTON:
    case HERO_UI_TEXT_FIELD:
    case HERO_UI_EDITABLE_COMBO:
    case HERO_UI_TEXT_AREA:
    case HERO_UI_CHECKBOX:
    case HERO_UI_MENU:
    case HERO_UI_MENU_ITEM:
    case HERO_UI_PAGE:
    case HERO_UI_GROUP:
    case HERO_UI_TRAY:
    case HERO_UI_FONT_BUTTON:
        break;
    default:
        return HERO_UI_INVALID;
    }
    made = hero_ui_gtk_text(text, count, false);
    if (made == NULL) {
        return HERO_UI_LIMIT;
    }
    if (widget->kind == HERO_UI_FONT_BUTTON) {
        int64_t answer = hero_ui_gtk_font_text(widget, made, false);

        hero_layer_free(made);
        return answer;
    }
    hero_ui_mute(1);
    switch (widget->kind) {
    case HERO_UI_WINDOW:
        hero_ui_gtk.window_set_title(widget->widget, made);
        break;
    case HERO_UI_LABEL:
        hero_ui_gtk.label_set_text(widget->widget, made);
        break;
    case HERO_UI_BUTTON:
        hero_ui_gtk.button_set_label(widget->widget, made);
        break;
    case HERO_UI_CHECKBOX:
        hero_ui_gtk.check_button_set_label(widget->widget, made);
        break;
    case HERO_UI_TEXT_FIELD:
    case HERO_UI_EDITABLE_COMBO:
        hero_ui_gtk.editable_set_text(hero_ui_gtk_entry_of(widget), made);
        hero_ui_gtk.editable_set_position(hero_ui_gtk_entry_of(widget), -1);
        break;
    case HERO_UI_TEXT_AREA:
        hero_ui_gtk_area_text(widget, made);
        break;
    case HERO_UI_PAGE: {
        hero_ui_native *tabs = hero_ui_find(widget->parent);

        if (tabs != NULL) {
            hero_ui_gtk.notebook_set_tab_label_text(tabs->widget, widget->widget, made);
        }
        break;
    }
    case HERO_UI_GROUP:
        hero_ui_gtk.frame_set_label(widget->widget, made);
        break;
    default:
        hero_layer_free(widget->label);
        widget->label = made;
        made = NULL;
        break;
    }
    hero_ui_mute(-1);
    hero_layer_free(made);
    if (widget->kind == HERO_UI_MENU) {
        hero_ui_native *owner = hero_ui_find(widget->parent);

        return owner->kind == HERO_UI_WINDOW ? hero_ui_gtk_fill_bar(owner) : hero_ui_gtk_fill_menu(owner);
    }
    if (widget->kind == HERO_UI_MENU_ITEM) {
        return hero_ui_gtk_fill_menu(hero_ui_find(widget->parent));
    }
    if (widget->kind == HERO_UI_TRAY) {
        hero_ui_gtk_tray_words(widget);
    }
    return HERO_UI_OK;
}

/* Places radio group `group`'s items inside its own fixed, at their places
 * less the group's. */
static void hero_ui_gtk_put_radios(hero_ui_native *group) {
    for (int64_t i = 0; i < group->radio_count; i += 1) {
        const int64_t *place = &group->radio_places[i * 4];

        if (place[2] < 0) {
            hero_ui_gtk.widget_set_visible(group->radios[i], 0);
            continue;
        }
        hero_ui_gtk.fixed_move(group->widget, group->radios[i], (double)(place[0] - group->x), (double)(place[1] - group->y));
        hero_ui_gtk.widget_set_size_request(group->radios[i], hero_ui_gtk_int(place[2]), hero_ui_gtk_int(place[3]));
        hero_ui_gtk.widget_set_visible(group->radios[i], 1);
    }
}

int64_t hero_ui_arm_set_items(int64_t id, const uint8_t *items, int64_t count) {
    hero_ui_native *widget = hero_ui_find(id);
    int64_t texts = hero_ui_texts_in(items, count);

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (widget->kind == HERO_UI_TABLE) {
        return hero_ui_gtk_table_rows(widget, items, count);
    }
    if (widget->kind == HERO_UI_EDITABLE_COMBO) {
        int64_t answer;

        hero_ui_mute(1);
        answer = hero_ui_gtk_combo_items(widget, items, count, texts);
        hero_ui_mute(-1);
        return answer;
    }
    if (widget->kind != HERO_UI_LIST && widget->kind != HERO_UI_LIST_MULTIPLE && widget->kind != HERO_UI_COMBO && widget->kind != HERO_UI_RADIO_GROUP) {
        return HERO_UI_INVALID;
    }
    hero_ui_mute(1);
    if (widget->kind == HERO_UI_RADIO_GROUP) {
        void **radios = texts > 0 ? hero_layer_alloc_zero((size_t)texts, sizeof *radios) : NULL;
        int64_t *places = texts > 0 ? hero_layer_alloc_zero((size_t)texts * 4, sizeof *places) : NULL;

        if (texts > 0 && (radios == NULL || places == NULL)) {
            hero_layer_free(radios);
            hero_layer_free(places);
            hero_ui_mute(-1);
            return HERO_UI_LIMIT;
        }
        for (int64_t i = 0; i < widget->radio_count; i += 1) {
            hero_ui_gtk.fixed_remove(widget->widget, widget->radios[i]);
        }
        hero_layer_free(widget->radios);
        hero_layer_free(widget->radio_places);
        widget->radios = radios;
        widget->radio_places = places;
        widget->radio_count = 0;
        for (int64_t i = 0; i < texts; i += 1) {
            int64_t length = 0;
            const uint8_t *text = hero_ui_text_at(items, count, i, &length);
            char *label = hero_ui_gtk_text(text, length, false);
            void *radio = label != NULL ? hero_ui_gtk.check_button_new_with_label(label) : NULL;

            hero_layer_free(label);
            if (radio == NULL) {
                hero_ui_mute(-1);
                return HERO_UI_LIMIT;
            }
            if (i > 0) {
                hero_ui_gtk.check_button_set_group(radio, radios[0]);
            }
            hero_ui_gtk.widget_set_sensitive(radio, widget->enabled ? 1 : 0);
            hero_ui_gtk.widget_set_visible(radio, 0);
            hero_ui_gtk.fixed_put(widget->widget, radio, 0, 0);
            hero_ui_gtk_connect(radio, "toggled", (hero_ui_gtk_callback)hero_ui_gtk_toggled, widget->id);
            radios[i] = radio;
            places[i * 4 + 2] = -1;
            widget->radio_count = i + 1;
        }
    } else if (widget->kind == HERO_UI_COMBO) {
        void *strings = hero_ui_gtk.string_list_new(NULL);

        if (strings == NULL) {
            hero_ui_mute(-1);
            return HERO_UI_LIMIT;
        }
        if (texts > 0) {
            hero_ui_gtk.string_list_append(strings, "");
        }
        for (int64_t i = 0; i < texts; i += 1) {
            int64_t length = 0;
            const uint8_t *text = hero_ui_text_at(items, count, i, &length);
            char *made = hero_ui_gtk_text(text, length, false);

            if (made == NULL) {
                hero_ui_gtk.object_unref(strings);
                hero_ui_mute(-1);
                return HERO_UI_LIMIT;
            }
            hero_ui_gtk.string_list_append(strings, made);
            hero_layer_free(made);
        }
        hero_ui_gtk.drop_down_set_model(widget->inner, strings);
        hero_ui_gtk.object_unref(strings);
        widget->strings = strings;
        widget->items = texts;
        widget->placeholder = texts > 0;
        hero_ui_gtk.drop_down_set_selected(widget->inner, texts > 0 ? 0 : HERO_GTK_INVALID_LIST_POSITION);
    } else {
        void *row;

        while ((row = hero_ui_gtk.list_box_get_row_at_index(widget->inner, 0)) != NULL) {
            hero_ui_gtk.list_box_remove(widget->inner, row);
        }
        widget->items = 0;
        for (int64_t i = 0; i < texts; i += 1) {
            int64_t length = 0;
            const uint8_t *text = hero_ui_text_at(items, count, i, &length);
            char *made = hero_ui_gtk_text(text, length, false);
            void *label = made != NULL ? hero_ui_gtk.label_new(made) : NULL;

            hero_layer_free(made);
            if (label == NULL) {
                hero_ui_mute(-1);
                return HERO_UI_LIMIT;
            }
            hero_ui_gtk.label_set_xalign(label, 0.0f);
            hero_ui_gtk.list_box_append(widget->inner, label);
            widget->items += 1;
        }
        hero_ui_gtk.list_box_unselect_all(widget->inner);
    }
    hero_ui_mute(-1);
    if (widget->kind == HERO_UI_RADIO_GROUP) {
        hero_ui_gtk_put_radios(widget);
    }
    return HERO_UI_OK;
}

/* Chooses item `item` of combo box `combo`, -1 for none, the empty row of no
 * choice put in or taken out as the choice needs. */
static void hero_ui_gtk_choose(hero_ui_native *combo, int64_t item) {
    if (item < 0 && combo->items > 0 && !combo->placeholder) {
        const char *const empty[] = {"", NULL};

        hero_ui_gtk.string_list_splice(combo->strings, 0, 0, empty);
        combo->placeholder = true;
    }
    if (item >= 0 && combo->placeholder) {
        combo->placeholder = false;
        hero_ui_gtk.string_list_remove(combo->strings, 0);
    }
    hero_ui_gtk.drop_down_set_selected(combo->inner, item < 0 ? (combo->placeholder ? 0 : HERO_GTK_INVALID_LIST_POSITION) : (unsigned)item);
}

/* Shows a slider's or a progress bar's range and value. */
static void hero_ui_gtk_show_range(hero_ui_native *widget) {
    if (widget->kind == HERO_UI_SLIDER) {
        hero_ui_gtk.range_set_range(widget->widget, hero_ui_gtk_double(widget, widget->least), hero_ui_gtk_double(widget, widget->most));
        hero_ui_gtk.range_set_value(widget->widget, hero_ui_gtk_double(widget, widget->value));
    } else if (widget->pulse == 0) {
        hero_ui_gtk.progress_bar_set_fraction(widget->widget, hero_ui_fraction(widget->value, widget->least, widget->most));
    }
}

int64_t hero_ui_arm_set_value(int64_t id, int64_t value) {
    hero_ui_native *widget = hero_ui_find(id);
    int64_t answer = HERO_UI_OK;

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    hero_ui_mute(1);
    switch (widget->kind) {
    case HERO_UI_CHECKBOX:
        if (value != 0 && value != 1) {
            answer = HERO_UI_INVALID;
            break;
        }
        hero_ui_gtk.check_button_set_active(widget->widget, value == 1 ? 1 : 0);
        break;
    case HERO_UI_SLIDER:
    case HERO_UI_PROGRESS:
        if (value < widget->least || value > widget->most) {
            answer = HERO_UI_INVALID;
            break;
        }
        widget->value = value;
        hero_ui_gtk_show_range(widget);
        break;
    case HERO_UI_SPIN:
        if (value < widget->least || value > widget->most) {
            answer = HERO_UI_INVALID;
            break;
        }
        widget->value = value;
        hero_ui_gtk.spin_button_set_value(widget->widget, (double)value);
        break;
    case HERO_UI_DATE_PICKER:
    case HERO_UI_TIME_PICKER:
    case HERO_UI_DATE_TIME_PICKER:
    case HERO_UI_CALENDAR:
        answer = hero_ui_gtk_picker_set(widget, value, false);
        break;
    case HERO_UI_COLOR_WELL:
        answer = hero_ui_gtk_color_set(widget, value, false);
        break;
    case HERO_UI_EDITABLE_COMBO:
        if (value < -1 || value >= widget->items) {
            answer = HERO_UI_INVALID;
        } else if (value >= 0) {
            hero_ui_gtk.editable_set_text(widget->inner, hero_ui_gtk.string_list_get_string(widget->strings, (unsigned)value));
            hero_ui_gtk.editable_set_position(widget->inner, -1);
        }
        break;
    case HERO_UI_COMBO:
        if (value < -1 || value >= widget->items) {
            answer = HERO_UI_INVALID;
            break;
        }
        hero_ui_gtk_choose(widget, value);
        break;
    case HERO_UI_RADIO_GROUP:
        if (value < -1 || value >= widget->radio_count) {
            answer = HERO_UI_INVALID;
            break;
        }
        for (int64_t i = 0; i < widget->radio_count; i += 1) {
            hero_ui_gtk.check_button_set_active(widget->radios[i], i == value ? 1 : 0);
        }
        break;
    case HERO_UI_MENU_ITEM:
        if (widget->check == HERO_UI_CHECK_NONE || (value != 0 && value != 1)) {
            answer = HERO_UI_INVALID;
            break;
        }
        if (widget->check == HERO_UI_CHECK_RADIO && value == 1) {
            hero_ui_gtk_check_radio(widget);
        } else {
            widget->checked = value == 1;
            hero_ui_gtk_show_check(widget);
        }
        break;
    case HERO_UI_SPLIT_ROW:
    case HERO_UI_SPLIT_COLUMN:
        if (value < 0) {
            answer = HERO_UI_INVALID;
            break;
        }
        widget->value = value;
        hero_ui_gtk.paned_set_position(widget->widget, hero_ui_gtk_int(value));
        break;
    default:
        answer = HERO_UI_INVALID;
        break;
    }
    hero_ui_mute(-1);
    return answer;
}

int64_t hero_ui_arm_set_range(int64_t id, int64_t least, int64_t most) {
    hero_ui_native *widget = hero_ui_find(id);

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (widget->kind == HERO_UI_SPLIT_ROW || widget->kind == HERO_UI_SPLIT_COLUMN) {
        /* Where the person may drag the divider: kept by `hero_ui_gtk_divided`. */
        widget->least = least;
        widget->most = most;
        return HERO_UI_OK;
    }
    if (hero_ui_gtk_is_picker(widget->kind)) {
        return hero_ui_gtk_picker_range(widget, least, most);
    }
    if (widget->kind == HERO_UI_COLOR_WELL) {
        return hero_ui_refused(HERO_UI_INVALID, "a colour well has no range: its value is a colour, four sRGB bytes");
    }
    if (widget->kind == HERO_UI_SPIN) {
        if (least < -HERO_UI_GTK_EXACT || most > HERO_UI_GTK_EXACT) {
            return hero_ui_refused(HERO_UI_LIMIT, "a spin holds its number as GTK's double, which keeps a whole number exactly within 2^53 of 0, and this range reaches past it");
        }
        widget->least = least;
        widget->most = most;
        widget->value = hero_ui_between(widget->value, least, most);
        hero_ui_mute(1);
        hero_ui_gtk.spin_button_set_range(widget->widget, (double)least, (double)most);
        hero_ui_gtk.spin_button_set_value(widget->widget, (double)widget->value);
        hero_ui_mute(-1);
        return HERO_UI_OK;
    }
    if (widget->kind != HERO_UI_SLIDER && widget->kind != HERO_UI_PROGRESS) {
        return HERO_UI_INVALID;
    }
    widget->least = least;
    widget->most = most;
    widget->value = hero_ui_between(widget->value, least, most);
    hero_ui_mute(1);
    hero_ui_gtk_show_range(widget);
    hero_ui_mute(-1);
    return HERO_UI_OK;
}

int64_t hero_ui_arm_set_selection(int64_t id, const int64_t *indices, int64_t count) {
    hero_ui_native *widget = hero_ui_find(id);

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (widget->kind == HERO_UI_TABS) {
        if (count != 1 || indices[0] >= hero_ui_gtk.notebook_get_n_pages(widget->widget)) {
            return HERO_UI_INVALID;
        }
        hero_ui_mute(1);
        hero_ui_gtk.notebook_set_current_page(widget->widget, (int)indices[0]);
        hero_ui_mute(-1);
        return HERO_UI_OK;
    }
    if (widget->kind == HERO_UI_TABLE) {
        for (int64_t i = 0; i < count; i += 1) {
            if (indices[i] >= widget->rows) {
                return HERO_UI_INVALID;
            }
        }
        hero_ui_mute(1);
        (void)hero_ui_gtk.selection_model_unselect_all(widget->selection);
        for (int64_t i = 0; i < count; i += 1) {
            (void)hero_ui_gtk.selection_model_select_item(widget->selection, (unsigned)indices[i], 0);
        }
        hero_ui_mute(-1);
        return HERO_UI_OK;
    }
    if (widget->kind == HERO_UI_TREE) {
        if (count > 1) {
            return HERO_UI_INVALID;
        }
        return hero_ui_gtk_tree_select(widget, count == 1 ? indices[0] : -1);
    }
    if ((widget->kind != HERO_UI_LIST && widget->kind != HERO_UI_LIST_MULTIPLE) || (count > 1 && widget->kind != HERO_UI_LIST_MULTIPLE)) {
        return HERO_UI_INVALID;
    }
    for (int64_t i = 0; i < count; i += 1) {
        if (indices[i] >= widget->items) {
            return HERO_UI_INVALID;
        }
    }
    hero_ui_mute(1);
    hero_ui_gtk.list_box_unselect_all(widget->inner);
    for (int64_t i = 0; i < count; i += 1) {
        hero_ui_gtk.list_box_select_row(widget->inner, hero_ui_gtk.list_box_get_row_at_index(widget->inner, (int)indices[i]));
    }
    hero_ui_mute(-1);
    return HERO_UI_OK;
}

/* Shows `widget` where it is placed and asked to be. */
static void hero_ui_gtk_show_placed(hero_ui_native *widget) {
    hero_ui_gtk.widget_set_visible(widget->widget, widget->placed && widget->visible ? 1 : 0);
}

int64_t hero_ui_arm_set_flag(int64_t id, int64_t which, int64_t on) {
    hero_ui_native *widget = hero_ui_find(id);

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (which == HERO_UI_FLAG_RESIZABLE) {
        if (widget->kind != HERO_UI_WINDOW) {
            return HERO_UI_INVALID;
        }
        hero_ui_gtk.window_set_resizable(widget->widget, on == 1 ? 1 : 0);
        return HERO_UI_OK;
    }
    if (which == HERO_UI_FLAG_VISIBLE) {
        widget->visible = on == 1;
        switch (widget->kind) {
        case HERO_UI_WINDOW:
            if (on == 1) {
                hero_ui_gtk.window_present(widget->widget);
            } else {
                hero_ui_gtk.widget_set_visible(widget->widget, 0);
            }
            return HERO_UI_OK;
        case HERO_UI_MENU: {
            hero_ui_native *owner = hero_ui_find(widget->parent);

            return owner->kind == HERO_UI_WINDOW ? hero_ui_gtk_fill_bar(owner) : hero_ui_gtk_fill_menu(owner);
        }
        case HERO_UI_MENU_ITEM:
        case HERO_UI_MENU_SEPARATOR:
        case HERO_UI_CONTEXT_MENU:
            return hero_ui_gtk_fill_menu(widget->kind == HERO_UI_CONTEXT_MENU ? widget : hero_ui_find(widget->parent));
        case HERO_UI_PAGE:
        case HERO_UI_PANE:
            /* The system sizes them, so they stand shown as the program asks. */
            hero_ui_gtk.widget_set_visible(widget->widget, on == 1 ? 1 : 0);
            return HERO_UI_OK;
        case HERO_UI_TRAY:
            return hero_ui_gtk_tray_shown(widget, on == 1);
        default:
            hero_ui_gtk_show_placed(widget);
            return HERO_UI_OK;
        }
    }
    if (which == HERO_UI_FLAG_ENABLED) {
        /* A window and a web view take no greying, as AppKit's take none. */
        if (widget->kind == HERO_UI_WINDOW || widget->kind == HERO_UI_WEBVIEW) {
            return HERO_UI_INVALID;
        }
        widget->enabled = on == 1;
        switch (widget->kind) {
        case HERO_UI_MENU:
        case HERO_UI_CONTEXT_MENU:
            return hero_ui_gtk_fill_menu(widget);
        case HERO_UI_MENU_ITEM:
        case HERO_UI_MENU_SEPARATOR:
            return hero_ui_gtk_fill_menu(hero_ui_find(widget->parent));
        case HERO_UI_TRAY:
            /* A greyed-out tray icon's menu chooses nothing. */
            return hero_ui_gtk_context_refill(widget);
        default:
            for (int64_t i = 0; i < widget->radio_count; i += 1) {
                hero_ui_gtk.widget_set_sensitive(widget->radios[i], on == 1 ? 1 : 0);
            }
            hero_ui_gtk.widget_set_sensitive(widget->widget, on == 1 ? 1 : 0);
            /* A greyed-out widget's context menu chooses nothing. */
            return hero_ui_gtk_context_refill(widget);
        }
    }
    return HERO_UI_INVALID;
}

/* The `at`th key `hero_ui.h` names by a word, its name and GDK's key value;
 * false past the last. Letters, digits and F1 to F12 are named by rule. */
static bool hero_ui_gtk_named_key(size_t at, const char **name, unsigned *keyval) {
    static const struct {
        const char *name;
        unsigned keyval;
    } named[] = {
        {"Enter", 0xFF0Du}, {"Escape", 0xFF1Bu}, {"Tab", 0xFF09u},  {"Space", 0x20u},   {"Delete", 0xFFFFu}, {"Backspace", 0xFF08u}, {"Up", 0xFF52u},
        {"Down", 0xFF54u},  {"Left", 0xFF51u},   {"Right", 0xFF53u}, {"Home", 0xFF50u}, {"End", 0xFF57u},    {"PageUp", 0xFF55u},    {"PageDown", 0xFF56u},
    };

    if (at >= sizeof named / sizeof named[0]) {
        return false;
    }
    *name = named[at].name;
    *keyval = named[at].keyval;
    return true;
}

/* The name `hero_ui.h` gives the key of GDK key value `keyval`, lower case
 * already, into `name` with its zero byte where it fits in `room`: its
 * length, 0 for a key it names none (`hero_ui_canvas_gtk_namer`). */
static size_t hero_ui_gtk_key_name(unsigned keyval, char *name, size_t room) {
    const char *word;
    unsigned each;
    int written;

    if ((keyval >= 'a' && keyval <= 'z') || (keyval >= '0' && keyval <= '9')) {
        written = snprintf(name, room, "%c", (char)keyval);
    } else if (keyval >= HERO_GDK_KEY_F1 && keyval < HERO_GDK_KEY_F1 + 12u) {
        written = snprintf(name, room, "F%u", keyval - HERO_GDK_KEY_F1 + 1u);
    } else {
        written = 0;
        for (size_t at = 0; hero_ui_gtk_named_key(at, &word, &each); at += 1) {
            if (each == keyval) {
                written = snprintf(name, room, "%s", word);
                break;
            }
        }
    }
    return written > 0 && (size_t)written < room ? (size_t)written : 0;
}

/* GDK's key value of the key `hero_ui.h` names; false for a name it does not
 * list. */
static bool hero_ui_gtk_key_of(const uint8_t *key, int64_t count, unsigned *keyval) {
    const char *word;
    unsigned each;

    if (count == 1 && ((key[0] >= 'a' && key[0] <= 'z') || (key[0] >= '0' && key[0] <= '9'))) {
        *keyval = key[0];
        return true;
    }
    if (count >= 2 && count <= 3 && key[0] == 'F') {
        unsigned n = 0;

        for (int64_t i = 1; i < count; i += 1) {
            if (key[i] < '0' || key[i] > '9') {
                return false;
            }
            n = n * 10u + (unsigned)(key[i] - '0');
        }
        if (n >= 1 && n <= 12 && !(count == 3 && key[1] == '0')) {
            *keyval = HERO_GDK_KEY_F1 + n - 1;
            return true;
        }
        return false;
    }
    for (size_t at = 0; hero_ui_gtk_named_key(at, &word, &each); at += 1) {
        if (strlen(word) == (size_t)count && memcmp(word, key, (size_t)count) == 0) {
            *keyval = each;
            return true;
        }
    }
    return false;
}

int64_t hero_ui_arm_set_shortcut(int64_t id, const uint8_t *key, int64_t count, int64_t modifiers) {
    hero_ui_native *item = hero_ui_find(id);
    hero_ui_native *window;
    unsigned keyval = 0;

    if (item == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (item->kind != HERO_UI_MENU_ITEM || (count > 0 && !hero_ui_gtk_key_of(key, count, &keyval))) {
        return HERO_UI_INVALID;
    }
    window = hero_ui_gtk_holder(item->window);
    if (window == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (item->shortcut != NULL) {
        hero_ui_gtk.shortcut_controller_remove_shortcut(window->shortcuts, item->shortcut);
        item->shortcut = NULL;
    }
    item->keyval = keyval;
    item->held = ((modifiers & HERO_UI_PRIMARY) != 0 ? HERO_GDK_CONTROL_MASK : 0u) | ((modifiers & HERO_UI_SHIFT) != 0 ? HERO_GDK_SHIFT_MASK : 0u) | ((modifiers & HERO_UI_ALT) != 0 ? HERO_GDK_ALT_MASK : 0u);
    /* A context menu's item shows its shortcut and takes no key, as the
     * systems' context menus do. */
    if (keyval != 0 && !hero_ui_gtk_in_context(item)) {
        char action[64];
        void *trigger = hero_ui_gtk.keyval_trigger_new(keyval, item->held);
        void *named;

        hero_ui_gtk_action_name(item->id, true, action, sizeof action);
        named = hero_ui_gtk.named_action_new(action);
        item->shortcut = trigger != NULL && named != NULL ? hero_ui_gtk.shortcut_new(trigger, named) : NULL;
        if (item->shortcut == NULL) {
            return HERO_UI_LIMIT;
        }
        if (item->check == HERO_UI_CHECK_RADIO) {
            hero_ui_gtk.shortcut_set_arguments(item->shortcut, hero_ui_gtk.variant_new_string(HERO_UI_GTK_RADIO_ON));
        }
        hero_ui_gtk.shortcut_controller_add_shortcut(window->shortcuts, item->shortcut);
    }
    return hero_ui_gtk_fill_menu(hero_ui_find(item->parent));
}

int64_t hero_ui_arm_set_image(int64_t id, const uint8_t *rgba, int64_t width, int64_t height) {
    hero_ui_native *picture = hero_ui_find(id);
    void *bytes;
    void *texture;

    if (picture == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (picture->kind == HERO_UI_TRAY) {
        return hero_ui_gtk_tray_image(picture, rgba, width, height);
    }
    if (picture->kind != HERO_UI_IMAGE) {
        return HERO_UI_INVALID;
    }
    if (width == 0 || height == 0) {
        hero_ui_gtk.picture_set_paintable(picture->widget, NULL);
        picture->image_width = 0;
        picture->image_height = 0;
        return HERO_UI_OK;
    }
    if (width > INT32_MAX / 4 || height > INT32_MAX / 4) {
        return HERO_UI_LIMIT;
    }
    bytes = hero_ui_gtk.bytes_new(rgba, (size_t)(width * height * 4));
    texture = bytes != NULL ? hero_ui_gtk.memory_texture_new((int)width, (int)height, HERO_GDK_MEMORY_R8G8B8A8, bytes, (size_t)width * 4) : NULL;
    if (bytes != NULL) {
        hero_ui_gtk.bytes_unref(bytes);
    }
    if (texture == NULL) {
        return HERO_UI_LIMIT;
    }
    hero_ui_gtk.picture_set_paintable(picture->widget, texture);
    hero_ui_gtk.object_unref(texture);
    picture->image_width = width;
    picture->image_height = height;
    return HERO_UI_OK;
}

int64_t hero_ui_arm_set_size(int64_t id, int64_t which, int64_t width, int64_t height) {
    hero_ui_native *window = hero_ui_find(id);

    if (window == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (window->kind == HERO_UI_SCROLL && which == HERO_UI_SIZE_CONTENT) {
        /* A scrolled box's content: its fixed's size, which the scrolled
         * window scrolls over. */
        hero_ui_gtk.widget_set_size_request(window->fixed, hero_ui_gtk_int(width), hero_ui_gtk_int(height));
        return HERO_UI_OK;
    }
    if (window->kind != HERO_UI_WINDOW) {
        return HERO_UI_INVALID;
    }
    if (which == HERO_UI_SIZE_LEAST) {
        window->least_width = width;
        window->least_height = height;
        hero_ui_gtk.widget_set_size_request(window->area, hero_ui_gtk_int(width), hero_ui_gtk_int(height));
        return HERO_UI_OK;
    }
    if (width == window->content_width && height == window->content_height && hero_ui_gtk.widget_get_width(window->area) == hero_ui_gtk_int(width) && hero_ui_gtk.widget_get_height(window->area) == hero_ui_gtk_int(height)) {
        return HERO_UI_OK;
    }
    window->content_width = width;
    window->content_height = height;
    hero_ui_gtk_size_content(window);
    return HERO_UI_OK;
}

int64_t hero_ui_arm_place(int64_t id, int64_t index, int64_t x, int64_t y, int64_t width, int64_t height) {
    hero_ui_native *widget = hero_ui_find(id);
    void *container;

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    container = hero_ui_gtk_container(widget);
    if (widget->widget == NULL || widget->kind == HERO_UI_WINDOW || widget->kind == HERO_UI_PAGE || widget->kind == HERO_UI_PANE || container == NULL) {
        return HERO_UI_INVALID;
    }
    if (index >= 0) {
        int64_t *place;

        if (widget->kind != HERO_UI_RADIO_GROUP || index >= widget->radio_count) {
            return HERO_UI_INVALID;
        }
        place = &widget->radio_places[index * 4];
        place[0] = x;
        place[1] = y;
        place[2] = width;
        place[3] = height;
        hero_ui_gtk_put_radios(widget);
        return HERO_UI_OK;
    }
    widget->x = x;
    widget->y = y;
    widget->width = width;
    widget->height = height;
    widget->placed = true;
    if (widget->kind == HERO_UI_IMAGE && widget->image_width > 0 && widget->image_width <= width && widget->image_height <= height) {
        /* A picture stands at its own size in the middle of its place, as
         * AppKit draws one. */
        x += (width - widget->image_width) / 2;
        y += (height - widget->image_height) / 2;
        width = widget->image_width;
        height = widget->image_height;
    }
    if (widget->kind == HERO_UI_SEPARATOR) {
        /* The line runs along its place's longer side. */
        hero_ui_gtk.orientable_set_orientation(widget->widget, width > height ? HERO_GTK_ORIENTATION_HORIZONTAL : HERO_GTK_ORIENTATION_VERTICAL);
    }
    hero_ui_gtk.fixed_move(container, widget->widget, (double)hero_ui_gtk_int(x), (double)hero_ui_gtk_int(y));
    hero_ui_gtk.widget_set_size_request(widget->widget, hero_ui_gtk_int(width), hero_ui_gtk_int(height));
    if (widget->kind == HERO_UI_TOOLBAR || widget->kind == HERO_UI_STATUS_BAR) {
        hero_ui_gtk_bar_rule(widget, width, height);
    }
    if (widget->kind == HERO_UI_RADIO_GROUP) {
        hero_ui_gtk_put_radios(widget);
    }
    hero_ui_gtk_show_placed(widget);
    return HERO_UI_OK;
}

/* The size GTK draws `widget` at as it stands with its text and items,
 * apart from the size it was placed at, and shown for the moment it is
 * measured: GTK 4 measures a widget it does not show as 0 by 0, and this arm
 * hides one until it is placed (measured under Xvfb, GTK 4.18.6). */
static hero_ui_gtk_size hero_ui_gtk_natural(void *widget) {
    int width = -1;
    int height = -1;
    int shown = hero_ui_gtk.widget_get_visible(widget);
    hero_ui_gtk_size least;
    hero_ui_gtk_size natural;

    hero_ui_gtk.widget_get_size_request(widget, &width, &height);
    hero_ui_gtk.widget_set_size_request(widget, -1, -1);
    if (!shown) {
        hero_ui_gtk.widget_set_visible(widget, 1);
    }
    hero_ui_gtk.widget_get_preferred_size(widget, &least, &natural);
    if (!shown) {
        hero_ui_gtk.widget_set_visible(widget, 0);
    }
    hero_ui_gtk.widget_set_size_request(widget, width, height);
    if (natural.width < least.width) {
        natural.width = least.width;
    }
    if (natural.height < least.height) {
        natural.height = least.height;
    }
    return natural;
}

int64_t hero_ui_arm_preferred(int64_t id, int64_t *width, int64_t *height) {
    hero_ui_native *widget = hero_ui_find(id);
    hero_ui_gtk_size size = {0, 0};

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    *width = 0;
    *height = 0;
    switch (widget->kind) {
    case HERO_UI_LABEL:
    case HERO_UI_BUTTON:
    case HERO_UI_CHECKBOX:
    case HERO_UI_COMBO:
        size = hero_ui_gtk_natural(widget->widget);
        break;
    case HERO_UI_SPIN:
    case HERO_UI_DATE_PICKER:
    case HERO_UI_TIME_PICKER:
    case HERO_UI_DATE_TIME_PICKER:
    case HERO_UI_CALENDAR:
    case HERO_UI_COLOR_WELL:
    case HERO_UI_FONT_BUTTON:
        size = hero_ui_gtk_natural(widget->widget);
        break;
    case HERO_UI_EDITABLE_COMBO:
        /* GTK's height, and at least the width of a text field. */
        size = hero_ui_gtk_natural(widget->widget);
        size.width = size.width > 160 ? size.width : 160;
        break;
    case HERO_UI_RADIO_GROUP:
        for (int64_t i = 0; i < widget->radio_count; i += 1) {
            hero_ui_gtk_size item = hero_ui_gtk_natural(widget->radios[i]);

            size.width = item.width > size.width ? item.width : size.width;
            size.height += item.height;
        }
        break;
    case HERO_UI_TEXT_FIELD:
    case HERO_UI_PROGRESS:
    case HERO_UI_SLIDER:
        /* The headless side's width, and GTK's height. */
        size = hero_ui_gtk_natural(widget->widget);
        size.width = 160;
        break;
    case HERO_UI_TEXT_AREA:
        size.width = 240;
        size.height = 96;
        break;
    case HERO_UI_LIST:
    case HERO_UI_LIST_MULTIPLE:
    case HERO_UI_TREE:
        size.width = 160;
        size.height = 96;
        break;
    case HERO_UI_TABLE:
        /* The headless side's: a hundred points a column, at least a text
         * field's width, and a row of headers above a text area's height. */
        size.width = 100 * widget->column_count > 160 ? 100 * (int)widget->column_count : 160;
        size.height = 96 + 24;
        break;
    case HERO_UI_SPLIT_ROW:
    case HERO_UI_SPLIT_COLUMN: {
        int thick = hero_ui_gtk_divider(widget);

        *width = thick;
        *height = thick;
        return HERO_UI_OK;
    }
    case HERO_UI_IMAGE:
        *width = widget->image_width;
        *height = widget->image_height;
        return HERO_UI_OK;
    case HERO_UI_SEPARATOR:
        /* One point thick across its box, whichever way it runs. */
        *width = 1;
        *height = 1;
        return HERO_UI_OK;
    case HERO_UI_TOOLBAR:
    case HERO_UI_STATUS_BAR:
        /* The room it takes of the content: no width of its own, the
         * window's across, and the height its items and its padding make. */
        *height = hero_ui_gtk_bar_height(widget);
        return HERO_UI_OK;
    case HERO_UI_WEBVIEW:
        /* The headless side's size of a web view, where nothing else decides
         * it (`ui/internal/sizes.hero`). */
        *width = 320;
        *height = 240;
        return HERO_UI_OK;
    default:
        return HERO_UI_OK;
    }
    *width = size.width;
    *height = size.height;
    return HERO_UI_OK;
}

int64_t hero_ui_arm_text(int64_t id, uint8_t *buffer, int64_t count, int64_t *length) {
    hero_ui_native *widget = hero_ui_find(id);

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (widget->kind == HERO_UI_TEXT_FIELD || widget->kind == HERO_UI_EDITABLE_COMBO) {
        const char *text = hero_ui_gtk.editable_get_text(hero_ui_gtk_entry_of(widget));
        size_t bytes = text != NULL ? strlen(text) : 0;

        *length = (int64_t)bytes;
        if (bytes > 0 && *length <= count) {
            memcpy(buffer, text, bytes);
        }
        return HERO_UI_OK;
    }
    if (widget->kind == HERO_UI_FONT_BUTTON) {
        size_t bytes = widget->label != NULL ? strlen(widget->label) : 0;

        *length = (int64_t)bytes;
        if (bytes > 0 && *length <= count) {
            memcpy(buffer, widget->label, bytes);
        }
        return HERO_UI_OK;
    }
    if (widget->kind == HERO_UI_GROUP) {
        const char *title = hero_ui_gtk.frame_get_label(widget->widget);
        size_t bytes = title != NULL ? strlen(title) : 0;

        *length = (int64_t)bytes;
        if (bytes > 0 && *length <= count) {
            memcpy(buffer, title, bytes);
        }
        return HERO_UI_OK;
    }
    if (widget->kind == HERO_UI_TEXT_AREA) {
        hero_ui_gtk_iter start;
        hero_ui_gtk_iter end;
        char *text;
        size_t bytes;

        hero_ui_gtk.text_buffer_get_start_iter(widget->buffer, &start);
        hero_ui_gtk.text_buffer_get_end_iter(widget->buffer, &end);
        text = hero_ui_gtk.text_buffer_get_text(widget->buffer, &start, &end, 1);
        if (text == NULL) {
            return HERO_UI_LIMIT;
        }
        bytes = strlen(text);
        *length = (int64_t)bytes;
        if (bytes > 0 && *length <= count) {
            memcpy(buffer, text, bytes);
        }
        hero_ui_gtk.g_free(text);
        return HERO_UI_OK;
    }
    return HERO_UI_INVALID;
}

/* The item radio group `group` has checked, -1 for none. */
static int64_t hero_ui_gtk_checked_radio(const hero_ui_native *group) {
    for (int64_t i = 0; i < group->radio_count; i += 1) {
        if (hero_ui_gtk.check_button_get_active(group->radios[i])) {
            return i;
        }
    }
    return -1;
}

int64_t hero_ui_arm_value(int64_t id, int64_t *value) {
    hero_ui_native *widget = hero_ui_find(id);

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    switch (widget->kind) {
    case HERO_UI_CHECKBOX:
        *value = hero_ui_gtk.check_button_get_active(widget->widget) ? 1 : 0;
        return HERO_UI_OK;
    case HERO_UI_SLIDER:
    case HERO_UI_PROGRESS:
    case HERO_UI_SPIN:
    case HERO_UI_DATE_PICKER:
    case HERO_UI_TIME_PICKER:
    case HERO_UI_DATE_TIME_PICKER:
    case HERO_UI_CALENDAR:
    case HERO_UI_COLOR_WELL:
        *value = widget->value;
        return HERO_UI_OK;
    case HERO_UI_COMBO:
        *value = hero_ui_gtk_combo_choice(widget);
        return HERO_UI_OK;
    case HERO_UI_RADIO_GROUP:
        *value = hero_ui_gtk_checked_radio(widget);
        return HERO_UI_OK;
    case HERO_UI_MENU_ITEM:
        if (widget->check == HERO_UI_CHECK_NONE) {
            return HERO_UI_INVALID;
        }
        *value = widget->checked ? 1 : 0;
        return HERO_UI_OK;
    case HERO_UI_SPLIT_ROW:
    case HERO_UI_SPLIT_COLUMN:
        *value = hero_ui_gtk.paned_get_position(widget->widget);
        return HERO_UI_OK;
    default:
        return HERO_UI_INVALID;
    }
}

int64_t hero_ui_arm_selection(int64_t id, int64_t *indices, int64_t count, int64_t *chosen) {
    hero_ui_native *widget = hero_ui_find(id);
    int64_t one;

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (widget->kind == HERO_UI_LIST || widget->kind == HERO_UI_LIST_MULTIPLE) {
        int64_t found = 0;

        for (int64_t i = 0; i < widget->items; i += 1) {
            void *row = hero_ui_gtk.list_box_get_row_at_index(widget->inner, (int)i);

            if (row != NULL && hero_ui_gtk.list_box_row_is_selected(row)) {
                if (found < count) {
                    indices[found] = i;
                }
                found += 1;
            }
        }
        *chosen = found;
        return HERO_UI_OK;
    }
    if (widget->kind == HERO_UI_TABLE) {
        int64_t found = 0;

        for (int64_t i = 0; i < widget->rows; i += 1) {
            if (hero_ui_gtk.selection_model_is_selected(widget->selection, (unsigned)i)) {
                if (found < count) {
                    indices[found] = i;
                }
                found += 1;
            }
        }
        *chosen = found;
        return HERO_UI_OK;
    }
    if (widget->kind == HERO_UI_COMBO) {
        one = hero_ui_gtk_combo_choice(widget);
    } else if (widget->kind == HERO_UI_EDITABLE_COMBO) {
        one = hero_ui_gtk_combo_text_choice(widget);
    } else if (widget->kind == HERO_UI_RADIO_GROUP) {
        one = hero_ui_gtk_checked_radio(widget);
    } else if (widget->kind == HERO_UI_TABS) {
        one = hero_ui_gtk.notebook_get_current_page(widget->widget);
    } else if (widget->kind == HERO_UI_TREE) {
        int64_t item = hero_ui_gtk_tree_chosen(widget);

        one = item > 0 ? item : -1;
    } else {
        return HERO_UI_INVALID;
    }
    *chosen = one >= 0 ? 1 : 0;
    if (one >= 0 && count >= 1) {
        indices[0] = one;
    }
    return HERO_UI_OK;
}

/* Wakes the loop `pump` blocks in: the deadline's timeout source. */
static int hero_ui_gtk_woke(void *data) {
    *(bool *)data = true;
    return 0;
}

/* The monotonic clock, in milliseconds. */
static int64_t hero_ui_gtk_now(void) {
    struct timespec now;

    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) {
        return 0;
    }
    return (int64_t)now.tv_sec * 1000 + (int64_t)now.tv_nsec / 1000000;
}

/* The set's or the mailbox's events the watched descriptors queued
 * (A SET AND A MAILBOX IN THE APP'S WAIT), which the common part queues
 * without counting them among the arm's own. The UI thread's, as
 * `hero_ui.c`'s `hero_ui_pushed` it is added to: the watches' sources stand
 * on the default main context, which only the arm's own functions iterate,
 * and `hero_ui.c` calls those on the UI thread alone. */
static _Thread_local uint64_t hero_ui_gtk_readied;

/* What `pump` compares to know that something was queued. */
static uint64_t hero_ui_gtk_queued(void) {
    return hero_ui_pushed_count() + hero_ui_gtk_readied;
}

int64_t hero_ui_arm_pump(int64_t ms) {
    uint64_t before = hero_ui_gtk_queued();
    int64_t deadline = hero_ui_gtk_now() + hero_ui_between(ms, 0, INT32_MAX);

    for (;;) {
        int64_t now;
        bool woke = false;
        unsigned timer;

        while (hero_ui_gtk_queued() == before && hero_ui_gtk.main_context_iteration(NULL, 0)) {
        }
        now = hero_ui_gtk_now();
        if (hero_ui_gtk_queued() != before || now >= deadline) {
            return HERO_UI_OK;
        }
        timer = hero_ui_gtk.timeout_add((unsigned)(deadline - now), hero_ui_gtk_woke, &woke);
        (void)hero_ui_gtk.main_context_iteration(NULL, 1);
        if (!woke) {
            (void)hero_ui_gtk.source_remove(timer);
        }
    }
}

int64_t hero_ui_arm_inject(int64_t kind, int64_t id, int64_t value, int64_t second, const uint8_t *text, int64_t count) {
    hero_ui_native *widget = hero_ui_find(id);
    int64_t answer = HERO_UI_OK;
    bool usable;

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    usable = widget->widget != NULL && hero_ui_gtk.widget_is_sensitive(widget->widget);
    hero_ui_gtk_injecting += 1;
    switch (kind) {
    case HERO_UI_EVENT_CLICK:
    case HERO_UI_EVENT_TOGGLE:
        if (widget->kind == HERO_UI_BUTTON) {
            if (usable) {
                hero_ui_gtk.signal_emit_by_name(widget->widget, "clicked");
            }
        } else if (widget->kind == HERO_UI_CHECKBOX) {
            if (usable) {
                hero_ui_gtk.check_button_set_active(widget->widget, hero_ui_gtk.check_button_get_active(widget->widget) ? 0 : 1);
            }
        } else {
            answer = HERO_UI_INVALID;
        }
        break;
    case HERO_UI_EVENT_TEXT:
        if (widget->kind == HERO_UI_TEXT_FIELD || widget->kind == HERO_UI_EDITABLE_COMBO) {
            char *typed = hero_ui_gtk_text(text, count, false);
            int position = 0;

            if (typed == NULL) {
                answer = HERO_UI_LIMIT;
            } else if (usable && hero_ui_gtk.editable_get_editable(hero_ui_gtk_entry_of(widget))) {
                hero_ui_gtk.editable_delete_text(hero_ui_gtk_entry_of(widget), 0, -1);
                hero_ui_gtk.editable_insert_text(hero_ui_gtk_entry_of(widget), typed, (int)count, &position);
            }
            hero_layer_free(typed);
        } else if (widget->kind == HERO_UI_FONT_BUTTON) {
            char *typed = hero_ui_gtk_text(text, count, false);

            /* Picked as the person does: the button's font changed, told
             * where it is not the one held. */
            if (typed == NULL) {
                answer = HERO_UI_LIMIT;
            } else if (usable) {
                answer = hero_ui_gtk_font_text(widget, typed, true);
            } else {
                hero_ui_gtk_font probe = {0, false, false, NULL};

                answer = hero_ui_gtk_font_check(widget->widget, typed, &probe);
                hero_layer_free(probe.family);
            }
            hero_layer_free(typed);
        } else if (widget->kind == HERO_UI_TEXT_AREA) {
            char *typed = hero_ui_gtk_text(text, count, false);

            if (typed == NULL) {
                answer = HERO_UI_LIMIT;
            } else if (usable && hero_ui_gtk.text_view_get_editable(widget->inner)) {
                hero_ui_gtk_iter start;
                hero_ui_gtk_iter end;

                hero_ui_gtk.text_buffer_begin_user_action(widget->buffer);
                hero_ui_gtk.text_buffer_get_start_iter(widget->buffer, &start);
                hero_ui_gtk.text_buffer_get_end_iter(widget->buffer, &end);
                (void)hero_ui_gtk.text_buffer_delete_interactive(widget->buffer, &start, &end, 1);
                (void)hero_ui_gtk.text_buffer_insert_interactive_at_cursor(widget->buffer, typed, (int)count, 1);
                hero_ui_gtk.text_buffer_end_user_action(widget->buffer);
            }
            hero_layer_free(typed);
        } else {
            answer = HERO_UI_INVALID;
        }
        break;
    case HERO_UI_EVENT_SELECT:
        if (widget->kind == HERO_UI_LIST || widget->kind == HERO_UI_LIST_MULTIPLE) {
            if (value >= widget->items) {
                answer = HERO_UI_INVALID;
            } else if (usable) {
                if (value < 0 || second != 1 || widget->kind == HERO_UI_LIST) {
                    hero_ui_gtk.list_box_unselect_all(widget->inner);
                }
                if (value >= 0) {
                    hero_ui_gtk.list_box_select_row(widget->inner, hero_ui_gtk.list_box_get_row_at_index(widget->inner, (int)value));
                }
            }
        } else if (widget->kind == HERO_UI_COMBO) {
            if (value < 0 || value >= widget->items) {
                answer = HERO_UI_INVALID;
            } else if (usable) {
                /* The empty row of no choice is taken out first, muted, as
                 * the person's choice would take it out after; a choice of
                 * what stands is told, as AppKit's is. */
                if (widget->placeholder) {
                    hero_ui_mute(1);
                    widget->placeholder = false;
                    hero_ui_gtk.string_list_remove(widget->strings, 0);
                    hero_ui_mute(-1);
                }
                if (hero_ui_gtk_combo_choice(widget) == value) {
                    hero_ui_tell(HERO_UI_EVENT_SELECT, widget->id, value, 0);
                } else {
                    hero_ui_gtk.drop_down_set_selected(widget->inner, (unsigned)value);
                }
            }
        } else if (widget->kind == HERO_UI_EDITABLE_COMBO) {
            if (value < 0 || value >= widget->items) {
                answer = HERO_UI_INVALID;
            } else if (usable) {
                hero_ui_gtk_combo_pick(widget, value);
            }
        } else if (widget->kind == HERO_UI_RADIO_GROUP) {
            if (value < 0 || value >= widget->radio_count) {
                answer = HERO_UI_INVALID;
            } else if (usable && hero_ui_gtk.widget_is_sensitive(widget->radios[value])) {
                if (hero_ui_gtk.check_button_get_active(widget->radios[value])) {
                    hero_ui_tell(HERO_UI_EVENT_SELECT, widget->id, value, 0);
                } else {
                    hero_ui_gtk.check_button_set_active(widget->radios[value], 1);
                }
            }
        } else {
            answer = hero_ui_gtk_act(kind, widget, value, second, usable);
        }
        break;
    case HERO_UI_EVENT_VALUE:
        if (widget->kind == HERO_UI_SPLIT_ROW || widget->kind == HERO_UI_SPLIT_COLUMN) {
            answer = hero_ui_gtk_act(kind, widget, value, second, usable);
        } else if (widget->kind == HERO_UI_COLOR_WELL) {
            /* Picked as the person does: the button's colour changed, and
             * told where it is not the one held. */
            answer = value < 0 || value > 0xFFFFFFFFLL ? hero_ui_gtk_color_set(widget, value, false) : HERO_UI_OK;
            if (answer == HERO_UI_OK && usable) {
                answer = hero_ui_gtk_color_set(widget, value, true);
            }
        } else if (hero_ui_gtk_is_picker(widget->kind)) {
            /* Picked as the person does: the moment shown and told, where it
             * is not the one held. */
            answer = hero_ui_gtk_picker_check(widget, value);
            if (answer == HERO_UI_OK && usable) {
                answer = hero_ui_gtk_picker_set(widget, value, true);
            }
        } else if (widget->kind == HERO_UI_SPIN) {
            if (value < widget->least || value > widget->most) {
                answer = HERO_UI_INVALID;
            } else if (usable) {
                /* Typed and committed as the person does: the field's text
                 * replaced, then the number asked of it. */
                char typed[32];

                (void)snprintf(typed, sizeof typed, "%lld", (long long)value);
                hero_ui_gtk.editable_set_text(widget->widget, typed);
                hero_ui_gtk.spin_button_update(widget->widget);
            }
        } else if (widget->kind != HERO_UI_SLIDER) {
            answer = HERO_UI_INVALID;
        } else if (usable) {
            int64_t held = hero_ui_between(value, widget->least, widget->most);

            if (held == widget->value) {
                hero_ui_tell(HERO_UI_EVENT_VALUE, widget->id, held, 0);
            } else {
                hero_ui_gtk.range_set_value(widget->widget, hero_ui_gtk_double(widget, held));
            }
        }
        break;
    case HERO_UI_EVENT_MENU:
        if (widget->kind != HERO_UI_MENU_ITEM) {
            answer = HERO_UI_INVALID;
        } else if (hero_ui_gtk_tray_of_node(widget) != NULL) {
            /* A tray icon's item is chosen as the desktop's tray chooses
             * it, by the menu's `Event` through the bus. */
            answer = hero_ui_gtk_tray_click(hero_ui_gtk_tray_of_node(widget), widget);
        } else if (hero_ui_gtk_usable(widget)) {
            /* A radio item's action takes its target, as its menu hands it. */
            hero_ui_gtk.action_activate(widget->action, widget->check == HERO_UI_CHECK_RADIO ? hero_ui_gtk.variant_new_string(HERO_UI_GTK_RADIO_ON) : NULL);
        }
        break;
    case HERO_UI_EVENT_MESSAGE:
        /* The page sends `text` by its own bridge, so the message comes as
         * the page's would. */
        answer = widget->kind == HERO_UI_WEBVIEW ? hero_ui_gtk_web(hero_ui_web_gtk_send(id, text, count)) : HERO_UI_INVALID;
        break;
    case HERO_UI_EVENT_CLOSE:
        if (widget->kind != HERO_UI_WINDOW) {
            answer = HERO_UI_INVALID;
        } else {
            if (!hero_ui_gtk.widget_get_realized(widget->widget)) {
                hero_ui_gtk.widget_realize(widget->widget);
            }
            hero_ui_gtk.window_close(widget->widget);
        }
        break;
    case HERO_UI_EVENT_RESIZE:
        if (widget->kind != HERO_UI_WINDOW) {
            answer = HERO_UI_INVALID;
        } else {
            int64_t content_width = widget->content_width;
            int64_t content_height = widget->content_height;

            widget->content_width = hero_ui_between(value, widget->least_width, INT64_C(1) << 24);
            widget->content_height = hero_ui_between(second, widget->least_height, INT64_C(1) << 24);
            hero_ui_gtk_size_content(widget);
            /* The content keeps its size until GTK gives it the new one,
             * which its `resize` then tells as the person's. */
            widget->resize_injected = true;
            widget->content_width = content_width;
            widget->content_height = content_height;
        }
        break;
    default:
        answer = hero_ui_gtk_act(kind, widget, value, second, usable);
        break;
    }
    hero_ui_gtk_injecting -= 1;
    return answer;
}

/* Keeps the path of GIO file `file`, followed by one zero byte, at the end
 * of `paths`; a file with no local path, or one that is no UTF-8, is passed
 * over, since `hero_ui.h` answers UTF-8 paths. */
static bool hero_ui_gtk_keep_path(void *file, uint8_t **paths, int64_t *count, int64_t *room) {
    char *path = hero_ui_gtk.file_get_path(file);
    size_t bytes = path != NULL ? strlen(path) : 0;

    if (bytes == 0 || !hero_ui_is_utf8((const uint8_t *)path, bytes)) {
        hero_ui_gtk.g_free(path);
        return true;
    }
    if (*count + (int64_t)bytes + 1 > *room) {
        int64_t grown_room = (*room + (int64_t)bytes + 1) * 2;
        uint8_t *grown = hero_layer_grow(*paths, (size_t)grown_room);

        if (grown == NULL) {
            hero_ui_gtk.g_free(path);
            return false;
        }
        *paths = grown;
        *room = grown_room;
    }
    memcpy(*paths + *count, path, bytes);
    *count += (int64_t)bytes;
    (*paths)[*count] = 0;
    *count += 1;
    hero_ui_gtk.g_free(path);
    return true;
}

/* GTK's file filters of `filters`, each filter's name and then its
 * extensions joined by `;`; NULL where it names none. */
static void *hero_ui_gtk_filters(const uint8_t *filters, int64_t count, int64_t *made) {
    int64_t texts = hero_ui_texts_in(filters, count);
    void *store = texts >= 2 ? hero_ui_gtk.list_store_new(hero_ui_gtk.file_filter_get_type()) : NULL;

    *made = 0;
    for (int64_t f = 0; store != NULL && f + 1 < texts; f += 2) {
        int64_t name_length = 0;
        int64_t list_length = 0;
        const uint8_t *name = hero_ui_text_at(filters, count, f, &name_length);
        const uint8_t *list = hero_ui_text_at(filters, count, f + 1, &list_length);
        char *spelled_name = hero_ui_gtk_text(name, name_length, false);
        char *spelled_list = hero_ui_gtk_text(list, list_length, false);
        void *filter = hero_ui_gtk.file_filter_new();

        if (spelled_name == NULL || spelled_list == NULL || filter == NULL) {
            hero_layer_free(spelled_name);
            hero_layer_free(spelled_list);
            continue;
        }
        hero_ui_gtk.file_filter_set_name(filter, spelled_name);
        if (strspn(spelled_list, ";.") == strlen(spelled_list)) {
            /* A filter naming no extension takes every file, as Win32's
             * `*.*` does. */
            hero_ui_gtk.file_filter_add_pattern(filter, "*");
        }
        for (char *each = spelled_list, *end; *each != '\0' || each == spelled_list; each = end + 1) {
            char pattern[256];

            end = (strchr)(each, ';');
            if (end == NULL) {
                end = each + strlen(each);
            }
            if (*each == '.') {
                each += 1;
            }
            if (end > each && (size_t)(end - each) < sizeof pattern - 3) {
                char held = *end;

                *end = '\0';
                if (hero_ui_gtk.file_filter_add_suffix != NULL) {
                    hero_ui_gtk.file_filter_add_suffix(filter, each);
                } else {
                    (void)snprintf(pattern, sizeof pattern, "*.%s", each);
                    hero_ui_gtk.file_filter_add_pattern(filter, pattern);
                }
                *end = held;
            }
            if (*end == '\0') {
                break;
            }
        }
        hero_ui_gtk.list_store_append(store, filter);
        hero_ui_gtk.object_unref(filter);
        hero_layer_free(spelled_name);
        hero_layer_free(spelled_list);
        *made += 1;
    }
    return store;
}

int64_t hero_ui_arm_web_load(int64_t id, const uint8_t *url, int64_t count) {
    hero_ui_native *widget = hero_ui_find(id);

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    return widget->kind == HERO_UI_WEBVIEW ? hero_ui_gtk_web(hero_ui_web_gtk_load(id, url, count)) : HERO_UI_INVALID;
}

int64_t hero_ui_arm_web_post(int64_t id, const uint8_t *text, int64_t count) {
    hero_ui_native *widget = hero_ui_find(id);

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    return widget->kind == HERO_UI_WEBVIEW ? hero_ui_gtk_web(hero_ui_web_gtk_post(id, text, count)) : HERO_UI_INVALID;
}

/* ==========================================================================
 * WHAT `hero_ui.c` ADDED AFTER THE WEB VIEW: boxes the system draws, a row
 * opened, Return and Escape, the widget with the keys, menus inside menus,
 * check and radio items, context menus, a masked field, a moving bar, the
 * clipboard, a table, a tree, windows among the screens, a key pressed,
 * dialogs answered through the queue, the task bar, a notification, the
 * appearance and accessible names.
 *
 * WHAT GTK 4 OR ITS DISPLAY CANNOT DO is answered `HERO_UI_UNSUPPORTED` with
 * words naming what is missing, kept by `hero_ui_gtk_said_so` and handed to
 * the entry point by `hero_ui_arm_windows_words`, which empties them as it
 * reads them, so no call reads another's. On Wayland no program places, reads
 * or raises its own window or reads whether it is minimized (`xdg_toplevel`
 * has no such request, and of `set_minimized` it says "the client cannot
 * query or undo this"), and GTK 4 makes no key event. On X11 a position is
 * the X server's own, read and set through the window's XID; a window's
 * state and its stacking are a window manager's, so with none running (no
 * `_NET_SUPPORTING_WM_CHECK` on the root window) they are refused; a key is
 * pressed through the XTest extension, `libXtst.so.6`, opened beside GTK
 * where it is installed, GTK itself needing none. No system of GTK 4 puts a
 * translucent material behind a window.
 * ========================================================================== */

/* The words of this part's last refusal, which `hero_ui_arm_windows_words`
 * hands on once. */
static _Thread_local char hero_ui_gtk_said[HERO_UI_WORDS_MOST];
/* What the last read of the clipboard found, and whether it found any. */
static _Thread_local uint8_t *hero_ui_gtk_clip;
static _Thread_local int64_t hero_ui_gtk_clip_count;
static _Thread_local bool hero_ui_gtk_clip_kept;
/* The app's icon, a `GdkTexture`, NULL for the system's own. */
static _Thread_local void *hero_ui_gtk_icon;
/* Whether the X11 display's events are watched, and whether a check of the
 * windows' places is queued. */
static _Thread_local bool hero_ui_gtk_xevents;
static _Thread_local bool hero_ui_gtk_places_due;
/* Whether the app's windows are kept out of the task bar (`set_docked`). */
static _Thread_local bool hero_ui_gtk_undocked;

/* `kind`, its words `words` kept for the entry point. */
static int64_t hero_ui_gtk_said_so(int64_t kind, const char *words) {
    (void)hero_ui_copy_text(hero_ui_gtk_said, sizeof hero_ui_gtk_said, words);
    return kind;
}

int64_t hero_ui_arm_windows_words(char *words, int64_t count) {
    int64_t given;

    if (words == NULL || count <= 0 || hero_ui_gtk_said[0] == '\0') {
        return 0;
    }
    given = (int64_t)hero_ui_copy_text(words, (size_t)count, hero_ui_gtk_said);
    hero_ui_gtk_said[0] = '\0';
    return given;
}

/* Runs GLib's loop for up to `ms` milliseconds, or until `done` reads true
 * (NULL for the whole time); true where `done` came true. */
static bool hero_ui_gtk_spin(int64_t ms, bool (*done)(void *data), void *data) {
    int64_t deadline = hero_ui_gtk_now() + ms;

    for (;;) {
        int64_t now;
        bool woke = false;
        unsigned timer;

        while (hero_ui_gtk.main_context_iteration(NULL, 0)) {
            if (done != NULL && done(data)) {
                return true;
            }
        }
        if (done != NULL && done(data)) {
            return true;
        }
        now = hero_ui_gtk_now();
        if (now >= deadline) {
            return false;
        }
        /* Waking at least every 20 ms, since what `done` reads may change
         * with no event of GLib's (an X server's answer read by Xlib). */
        timer = hero_ui_gtk.timeout_add((unsigned)(deadline - now < 20 ? deadline - now : 20), hero_ui_gtk_woke, &woke);
        (void)hero_ui_gtk.main_context_iteration(NULL, 1);
        if (!woke) {
            (void)hero_ui_gtk.source_remove(timer);
        }
    }
}

/* -- BOXES THE SYSTEM DRAWS: PAGES, A SCROLLED BOX, TWO PANES ---------------
 *
 * Tabs are a `GtkNotebook`, a page a `GtkFixed` it holds, its tab a label; a
 * scrolled box a `GtkScrolledWindow` over a `GtkFixed` the program sizes; a
 * split a `GtkPaned`, a pane a `GtkFixed` it holds first or second. A page's,
 * a scrolled box's and a pane's widgets stand in its fixed as a window's
 * stand in its content (`hero_ui_gtk_container`). The person choosing a tab
 * is the notebook's `page` changing; the person dragging the divider is the
 * paned's `position` changing while its own size along its axis does not,
 * which a resize of its place changes; the divider is kept within the range
 * the program set by putting it back at the nearest end. */

/* The pane of split `split` hung first, `slot` 0, or second, else NULL;
 * `apart` is never answered. */
static hero_ui_native *hero_ui_gtk_pane(const hero_ui_native *split, int slot, const hero_ui_native *apart) {
    for (size_t at = 0; at < hero_ui_map_room(); at += 1) {
        hero_ui_native *each = hero_ui_at(at);

        if (each != NULL && each != apart && each->kind == HERO_UI_PANE && each->parent == split->id && each->pane_slot == slot) {
            return each;
        }
    }
    return NULL;
}

/* The person chose another tab of notebook `notebook`. */
static void hero_ui_gtk_page_shown(void *notebook, void *spec, void *data) {
    hero_ui_native *tabs = hero_ui_gtk_of(data, notebook);

    (void)spec;
    if (tabs != NULL && tabs->kind == HERO_UI_TABS) {
        hero_ui_tell(HERO_UI_EVENT_SELECT, tabs->id, hero_ui_gtk.notebook_get_current_page(notebook), 0);
    }
}

/* The divider of paned `paned` moved: by the person's drag, kept within the
 * program's range and told; by a resize of the split's own place, not told;
 * by the program, muted. */
static void hero_ui_gtk_divided(void *paned, void *spec, void *data) {
    hero_ui_native *split = hero_ui_gtk_of(data, paned);
    int extent;
    int64_t at;
    int64_t held;

    (void)spec;
    if (split == NULL || (split->kind != HERO_UI_SPLIT_ROW && split->kind != HERO_UI_SPLIT_COLUMN) || hero_ui_is_muted()) {
        return;
    }
    extent = split->kind == HERO_UI_SPLIT_ROW ? hero_ui_gtk.widget_get_width(paned) : hero_ui_gtk.widget_get_height(paned);
    at = hero_ui_gtk.paned_get_position(paned);
    if (extent != split->split_extent && hero_ui_gtk_injecting == 0) {
        split->split_extent = extent;
        split->value = at;
        return;
    }
    held = hero_ui_between(at, split->least, split->most);
    if (held != at) {
        hero_ui_mute(1);
        hero_ui_gtk.paned_set_position(paned, hero_ui_gtk_int(held));
        hero_ui_mute(-1);
    }
    if (held != split->value || hero_ui_gtk_injecting > 0) {
        split->value = held;
        hero_ui_tell(HERO_UI_EVENT_VALUE, split->id, held, 0);
    }
}

/* A group box: a `GtkFrame` holding a `GtkFixed` the widgets stand in. The
 * frame always holds its title row, empty where the program gave no title,
 * so the insets measured here (the frame's natural size around a content
 * of 400 by 300 points, the room beside and below it the border and the
 * room above it the title and the border, as tabs are measured) hold
 * whatever the title becomes. */
static bool hero_ui_gtk_make_group(hero_ui_native *made) {
    hero_ui_gtk_size whole;
    int64_t wide;
    int64_t high;

    made->widget = hero_ui_gtk.frame_new("");
    made->fixed = hero_ui_gtk.fixed_new();
    if (made->widget == NULL || made->fixed == NULL) {
        return false;
    }
    hero_ui_gtk.widget_set_overflow(made->fixed, HERO_GTK_OVERFLOW_HIDDEN);
    hero_ui_gtk.widget_set_size_request(made->fixed, 400, 300);
    hero_ui_gtk.frame_set_child(made->widget, made->fixed);
    whole = hero_ui_gtk_natural(made->widget);
    hero_ui_gtk.widget_set_size_request(made->fixed, -1, -1);
    wide = whole.width > 400 ? whole.width - 400 : 0;
    high = whole.height > 300 ? whole.height - 300 : 0;
    made->insets[0] = wide / 2;
    made->insets[2] = wide - wide / 2;
    made->insets[3] = made->insets[0] < high ? made->insets[0] : 0;
    made->insets[1] = high - made->insets[3];
    return true;
}

/* The room a bar leaves inside it on every side, in points: the face's
 * `BAR_PADDING`, which places each item from the bar's corner. */
#define HERO_UI_GTK_BAR_PADDING 4

/* A toolbar or a status bar: a `GtkFixed` the items stand in, a hairline
 * across its inner edge (the foot of a toolbar, the head of a status bar)
 * drawn by a separator the arm keeps in it. GTK 4 removed `GtkToolbar` and
 * `GtkStatusbar` holds texts only, and a CSS class of the theme's would add a
 * padding the face's places do not count, so the bar carries none. */
static bool hero_ui_gtk_make_bar(hero_ui_native *made) {
    made->widget = hero_ui_gtk.fixed_new();
    made->fixed = made->widget;
    if (made->widget == NULL) {
        return false;
    }
    made->inner = hero_ui_gtk.separator_new(HERO_GTK_ORIENTATION_HORIZONTAL);
    if (made->inner == NULL) {
        return false;
    }
    hero_ui_gtk.widget_set_overflow(made->fixed, HERO_GTK_OVERFLOW_HIDDEN);
    hero_ui_gtk.fixed_put(made->fixed, made->inner, 0, 0);
    return true;
}

/* The height bar `bar` is drawn at: its tallest item, or what one of its
 * own kind's first item would be (a button in a toolbar, a label in a status
 * bar) where it is taller, and the padding above and below. */
static int64_t hero_ui_gtk_bar_height(const hero_ui_native *bar) {
    void *probe = bar->kind == HERO_UI_TOOLBAR ? hero_ui_gtk.button_new_with_label("Ag") : hero_ui_gtk.label_new("Ag");
    int64_t tall = 0;

    if (probe != NULL) {
        /* Unparented, so floating: sunk, measured and let go. */
        (void)hero_ui_gtk.object_ref_sink(probe);
        tall = hero_ui_gtk_natural(probe).height;
        hero_ui_gtk.object_unref(probe);
    }
    for (size_t at = 0; at < hero_ui_map_room(); at += 1) {
        const hero_ui_native *each = hero_ui_at(at);
        int64_t wide = 0;
        int64_t high = 0;

        if (each != NULL && each->parent == bar->id && hero_ui_arm_preferred(each->id, &wide, &high) == HERO_UI_OK && high > tall) {
            tall = high;
        }
    }
    return tall + 2 * HERO_UI_GTK_BAR_PADDING;
}

/* Lays the hairline of bar `bar` across the place it was given. */
static void hero_ui_gtk_bar_rule(const hero_ui_native *bar, int64_t width, int64_t height) {
    hero_ui_gtk.fixed_move(bar->fixed, bar->inner, 0, bar->kind == HERO_UI_TOOLBAR && height > 0 ? (double)(hero_ui_gtk_int(height) - 1) : 0);
    hero_ui_gtk.widget_set_size_request(bar->inner, hero_ui_gtk_int(width), 1);
}

static bool hero_ui_gtk_make_box(hero_ui_native *made, hero_ui_native *owner) {
    (void)owner;
    switch (made->kind) {
    case HERO_UI_TABS:
        made->widget = hero_ui_gtk.notebook_new();
        if (made->widget == NULL) {
            return false;
        }
        hero_ui_gtk.notebook_set_scrollable(made->widget, 1);
        hero_ui_gtk_connect(made->widget, "notify::page", (hero_ui_gtk_callback)hero_ui_gtk_page_shown, made->id);
        return true;
    case HERO_UI_PAGE:
    case HERO_UI_PANE:
        made->widget = hero_ui_gtk.fixed_new();
        made->fixed = made->widget;
        if (made->widget != NULL) {
            /* What stands past a page's or a pane's edge is cut there, as a
             * window's content is. */
            hero_ui_gtk.widget_set_overflow(made->widget, HERO_GTK_OVERFLOW_HIDDEN);
        }
        return made->widget != NULL;
    case HERO_UI_SCROLL:
        made->widget = hero_ui_gtk.scrolled_window_new();
        made->fixed = hero_ui_gtk.fixed_new();
        if (made->widget == NULL || made->fixed == NULL) {
            return false;
        }
        hero_ui_gtk.scrolled_window_set_policy(made->widget, HERO_GTK_POLICY_NEVER, HERO_GTK_POLICY_AUTOMATIC);
        hero_ui_gtk.scrolled_window_set_child(made->widget, made->fixed);
        return true;
    case HERO_UI_GROUP:
        return hero_ui_gtk_make_group(made);
    default:
        made->widget = hero_ui_gtk.paned_new(made->kind == HERO_UI_SPLIT_ROW ? HERO_GTK_ORIENTATION_HORIZONTAL : HERO_GTK_ORIENTATION_VERTICAL);
        if (made->widget == NULL) {
            return false;
        }
        /* The program's range bounds the divider, never GTK's least sizes;
         * the first pane keeps its size as the split's place grows. */
        hero_ui_gtk.paned_set_shrink_start_child(made->widget, 1);
        hero_ui_gtk.paned_set_shrink_end_child(made->widget, 1);
        hero_ui_gtk.paned_set_resize_start_child(made->widget, 0);
        hero_ui_gtk.paned_set_resize_end_child(made->widget, 1);
        made->least = 0;
        made->most = INT32_MAX;
        made->value = 0;
        hero_ui_gtk_connect(made->widget, "notify::position", (hero_ui_gtk_callback)hero_ui_gtk_divided, made->id);
        return true;
    }
}

static int64_t hero_ui_gtk_hang(hero_ui_native *made, hero_ui_native *owner) {
    if (made->kind == HERO_UI_PAGE) {
        int at;

        hero_ui_mute(1);
        at = hero_ui_gtk.notebook_append_page(owner->widget, made->widget, NULL);
        hero_ui_mute(-1);
        if (at < 0) {
            hero_ui_gtk_drop(made);
            return hero_ui_refused(HERO_UI_OTHER, "GTK's notebook took no page");
        }
        return HERO_UI_OK;
    }
    made->pane_slot = hero_ui_gtk_pane(owner, 0, made) != NULL ? 1 : 0;
    hero_ui_mute(1);
    if (made->pane_slot == 0) {
        hero_ui_gtk.paned_set_start_child(owner->widget, made->widget);
    } else {
        hero_ui_gtk.paned_set_end_child(owner->widget, made->widget);
    }
    hero_ui_mute(-1);
    owner->panes += 1;
    return HERO_UI_OK;
}

static void hero_ui_gtk_unhang(hero_ui_native *widget, hero_ui_native *owner) {
    if (owner == NULL) {
        return;
    }
    hero_ui_mute(1);
    if (widget->kind == HERO_UI_PAGE) {
        int at = hero_ui_gtk.notebook_page_num(owner->widget, widget->widget);

        if (at >= 0) {
            hero_ui_gtk.notebook_remove_page(owner->widget, at);
        }
    } else {
        if (widget->pane_slot == 0) {
            hero_ui_gtk.paned_set_start_child(owner->widget, NULL);
        } else {
            hero_ui_gtk.paned_set_end_child(owner->widget, NULL);
        }
        owner->panes -= 1;
    }
    hero_ui_mute(-1);
}

/* The thickness of split `split`'s divider: the paned's natural size along
 * its axis less its two panes', a pane it does not hold yet stood in for by
 * an empty fixed while it is measured. */
static int hero_ui_gtk_divider(hero_ui_native *split) {
    bool row = split->kind == HERO_UI_SPLIT_ROW;
    hero_ui_native *first = hero_ui_gtk_pane(split, 0, NULL);
    hero_ui_native *second = hero_ui_gtk_pane(split, 1, NULL);
    void *start = first != NULL ? first->widget : hero_ui_gtk.fixed_new();
    void *end = second != NULL ? second->widget : hero_ui_gtk.fixed_new();
    hero_ui_gtk_size whole;
    hero_ui_gtk_size one;
    hero_ui_gtk_size two;
    int thick;

    hero_ui_mute(1);
    if (first == NULL) {
        hero_ui_gtk.paned_set_start_child(split->widget, start);
    }
    if (second == NULL) {
        hero_ui_gtk.paned_set_end_child(split->widget, end);
    }
    whole = hero_ui_gtk_natural(split->widget);
    one = hero_ui_gtk_natural(start);
    two = hero_ui_gtk_natural(end);
    if (first == NULL) {
        hero_ui_gtk.paned_set_start_child(split->widget, NULL);
    }
    if (second == NULL) {
        hero_ui_gtk.paned_set_end_child(split->widget, NULL);
    }
    hero_ui_mute(-1);
    thick = row ? whole.width - one.width - two.width : whole.height - one.height - two.height;
    return thick > 0 ? thick : 1;
}

int64_t hero_ui_arm_insets(int64_t id, int64_t *left, int64_t *top, int64_t *right, int64_t *bottom) {
    hero_ui_native *widget = hero_ui_find(id);

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    *left = 0;
    *top = 0;
    *right = 0;
    *bottom = 0;
    if (widget->kind == HERO_UI_SCROLL) {
        int overlay = 1;
        void *settings = hero_ui_gtk.settings_get_default();

        if (settings != NULL) {
            hero_ui_gtk.object_get(settings, "gtk-overlay-scrolling", &overlay, NULL);
        }
        if (!overlay || !hero_ui_gtk.scrolled_window_get_overlay_scrolling(widget->widget)) {
            /* The scroll bar stands beside the content rather than over it. */
            *right = hero_ui_gtk_natural(hero_ui_gtk.scrolled_window_get_vscrollbar(widget->widget)).width;
        }
        return HERO_UI_OK;
    }
    if (widget->kind == HERO_UI_GROUP) {
        *left = widget->insets[0];
        *top = widget->insets[1];
        *right = widget->insets[2];
        *bottom = widget->insets[3];
        return HERO_UI_OK;
    }
    if (widget->kind == HERO_UI_TABS) {
        /* Measured around a page of 400 by 300 points put in for the
         * moment: the room left beside and below it is the border, the room
         * above it the tabs and the border. */
        void *probe = hero_ui_gtk.fixed_new();
        hero_ui_gtk_size whole;
        int at;
        int64_t wide;
        int64_t high;

        if (probe == NULL) {
            return HERO_UI_LIMIT;
        }
        hero_ui_gtk.widget_set_size_request(probe, 400, 300);
        hero_ui_mute(1);
        at = hero_ui_gtk.notebook_append_page(widget->widget, probe, NULL);
        whole = hero_ui_gtk_natural(widget->widget);
        if (at >= 0) {
            hero_ui_gtk.notebook_remove_page(widget->widget, at);
        }
        hero_ui_mute(-1);
        wide = whole.width > 400 ? whole.width - 400 : 0;
        high = whole.height > 300 ? whole.height - 300 : 0;
        *left = wide / 2;
        *right = wide - wide / 2;
        *bottom = *left < high ? *left : 0;
        *top = high - *bottom;
        return HERO_UI_OK;
    }
    return HERO_UI_INVALID;
}

/* -- A LIST'S ROW OPENED, RETURN AND ESCAPE, THE WIDGET WITH THE KEYS ---------
 *
 * A list opens a row on a double click and on Return, its `row-activated`
 * (single-click activation is off). A text field's `activate` is Return in
 * it: its window's button for Return is clicked where the person reaches it,
 * else the field is submitted; the button is also the window's default
 * widget, so Return anywhere else in the window clicks it, as GTK draws and
 * does for a dialog's. Escape is a shortcut of the window's, held by a
 * controller on its button in the window's global scope, activating it. */

static void hero_ui_gtk_row_opened(void *box, void *row, void *data) {
    hero_ui_native *list = hero_ui_gtk_of(data, box);

    if (list != NULL && (list->kind == HERO_UI_LIST || list->kind == HERO_UI_LIST_MULTIPLE)) {
        hero_ui_tell(HERO_UI_EVENT_ACTIVATE, list->id, hero_ui_gtk.list_box_row_get_index(row), 0);
    }
}

/* Button `id` where the person reaches it: shown and taking their acts. */
static hero_ui_native *hero_ui_gtk_reachable_button(int64_t id) {
    hero_ui_native *button = id != 0 ? hero_ui_find(id) : NULL;

    if (button == NULL || button->kind != HERO_UI_BUTTON || !hero_ui_gtk.widget_get_visible(button->widget) || !hero_ui_gtk.widget_is_sensitive(button->widget)) {
        return NULL;
    }
    return button;
}

static void hero_ui_gtk_returned(void *entry, void *data) {
    hero_ui_native *field = hero_ui_gtk_of(data, entry);
    hero_ui_native *window;
    hero_ui_native *button;

    if (field == NULL || field->kind != HERO_UI_TEXT_FIELD) {
        return;
    }
    window = hero_ui_gtk_window(field->window);
    button = window != NULL ? hero_ui_gtk_reachable_button(window->enter_button) : NULL;
    if (button != NULL) {
        (void)hero_ui_gtk.widget_activate(button->widget);
        return;
    }
    hero_ui_tell(HERO_UI_EVENT_SUBMIT, field->id, 0, 0);
}

static void hero_ui_gtk_forget_keys(hero_ui_native *button) {
    hero_ui_native *window = hero_ui_gtk_window(button->window);

    if (window != NULL && window->enter_button == button->id) {
        window->enter_button = 0;
        hero_ui_gtk.window_set_default_widget(window->widget, NULL);
    }
    if (window != NULL && window->escape_button == button->id) {
        window->escape_button = 0;
    }
    if (button->key_controller != NULL) {
        hero_ui_gtk.widget_remove_controller(button->widget, button->key_controller);
        button->key_controller = NULL;
    }
    button->button_key = HERO_UI_BUTTON_KEY_NONE;
}

int64_t hero_ui_arm_set_button_key(int64_t id, int64_t key) {
    hero_ui_native *button = hero_ui_find(id);
    hero_ui_native *window;

    if (button == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (button->kind != HERO_UI_BUTTON) {
        return HERO_UI_INVALID;
    }
    window = hero_ui_gtk_window(button->window);
    if (window == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    hero_ui_gtk_forget_keys(button);
    if (key == HERO_UI_BUTTON_KEY_ENTER) {
        hero_ui_native *before = hero_ui_find(window->enter_button);

        if (before != NULL) {
            hero_ui_gtk_forget_keys(before);
        }
        window->enter_button = id;
        hero_ui_gtk.window_set_default_widget(window->widget, button->widget);
    } else if (key == HERO_UI_BUTTON_KEY_ESCAPE) {
        hero_ui_native *before = hero_ui_find(window->escape_button);
        void *controller = hero_ui_gtk.shortcut_controller_new();
        void *trigger = hero_ui_gtk.keyval_trigger_new(HERO_GDK_KEY_ESCAPE, 0);
        void *shortcut;

        if (before != NULL) {
            hero_ui_gtk_forget_keys(before);
        }
        if (controller == NULL || trigger == NULL) {
            return HERO_UI_LIMIT;
        }
        shortcut = hero_ui_gtk.shortcut_new(trigger, hero_ui_gtk.object_ref(hero_ui_gtk.activate_action_get()));
        if (shortcut == NULL) {
            return HERO_UI_LIMIT;
        }
        hero_ui_gtk.shortcut_controller_set_scope(controller, HERO_GTK_SHORTCUT_SCOPE_GLOBAL);
        hero_ui_gtk.shortcut_controller_add_shortcut(controller, shortcut);
        hero_ui_gtk.widget_add_controller(button->widget, controller);
        button->key_controller = controller;
        window->escape_button = id;
    }
    button->button_key = key;
    return HERO_UI_OK;
}

static bool hero_ui_gtk_takes_keys(int64_t kind) {
    return kind == HERO_UI_TEXT_FIELD || kind == HERO_UI_TEXT_AREA || kind == HERO_UI_LIST || kind == HERO_UI_LIST_MULTIPLE || kind == HERO_UI_EDITABLE_COMBO || kind == HERO_UI_SPIN || kind == HERO_UI_CANVAS;
}

/* The GTK widget given the keys for `widget`: the field, a spin button (its
 * field's text takes them), an editable combo box's entry, the text view, or
 * a list's first chosen row, else its first row, else the list box. */
static void *hero_ui_gtk_key_target(const hero_ui_native *widget) {
    if (widget->kind == HERO_UI_TEXT_FIELD || widget->kind == HERO_UI_SPIN || widget->kind == HERO_UI_CANVAS) {
        return widget->widget;
    }
    if (widget->kind == HERO_UI_TEXT_AREA || widget->kind == HERO_UI_EDITABLE_COMBO) {
        return widget->inner;
    }
    for (int64_t i = 0; i < widget->items; i += 1) {
        void *row = hero_ui_gtk.list_box_get_row_at_index(widget->inner, (int)i);

        if (row != NULL && hero_ui_gtk.list_box_row_is_selected(row)) {
            return row;
        }
    }
    {
        void *first = hero_ui_gtk.list_box_get_row_at_index(widget->inner, 0);

        return first != NULL ? first : widget->inner;
    }
}

int64_t hero_ui_arm_set_focus(int64_t id) {
    hero_ui_native *widget = hero_ui_find(id);

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (!hero_ui_gtk_takes_keys(widget->kind) || !widget->visible || !hero_ui_gtk.widget_get_visible(widget->widget) || !hero_ui_gtk.widget_is_sensitive(widget->widget)) {
        return HERO_UI_INVALID;
    }
    return hero_ui_gtk.widget_grab_focus(hero_ui_gtk_key_target(widget)) ? HERO_UI_OK : HERO_UI_INVALID;
}

/* The widget of window `window` that takes the keys and holds GTK widget
 * `gtk`, or NULL. */
static hero_ui_native *hero_ui_gtk_keyed(const hero_ui_native *window, const void *gtk) {
    for (size_t at = 0; at < hero_ui_map_room(); at += 1) {
        hero_ui_native *each = hero_ui_at(at);

        if (each != NULL && each->window == window->id && hero_ui_gtk_takes_keys(each->kind) && (each->widget == gtk || each->inner == gtk)) {
            return each;
        }
    }
    return NULL;
}

/* The widget of window `window` with the keys, or NULL where none of its
 * widgets that take them has them. */
static hero_ui_native *hero_ui_gtk_focused(const hero_ui_native *window) {
    for (void *at = hero_ui_gtk.root_get_focus(window->widget); at != NULL && at != window->widget; at = hero_ui_gtk.widget_get_parent(at)) {
        hero_ui_native *found = hero_ui_gtk_keyed(window, at);

        if (found != NULL) {
            return found;
        }
    }
    return NULL;
}

int64_t hero_ui_arm_focus(int64_t id, int64_t *focus) {
    hero_ui_native *window = hero_ui_find(id);
    hero_ui_native *found;

    if (window == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (window->kind != HERO_UI_WINDOW) {
        return HERO_UI_INVALID;
    }
    found = hero_ui_gtk_focused(window);
    *focus = found != NULL ? found->id : id;
    return HERO_UI_OK;
}

/* Gives the first widget of window `window` that takes the keys, in reading
 * order, the keys, where none of them has them: what a window shown the
 * first time does on every system (GTK's own first focus may be a button). */
static void hero_ui_gtk_first_focus(hero_ui_native *window) {
    hero_ui_native *best = NULL;
    double best_x = 0;
    double best_y = 0;

    if (hero_ui_gtk_focused(window) != NULL) {
        return;
    }
    for (size_t at = 0; at < hero_ui_map_room(); at += 1) {
        hero_ui_native *each = hero_ui_at(at);
        float origin[2] = {0.0f, 0.0f};
        float found[2] = {0.0f, 0.0f};

        if (each == NULL || each->window != window->id || !hero_ui_gtk_takes_keys(each->kind) || !hero_ui_gtk.widget_get_visible(each->widget) || !hero_ui_gtk.widget_is_sensitive(each->widget)) {
            continue;
        }
        if (!hero_ui_gtk.widget_compute_point(each->widget, window->widget, origin, found)) {
            found[0] = (float)each->x;
            found[1] = (float)each->y;
        }
        if (best == NULL || found[1] < best_y || (found[1] == best_y && found[0] < best_x)) {
            best = each;
            best_x = found[0];
            best_y = found[1];
        }
    }
    if (best != NULL) {
        (void)hero_ui_gtk.widget_grab_focus(hero_ui_gtk_key_target(best));
    }
}

/* -- MENUS INSIDE MENUS, CHECK AND RADIO ITEMS, ROLES, CONTEXT MENUS ---------
 *
 * A menu inside a menu is a submenu of the GMenu it stands in. A check item's
 * action has a boolean state, which GTK draws as a check; a radio item's
 * action a string state and the item a target, `on`, which GTK draws as a
 * radio checked where the two match; the arm turns them itself before it
 * tells the choice (`hero_ui_gtk_chosen`). GTK 4 holds no application menu,
 * so a role leaves an item where the program put it. A context menu is a
 * `GtkPopoverMenu` over the widget's GMenu, opened by a secondary click or
 * by Shift+F10 and the Menu key on its widget; a text field's and a text
 * area's are their own context menu's extra items, beside Cut, Copy and
 * Paste, as GTK gives a text widget's. */

int64_t hero_ui_arm_set_role(int64_t id, int64_t role) {
    hero_ui_native *item = hero_ui_find(id);

    if (item == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (item->kind != HERO_UI_MENU_ITEM) {
        return HERO_UI_INVALID;
    }
    item->role = role;
    return HERO_UI_OK;
}

int64_t hero_ui_arm_set_check(int64_t id, int64_t mode) {
    hero_ui_native *item = hero_ui_find(id);
    hero_ui_native *window;
    char name[64];
    void *action;

    if (item == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (item->kind != HERO_UI_MENU_ITEM) {
        return HERO_UI_INVALID;
    }
    window = hero_ui_gtk_holder(item->window);
    if (window == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    hero_ui_gtk_action_name(id, false, name, sizeof name);
    if (mode == HERO_UI_CHECK_BOX) {
        action = hero_ui_gtk.simple_action_new_stateful(name, NULL, hero_ui_gtk.variant_new_boolean(0));
    } else if (mode == HERO_UI_CHECK_RADIO) {
        void *type = hero_ui_gtk.variant_type_new("s");

        action = type != NULL ? hero_ui_gtk.simple_action_new_stateful(name, type, hero_ui_gtk.variant_new_string(HERO_UI_GTK_RADIO_OFF)) : NULL;
        if (type != NULL) {
            hero_ui_gtk.variant_type_free(type);
        }
    } else {
        action = hero_ui_gtk.simple_action_new(name, NULL);
    }
    if (action == NULL) {
        return HERO_UI_LIMIT;
    }
    hero_ui_gtk.action_map_remove_action(window->actions, name);
    hero_ui_gtk.object_unref(item->action);
    item->action = action;
    item->check = mode;
    item->checked = false;
    hero_ui_gtk_connect(action, "activate", (hero_ui_gtk_callback)hero_ui_gtk_chosen, id);
    hero_ui_gtk.action_map_add_action(window->actions, action);
    if (item->shortcut != NULL) {
        hero_ui_gtk.shortcut_set_arguments(item->shortcut, mode == HERO_UI_CHECK_RADIO ? hero_ui_gtk.variant_new_string(HERO_UI_GTK_RADIO_ON) : NULL);
    }
    return hero_ui_gtk_fill_menu(hero_ui_find(item->parent));
}

/* The person's secondary click on context menu `data`'s widget. */
static void hero_ui_gtk_context_pressed(void *gesture, int presses, double x, double y, void *data) {
    hero_ui_native *menu = hero_ui_gtk_of(data, gesture);
    hero_ui_native *owner = menu != NULL ? hero_ui_find(menu->parent) : NULL;
    int point[4];

    (void)presses;
    if (menu == NULL || owner == NULL || !owner->enabled || !menu->visible) {
        return;
    }
    (void)hero_ui_gtk.gesture_set_state(gesture, HERO_GTK_EVENT_SEQUENCE_CLAIMED);
    point[0] = (int)x;
    point[1] = (int)y;
    point[2] = 1;
    point[3] = 1;
    hero_ui_gtk.popover_set_pointing_to(menu->popover, point);
    hero_ui_gtk.popover_popup(menu->popover);
}

/* Shift+F10 or the Menu key on context menu `data`'s widget: the menu shown
 * at the widget's corner. */
static int hero_ui_gtk_context_keyed(void *widget, void *arguments, void *data) {
    hero_ui_native *menu = hero_ui_find((int64_t)(intptr_t)data);
    hero_ui_native *owner = menu != NULL && menu->kind == HERO_UI_CONTEXT_MENU ? hero_ui_find(menu->parent) : NULL;
    int point[4] = {0, 0, 1, 1};

    (void)widget;
    (void)arguments;
    if (owner == NULL || !owner->enabled || !menu->visible) {
        return 0;
    }
    hero_ui_gtk.popover_set_pointing_to(menu->popover, point);
    hero_ui_gtk.popover_popup(menu->popover);
    return 1;
}

/* Sets text field `field`'s, or text area `area`'s, extra menu `model`. */
static void hero_ui_gtk_extra_menu(hero_ui_native *owner, void *model) {
    if (owner->kind == HERO_UI_TEXT_AREA) {
        hero_ui_gtk.text_view_set_extra_menu(owner->inner, model);
    } else if (owner->masked) {
        hero_ui_gtk.password_entry_set_extra_menu(owner->widget, model);
    } else {
        hero_ui_gtk.entry_set_extra_menu(owner->widget, model);
    }
}

static int64_t hero_ui_gtk_attach_context(hero_ui_native *menu, hero_ui_native *owner) {
    static const struct {
        unsigned keyval;
        unsigned held;
    } opening[] = {{HERO_GDK_KEY_F10, HERO_GDK_SHIFT_MASK}, {HERO_GDK_KEY_MENU, 0u}};
    void *target;

    owner->context = menu->id;
    if (owner->kind == HERO_UI_TRAY) {
        /* The desktop's tray opens it, from the menu the icon serves. */
        return hero_ui_gtk_fill_menu(menu);
    }
    if (owner->kind == HERO_UI_TEXT_FIELD || owner->kind == HERO_UI_TEXT_AREA) {
        hero_ui_gtk_extra_menu(owner, menu->menu_model);
        return hero_ui_gtk_fill_menu(menu);
    }
    target = owner->kind == HERO_UI_WINDOW ? hero_ui_gtk.widget_get_parent(owner->area) : owner->widget;
    menu->inner = target;
    menu->popover = hero_ui_gtk.popover_menu_new_from_model(menu->menu_model);
    menu->gesture = hero_ui_gtk.gesture_click_new();
    menu->keys = hero_ui_gtk.shortcut_controller_new();
    if (target == NULL || menu->popover == NULL || menu->gesture == NULL || menu->keys == NULL) {
        return HERO_UI_LIMIT;
    }
    hero_ui_gtk.popover_set_has_arrow(menu->popover, 0);
    hero_ui_gtk.widget_set_halign(menu->popover, HERO_GTK_ALIGN_START);
    hero_ui_gtk.widget_set_parent(menu->popover, target);
    hero_ui_gtk.gesture_single_set_button(menu->gesture, HERO_GDK_BUTTON_SECONDARY);
    hero_ui_gtk_connect(menu->gesture, "pressed", (hero_ui_gtk_callback)hero_ui_gtk_context_pressed, menu->id);
    hero_ui_gtk.widget_add_controller(target, menu->gesture);
    for (size_t i = 0; i < sizeof opening / sizeof opening[0]; i += 1) {
        void *trigger = hero_ui_gtk.keyval_trigger_new(opening[i].keyval, opening[i].held);
        void *action = hero_ui_gtk.callback_action_new((hero_ui_gtk_callback)hero_ui_gtk_context_keyed, (void *)(intptr_t)menu->id, NULL);
        void *shortcut = trigger != NULL && action != NULL ? hero_ui_gtk.shortcut_new(trigger, action) : NULL;

        if (shortcut != NULL) {
            hero_ui_gtk.shortcut_controller_add_shortcut(menu->keys, shortcut);
        }
    }
    hero_ui_gtk.widget_add_controller(target, menu->keys);
    return hero_ui_gtk_fill_menu(menu);
}

static void hero_ui_gtk_detach_context(hero_ui_native *menu) {
    hero_ui_native *owner = hero_ui_find(menu->parent);

    if (owner != NULL && owner->context == menu->id) {
        owner->context = 0;
        if (owner->kind == HERO_UI_TEXT_FIELD || owner->kind == HERO_UI_TEXT_AREA) {
            hero_ui_gtk_extra_menu(owner, NULL);
        }
    }
    if (menu->popover != NULL) {
        hero_ui_gtk.widget_unparent(menu->popover);
        menu->popover = NULL;
    }
    if (menu->inner != NULL && menu->gesture != NULL) {
        hero_ui_gtk.widget_remove_controller(menu->inner, menu->gesture);
    }
    if (menu->inner != NULL && menu->keys != NULL) {
        hero_ui_gtk.widget_remove_controller(menu->inner, menu->keys);
    }
    menu->gesture = NULL;
    menu->keys = NULL;
}

static int64_t hero_ui_gtk_context_refill(hero_ui_native *owner) {
    hero_ui_native *menu = owner->context != 0 ? hero_ui_find(owner->context) : NULL;

    return menu != NULL ? hero_ui_gtk_fill_menu(menu) : HERO_UI_OK;
}

/* -- A MASKED FIELD, AND A PROGRESS BAR WITH NO VALUE ------------------------
 *
 * A masked field is a `GtkPasswordEntry` put in the text field's place, its
 * text, its place, its greying, its keys and its context menu carried over,
 * as macOS puts an `NSSecureTextField` there; GTK refuses to copy its text
 * and shows Caps Lock held. A moving bar is pulsed every 100 ms by a timeout
 * of its own, removed when it stops or goes. */

int64_t hero_ui_arm_set_masked(int64_t id, int64_t on) {
    hero_ui_native *field = hero_ui_find(id);
    hero_ui_native *window;
    void *container;
    void *old;
    void *fresh;
    const char *held;
    char *text;
    bool focused;

    if (field == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (field->kind != HERO_UI_TEXT_FIELD) {
        return HERO_UI_INVALID;
    }
    if (field->masked == (on == 1)) {
        return HERO_UI_OK;
    }
    window = hero_ui_gtk_window(field->window);
    container = hero_ui_gtk_container(field);
    old = field->widget;
    held = hero_ui_gtk.editable_get_text(old);
    text = hero_ui_gtk_text((const uint8_t *)(held != NULL ? held : ""), held != NULL ? (int64_t)strlen(held) : 0, false);
    fresh = on == 1 ? hero_ui_gtk.password_entry_new() : hero_ui_gtk.entry_new();
    if (text == NULL || fresh == NULL || container == NULL || window == NULL) {
        hero_layer_free(text);
        return HERO_UI_LIMIT;
    }
    focused = hero_ui_gtk_focused(window) == field;
    hero_ui_mute(1);
    hero_ui_gtk.editable_set_text(fresh, text);
    hero_ui_mute(-1);
    hero_layer_free(text);
    hero_ui_gtk.widget_set_sensitive(fresh, field->enabled ? 1 : 0);
    hero_ui_gtk.widget_set_visible(fresh, 0);
    hero_ui_gtk.fixed_put(container, fresh, (double)hero_ui_gtk_int(field->x), (double)hero_ui_gtk_int(field->y));
    if (field->placed) {
        hero_ui_gtk.widget_set_size_request(fresh, hero_ui_gtk_int(field->width), hero_ui_gtk_int(field->height));
    }
    hero_ui_gtk_connect(fresh, "changed", (hero_ui_gtk_callback)hero_ui_gtk_edited, id);
    hero_ui_gtk_connect(fresh, "activate", (hero_ui_gtk_callback)hero_ui_gtk_returned, id);
    field->widget = fresh;
    field->masked = on == 1;
    if (field->context != 0) {
        hero_ui_native *menu = hero_ui_find(field->context);

        if (menu != NULL) {
            hero_ui_gtk_extra_menu(field, menu->menu_model);
        }
    }
    hero_ui_gtk_show_placed(field);
    hero_ui_gtk.fixed_remove(container, old);
    if (focused) {
        (void)hero_ui_gtk.widget_grab_focus(fresh);
    }
    return HERO_UI_OK;
}

/* Pulses moving bar `data` once more. */
static int hero_ui_gtk_pulsed(void *data) {
    hero_ui_native *bar = hero_ui_find((int64_t)(intptr_t)data);

    if (bar == NULL || bar->kind != HERO_UI_PROGRESS || bar->pulse == 0) {
        return 0;
    }
    hero_ui_gtk.progress_bar_pulse(bar->widget);
    return 1;
}

int64_t hero_ui_arm_set_moving(int64_t id, int64_t on) {
    hero_ui_native *bar = hero_ui_find(id);

    if (bar == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (bar->kind != HERO_UI_PROGRESS) {
        return HERO_UI_INVALID;
    }
    if (on == 1 && bar->pulse == 0) {
        hero_ui_gtk.progress_bar_set_pulse_step(bar->widget, 0.1);
        hero_ui_gtk.progress_bar_pulse(bar->widget);
        bar->pulse = hero_ui_gtk.timeout_add(100, hero_ui_gtk_pulsed, (void *)(intptr_t)id);
    } else if (on == 0 && bar->pulse != 0) {
        (void)hero_ui_gtk.source_remove(bar->pulse);
        bar->pulse = 0;
        hero_ui_gtk_show_range(bar);
    }
    return HERO_UI_OK;
}

/* -- THE CLIPBOARD -----------------------------------------------------------
 *
 * The display's `GdkClipboard`. What a write puts is offered as its own kind
 * alone, so a read of another kind finds nothing, as `hero_ui.h` says: text
 * as `text/plain;charset=utf-8`, its bytes exact; paths as `text/uri-list`
 * and as GNOME's `x-special/gnome-copied-files`, which file managers paste,
 * and never as text, which a `GdkFileList` value would also have offered; an
 * image as a `GdkMemoryTexture` of straight RGBA. A read is asynchronous: the
 * arm runs GLib's loop until its callback, which keeps what it found, ran, or
 * cancels it after five seconds where the program holding the clipboard does
 * not answer. A read that finds no format of the kind asked is NOT_FOUND. */

/* What one read of the clipboard found. */
typedef struct hero_ui_gtk_read {
    bool done;
    int64_t kind;
    int64_t answer;
    uint8_t *bytes;
    int64_t count;
    int64_t room;
    int64_t width;
    int64_t height;
    char words[HERO_UI_WORDS_MOST];
} hero_ui_gtk_read;

/* GLib's `GSList`. */
typedef struct hero_ui_gtk_slist {
    void *data;
    struct hero_ui_gtk_slist *next;
} hero_ui_gtk_slist;

/* The display's clipboard, or NULL. */
static void *hero_ui_gtk_clipboard(void) {
    void *display = hero_ui_gtk.display_get_default();

    return display != NULL ? hero_ui_gtk.display_get_clipboard(display) : NULL;
}

/* Appends `count` bytes at `bytes` to `read`'s, growing them; false where
 * no memory is left. */
static bool hero_ui_gtk_read_add(hero_ui_gtk_read *read, const void *bytes, int64_t count) {
    if (read->count + count > read->room) {
        int64_t room = (read->room + count) * 2 + 64;
        uint8_t *grown = hero_layer_grow(read->bytes, (size_t)room);

        if (grown == NULL) {
            return false;
        }
        read->bytes = grown;
        read->room = room;
    }
    if (count > 0) {
        memcpy(read->bytes + read->count, bytes, (size_t)count);
    }
    read->count += count;
    return true;
}

/* Keeps the error `error` of a read as its answer: an empty clipboard, and
 * one holding no format of the kind asked, NOT_FOUND (GIO's `NOT_FOUND` and
 * `NOT_SUPPORTED`, measured under Xvfb on GTK 4.18.6); any other, GTK's
 * words. */
static void hero_ui_gtk_read_failed(hero_ui_gtk_read *read, hero_ui_gerror *error) {
    if (error->domain == hero_ui_gtk.io_error_quark() && (error->code == HERO_G_IO_ERROR_NOT_FOUND || error->code == HERO_G_IO_ERROR_NOT_SUPPORTED)) {
        read->answer = HERO_UI_NOT_FOUND;
    } else {
        (void)snprintf(read->words, sizeof read->words, "GTK's clipboard failed: %s", error->message != NULL ? error->message : "no words");
        read->answer = HERO_UI_OTHER;
    }
    hero_ui_gtk.error_free(error);
}

/* Writes texture `texture`'s pixels into `read` as 8-bit RGBA, alpha
 * straight, rows from the top: GTK 4.10's downloader where the library has
 * it, else Cairo's premultiplied 32-bit pixels taken back to straight. */
static void hero_ui_gtk_read_texture(hero_ui_gtk_read *read, void *texture) {
    int64_t width = hero_ui_gtk.texture_get_width(texture);
    int64_t height = hero_ui_gtk.texture_get_height(texture);
    int64_t count = width * height * 4;

    if (width <= 0 || height <= 0 || count > HERO_UI_CLIP_MOST) {
        (void)snprintf(read->words, sizeof read->words, "an image of %lld by %lld pixels is past the %d bytes a read takes", (long long)width, (long long)height, HERO_UI_CLIP_MOST);
        read->answer = HERO_UI_LIMIT;
        return;
    }
    read->bytes = hero_layer_alloc((size_t)count);
    if (read->bytes == NULL) {
        read->answer = HERO_UI_LIMIT;
        return;
    }
    if (hero_ui_gtk.texture_downloader_new != NULL && hero_ui_gtk.texture_downloader_set_format != NULL && hero_ui_gtk.texture_downloader_download_into != NULL && hero_ui_gtk.texture_downloader_free != NULL) {
        void *downloader = hero_ui_gtk.texture_downloader_new(texture);

        hero_ui_gtk.texture_downloader_set_format(downloader, HERO_GDK_MEMORY_R8G8B8A8);
        hero_ui_gtk.texture_downloader_download_into(downloader, read->bytes, (size_t)width * 4);
        hero_ui_gtk.texture_downloader_free(downloader);
    } else {
        hero_ui_gtk.texture_download(texture, read->bytes, (size_t)width * 4);
        for (int64_t at = 0; at < count; at += 4) {
            uint32_t pixel;
            uint32_t alpha;
            uint32_t channel[3];

            memcpy(&pixel, read->bytes + at, sizeof pixel);
            alpha = pixel >> 24;
            channel[0] = (pixel >> 16) & 0xFFu;
            channel[1] = (pixel >> 8) & 0xFFu;
            channel[2] = pixel & 0xFFu;
            for (int c = 0; c < 3; c += 1) {
                uint32_t straight = alpha == 0 ? 0 : (channel[c] * 255u + alpha / 2u) / alpha;

                read->bytes[at + c] = (uint8_t)(straight > 255u ? 255u : straight);
            }
            read->bytes[at + 3] = (uint8_t)alpha;
        }
    }
    read->count = count;
    read->room = count;
    read->width = width;
    read->height = height;
}

/* A read's callback: what was found kept in the read, before GLib frees the
 * result that holds it. */
static void hero_ui_gtk_clip_answered(void *clipboard, void *result, void *data) {
    hero_ui_gtk_read *read = data;
    hero_ui_gerror *error = NULL;

    read->answer = HERO_UI_OK;
    if (read->kind == HERO_UI_CLIP_TEXT) {
        char *text = hero_ui_gtk.clipboard_read_text_finish(clipboard, result, &error);

        if (text != NULL) {
            if (!hero_ui_gtk_read_add(read, text, (int64_t)strlen(text))) {
                read->answer = HERO_UI_LIMIT;
            }
            hero_ui_gtk.g_free(text);
        }
    } else if (read->kind == HERO_UI_CLIP_FILES) {
        const void *value = hero_ui_gtk.clipboard_read_value_finish(clipboard, result, &error);

        if (value != NULL) {
            void *list = hero_ui_gtk.value_get_boxed(value);
            hero_ui_gtk_slist *files = list != NULL ? hero_ui_gtk.file_list_get_files(list) : NULL;

            for (hero_ui_gtk_slist *each = files; each != NULL && read->answer == HERO_UI_OK; each = each->next) {
                char *path = hero_ui_gtk.file_get_path(each->data);
                size_t bytes = path != NULL ? strlen(path) : 0;

                /* A file with no local path, or none of UTF-8, is passed over,
                 * as the file dialogs pass it over. */
                if (bytes > 0 && hero_ui_is_utf8((const uint8_t *)path, bytes) && (!hero_ui_gtk_read_add(read, path, (int64_t)bytes) || !hero_ui_gtk_read_add(read, "", 1))) {
                    read->answer = HERO_UI_LIMIT;
                }
                hero_ui_gtk.g_free(path);
            }
            hero_ui_gtk.slist_free(files);
            if (read->answer == HERO_UI_OK && read->count == 0) {
                read->answer = HERO_UI_NOT_FOUND;
            }
        }
    } else {
        void *texture = hero_ui_gtk.clipboard_read_texture_finish(clipboard, result, &error);

        if (texture != NULL) {
            hero_ui_gtk_read_texture(read, texture);
            hero_ui_gtk.object_unref(texture);
        }
    }
    if (error != NULL) {
        hero_ui_gtk_read_failed(read, error);
    }
    if (read->answer == HERO_UI_OK && read->count > HERO_UI_CLIP_MOST) {
        read->answer = HERO_UI_LIMIT;
    }
    read->done = true;
}

/* Whether read `data` is done. */
static bool hero_ui_gtk_read_done(void *data) {
    return ((hero_ui_gtk_read *)data)->done;
}

int64_t hero_ui_arm_clipboard_set(int64_t kind, const uint8_t *bytes, int64_t count, int64_t width, int64_t height) {
    void *clipboard = hero_ui_gtk_clipboard();
    bool ok = true;

    if (clipboard == NULL) {
        return hero_ui_gtk_said_so(HERO_UI_OTHER, "GTK holds no display, so no clipboard");
    }
    if (kind == HERO_UI_CLIP_NOTHING) {
        ok = hero_ui_gtk.clipboard_set_content(clipboard, NULL) != 0;
    } else if (kind == HERO_UI_CLIP_TEXT) {
        void *held = hero_ui_gtk.bytes_new(bytes, (size_t)count);
        void *provider = held != NULL ? hero_ui_gtk.content_provider_new_for_bytes("text/plain;charset=utf-8", held) : NULL;

        if (held != NULL) {
            hero_ui_gtk.bytes_unref(held);
        }
        if (provider == NULL) {
            return HERO_UI_LIMIT;
        }
        ok = hero_ui_gtk.clipboard_set_content(clipboard, provider) != 0;
        hero_ui_gtk.object_unref(provider);
    } else if (kind == HERO_UI_CLIP_FILES) {
        hero_ui_gtk_read uris = {0};
        hero_ui_gtk_read copied = {0};
        void *providers[2] = {NULL, NULL};
        void *both = NULL;

        ok = hero_ui_gtk_read_add(&copied, "copy", 4);
        for (int64_t at = 0; ok && at < count;) {
            const uint8_t *end = (memchr)(bytes + at, 0, (size_t)(count - at));
            hero_ui_gerror *error = NULL;
            char *uri = hero_ui_gtk.filename_to_uri((const char *)(bytes + at), NULL, &error);

            if (uri == NULL) {
                if (error != NULL) {
                    hero_ui_gtk.error_free(error);
                }
                hero_layer_free(uris.bytes);
                hero_layer_free(copied.bytes);
                return HERO_UI_INVALID;
            }
            ok = hero_ui_gtk_read_add(&uris, uri, (int64_t)strlen(uri)) && hero_ui_gtk_read_add(&uris, "\r\n", 2) && hero_ui_gtk_read_add(&copied, "\n", 1) && hero_ui_gtk_read_add(&copied, uri, (int64_t)strlen(uri));
            hero_ui_gtk.g_free(uri);
            at = (int64_t)(end - bytes) + 1;
        }
        if (ok) {
            void *listed = hero_ui_gtk.bytes_new(uris.bytes, (size_t)uris.count);
            void *gnome = hero_ui_gtk.bytes_new(copied.bytes, (size_t)copied.count);

            providers[0] = listed != NULL ? hero_ui_gtk.content_provider_new_for_bytes("text/uri-list", listed) : NULL;
            providers[1] = gnome != NULL ? hero_ui_gtk.content_provider_new_for_bytes("x-special/gnome-copied-files", gnome) : NULL;
            if (listed != NULL) {
                hero_ui_gtk.bytes_unref(listed);
            }
            if (gnome != NULL) {
                hero_ui_gtk.bytes_unref(gnome);
            }
            both = providers[0] != NULL && providers[1] != NULL ? hero_ui_gtk.content_provider_new_union(providers, 2) : NULL;
        }
        hero_layer_free(uris.bytes);
        hero_layer_free(copied.bytes);
        if (both == NULL) {
            return HERO_UI_LIMIT;
        }
        ok = hero_ui_gtk.clipboard_set_content(clipboard, both) != 0;
        hero_ui_gtk.object_unref(both);
    } else {
        void *held = hero_ui_gtk.bytes_new(bytes, (size_t)count);
        void *texture = held != NULL && width <= INT32_MAX / 4 && height <= INT32_MAX ? hero_ui_gtk.memory_texture_new((int)width, (int)height, HERO_GDK_MEMORY_R8G8B8A8, held, (size_t)width * 4) : NULL;

        if (held != NULL) {
            hero_ui_gtk.bytes_unref(held);
        }
        if (texture == NULL) {
            return HERO_UI_LIMIT;
        }
        hero_ui_gtk.clipboard_set_texture(clipboard, texture);
        hero_ui_gtk.object_unref(texture);
    }
    return ok ? HERO_UI_OK : hero_ui_gtk_said_so(HERO_UI_OTHER, "GTK's clipboard refused what was put on it");
}

/* Whether `clipboard` holds a format GTK can read as `type`: the formats
 * GTK's own read builds for it (the type, and every MIME type a deserializer
 * makes it from) matched against the formats the clipboard says it holds,
 * a GType or a MIME type in common, as `gdk_clipboard_read_value_async`
 * matches them before it reads.
 *
 * A read is never started for a kind the clipboard does not hold, since GTK
 * keeps that read's task (defect 3240): `gdk_clipboard_read_value_got_stream`
 * returns the stream's error and never drops the reference
 * `gdk_clipboard_read_value_internal` gave it, in each release read on
 * 2026-12-11, 4.6.0, 4.12.0, 4.16.0, 4.18.6 and 4.20.0 (GTK's `main` drops
 * it), so each such read left
 * the task, its value and the cancellable it holds, 272 bytes, at the exit
 * of a program under LeakSanitizer. What stays GTK's to leak, said: a read
 * that fails after a format was matched, an owner that offers a format and
 * then sends nothing, or one cancelled at its five seconds. */
static bool hero_ui_gtk_clip_offers(void *clipboard, size_t type) {
    void *held = hero_ui_gtk.clipboard_get_formats(clipboard);
    void *builder = hero_ui_gtk.content_formats_builder_new();
    void *wanted;
    bool offers;

    if (builder == NULL) {
        return true;
    }
    hero_ui_gtk.content_formats_builder_add_gtype(builder, type);
    wanted = hero_ui_gtk.content_formats_union_deserialize_mime_types(hero_ui_gtk.content_formats_builder_free_to_formats(builder));
    if (wanted == NULL) {
        return true;
    }
    offers = held != NULL && hero_ui_gtk.content_formats_match(held, wanted) != 0;
    hero_ui_gtk.content_formats_unref(wanted);
    return offers;
}

int64_t hero_ui_arm_clipboard_get(int64_t kind, int64_t *bytes, int64_t *width, int64_t *height) {
    void *clipboard = hero_ui_gtk_clipboard();
    void *cancel;
    hero_ui_gtk_read read = {0};
    size_t type;

    *bytes = 0;
    if (clipboard == NULL) {
        return hero_ui_gtk_said_so(HERO_UI_OTHER, "GTK holds no display, so no clipboard");
    }
    if (kind == HERO_UI_CLIP_FILES && hero_ui_gtk.file_list_get_files == NULL) {
        return hero_ui_gtk_said_so(HERO_UI_UNSUPPORTED, "GTK 4.6 reads a clipboard's paths, and this GTK lacks gdk_file_list_get_files");
    }
    type = kind == HERO_UI_CLIP_TEXT ? (size_t)HERO_G_TYPE_STRING : kind == HERO_UI_CLIP_FILES ? hero_ui_gtk.file_list_get_type() : hero_ui_gtk.texture_get_type();
    if (!hero_ui_gtk_clip_offers(clipboard, type)) {
        /* What GTK's read answers for a kind not held (`NOT_SUPPORTED`, or
         * `NOT_FOUND` from an empty clipboard), told without the read. */
        return HERO_UI_NOT_FOUND;
    }
    cancel = hero_ui_gtk.cancellable_new();
    read.kind = kind;
    if (kind == HERO_UI_CLIP_TEXT) {
        hero_ui_gtk.clipboard_read_text_async(clipboard, cancel, hero_ui_gtk_clip_answered, &read);
    } else if (kind == HERO_UI_CLIP_FILES) {
        hero_ui_gtk.clipboard_read_value_async(clipboard, hero_ui_gtk.file_list_get_type(), 0, cancel, hero_ui_gtk_clip_answered, &read);
    } else {
        hero_ui_gtk.clipboard_read_texture_async(clipboard, cancel, hero_ui_gtk_clip_answered, &read);
    }
    if (!hero_ui_gtk_spin(5000, hero_ui_gtk_read_done, &read)) {
        /* The program holding the clipboard did not answer: the read is
         * cancelled, and its callback runs once more before `read` goes. */
        hero_ui_gtk.cancellable_cancel(cancel);
        while (!read.done) {
            (void)hero_ui_gtk.main_context_iteration(NULL, 1);
        }
        hero_layer_free(read.bytes);
        hero_ui_gtk.object_unref(cancel);
        return hero_ui_gtk_said_so(HERO_UI_OTHER, "the program holding the clipboard did not answer within five seconds");
    }
    hero_ui_gtk.object_unref(cancel);
    if (read.answer != HERO_UI_OK) {
        hero_layer_free(read.bytes);
        if (read.words[0] != '\0') {
            (void)hero_ui_gtk_said_so(read.answer, read.words);
        }
        return read.answer;
    }
    hero_layer_free(hero_ui_gtk_clip);
    hero_ui_gtk_clip = read.bytes;
    hero_ui_gtk_clip_count = read.count;
    hero_ui_gtk_clip_kept = true;
    *bytes = read.count;
    *width = read.width;
    *height = read.height;
    return HERO_UI_OK;
}

int64_t hero_ui_arm_clipboard_bytes(uint8_t *buffer, int64_t count) {
    if (!hero_ui_gtk_clip_kept) {
        return -1;
    }
    if (hero_ui_gtk_clip_count > 0 && hero_ui_gtk_clip_count <= count) {
        memcpy(buffer, hero_ui_gtk_clip, (size_t)hero_ui_gtk_clip_count);
    }
    return hero_ui_gtk_clip_count;
}

/* -- A TABLE ------------------------------------------------------------------
 *
 * A `GtkColumnView` in a scrolled window, over a `GtkMultiSelection` of a
 * `GtkStringList` whose strings are the rows' numbers, each column a
 * `GtkSignalListItemFactory` whose labels read the row's cell from the arm's
 * own cells. Every column has a sorter that finds every two rows equal, so
 * its header is clicked as a sortable one's and the view's sorter tells the
 * click, which the arm tells as `SORT` (GTK 4.10's primary sort column and
 * order), while the rows are never reordered: the program sorts them and
 * gives them again. A row opened is the view's `activate`. */

static void hero_ui_gtk_rows_picked(void *model, unsigned position, unsigned count, void *data) {
    hero_ui_native *table = hero_ui_gtk_of(data, model);

    (void)position;
    (void)count;
    if (table != NULL && table->kind == HERO_UI_TABLE) {
        hero_ui_tell(HERO_UI_EVENT_SELECT, table->id, 0, 0);
    }
}

static void hero_ui_gtk_table_opened(void *view, unsigned position, void *data) {
    hero_ui_native *table = hero_ui_gtk_of(data, view);

    if (table != NULL && table->kind == HERO_UI_TABLE) {
        hero_ui_tell(HERO_UI_EVENT_ACTIVATE, table->id, (int64_t)position, 0);
    }
}

/* The column and the order table `table` is sorted by, -1 for none. */
static int64_t hero_ui_gtk_sorted_by(const hero_ui_native *table, bool *ascending) {
    void *column = hero_ui_gtk.column_view_sorter_get_primary_sort_column(table->sorter);

    *ascending = hero_ui_gtk.column_view_sorter_get_primary_sort_order(table->sorter) == HERO_GTK_SORT_ASCENDING;
    for (int64_t i = 0; column != NULL && i < table->column_count; i += 1) {
        if (table->columns[i] == column) {
            return i;
        }
    }
    return -1;
}

static void hero_ui_gtk_sort_asked(void *sorter, int change, void *data) {
    hero_ui_native *table = hero_ui_gtk_of(data, sorter);
    bool ascending = true;
    int64_t column;

    (void)change;
    if (table == NULL || table->kind != HERO_UI_TABLE || hero_ui_is_muted()) {
        return;
    }
    column = hero_ui_gtk_sorted_by(table, &ascending);
    if (column >= 0) {
        hero_ui_tell(HERO_UI_EVENT_SORT, table->id, column, ascending ? 1 : 0);
    }
}

static void hero_ui_gtk_cell_made(void *factory, void *item, void *data) {
    void *label = hero_ui_gtk.label_new("");

    (void)factory;
    (void)data;
    if (label != NULL) {
        hero_ui_gtk.label_set_xalign(label, 0.0f);
        hero_ui_gtk.list_item_set_child(item, label);
    }
}

/* The number text `number` writes in decimal, -1 where it writes none. */
static int64_t hero_ui_gtk_number_of(const char *number) {
    char *end = NULL;
    long long value;

    if (number == NULL) {
        return -1;
    }
    value = strtoll(number, &end, 10);
    return end != number && *end == '\0' && value >= 0 ? (int64_t)value : -1;
}

/* The row a list item's string object names, -1 where none. */
static int64_t hero_ui_gtk_row_named(void *object) {
    return hero_ui_gtk_number_of(object != NULL ? hero_ui_gtk.string_object_get_string(object) : NULL);
}

static void hero_ui_gtk_cell_shown(void *factory, void *item, void *data) {
    hero_ui_native *table = hero_ui_find((int64_t)(intptr_t)data);
    void *label = hero_ui_gtk.list_item_get_child(item);
    int64_t column = (int64_t)(intptr_t)hero_ui_gtk.object_get_data(factory, "hero-column");
    int64_t row = hero_ui_gtk_row_named(hero_ui_gtk.list_item_get_item(item));

    if (label == NULL) {
        return;
    }
    if (table != NULL && table->kind == HERO_UI_TABLE && row >= 0 && row < table->rows && column >= 0 && column < table->column_count) {
        hero_ui_gtk.label_set_text(label, table->cells[row * table->column_count + column]);
    } else {
        hero_ui_gtk.label_set_text(label, "");
    }
}

static bool hero_ui_gtk_make_table(hero_ui_native *made) {
    made->strings = hero_ui_gtk.string_list_new(NULL);
    made->selection = made->strings != NULL ? hero_ui_gtk.multi_selection_new(made->strings) : NULL;
    made->inner = made->selection != NULL ? hero_ui_gtk.column_view_new(made->selection) : NULL;
    made->widget = hero_ui_gtk.scrolled_window_new();
    if (made->inner == NULL || made->widget == NULL) {
        return false;
    }
    hero_ui_gtk.column_view_set_reorderable(made->inner, 0);
    hero_ui_gtk.scrolled_window_set_policy(made->widget, HERO_GTK_POLICY_AUTOMATIC, HERO_GTK_POLICY_AUTOMATIC);
    hero_ui_gtk.scrolled_window_set_has_frame(made->widget, 1);
    hero_ui_gtk.scrolled_window_set_child(made->widget, made->inner);
    made->sorter = hero_ui_gtk.column_view_get_sorter(made->inner);
    hero_ui_gtk_connect(made->inner, "activate", (hero_ui_gtk_callback)hero_ui_gtk_table_opened, made->id);
    hero_ui_gtk_connect(made->selection, "selection-changed", (hero_ui_gtk_callback)hero_ui_gtk_rows_picked, made->id);
    if (made->sorter != NULL) {
        hero_ui_gtk_connect(made->sorter, "changed", (hero_ui_gtk_callback)hero_ui_gtk_sort_asked, made->id);
    }
    return made->sorter != NULL;
}

/* Gives back table `table`'s cells. */
static void hero_ui_gtk_free_cells(hero_ui_native *table) {
    for (int64_t i = 0; table->cells != NULL && i < table->rows * table->column_count; i += 1) {
        hero_layer_free(table->cells[i]);
    }
    hero_layer_free(table->cells);
    table->cells = NULL;
}

/* Gives the rows `rows` to table `table`'s list, as the numbers 0 to
 * `rows` - 1, in place of what it held, muted: a choice of a row it held is
 * let go. */
static bool hero_ui_gtk_number_rows(hero_ui_native *table, int64_t rows) {
    char (*numbers)[24] = rows > 0 ? hero_layer_alloc((size_t)rows * sizeof *numbers) : NULL;
    const char **additions = hero_layer_alloc_zero((size_t)rows + 1, sizeof *additions);

    if ((rows > 0 && numbers == NULL) || additions == NULL) {
        hero_layer_free(numbers);
        hero_layer_free(additions);
        return false;
    }
    for (int64_t i = 0; i < rows; i += 1) {
        (void)snprintf(numbers[i], sizeof numbers[i], "%lld", (long long)i);
        additions[i] = numbers[i];
    }
    hero_ui_mute(1);
    hero_ui_gtk.string_list_splice(table->strings, 0, hero_ui_gtk.list_model_get_n_items(table->strings), (const char *const *)additions);
    hero_ui_mute(-1);
    hero_layer_free(numbers);
    hero_layer_free(additions);
    return true;
}

int64_t hero_ui_arm_set_columns(int64_t id, const uint8_t *titles, int64_t count) {
    hero_ui_native *table = hero_ui_find(id);
    int64_t made = hero_ui_texts_in(titles, count);
    void **columns;

    if (table == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (table->kind != HERO_UI_TABLE || made < 1) {
        return HERO_UI_INVALID;
    }
    columns = hero_layer_alloc_zero((size_t)made, sizeof *columns);
    if (columns == NULL) {
        return HERO_UI_LIMIT;
    }
    hero_ui_mute(1);
    for (int64_t i = 0; i < table->column_count; i += 1) {
        hero_ui_gtk.column_view_remove_column(table->inner, table->columns[i]);
        hero_ui_gtk.object_unref(table->columns[i]);
    }
    hero_layer_free(table->columns);
    hero_ui_gtk_free_cells(table);
    table->columns = columns;
    table->column_count = 0;
    table->rows = 0;
    (void)hero_ui_gtk_number_rows(table, 0);
    for (int64_t i = 0; i < made; i += 1) {
        int64_t length = 0;
        const uint8_t *text = hero_ui_text_at(titles, count, i, &length);
        char *title = hero_ui_gtk_text(text, length, false);
        void *factory = hero_ui_gtk.signal_list_item_factory_new();
        void *sorter = hero_ui_gtk.custom_sorter_new(NULL, NULL, NULL);
        void *column;

        if (title == NULL || factory == NULL || sorter == NULL) {
            hero_layer_free(title);
            hero_ui_mute(-1);
            return HERO_UI_LIMIT;
        }
        hero_ui_gtk.object_set_data(factory, "hero-column", (void *)(intptr_t)i);
        hero_ui_gtk_connect(factory, "setup", (hero_ui_gtk_callback)hero_ui_gtk_cell_made, id);
        hero_ui_gtk_connect(factory, "bind", (hero_ui_gtk_callback)hero_ui_gtk_cell_shown, id);
        column = hero_ui_gtk.column_view_column_new(title, factory);
        hero_layer_free(title);
        if (column == NULL) {
            hero_ui_gtk.object_unref(sorter);
            hero_ui_mute(-1);
            return HERO_UI_LIMIT;
        }
        hero_ui_gtk.column_view_column_set_resizable(column, 1);
        hero_ui_gtk.column_view_column_set_sorter(column, sorter);
        hero_ui_gtk.object_unref(sorter);
        hero_ui_gtk.column_view_column_set_expand(column, i == made - 1 ? 1 : 0);
        hero_ui_gtk.column_view_append_column(table->inner, column);
        table->columns[i] = column;
        table->column_count = i + 1;
    }
    hero_ui_mute(-1);
    return HERO_UI_OK;
}

/* Gives table `table` the cells `items`, row after row. */
static int64_t hero_ui_gtk_table_rows(hero_ui_native *table, const uint8_t *items, int64_t count) {
    int64_t texts = hero_ui_texts_in(items, count);
    char **cells;

    if (table->column_count < 1 || texts % table->column_count != 0) {
        return HERO_UI_INVALID;
    }
    cells = texts > 0 ? hero_layer_alloc_zero((size_t)texts, sizeof *cells) : NULL;
    if (texts > 0 && cells == NULL) {
        return HERO_UI_LIMIT;
    }
    for (int64_t i = 0; i < texts; i += 1) {
        int64_t length = 0;
        const uint8_t *text = hero_ui_text_at(items, count, i, &length);

        cells[i] = hero_ui_gtk_text(text, length, false);
        if (cells[i] == NULL) {
            for (int64_t j = 0; j < i; j += 1) {
                hero_layer_free(cells[j]);
            }
            hero_layer_free(cells);
            return HERO_UI_LIMIT;
        }
    }
    hero_ui_gtk_free_cells(table);
    table->cells = cells;
    table->rows = texts / table->column_count;
    return hero_ui_gtk_number_rows(table, table->rows) ? HERO_UI_OK : HERO_UI_LIMIT;
}

int64_t hero_ui_arm_set_sort(int64_t id, int64_t column, int64_t ascending) {
    hero_ui_native *table = hero_ui_find(id);

    if (table == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (table->kind != HERO_UI_TABLE || column >= table->column_count) {
        return HERO_UI_INVALID;
    }
    hero_ui_mute(1);
    hero_ui_gtk.column_view_sort_by_column(table->inner, column < 0 ? NULL : table->columns[column], ascending == 1 ? HERO_GTK_SORT_ASCENDING : HERO_GTK_SORT_DESCENDING);
    hero_ui_mute(-1);
    return HERO_UI_OK;
}

/* -- A TREE -------------------------------------------------------------------
 *
 * A `GtkListView` of `GtkTreeExpander` rows over a `GtkSingleSelection` of a
 * `GtkTreeListModel`, whose root and each item's children are a
 * `GtkStringList` of the items' numbers. The arm keeps each item, sorted by
 * its number: its text, the item it stands under, whether it is foldable,
 * and its children's list, made when it first holds or may hold an item;
 * the model asks for that list when a row unfolds, and a row is foldable
 * where its item is or holds items. GTK decides once whether a row unfolds,
 * so an item given its first child is put in its list again, its row made
 * anew. The person unfolding or folding a row is its `expanded` changing,
 * watched while the row is shown; folding a row that holds the item chosen
 * lets the choice go before GTK tells the fold, so the arm tells the fold
 * first, then the choice, as macOS tells them. */

typedef struct hero_ui_gtk_item {
    int64_t item;
    int64_t under;
    char *text;
    bool foldable;
    void *children;
} hero_ui_gtk_item;

typedef struct hero_ui_gtk_tree {
    hero_ui_gtk_item *items;
    int64_t count;
    int64_t room;
    void *root;
    void *model;
    /* The item chosen as the arm last told it, 0 for none; the item whose
     * fold was told before the choice it let go; whether an act's unfolding
     * was told. */
    int64_t chosen;
    int64_t folding;
    bool told;
} hero_ui_gtk_tree;

/* Where item `item` stands in the tree's sorted items, or where it would. */
static int64_t hero_ui_gtk_item_at(const hero_ui_gtk_tree *tree, int64_t item, bool *found) {
    int64_t low = 0;
    int64_t high = tree->count;

    while (low < high) {
        int64_t middle = low + (high - low) / 2;

        if (tree->items[middle].item < item) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    *found = low < tree->count && tree->items[low].item == item;
    return low;
}

/* Item `item` of tree `tree`, or NULL. */
static hero_ui_gtk_item *hero_ui_gtk_item_of(const hero_ui_gtk_tree *tree, int64_t item) {
    bool found = false;
    int64_t at = hero_ui_gtk_item_at(tree, item, &found);

    return found ? &tree->items[at] : NULL;
}

/* The number a tree's string object names, 0 where none. */
static int64_t hero_ui_gtk_item_named(void *object) {
    int64_t item = hero_ui_gtk_row_named(object);

    return item > 0 ? item : 0;
}

/* The model's create function: the list of an item's children, where it is
 * foldable or holds items, else NULL, so its row does not unfold. */
static void *hero_ui_gtk_children_of(void *object, void *data) {
    hero_ui_native *widget = hero_ui_find((int64_t)(intptr_t)data);
    hero_ui_gtk_item *item;

    if (widget == NULL || widget->kind != HERO_UI_TREE || widget->tree == NULL) {
        return NULL;
    }
    item = hero_ui_gtk_item_of(widget->tree, hero_ui_gtk_item_named(object));
    if (item == NULL) {
        return NULL;
    }
    if (item->children == NULL && item->foldable) {
        item->children = hero_ui_gtk.string_list_new(NULL);
    }
    if (item->children == NULL || (!item->foldable && hero_ui_gtk.list_model_get_n_items(item->children) == 0)) {
        return NULL;
    }
    return hero_ui_gtk.object_ref(item->children);
}

/* The list item `under` holds its items in: the root for 0. */
static void *hero_ui_gtk_list_under(const hero_ui_gtk_tree *tree, int64_t under) {
    hero_ui_gtk_item *item;

    if (under == 0) {
        return tree->root;
    }
    item = hero_ui_gtk_item_of(tree, under);
    return item != NULL ? item->children : NULL;
}

/* Where item `item` stands in list `list`, -1 where it does not. */
static int64_t hero_ui_gtk_position_in(void *list, int64_t item) {
    unsigned count = list != NULL ? hero_ui_gtk.list_model_get_n_items(list) : 0;
    char number[24];

    (void)snprintf(number, sizeof number, "%lld", (long long)item);
    for (unsigned i = 0; i < count; i += 1) {
        const char *each = hero_ui_gtk.string_list_get_string(list, i);

        if (each != NULL && strcmp(each, number) == 0) {
            return i;
        }
    }
    return -1;
}

/* The row of item `item` where the person sees it, every item over it
 * unfolded; NULL where one is folded. A reference the caller gives back. */
static void *hero_ui_gtk_tree_row(const hero_ui_gtk_tree *tree, int64_t item) {
    int64_t path[64];
    int64_t depth = 0;
    void *row = NULL;

    for (int64_t at = item; at != 0 && depth < (int64_t)(sizeof path / sizeof path[0]); depth += 1) {
        hero_ui_gtk_item *each = hero_ui_gtk_item_of(tree, at);

        if (each == NULL) {
            return NULL;
        }
        path[depth] = at;
        at = each->under;
    }
    for (int64_t level = depth - 1; level >= 0; level -= 1) {
        int64_t under = level == depth - 1 ? 0 : path[level + 1];
        int64_t position = hero_ui_gtk_position_in(hero_ui_gtk_list_under(tree, under), path[level]);
        void *next;

        if (position < 0) {
            next = NULL;
        } else if (row == NULL) {
            next = hero_ui_gtk.tree_list_model_get_child_row(tree->model, (unsigned)position);
        } else {
            next = hero_ui_gtk.tree_list_row_get_child_row(row, (unsigned)position);
        }
        if (row != NULL) {
            hero_ui_gtk.object_unref(row);
        }
        row = next;
        if (row == NULL) {
            return NULL;
        }
    }
    return row;
}

/* The item of tree `widget` chosen in GTK's selection, 0 for none. */
static int64_t hero_ui_gtk_tree_chosen(const hero_ui_native *widget) {
    unsigned position = hero_ui_gtk.single_selection_get_selected(widget->selection);
    void *row;
    void *object;
    int64_t item;

    if (position == HERO_GTK_INVALID_LIST_POSITION || widget->tree == NULL) {
        return 0;
    }
    row = hero_ui_gtk.tree_list_model_get_row(widget->tree->model, position);
    object = row != NULL ? hero_ui_gtk.tree_list_row_get_item(row) : NULL;
    item = hero_ui_gtk_item_named(object);
    if (object != NULL) {
        hero_ui_gtk.object_unref(object);
    }
    if (row != NULL) {
        hero_ui_gtk.object_unref(row);
    }
    return item;
}

/* The item folded that holds item `item` and stands where the person sees
 * it, every item over it unfolded; 0 for none. */
static int64_t hero_ui_gtk_fold_over(const hero_ui_gtk_tree *tree, int64_t item) {
    int64_t path[64];
    int64_t depth = 0;
    hero_ui_gtk_item *each = hero_ui_gtk_item_of(tree, item);

    for (int64_t at = each != NULL ? each->under : 0; at != 0 && depth < (int64_t)(sizeof path / sizeof path[0]); depth += 1) {
        hero_ui_gtk_item *over = hero_ui_gtk_item_of(tree, at);

        if (over == NULL) {
            return 0;
        }
        path[depth] = at;
        at = over->under;
    }
    for (int64_t level = depth - 1; level >= 0; level -= 1) {
        void *row = hero_ui_gtk_tree_row(tree, path[level]);
        bool unfolded = row != NULL && hero_ui_gtk.tree_list_row_get_expanded(row);

        if (row != NULL) {
            hero_ui_gtk.object_unref(row);
        }
        if (!unfolded) {
            return path[level];
        }
    }
    return 0;
}

/* The tree's choice changed: told where the item chosen is another, the
 * fold that let it go told first. */
static void hero_ui_gtk_tree_picked(void *selection, void *spec, void *data) {
    hero_ui_native *widget = hero_ui_gtk_of(data, selection);
    int64_t now;

    (void)spec;
    if (widget == NULL || widget->kind != HERO_UI_TREE || widget->tree == NULL) {
        return;
    }
    now = hero_ui_gtk_tree_chosen(widget);
    if (now == widget->tree->chosen) {
        return;
    }
    if (now == 0 && !hero_ui_is_muted()) {
        int64_t folded = hero_ui_gtk_fold_over(widget->tree, widget->tree->chosen);

        if (folded != 0) {
            hero_ui_tell(HERO_UI_EVENT_UNFOLD, widget->id, folded, 0);
            widget->tree->folding = folded;
            widget->tree->told = true;
        }
    }
    widget->tree->chosen = now;
    hero_ui_tell(HERO_UI_EVENT_SELECT, widget->id, now, 0);
}

/* Row `row` of tree `data` unfolded or folded. */
static void hero_ui_gtk_row_folded(void *row, void *spec, void *data) {
    hero_ui_native *widget = hero_ui_find((int64_t)(intptr_t)data);
    void *object;
    int64_t item;

    (void)spec;
    if (widget == NULL || widget->kind != HERO_UI_TREE || widget->tree == NULL || hero_ui_is_muted()) {
        return;
    }
    object = hero_ui_gtk.tree_list_row_get_item(row);
    item = hero_ui_gtk_item_named(object);
    if (object != NULL) {
        hero_ui_gtk.object_unref(object);
    }
    if (item == 0) {
        return;
    }
    if (widget->tree->folding == item) {
        widget->tree->folding = 0;
        return;
    }
    widget->tree->told = true;
    hero_ui_tell(HERO_UI_EVENT_UNFOLD, widget->id, item, hero_ui_gtk.tree_list_row_get_expanded(row) ? 1 : 0);
}

static void hero_ui_gtk_tree_row_made(void *factory, void *item, void *data) {
    void *expander = hero_ui_gtk.tree_expander_new();
    void *label = hero_ui_gtk.label_new("");

    (void)factory;
    (void)data;
    if (expander == NULL || label == NULL) {
        return;
    }
    hero_ui_gtk.label_set_xalign(label, 0.0f);
    hero_ui_gtk.tree_expander_set_child(expander, label);
    hero_ui_gtk.object_set_data(expander, "hero-label", label);
    hero_ui_gtk.list_item_set_child(item, expander);
}

static void hero_ui_gtk_tree_row_shown(void *factory, void *item, void *data) {
    hero_ui_native *widget = hero_ui_find((int64_t)(intptr_t)data);
    void *row = hero_ui_gtk.list_item_get_item(item);
    void *expander = hero_ui_gtk.list_item_get_child(item);
    void *label = expander != NULL ? hero_ui_gtk.object_get_data(expander, "hero-label") : NULL;
    void *object;
    hero_ui_gtk_item *shown = NULL;

    (void)factory;
    if (row == NULL || expander == NULL || label == NULL || widget == NULL || widget->tree == NULL) {
        return;
    }
    hero_ui_gtk.tree_expander_set_list_row(expander, row);
    object = hero_ui_gtk.tree_list_row_get_item(row);
    shown = hero_ui_gtk_item_of(widget->tree, hero_ui_gtk_item_named(object));
    if (object != NULL) {
        hero_ui_gtk.object_unref(object);
    }
    hero_ui_gtk.label_set_text(label, shown != NULL && shown->text != NULL ? shown->text : "");
    (void)hero_ui_gtk.signal_connect_data(row, "notify::expanded", (hero_ui_gtk_callback)hero_ui_gtk_row_folded, data, NULL, 0);
}

static void hero_ui_gtk_tree_row_hidden(void *factory, void *item, void *data) {
    void *row = hero_ui_gtk.list_item_get_item(item);
    void *expander = hero_ui_gtk.list_item_get_child(item);

    (void)factory;
    if (row != NULL) {
        (void)hero_ui_gtk.signal_handlers_disconnect_matched(row, HERO_G_SIGNAL_MATCH_FUNC_DATA, 0, 0, NULL, (hero_ui_gtk_callback)hero_ui_gtk_row_folded, data);
    }
    if (expander != NULL) {
        hero_ui_gtk.tree_expander_set_list_row(expander, NULL);
    }
}

static void hero_ui_gtk_tree_opened(void *view, unsigned position, void *data) {
    hero_ui_native *widget = hero_ui_gtk_of(data, view);
    void *row;
    void *object;
    int64_t item;

    if (widget == NULL || widget->kind != HERO_UI_TREE || widget->tree == NULL) {
        return;
    }
    row = hero_ui_gtk.tree_list_model_get_row(widget->tree->model, position);
    object = row != NULL ? hero_ui_gtk.tree_list_row_get_item(row) : NULL;
    item = hero_ui_gtk_item_named(object);
    if (object != NULL) {
        hero_ui_gtk.object_unref(object);
    }
    if (row != NULL) {
        hero_ui_gtk.object_unref(row);
    }
    if (item != 0) {
        hero_ui_tell(HERO_UI_EVENT_ACTIVATE, widget->id, item, 0);
    }
}

static bool hero_ui_gtk_make_tree(hero_ui_native *made) {
    void *factory = hero_ui_gtk.signal_list_item_factory_new();

    made->tree = hero_layer_alloc_zero(1, sizeof *made->tree);
    if (made->tree == NULL || factory == NULL) {
        return false;
    }
    made->tree->root = hero_ui_gtk.string_list_new(NULL);
    made->tree->model = made->tree->root != NULL ? hero_ui_gtk.tree_list_model_new(made->tree->root, 0, 0, hero_ui_gtk_children_of, (void *)(intptr_t)made->id, NULL) : NULL;
    made->selection = made->tree->model != NULL ? hero_ui_gtk.single_selection_new(made->tree->model) : NULL;
    if (made->selection == NULL) {
        return false;
    }
    hero_ui_gtk.single_selection_set_autoselect(made->selection, 0);
    hero_ui_gtk.single_selection_set_can_unselect(made->selection, 1);
    hero_ui_gtk.single_selection_set_selected(made->selection, HERO_GTK_INVALID_LIST_POSITION);
    hero_ui_gtk_connect(factory, "setup", (hero_ui_gtk_callback)hero_ui_gtk_tree_row_made, made->id);
    hero_ui_gtk_connect(factory, "bind", (hero_ui_gtk_callback)hero_ui_gtk_tree_row_shown, made->id);
    hero_ui_gtk_connect(factory, "unbind", (hero_ui_gtk_callback)hero_ui_gtk_tree_row_hidden, made->id);
    made->inner = hero_ui_gtk.list_view_new(made->selection, factory);
    made->widget = hero_ui_gtk.scrolled_window_new();
    if (made->inner == NULL || made->widget == NULL) {
        return false;
    }
    hero_ui_gtk.scrolled_window_set_policy(made->widget, HERO_GTK_POLICY_AUTOMATIC, HERO_GTK_POLICY_AUTOMATIC);
    hero_ui_gtk.scrolled_window_set_has_frame(made->widget, 1);
    hero_ui_gtk.scrolled_window_set_child(made->widget, made->inner);
    hero_ui_gtk_connect(made->selection, "notify::selected", (hero_ui_gtk_callback)hero_ui_gtk_tree_picked, made->id);
    hero_ui_gtk_connect(made->inner, "activate", (hero_ui_gtk_callback)hero_ui_gtk_tree_opened, made->id);
    return true;
}

static void hero_ui_gtk_free_view(hero_ui_native *widget) {
    hero_ui_gtk_free_cells(widget);
    for (int64_t i = 0; i < widget->column_count; i += 1) {
        hero_ui_gtk.object_unref(widget->columns[i]);
    }
    hero_layer_free(widget->columns);
    widget->columns = NULL;
    widget->column_count = 0;
    if (widget->tree != NULL) {
        for (int64_t i = 0; i < widget->tree->count; i += 1) {
            hero_layer_free(widget->tree->items[i].text);
            if (widget->tree->items[i].children != NULL) {
                hero_ui_gtk.object_unref(widget->tree->items[i].children);
            }
        }
        hero_layer_free(widget->tree->items);
        hero_layer_free(widget->tree);
        widget->tree = NULL;
    }
}

/* Puts item `item`'s number in its list again at the same place, so GTK
 * asks again whether its row unfolds; its choice kept, muted. */
static void hero_ui_gtk_remake_row(hero_ui_native *widget, int64_t item) {
    hero_ui_gtk_item *each = hero_ui_gtk_item_of(widget->tree, item);
    void *list = each != NULL ? hero_ui_gtk_list_under(widget->tree, each->under) : NULL;
    int64_t position = hero_ui_gtk_position_in(list, item);
    char number[24];
    const char *again[2] = {number, NULL};
    int64_t chosen = widget->tree->chosen;

    if (position < 0) {
        return;
    }
    (void)snprintf(number, sizeof number, "%lld", (long long)item);
    hero_ui_mute(1);
    hero_ui_gtk.string_list_splice(list, (unsigned)position, 1, again);
    hero_ui_mute(-1);
    if (chosen != 0 && hero_ui_gtk_tree_chosen(widget) != chosen) {
        (void)hero_ui_gtk_tree_select(widget, chosen);
    }
}

int64_t hero_ui_arm_tree_add(int64_t id, int64_t item, int64_t under, const uint8_t *text, int64_t count, int64_t foldable) {
    hero_ui_native *widget = hero_ui_find(id);
    hero_ui_gtk_tree *tree;
    hero_ui_gtk_item *parent = NULL;
    bool found = false;
    bool listed = true;
    int64_t at;
    char *shown;
    char number[24];

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (widget->kind != HERO_UI_TREE || widget->tree == NULL) {
        return HERO_UI_INVALID;
    }
    tree = widget->tree;
    at = hero_ui_gtk_item_at(tree, item, &found);
    parent = under != 0 ? hero_ui_gtk_item_of(tree, under) : NULL;
    if (found || (under != 0 && parent == NULL)) {
        return HERO_UI_NOT_FOUND;
    }
    if (parent != NULL && parent->children == NULL) {
        listed = false;
        parent->children = hero_ui_gtk.string_list_new(NULL);
        if (parent->children == NULL) {
            return HERO_UI_LIMIT;
        }
    }
    shown = hero_ui_gtk_text(text, count, false);
    if (shown == NULL) {
        return HERO_UI_LIMIT;
    }
    if (tree->count == tree->room) {
        int64_t room = tree->room * 2 + 16;
        hero_ui_gtk_item *grown = hero_layer_grow(tree->items, (size_t)room * sizeof *grown);

        if (grown == NULL) {
            hero_layer_free(shown);
            return HERO_UI_LIMIT;
        }
        tree->items = grown;
        tree->room = room;
    }
    memmove(&tree->items[at + 1], &tree->items[at], (size_t)(tree->count - at) * sizeof tree->items[0]);
    tree->items[at] = (hero_ui_gtk_item){item, under, shown, foldable == 1, NULL};
    tree->count += 1;
    /* The items moved: the parent is found again. */
    parent = under != 0 ? hero_ui_gtk_item_of(tree, under) : NULL;
    (void)snprintf(number, sizeof number, "%lld", (long long)item);
    hero_ui_mute(1);
    hero_ui_gtk.string_list_append(under == 0 ? tree->root : parent->children, number);
    hero_ui_mute(-1);
    if (parent != NULL && !parent->foldable && (!listed || hero_ui_gtk.list_model_get_n_items(parent->children) == 1)) {
        /* Its first item: GTK is to ask again whether its row unfolds. */
        hero_ui_gtk_remake_row(widget, under);
    }
    return HERO_UI_OK;
}

/* Takes item `item` and every item under it out of tree `tree`'s items. */
static void hero_ui_gtk_forget_item(hero_ui_gtk_tree *tree, int64_t item) {
    bool found = false;
    int64_t at = hero_ui_gtk_item_at(tree, item, &found);
    void *children;

    if (!found) {
        return;
    }
    children = tree->items[at].children;
    while (children != NULL && hero_ui_gtk.list_model_get_n_items(children) > 0) {
        int64_t child = hero_ui_gtk_number_of(hero_ui_gtk.string_list_get_string(children, 0));

        hero_ui_gtk.string_list_remove(children, 0);
        hero_ui_gtk_forget_item(tree, child);
    }
    at = hero_ui_gtk_item_at(tree, item, &found);
    hero_layer_free(tree->items[at].text);
    if (tree->items[at].children != NULL) {
        hero_ui_gtk.object_unref(tree->items[at].children);
    }
    memmove(&tree->items[at], &tree->items[at + 1], (size_t)(tree->count - at - 1) * sizeof tree->items[0]);
    tree->count -= 1;
}

int64_t hero_ui_arm_tree_remove(int64_t id, int64_t item) {
    hero_ui_native *widget = hero_ui_find(id);
    hero_ui_gtk_item *each;
    void *list;
    int64_t under;
    int64_t position;

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (widget->kind != HERO_UI_TREE || widget->tree == NULL) {
        return HERO_UI_INVALID;
    }
    each = hero_ui_gtk_item_of(widget->tree, item);
    if (each == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    under = each->under;
    list = hero_ui_gtk_list_under(widget->tree, under);
    position = hero_ui_gtk_position_in(list, item);
    hero_ui_mute(1);
    if (position >= 0) {
        hero_ui_gtk.string_list_remove(list, (unsigned)position);
    }
    hero_ui_gtk_forget_item(widget->tree, item);
    widget->tree->chosen = hero_ui_gtk_tree_chosen(widget);
    hero_ui_mute(-1);
    {
        hero_ui_gtk_item *parent = under != 0 ? hero_ui_gtk_item_of(widget->tree, under) : NULL;

        if (parent != NULL && !parent->foldable && parent->children != NULL && hero_ui_gtk.list_model_get_n_items(parent->children) == 0) {
            /* Its last item gone: its row no longer unfolds. */
            hero_ui_gtk_remake_row(widget, under);
        }
    }
    return HERO_UI_OK;
}

/* Unfolds every item over item `item` of tree `widget`, muted. */
static void hero_ui_gtk_unfold_over(hero_ui_native *widget, int64_t item) {
    hero_ui_gtk_item *each = hero_ui_gtk_item_of(widget->tree, item);
    int64_t path[64];
    int64_t depth = 0;

    for (int64_t at = each != NULL ? each->under : 0; at != 0 && depth < (int64_t)(sizeof path / sizeof path[0]); depth += 1) {
        hero_ui_gtk_item *over = hero_ui_gtk_item_of(widget->tree, at);

        if (over == NULL) {
            return;
        }
        path[depth] = at;
        at = over->under;
    }
    hero_ui_mute(1);
    for (int64_t level = depth - 1; level >= 0; level -= 1) {
        void *row = hero_ui_gtk_tree_row(widget->tree, path[level]);

        if (row != NULL) {
            hero_ui_gtk.tree_list_row_set_expanded(row, 1);
            hero_ui_gtk.object_unref(row);
        }
    }
    hero_ui_mute(-1);
}

static int64_t hero_ui_gtk_tree_select(hero_ui_native *widget, int64_t item) {
    void *row;

    if (widget->tree == NULL) {
        return HERO_UI_INVALID;
    }
    if (item < 0) {
        hero_ui_mute(1);
        hero_ui_gtk.single_selection_set_selected(widget->selection, HERO_GTK_INVALID_LIST_POSITION);
        widget->tree->chosen = 0;
        hero_ui_mute(-1);
        return HERO_UI_OK;
    }
    if (hero_ui_gtk_item_of(widget->tree, item) == NULL) {
        return HERO_UI_INVALID;
    }
    hero_ui_gtk_unfold_over(widget, item);
    row = hero_ui_gtk_tree_row(widget->tree, item);
    if (row == NULL) {
        return HERO_UI_INVALID;
    }
    hero_ui_mute(1);
    hero_ui_gtk.single_selection_set_selected(widget->selection, hero_ui_gtk.tree_list_row_get_position(row));
    widget->tree->chosen = item;
    hero_ui_mute(-1);
    hero_ui_gtk.object_unref(row);
    return HERO_UI_OK;
}

int64_t hero_ui_arm_tree_unfold(int64_t id, int64_t item, int64_t on) {
    hero_ui_native *widget = hero_ui_find(id);
    hero_ui_gtk_item *each;
    void *row;

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (widget->kind != HERO_UI_TREE || widget->tree == NULL) {
        return HERO_UI_INVALID;
    }
    each = hero_ui_gtk_item_of(widget->tree, item);
    if (each == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (!each->foldable && (each->children == NULL || hero_ui_gtk.list_model_get_n_items(each->children) == 0)) {
        return HERO_UI_INVALID;
    }
    if (on == 1) {
        hero_ui_gtk_unfold_over(widget, item);
    }
    row = hero_ui_gtk_tree_row(widget->tree, item);
    if (row == NULL) {
        return HERO_UI_OK;
    }
    hero_ui_mute(1);
    hero_ui_gtk.tree_list_row_set_expanded(row, on == 1 ? 1 : 0);
    widget->tree->chosen = hero_ui_gtk_tree_chosen(widget);
    hero_ui_mute(-1);
    hero_ui_gtk.object_unref(row);
    return HERO_UI_OK;
}

/* -- WHAT THE PERSON DOES TO THE NEW KINDS -------------------------------- */

static int64_t hero_ui_gtk_act(int64_t kind, hero_ui_native *widget, int64_t value, int64_t second, bool usable) {
    if (kind == HERO_UI_EVENT_SELECT && widget->kind == HERO_UI_TABS) {
        if (value < 0 || value >= hero_ui_gtk.notebook_get_n_pages(widget->widget)) {
            return HERO_UI_INVALID;
        }
        if (usable) {
            if (hero_ui_gtk.notebook_get_current_page(widget->widget) == value) {
                hero_ui_tell(HERO_UI_EVENT_SELECT, widget->id, value, 0);
            } else {
                hero_ui_gtk.notebook_set_current_page(widget->widget, (int)value);
            }
        }
        return HERO_UI_OK;
    }
    if (kind == HERO_UI_EVENT_SELECT && widget->kind == HERO_UI_TABLE) {
        if (value >= widget->rows) {
            return HERO_UI_INVALID;
        }
        if (usable) {
            if (value < 0) {
                (void)hero_ui_gtk.selection_model_unselect_all(widget->selection);
            } else {
                (void)hero_ui_gtk.selection_model_select_item(widget->selection, (unsigned)value, second == 1 ? 0 : 1);
            }
        }
        return HERO_UI_OK;
    }
    if (kind == HERO_UI_EVENT_SELECT && widget->kind == HERO_UI_TREE) {
        void *row;

        if (value < 0) {
            if (usable) {
                hero_ui_gtk.single_selection_set_selected(widget->selection, HERO_GTK_INVALID_LIST_POSITION);
            }
            return HERO_UI_OK;
        }
        row = hero_ui_gtk_tree_row(widget->tree, value);
        if (row == NULL) {
            return HERO_UI_INVALID;
        }
        if (usable) {
            if (widget->tree->chosen == value) {
                hero_ui_tell(HERO_UI_EVENT_SELECT, widget->id, value, 0);
            } else {
                hero_ui_gtk.single_selection_set_selected(widget->selection, hero_ui_gtk.tree_list_row_get_position(row));
            }
        }
        hero_ui_gtk.object_unref(row);
        return HERO_UI_OK;
    }
    if (kind == HERO_UI_EVENT_VALUE) {
        int64_t held = hero_ui_between(value, widget->least, widget->most);

        if (usable) {
            widget->split_extent = widget->kind == HERO_UI_SPLIT_ROW ? hero_ui_gtk.widget_get_width(widget->widget) : hero_ui_gtk.widget_get_height(widget->widget);
            if (hero_ui_gtk.paned_get_position(widget->widget) == held) {
                widget->value = held;
                hero_ui_tell(HERO_UI_EVENT_VALUE, widget->id, held, 0);
            } else {
                hero_ui_gtk.paned_set_position(widget->widget, hero_ui_gtk_int(held));
            }
        }
        return HERO_UI_OK;
    }
    if (kind == HERO_UI_EVENT_ACTIVATE && (widget->kind == HERO_UI_LIST || widget->kind == HERO_UI_LIST_MULTIPLE)) {
        void *row;

        if (value < 0 || value >= widget->items) {
            return HERO_UI_INVALID;
        }
        row = hero_ui_gtk.list_box_get_row_at_index(widget->inner, (int)value);
        if (usable && row != NULL) {
            /* A row not chosen is chosen first, as the first click of a
             * double click chooses it. */
            if (!hero_ui_gtk.list_box_row_is_selected(row)) {
                hero_ui_gtk.list_box_unselect_all(widget->inner);
                hero_ui_gtk.list_box_select_row(widget->inner, row);
            }
            (void)hero_ui_gtk.widget_activate(row);
        }
        return HERO_UI_OK;
    }
    if (kind == HERO_UI_EVENT_ACTIVATE && widget->kind == HERO_UI_TABLE) {
        if (value < 0 || value >= widget->rows) {
            return HERO_UI_INVALID;
        }
        if (usable) {
            if (!hero_ui_gtk.selection_model_is_selected(widget->selection, (unsigned)value)) {
                (void)hero_ui_gtk.selection_model_select_item(widget->selection, (unsigned)value, 1);
            }
            hero_ui_gtk.signal_emit_by_name(widget->inner, "activate", (unsigned)value);
        }
        return HERO_UI_OK;
    }
    if (kind == HERO_UI_EVENT_ACTIVATE && widget->kind == HERO_UI_TREE) {
        void *row = hero_ui_gtk_tree_row(widget->tree, value);
        unsigned position;

        if (row == NULL) {
            return HERO_UI_INVALID;
        }
        position = hero_ui_gtk.tree_list_row_get_position(row);
        hero_ui_gtk.object_unref(row);
        if (usable) {
            if (widget->tree->chosen != value) {
                hero_ui_gtk.single_selection_set_selected(widget->selection, position);
            }
            hero_ui_gtk.signal_emit_by_name(widget->inner, "activate", position);
        }
        return HERO_UI_OK;
    }
    if (kind == HERO_UI_EVENT_SUBMIT) {
        if (widget->kind != HERO_UI_TEXT_FIELD) {
            return HERO_UI_INVALID;
        }
        if (usable) {
            /* Return in the field: the signal GTK's Return key emits on the
             * field's text widget, which the field hands on as its own. */
            void *text = hero_ui_gtk.editable_get_delegate(widget->widget);

            hero_ui_gtk.signal_emit_by_name(text != NULL ? text : widget->widget, "activate");
        }
        return HERO_UI_OK;
    }
    if (kind == HERO_UI_EVENT_SORT && widget->kind == HERO_UI_TABLE) {
        bool ascending = true;
        int64_t column;

        if (value < 0 || value >= widget->column_count || (second != 0 && second != 1)) {
            return HERO_UI_INVALID;
        }
        if (usable) {
            column = hero_ui_gtk_sorted_by(widget, &ascending);
            if (column == value && ascending == (second == 1)) {
                hero_ui_tell(HERO_UI_EVENT_SORT, widget->id, value, second);
            } else {
                hero_ui_gtk.column_view_sort_by_column(widget->inner, widget->columns[value], second == 1 ? HERO_GTK_SORT_ASCENDING : HERO_GTK_SORT_DESCENDING);
            }
        }
        return HERO_UI_OK;
    }
    if (kind == HERO_UI_EVENT_UNFOLD && widget->kind == HERO_UI_TREE) {
        hero_ui_gtk_item *each = hero_ui_gtk_item_of(widget->tree, value);
        void *row;

        if (each == NULL || (second != 0 && second != 1) || (!each->foldable && (each->children == NULL || hero_ui_gtk.list_model_get_n_items(each->children) == 0))) {
            return HERO_UI_INVALID;
        }
        row = hero_ui_gtk_tree_row(widget->tree, value);
        if (row == NULL) {
            return HERO_UI_INVALID;
        }
        if (usable && hero_ui_gtk.tree_list_row_get_expanded(row) != (second == 1)) {
            widget->tree->told = false;
            widget->tree->folding = 0;
            hero_ui_gtk.tree_list_row_set_expanded(row, second == 1 ? 1 : 0);
            if (!widget->tree->told) {
                /* Its row was not shown, so no watch of it told the fold. */
                hero_ui_tell(HERO_UI_EVENT_UNFOLD, widget->id, value, second);
            }
            widget->tree->folding = 0;
        }
        hero_ui_gtk.object_unref(row);
        return HERO_UI_OK;
    }
    return HERO_UI_INVALID;
}

/* -- WINDOWS ON THE SCREEN ----------------------------------------------------
 *
 * THE SCREENS are GDK's monitors, in the desktop's points (GDK's
 * application pixels), the X server's primary monitor first where the
 * display is X11, its top-left corner the desktop's origin; a work area is
 * the X11 backend's (`_NET_WORKAREA` or GNOME's per-monitor areas, set by a
 * window manager), else the whole area, Wayland telling a program none.
 *
 * ON X11 a window's frame is read from the X server: its X window's place
 * on the root window, less the frame a window manager draws around it
 * (`_NET_FRAME_EXTENTS`) and the shadow GTK draws inside it
 * (`_GTK_FRAME_EXTENTS`), in pixels over the surface's scale. A window is
 * moved by `XMoveWindow` on its X window, which a window manager reads by
 * the window's gravity: the arm asks once, reads where the frame went, and
 * asks again corrected for what the manager added, until it stands where
 * asked. A place asked while the window is not shown is kept and given
 * once it is mapped. A window's moves are told from the X server's
 * `ConfigureNotify`, read through GDK's `xevent` signal and checked from an
 * idle source, each window's screen before its place.
 *
 * A STATE is GTK's (`gtk_window_maximize` and the rest), read back from the
 * surface's `GdkToplevelState`, whose changes are told as the person's
 * unless the program's own call is bringing the window there. Keeping a
 * window above the others is `_NET_WM_STATE_ABOVE`, asked of the window
 * manager by the client message EWMH names. The app's icon is
 * `gdk_toplevel_set_icon_list` on every window's surface, X11's
 * `_NET_WM_ICON`, given again to each window as it is realized. A modal
 * window is GTK's, `gtk_window_set_modal`, transient for another window of
 * the app's, whose grab keeps the other windows from the person's acts. */

/* The most screens read. */
#define HERO_UI_GTK_SCREENS_MOST 64

/* Xlib's `XClientMessageEvent` inside its `XEvent`, as libX11 1.8.12 lays
 * them out on every 64-bit target: 192 bytes, the window at 32, the message's
 * type at 40, its format at 48, its data at 56. */
typedef union hero_ui_x_event {
    struct {
        int type;
        unsigned long serial;
        int send_event;
        void *display;
        unsigned long window;
        unsigned long message_type;
        int format;
        long data[5];
    } client;
    long pad[24];
} hero_ui_x_event;

_Static_assert(sizeof(hero_ui_x_event) == 192, "XEvent is 192 bytes on a 64-bit target");

/* Xlib's `XWindowAttributes`, 136 bytes, read for its map state at 92. */
typedef union hero_ui_x_attributes {
    unsigned char bytes[136];
    long align;
} hero_ui_x_attributes;

#define HERO_X_MAP_STATE_AT 92
#define HERO_X_IS_VIEWABLE 2
#define HERO_X_REVERT_TO_PARENT 2

typedef struct hero_ui_gtk_rect {
    int64_t x;
    int64_t y;
    int64_t width;
    int64_t height;
} hero_ui_gtk_rect;

typedef struct hero_ui_gtk_screen {
    hero_ui_gtk_rect area;
    hero_ui_gtk_rect work;
    int64_t scale;
    void *monitor;
} hero_ui_gtk_screen;

static const char hero_ui_gtk_wayland_place[] = "Wayland lets no program place or read its own window's position: xdg_toplevel has no such request";
static const char hero_ui_gtk_wayland_top[] = "Wayland lets no program keep its window above every other: xdg_toplevel has no such request";
static const char hero_ui_gtk_wayland_minimized[] = "Wayland lets no program read whether its window is minimized: xdg_toplevel's set_minimized says the client cannot query or undo it";
static const char hero_ui_gtk_wayland_key[] = "Wayland lets no program press a key: GTK 4 makes no key event, and the compositor takes keys from the person's devices alone";
static const char hero_ui_gtk_no_manager[] =
    "no window manager runs on this X display (its root window names none in _NET_SUPPORTING_WM_CHECK), and X11 leaves a window's state and its stacking to one";

/* Xlib's display GTK opened, where the display is X11 and the backend's
 * functions and Xlib's are all found; else NULL. */
static void *hero_ui_gtk_xdisplay(void) {
    void *display = hero_ui_gtk.display_get_default();

    if (display == NULL || hero_ui_gtk.x11_display_get_type == NULL || hero_ui_gtk.x11_display_get_xdisplay == NULL || hero_ui_gtk.x11_display_get_xrootwindow == NULL || hero_ui_gtk.x11_surface_get_xid == NULL ||
        hero_ui_gtk.x11_get_xatom_by_name_for_display == NULL || hero_ui_gtk.x_move_window == NULL || hero_ui_gtk.x_translate_coordinates == NULL || hero_ui_gtk.x_get_window_property == NULL ||
        hero_ui_gtk.x_free == NULL || hero_ui_gtk.x_sync == NULL || hero_ui_gtk.x_send_event == NULL || hero_ui_gtk.x_get_window_attributes == NULL) {
        return NULL;
    }
    if (!hero_ui_gtk.type_check_instance_is_a(display, hero_ui_gtk.x11_display_get_type())) {
        return NULL;
    }
    return hero_ui_gtk.x11_display_get_xdisplay(display);
}

/* `words` where the display is Wayland's; else what GTK's backend there,
 * neither X11 nor Wayland, offers no program. */
static int64_t hero_ui_gtk_not_x11(const char *words) {
    void *display = hero_ui_gtk.display_get_default();

    if (display != NULL && hero_ui_gtk.wayland_display_get_type != NULL && hero_ui_gtk.type_check_instance_is_a(display, hero_ui_gtk.wayland_display_get_type())) {
        return hero_ui_gtk_said_so(HERO_UI_UNSUPPORTED, words);
    }
    return hero_ui_gtk_said_so(HERO_UI_UNSUPPORTED, "GTK's backend on this display is neither X11 nor Wayland, and offers no program this");
}

/* The X atom of `name`. */
static unsigned long hero_ui_gtk_atom(const char *name) {
    return hero_ui_gtk.x11_get_xatom_by_name_for_display(hero_ui_gtk.display_get_default(), name);
}

/* The first `count` 32-bit numbers of property `name` of type `type` on X
 * window `window`, into `into`; false where it holds fewer. */
static bool hero_ui_gtk_x_numbers(void *xd, unsigned long window, const char *name, unsigned long type, long *into, long count) {
    unsigned long actual = 0;
    unsigned long items = 0;
    unsigned long after = 0;
    int format = 0;
    unsigned char *data = NULL;
    bool ok;

    if (hero_ui_gtk.x_get_window_property(xd, window, hero_ui_gtk_atom(name), 0, count, 0, type, &actual, &format, &items, &after, &data) != 0 || data == NULL) {
        return false;
    }
    /* Xlib hands a property of format 32 as C `long`s. */
    ok = actual == type && format == 32 && items >= (unsigned long)count;
    if (ok) {
        memcpy(into, data, (size_t)count * sizeof *into);
    }
    (void)hero_ui_gtk.x_free(data);
    return ok;
}

/* Whether a window manager runs on X display `xd`, by EWMH's check: the
 * root window names a window that names itself. */
static bool hero_ui_gtk_manager_runs(void *xd) {
    unsigned long root = hero_ui_gtk.x11_display_get_xrootwindow(hero_ui_gtk.display_get_default());
    long checked = 0;
    long again = 0;

    return hero_ui_gtk_x_numbers(xd, root, "_NET_SUPPORTING_WM_CHECK", HERO_XA_WINDOW, &checked, 1) && hero_ui_gtk_x_numbers(xd, (unsigned long)checked, "_NET_SUPPORTING_WM_CHECK", HERO_XA_WINDOW, &again, 1) && again == checked;
}

/* Whether the window manager on X display `xd` names `hint` among the hints
 * it supports (`_NET_SUPPORTED`). */
static bool hero_ui_gtk_manager_offers(void *xd, const char *hint) {
    unsigned long root = hero_ui_gtk.x11_display_get_xrootwindow(hero_ui_gtk.display_get_default());
    unsigned long wanted = hero_ui_gtk_atom(hint);
    unsigned long actual = 0;
    unsigned long items = 0;
    unsigned long after = 0;
    int format = 0;
    unsigned char *data = NULL;
    bool found = false;

    if (hero_ui_gtk.x_get_window_property(xd, root, hero_ui_gtk_atom("_NET_SUPPORTED"), 0, 4096, 0, HERO_XA_ATOM, &actual, &format, &items, &after, &data) != 0 || data == NULL) {
        return false;
    }
    for (unsigned long i = 0; actual == HERO_XA_ATOM && format == 32 && i < items && !found; i += 1) {
        long each;

        memcpy(&each, data + i * sizeof each, sizeof each);
        found = (unsigned long)each == wanted;
    }
    (void)hero_ui_gtk.x_free(data);
    return found;
}

/* The screens, at most `most`, the main one first; their count. */
static int64_t hero_ui_gtk_screens_now(hero_ui_gtk_screen *into, int64_t most) {
    void *display = hero_ui_gtk.display_get_default();
    void *monitors = display != NULL ? hero_ui_gtk.display_get_monitors(display) : NULL;
    unsigned count = monitors != NULL ? hero_ui_gtk.list_model_get_n_items(monitors) : 0;
    void *primary = NULL;
    int64_t made = 0;
    int64_t main = 0;
    bool x11 = hero_ui_gtk_xdisplay() != NULL;

    if (x11 && hero_ui_gtk.x11_display_get_primary_monitor != NULL) {
        primary = hero_ui_gtk.x11_display_get_primary_monitor(display);
    }
    for (unsigned i = 0; i < count && made < most; i += 1) {
        void *monitor = hero_ui_gtk.list_model_get_item(monitors, i);
        int area[4] = {0, 0, 0, 0};
        int work[4];

        if (monitor == NULL) {
            continue;
        }
        hero_ui_gtk.monitor_get_geometry(monitor, area);
        memcpy(work, area, sizeof work);
        if (x11 && hero_ui_gtk.x11_monitor_get_workarea != NULL) {
            hero_ui_gtk.x11_monitor_get_workarea(monitor, work);
        }
        into[made].area = (hero_ui_gtk_rect){area[0], area[1], area[2], area[3]};
        into[made].work = (hero_ui_gtk_rect){work[0], work[1], work[2], work[3]};
        if (hero_ui_gtk.monitor_get_scale != NULL) {
            into[made].scale = (int64_t)(hero_ui_gtk.monitor_get_scale(monitor) * 100.0 + 0.5);
        } else {
            into[made].scale = (int64_t)hero_ui_gtk.monitor_get_scale_factor(monitor) * 100;
        }
        into[made].monitor = monitor;
        if (monitor == primary) {
            main = made;
        }
        hero_ui_gtk.object_unref(monitor);
        made += 1;
    }
    for (int64_t i = 0; primary == NULL && i < made; i += 1) {
        /* With no primary monitor named, the one at the desktop's origin. */
        if (into[i].area.x == 0 && into[i].area.y == 0) {
            main = i;
            break;
        }
    }
    if (main > 0) {
        hero_ui_gtk_screen first = into[main];

        memmove(&into[1], &into[0], (size_t)main * sizeof into[0]);
        into[0] = first;
    }
    for (int64_t i = made - 1; i >= 0; i -= 1) {
        /* The desktop's origin is the main screen's top-left corner. */
        into[i].area.x -= into[0].area.x;
        into[i].area.y -= into[0].area.y;
        into[i].work.x -= into[0].area.x;
        into[i].work.y -= into[0].area.y;
        if (i == 0) {
            into[0].area.x = 0;
            into[0].area.y = 0;
        }
    }
    return made;
}

/* The screen rectangle `rect` stands on most, by the area they share; 0
 * where it shares none with any. */
static int64_t hero_ui_gtk_screen_under(const hero_ui_gtk_screen *screens, int64_t count, hero_ui_gtk_rect rect) {
    int64_t best = 0;
    int64_t most = -1;

    for (int64_t i = 0; i < count; i += 1) {
        const hero_ui_gtk_rect *area = &screens[i].area;
        int64_t wide = (rect.x + rect.width < area->x + area->width ? rect.x + rect.width : area->x + area->width) - (rect.x > area->x ? rect.x : area->x);
        int64_t high = (rect.y + rect.height < area->y + area->height ? rect.y + rect.height : area->y + area->height) - (rect.y > area->y ? rect.y : area->y);
        int64_t shared = wide > 0 && high > 0 ? wide * high : 0;

        if (shared > most) {
            best = i;
            most = shared;
        }
    }
    return best;
}

/* Window `window`'s surface, or NULL where it was never realized. */
static void *hero_ui_gtk_surface(const hero_ui_native *window) {
    return window->widget != NULL ? hero_ui_gtk.native_get_surface(window->widget) : NULL;
}

/* Whether window `window`'s X window is viewable, mapped with every window
 * over it. */
static bool hero_ui_gtk_viewable(void *data) {
    hero_ui_native *window = data;
    void *xd = hero_ui_gtk_xdisplay();
    void *surface = hero_ui_gtk_surface(window);
    hero_ui_x_attributes attributes;
    int state;

    if (xd == NULL || surface == NULL) {
        return false;
    }
    memset(&attributes, 0, sizeof attributes);
    if (hero_ui_gtk.x_get_window_attributes(xd, hero_ui_gtk.x11_surface_get_xid(surface), &attributes) == 0) {
        return false;
    }
    memcpy(&state, attributes.bytes + HERO_X_MAP_STATE_AT, sizeof state);
    return state == HERO_X_IS_VIEWABLE;
}

/* The state window `window` stands in, as GDK last read it. */
static int64_t hero_ui_gtk_state_of(const hero_ui_native *window) {
    void *surface = hero_ui_gtk_surface(window);
    unsigned flags;

    if (surface == NULL) {
        return window->asked_state != 0 ? window->asked_state : HERO_UI_STATE_NORMAL;
    }
    flags = hero_ui_gtk.toplevel_get_state(surface);
    if ((flags & HERO_GDK_TOPLEVEL_STATE_MINIMIZED) != 0) {
        return HERO_UI_STATE_MINIMIZED;
    }
    if ((flags & HERO_GDK_TOPLEVEL_STATE_FULLSCREEN) != 0) {
        return HERO_UI_STATE_FULL_SCREEN;
    }
    if ((flags & HERO_GDK_TOPLEVEL_STATE_MAXIMIZED) != 0) {
        return HERO_UI_STATE_MAXIMIZED;
    }
    return HERO_UI_STATE_NORMAL;
}

/* Window `window`'s frame in the desktop's pixels and the scale of its
 * surface; false where it has no X window. */
static bool hero_ui_gtk_x_frame(const hero_ui_native *window, hero_ui_gtk_rect *frame, int *scale) {
    void *xd = hero_ui_gtk_xdisplay();
    void *surface = hero_ui_gtk_surface(window);
    unsigned long xid;
    unsigned long child = 0;
    int x = 0;
    int y = 0;
    long managed[4] = {0, 0, 0, 0};
    long shadow[4] = {0, 0, 0, 0};

    if (xd == NULL || surface == NULL) {
        return false;
    }
    xid = hero_ui_gtk.x11_surface_get_xid(surface);
    if (!hero_ui_gtk.x_translate_coordinates(xd, xid, hero_ui_gtk.x11_display_get_xrootwindow(hero_ui_gtk.display_get_default()), 0, 0, &x, &y, &child)) {
        return false;
    }
    *scale = hero_ui_gtk.surface_get_scale_factor(surface);
    if (*scale < 1) {
        *scale = 1;
    }
    (void)hero_ui_gtk_x_numbers(xd, xid, "_NET_FRAME_EXTENTS", HERO_XA_CARDINAL, managed, 4);
    (void)hero_ui_gtk_x_numbers(xd, xid, "_GTK_FRAME_EXTENTS", HERO_XA_CARDINAL, shadow, 4);
    frame->x = (int64_t)x + shadow[0] - managed[0];
    frame->y = (int64_t)y + shadow[2] - managed[2];
    frame->width = (int64_t)hero_ui_gtk.surface_get_width(surface) * *scale - shadow[0] - shadow[1] + managed[0] + managed[1];
    frame->height = (int64_t)hero_ui_gtk.surface_get_height(surface) * *scale - shadow[2] - shadow[3] + managed[2] + managed[3];
    return true;
}

/* Window `window`'s frame in the desktop's points, the screen it stands on
 * most and its place there; an estimate from its content where it has no X
 * window yet, at the place the program asked. */
static void hero_ui_gtk_frame_points(const hero_ui_native *window, const hero_ui_gtk_screen *screens, int64_t count, hero_ui_gtk_rect *frame, int64_t *screen) {
    int scale = 1;

    if (hero_ui_gtk_x_frame(window, frame, &scale)) {
        frame->x /= scale;
        frame->y /= scale;
        frame->width /= scale;
        frame->height /= scale;
    } else {
        frame->x = 0;
        frame->y = 0;
        frame->width = window->content_width;
        frame->height = window->content_height;
    }
    if (window->want_placed && window->want_screen < count) {
        frame->x = screens[window->want_screen].area.x + window->want_x;
        frame->y = screens[window->want_screen].area.y + window->want_y;
    }
    *screen = hero_ui_gtk_screen_under(screens, count, *frame);
}

/* What `hero_ui_gtk_moved` waits for. */
typedef struct hero_ui_gtk_move {
    hero_ui_native *window;
    hero_ui_gtk_rect before;
    int64_t x;
    int64_t y;
} hero_ui_gtk_move;

/* Whether the frame of the move `data` waits for left where it stood. */
static bool hero_ui_gtk_moved(void *data) {
    hero_ui_gtk_move *move = data;
    hero_ui_gtk_rect now;
    int scale = 1;

    return hero_ui_gtk_x_frame(move->window, &now, &scale) && (now.x != move->before.x || now.y != move->before.y || (now.x == move->x && now.y == move->y));
}

/* Moves window `window`'s frame to `x`, `y` in the desktop's points, as
 * this part's words say; the person's move told where `person`, else the
 * window's moves kept quiet until it stands there. */
static int64_t hero_ui_gtk_move_to(hero_ui_native *window, int64_t x, int64_t y, bool person) {
    void *xd = hero_ui_gtk_xdisplay();
    void *surface = hero_ui_gtk_surface(window);
    hero_ui_gtk_move move = {window, {0, 0, 0, 0}, 0, 0};
    int64_t ask_x;
    int64_t ask_y;
    int scale = 1;
    bool there = false;

    if (xd == NULL || surface == NULL || !hero_ui_gtk_x_frame(window, &move.before, &scale)) {
        return hero_ui_gtk_said_so(HERO_UI_OTHER, "the window has no X window to move");
    }
    move.x = x * scale;
    move.y = y * scale;
    window->quiet = !person;
    if (!window->move_known) {
        int client_x = 0;
        int client_y = 0;
        unsigned long child = 0;

        /* A window manager reads a move by the window's gravity, which
         * ICCCM puts at the frame's corner; with none, the X window itself
         * stands where it is moved. */
        (void)hero_ui_gtk.x_translate_coordinates(xd, hero_ui_gtk.x11_surface_get_xid(surface), hero_ui_gtk.x11_display_get_xrootwindow(hero_ui_gtk.display_get_default()), 0, 0, &client_x, &client_y, &child);
        window->move_dx = hero_ui_gtk_manager_runs(xd) ? 0 : client_x - move.before.x;
        window->move_dy = hero_ui_gtk_manager_runs(xd) ? 0 : client_y - move.before.y;
    }
    ask_x = move.x + window->move_dx;
    ask_y = move.y + window->move_dy;
    for (int attempt = 0; attempt < 3 && !there; attempt += 1) {
        hero_ui_gtk_rect now;

        if (move.before.x == move.x && move.before.y == move.y) {
            there = true;
            break;
        }
        (void)hero_ui_gtk.x_move_window(xd, hero_ui_gtk.x11_surface_get_xid(surface), (int)hero_ui_between(ask_x, INT32_MIN / 2, INT32_MAX / 2), (int)hero_ui_between(ask_y, INT32_MIN / 2, INT32_MAX / 2));
        (void)hero_ui_gtk.x_sync(xd, 0);
        (void)hero_ui_gtk_spin(1000, hero_ui_gtk_moved, &move);
        if (!hero_ui_gtk_x_frame(window, &now, &scale)) {
            break;
        }
        there = now.x == move.x && now.y == move.y;
        /* The window manager put the frame off by what it adds: asked
         * again, corrected by that much, and the correction kept for the
         * window's next move. */
        ask_x -= now.x - move.x;
        ask_y -= now.y - move.y;
        window->move_dx = ask_x - move.x;
        window->move_dy = ask_y - move.y;
        window->move_known = true;
        move.before = now;
    }
    if (!person) {
        hero_ui_gtk_screen screens[HERO_UI_GTK_SCREENS_MOST];
        int64_t count = hero_ui_gtk_screens_now(screens, HERO_UI_GTK_SCREENS_MOST);
        hero_ui_gtk_rect frame;
        int64_t screen = 0;

        /* What the program set is no move of the person's. */
        (void)hero_ui_gtk_spin(0, NULL, NULL);
        hero_ui_gtk_frame_points(window, screens, count, &frame, &screen);
        window->told_screen = screen;
        window->told_x = frame.x - (count > 0 ? screens[screen].area.x : 0);
        window->told_y = frame.y - (count > 0 ? screens[screen].area.y : 0);
        window->placed_known = true;
        window->quiet = false;
    }
    return there ? HERO_UI_OK : hero_ui_gtk_said_so(HERO_UI_OTHER, "the window manager did not put the window where it was asked within three seconds");
}

/* Asks the window manager to keep window `window` above every other, or
 * not, by EWMH's `_NET_WM_STATE` client message. */
static void hero_ui_gtk_send_above(hero_ui_native *window) {
    void *xd = hero_ui_gtk_xdisplay();
    void *surface = hero_ui_gtk_surface(window);
    hero_ui_x_event event;

    if (xd == NULL || surface == NULL) {
        return;
    }
    memset(&event, 0, sizeof event);
    event.client.type = HERO_X_CLIENT_MESSAGE;
    event.client.send_event = 1;
    event.client.window = hero_ui_gtk.x11_surface_get_xid(surface);
    event.client.message_type = hero_ui_gtk_atom("_NET_WM_STATE");
    event.client.format = 32;
    event.client.data[0] = window->on_top ? 1 : 0;
    event.client.data[1] = (long)hero_ui_gtk_atom("_NET_WM_STATE_ABOVE");
    event.client.data[2] = 0;
    /* 1: the request is an application's. */
    event.client.data[3] = 1;
    (void)hero_ui_gtk.x_send_event(xd, hero_ui_gtk.x11_display_get_xrootwindow(hero_ui_gtk.display_get_default()), 0, HERO_X_SUBSTRUCTURE_MASKS, &event);
    (void)hero_ui_gtk.x_sync(xd, 0);
}

/* Waits up to two seconds for window `window`, shown, to be viewable, and
 * gives it the place the program asked while it was not. */
static void hero_ui_gtk_settle(hero_ui_native *window) {
    if (!window->visible || hero_ui_gtk_xdisplay() == NULL || hero_ui_gtk_state_of(window) == HERO_UI_STATE_MINIMIZED) {
        return;
    }
    (void)hero_ui_gtk_spin(2000, hero_ui_gtk_viewable, window);
    if (window->want_placed && hero_ui_gtk_viewable(window)) {
        hero_ui_gtk_screen screens[HERO_UI_GTK_SCREENS_MOST];
        int64_t count = hero_ui_gtk_screens_now(screens, HERO_UI_GTK_SCREENS_MOST);

        window->want_placed = false;
        if (window->want_screen < count) {
            (void)hero_ui_gtk_move_to(window, screens[window->want_screen].area.x + window->want_x, screens[window->want_screen].area.y + window->want_y, false);
        }
    }
}

/* Gives window `data`, mapped a moment ago, the place and the stacking the
 * program asked while it was not shown. */
static int hero_ui_gtk_after_map(void *data) {
    hero_ui_native *window = hero_ui_gtk_window((int64_t)(intptr_t)data);

    if (window != NULL) {
        hero_ui_gtk_settle(window);
        if (window->on_top) {
            hero_ui_gtk_send_above(window);
        }
        if (hero_ui_gtk_undocked) {
            hero_ui_gtk_send_docked(window);
        }
    }
    return 0;
}

/* Gives window `window`'s surface the app's icon, or none. */
static void hero_ui_gtk_give_icon(const hero_ui_native *window) {
    void *surface = hero_ui_gtk_surface(window);
    void *icons;

    if (surface == NULL) {
        return;
    }
    icons = hero_ui_gtk_icon != NULL ? hero_ui_gtk.list_append(NULL, hero_ui_gtk_icon) : NULL;
    hero_ui_gtk.toplevel_set_icon_list(surface, icons);
    if (icons != NULL) {
        hero_ui_gtk.list_free(icons);
    }
}

static void hero_ui_gtk_realized(void *widget, void *data) {
    hero_ui_native *window = hero_ui_gtk_of(data, widget);

    if (window != NULL && window->kind == HERO_UI_WINDOW && hero_ui_gtk_icon != NULL) {
        hero_ui_gtk_give_icon(window);
    }
}

static void hero_ui_gtk_mapped(void *widget, void *data) {
    hero_ui_native *window = hero_ui_gtk_of(data, widget);

    if (window == NULL || window->kind != HERO_UI_WINDOW) {
        return;
    }
    if (!window->focus_given) {
        window->focus_given = true;
        hero_ui_gtk_first_focus(window);
    }
    if (window->want_placed || window->on_top || hero_ui_gtk_undocked) {
        (void)hero_ui_gtk.idle_add(hero_ui_gtk_after_map, data);
    }
}

/* Checks each watched window's screen and place against what was told of
 * them, from an idle source after the X server moved a window, and tells
 * what the person changed: its screen before its place. */
static int hero_ui_gtk_check_places(void *data) {
    hero_ui_gtk_screen screens[HERO_UI_GTK_SCREENS_MOST];
    int64_t count = hero_ui_gtk_screens_now(screens, HERO_UI_GTK_SCREENS_MOST);

    (void)data;
    hero_ui_gtk_places_due = false;
    for (size_t at = 0; at < hero_ui_map_room(); at += 1) {
        hero_ui_native *window = hero_ui_at(at);
        hero_ui_gtk_rect frame;
        int64_t screen = 0;
        int64_t x;
        int64_t y;

        if (window == NULL || window->kind != HERO_UI_WINDOW || !window->watched || window->quiet || !hero_ui_gtk_viewable(window) || count == 0) {
            continue;
        }
        hero_ui_gtk_frame_points(window, screens, count, &frame, &screen);
        x = frame.x - screens[screen].area.x;
        y = frame.y - screens[screen].area.y;
        if (window->placed_known && screen != window->told_screen) {
            hero_ui_tell(HERO_UI_EVENT_SCREEN, window->id, screen, 0);
        }
        if (window->placed_known && (screen != window->told_screen || x != window->told_x || y != window->told_y)) {
            hero_ui_tell(HERO_UI_EVENT_MOVE, window->id, x, y);
        }
        window->told_screen = screen;
        window->told_x = x;
        window->told_y = y;
        window->placed_known = true;
    }
    return 0;
}

/* An X event GDK read: a window configured queues a check of the places. */
static int hero_ui_gtk_x_event(void *display, void *event, void *data) {
    int type;

    (void)display;
    (void)data;
    memcpy(&type, event, sizeof type);
    if (type == HERO_X_CONFIGURE_NOTIFY && !hero_ui_gtk_places_due) {
        hero_ui_gtk_places_due = true;
        (void)hero_ui_gtk.idle_add(hero_ui_gtk_check_places, NULL);
    }
    return 0;
}

/* Window `data`'s surface changed its state: told where the person changed
 * it, never while the program's own call brings it there. */
static void hero_ui_gtk_restated(void *surface, void *spec, void *data) {
    hero_ui_native *window = hero_ui_gtk_window((int64_t)(intptr_t)data);
    int64_t state;

    (void)spec;
    if (window == NULL || !window->watched || hero_ui_gtk_surface(window) != surface) {
        return;
    }
    state = hero_ui_gtk_state_of(window);
    if (state == window->told_state) {
        return;
    }
    window->told_state = state;
    if (!window->quiet) {
        hero_ui_tell(HERO_UI_EVENT_STATE, window->id, state, 0);
    }
}

/* Window `data`'s surface entered monitor `monitor`, away from X11: its new
 * screen told. */
static void hero_ui_gtk_entered(void *surface, void *monitor, void *data) {
    hero_ui_native *window = hero_ui_gtk_window((int64_t)(intptr_t)data);
    hero_ui_gtk_screen screens[HERO_UI_GTK_SCREENS_MOST];
    int64_t count = hero_ui_gtk_screens_now(screens, HERO_UI_GTK_SCREENS_MOST);

    if (window == NULL || !window->watched || hero_ui_gtk_surface(window) != surface) {
        return;
    }
    for (int64_t i = 0; i < count; i += 1) {
        if (screens[i].monitor == monitor && i != window->told_screen) {
            window->told_screen = i;
            hero_ui_tell(HERO_UI_EVENT_SCREEN, window->id, i, 0);
        }
    }
}

int64_t hero_ui_arm_watch(int64_t id) {
    hero_ui_native *window = hero_ui_gtk_window(id);
    void *surface;

    if (window == NULL || window->watched) {
        return HERO_UI_OK;
    }
    surface = hero_ui_gtk_surface(window);
    if (surface == NULL) {
        return HERO_UI_OK;
    }
    window->watched = true;
    window->told_state = hero_ui_gtk_state_of(window);
    hero_ui_gtk_connect(surface, "notify::state", (hero_ui_gtk_callback)hero_ui_gtk_restated, id);
    if (hero_ui_gtk_xdisplay() != NULL) {
        if (!hero_ui_gtk_xevents) {
            (void)hero_ui_gtk.signal_connect_data(hero_ui_gtk.display_get_default(), "xevent", (hero_ui_gtk_callback)hero_ui_gtk_x_event, NULL, NULL, 0);
            hero_ui_gtk_xevents = true;
        }
    } else {
        hero_ui_gtk_connect(surface, "enter-monitor", (hero_ui_gtk_callback)hero_ui_gtk_entered, id);
    }
    return HERO_UI_OK;
}

int64_t hero_ui_arm_screens(int64_t *values, int64_t count, int64_t *screens) {
    hero_ui_gtk_screen found[HERO_UI_GTK_SCREENS_MOST];
    int64_t made = hero_ui_gtk_screens_now(found, HERO_UI_GTK_SCREENS_MOST);

    *screens = made;
    if (made == 0) {
        return hero_ui_gtk_said_so(HERO_UI_OTHER, "GDK lists no monitor on this display");
    }
    if (made * HERO_UI_SCREEN_FIELDS > count) {
        return HERO_UI_OK;
    }
    for (int64_t i = 0; i < made; i += 1) {
        int64_t *at = &values[i * HERO_UI_SCREEN_FIELDS];

        at[HERO_UI_SCREEN_LEFT] = found[i].area.x;
        at[HERO_UI_SCREEN_TOP] = found[i].area.y;
        at[HERO_UI_SCREEN_WIDTH] = found[i].area.width;
        at[HERO_UI_SCREEN_HEIGHT] = found[i].area.height;
        at[HERO_UI_SCREEN_WORK_LEFT] = found[i].work.x;
        at[HERO_UI_SCREEN_WORK_TOP] = found[i].work.y;
        at[HERO_UI_SCREEN_WORK_WIDTH] = found[i].work.width;
        at[HERO_UI_SCREEN_WORK_HEIGHT] = found[i].work.height;
        at[HERO_UI_SCREEN_SCALE] = found[i].scale;
    }
    return HERO_UI_OK;
}

/* Window `id` of the native side, or NULL with `*kind` the answer. */
static hero_ui_native *hero_ui_gtk_own_window(int64_t id, int64_t *kind) {
    hero_ui_native *found = hero_ui_find(id);

    if (found == NULL) {
        *kind = HERO_UI_NOT_FOUND;
        return NULL;
    }
    if (found->kind != HERO_UI_WINDOW) {
        *kind = HERO_UI_INVALID;
        return NULL;
    }
    return found;
}

int64_t hero_ui_arm_frame_of(int64_t id, int64_t *screen, int64_t *x, int64_t *y, int64_t *width, int64_t *height) {
    int64_t kind = HERO_UI_OK;
    hero_ui_native *window = hero_ui_gtk_own_window(id, &kind);
    hero_ui_gtk_screen screens[HERO_UI_GTK_SCREENS_MOST];
    int64_t count;
    hero_ui_gtk_rect frame;

    if (window == NULL) {
        return kind;
    }
    if (hero_ui_gtk_xdisplay() == NULL) {
        return hero_ui_gtk_not_x11(hero_ui_gtk_wayland_place);
    }
    hero_ui_gtk_settle(window);
    count = hero_ui_gtk_screens_now(screens, HERO_UI_GTK_SCREENS_MOST);
    if (count == 0) {
        return hero_ui_gtk_said_so(HERO_UI_OTHER, "GDK lists no monitor on this display");
    }
    hero_ui_gtk_frame_points(window, screens, count, &frame, screen);
    *x = frame.x - screens[*screen].area.x;
    *y = frame.y - screens[*screen].area.y;
    *width = frame.width;
    *height = frame.height;
    return HERO_UI_OK;
}

int64_t hero_ui_arm_set_position(int64_t id, int64_t screen, int64_t x, int64_t y, int64_t person) {
    int64_t kind = HERO_UI_OK;
    hero_ui_native *window = hero_ui_gtk_own_window(id, &kind);
    hero_ui_gtk_screen screens[HERO_UI_GTK_SCREENS_MOST];
    int64_t count;

    if (window == NULL) {
        return kind;
    }
    if (hero_ui_gtk_xdisplay() == NULL) {
        return hero_ui_gtk_not_x11(hero_ui_gtk_wayland_place);
    }
    count = hero_ui_gtk_screens_now(screens, HERO_UI_GTK_SCREENS_MOST);
    if (screen >= count) {
        return HERO_UI_INVALID;
    }
    hero_ui_gtk_settle(window);
    if (!window->visible || !hero_ui_gtk_viewable(window)) {
        /* Given once the window is mapped (`hero_ui_gtk_after_map`). */
        window->want_placed = true;
        window->want_screen = screen;
        window->want_x = x;
        window->want_y = y;
        return HERO_UI_OK;
    }
    window->want_placed = false;
    return hero_ui_gtk_move_to(window, screens[screen].area.x + x, screens[screen].area.y + y, person == 1);
}

int64_t hero_ui_arm_center(int64_t id, int64_t over) {
    int64_t kind = HERO_UI_OK;
    hero_ui_native *window = hero_ui_gtk_own_window(id, &kind);
    hero_ui_native *anchor = NULL;
    hero_ui_gtk_screen screens[HERO_UI_GTK_SCREENS_MOST];
    int64_t count;
    hero_ui_gtk_rect frame;
    hero_ui_gtk_rect around;
    hero_ui_gtk_rect work;
    int64_t screen = 0;
    int64_t x;
    int64_t y;

    if (window == NULL) {
        return kind;
    }
    if (over != 0) {
        anchor = hero_ui_gtk_own_window(over, &kind);
        if (anchor == NULL) {
            return kind;
        }
    }
    if (hero_ui_gtk_xdisplay() == NULL) {
        return hero_ui_gtk_not_x11(hero_ui_gtk_wayland_place);
    }
    hero_ui_gtk_settle(window);
    count = hero_ui_gtk_screens_now(screens, HERO_UI_GTK_SCREENS_MOST);
    if (count == 0) {
        return hero_ui_gtk_said_so(HERO_UI_OTHER, "GDK lists no monitor on this display");
    }
    hero_ui_gtk_frame_points(window, screens, count, &frame, &screen);
    if (anchor != NULL) {
        hero_ui_gtk_settle(anchor);
        hero_ui_gtk_frame_points(anchor, screens, count, &around, &screen);
    } else {
        around = screens[screen].work;
    }
    work = screens[screen].work;
    x = around.x + (around.width - frame.width) / 2;
    y = around.y + (around.height - frame.height) / 2;
    /* Within the work area as far as the window's size allows. */
    x = x + frame.width > work.x + work.width ? work.x + work.width - frame.width : x;
    y = y + frame.height > work.y + work.height ? work.y + work.height - frame.height : y;
    x = x < work.x ? work.x : x;
    y = y < work.y ? work.y : y;
    if (!window->visible || !hero_ui_gtk_viewable(window)) {
        window->want_placed = true;
        window->want_screen = screen;
        window->want_x = x - screens[screen].area.x;
        window->want_y = y - screens[screen].area.y;
        return HERO_UI_OK;
    }
    return hero_ui_gtk_move_to(window, x, y, false);
}

/* Waits, up to a second, for window `window`'s frame to read the same
 * twice 50 ms apart. */
static void hero_ui_gtk_still(const hero_ui_native *window) {
    hero_ui_gtk_rect before = {0, 0, 0, 0};
    int scale = 1;

    (void)hero_ui_gtk_x_frame(window, &before, &scale);
    for (int turn = 0; turn < 20; turn += 1) {
        hero_ui_gtk_rect now = {0, 0, 0, 0};

        (void)hero_ui_gtk_spin(50, NULL, NULL);
        (void)hero_ui_gtk_x_frame(window, &now, &scale);
        if (now.x == before.x && now.y == before.y && now.width == before.width && now.height == before.height) {
            return;
        }
        before = now;
    }
}

/* What `hero_ui_gtk_reached` waits for. */
typedef struct hero_ui_gtk_goal {
    hero_ui_native *window;
    int64_t state;
} hero_ui_gtk_goal;

static bool hero_ui_gtk_reached(void *data) {
    hero_ui_gtk_goal *goal = data;

    return hero_ui_gtk_state_of(goal->window) == goal->state;
}

/* Whether the window X11's focus is in is another program's (defect 3289):
 * the `_NET_WM_PID` of the focus window, or of the nearest window above it
 * that names one, read against this process. False on Wayland, which names
 * no program in front to a client; where the focus is none or the
 * pointer's root; where no window up to the root names a process; and
 * where the one named is this program. */
static bool hero_ui_gtk_other_in_front(void *xd) {
    unsigned long at = 0;
    int revert = 0;

    if (xd == NULL || hero_ui_gtk.x_get_input_focus == NULL || hero_ui_gtk.x_query_tree == NULL || hero_ui_gtk.x_get_window_property == NULL) {
        return false;
    }
    (void)hero_ui_gtk.x_get_input_focus(xd, &at, &revert);
    for (int depth = 0; at > 1 && depth < 16; depth += 1) {
        unsigned long root = 0;
        unsigned long parent = 0;
        unsigned long *children = NULL;
        unsigned count = 0;
        long pid = 0;

        if (hero_ui_gtk_x_numbers(xd, at, "_NET_WM_PID", HERO_XA_CARDINAL, &pid, 1)) {
            return pid > 0 && (pid_t)pid != getpid();
        }
        if (!hero_ui_gtk.x_query_tree(xd, at, &root, &parent, &children, &count)) {
            return false;
        }
        if (children != NULL) {
            (void)hero_ui_gtk.x_free(children);
        }
        at = parent == root ? 0 : parent;
    }
    return false;
}

int64_t hero_ui_arm_set_state(int64_t id, int64_t state, int64_t person) {
    int64_t kind = HERO_UI_OK;
    hero_ui_native *window = hero_ui_gtk_own_window(id, &kind);
    void *xd;
    int64_t now;
    hero_ui_gtk_goal goal;
    bool reached;

    if (window == NULL) {
        return kind;
    }
    xd = hero_ui_gtk_xdisplay();
    if (xd != NULL && !hero_ui_gtk_manager_runs(xd)) {
        return hero_ui_gtk_said_so(HERO_UI_UNSUPPORTED, hero_ui_gtk_no_manager);
    }
    hero_ui_gtk_settle(window);
    now = hero_ui_gtk_state_of(window);
    window->asked_state = state;
    if (now == state) {
        return HERO_UI_OK;
    }
    window->quiet = person != 1;
    if (now == HERO_UI_STATE_MINIMIZED) {
        hero_ui_gtk.window_unminimize(window->widget);
    }
    if (now == HERO_UI_STATE_FULL_SCREEN && state != HERO_UI_STATE_MINIMIZED) {
        hero_ui_gtk.window_unfullscreen(window->widget);
    }
    if (now == HERO_UI_STATE_MAXIMIZED && state != HERO_UI_STATE_MINIMIZED) {
        hero_ui_gtk.window_unmaximize(window->widget);
    }
    if (state == HERO_UI_STATE_MINIMIZED) {
        hero_ui_gtk.window_minimize(window->widget);
    } else if (state == HERO_UI_STATE_MAXIMIZED) {
        hero_ui_gtk.window_maximize(window->widget);
    } else if (state == HERO_UI_STATE_FULL_SCREEN) {
        hero_ui_gtk.window_fullscreen(window->widget);
    }
    if (xd == NULL && state == HERO_UI_STATE_MINIMIZED) {
        /* Wayland tells no program its window was minimized. */
        window->quiet = false;
        return HERO_UI_OK;
    }
    goal.window = window;
    goal.state = state;
    reached = hero_ui_gtk_spin(5000, hero_ui_gtk_reached, &goal);
    if (reached && state != HERO_UI_STATE_MINIMIZED) {
        /* The window manager names the state before it gives the window
         * its new size: waited for until its frame stands still. */
        hero_ui_gtk_still(window);
    }
    if (window->quiet) {
        window->told_state = hero_ui_gtk_state_of(window);
        window->quiet = false;
    }
    if (reached) {
        return HERO_UI_OK;
    }
    /* Another program in front is a kind of its own, as on macOS and
     * Windows (defect 3289). */
    if (hero_ui_gtk_other_in_front(xd)) {
        return hero_ui_gtk_said_so(HERO_UI_BEHIND, "the window manager kept another program's window in front and did not bring the window to that state within five seconds");
    }
    return hero_ui_gtk_said_so(HERO_UI_OTHER, "the window manager did not bring the window to that state within five seconds");
}

int64_t hero_ui_arm_state(int64_t id, int64_t *state) {
    int64_t kind = HERO_UI_OK;
    hero_ui_native *window = hero_ui_gtk_own_window(id, &kind);

    if (window == NULL) {
        return kind;
    }
    *state = hero_ui_gtk_state_of(window);
    if (hero_ui_gtk_xdisplay() == NULL && *state == HERO_UI_STATE_NORMAL && window->asked_state == HERO_UI_STATE_MINIMIZED) {
        return hero_ui_gtk_not_x11(hero_ui_gtk_wayland_minimized);
    }
    return HERO_UI_OK;
}

/* Whether window `data`'s frame extents read as framed, `true`, or bare. */
static bool hero_ui_gtk_framed_now(void *data) {
    hero_ui_native *window = data;
    void *xd = hero_ui_gtk_xdisplay();
    void *surface = hero_ui_gtk_surface(window);
    long managed[4] = {0, 0, 0, 0};
    bool framed;

    if (xd == NULL || surface == NULL) {
        return true;
    }
    (void)hero_ui_gtk_x_numbers(xd, hero_ui_gtk.x11_surface_get_xid(surface), "_NET_FRAME_EXTENTS", HERO_XA_CARDINAL, managed, 4);
    framed = managed[0] + managed[1] + managed[2] + managed[3] > 0;
    return framed == window->want_framed;
}

/* Whether window `data`'s surface reads as kept above, as asked. */
static bool hero_ui_gtk_above_now(void *data) {
    hero_ui_native *window = data;
    void *surface = hero_ui_gtk_surface(window);

    return surface != NULL && ((hero_ui_gtk.toplevel_get_state(surface) & HERO_GDK_TOPLEVEL_STATE_ABOVE) != 0) == window->on_top;
}

int64_t hero_ui_arm_window_set(int64_t id, int64_t which, int64_t value) {
    int64_t kind = HERO_UI_OK;
    hero_ui_native *window = hero_ui_gtk_own_window(id, &kind);
    void *xd = hero_ui_gtk_xdisplay();

    if (window == NULL) {
        return kind;
    }
    switch (which) {
    case HERO_UI_WINDOW_SET_ON_TOP:
        if (xd == NULL) {
            return hero_ui_gtk_not_x11(hero_ui_gtk_wayland_top);
        }
        if (!hero_ui_gtk_manager_runs(xd)) {
            return hero_ui_gtk_said_so(HERO_UI_UNSUPPORTED, hero_ui_gtk_no_manager);
        }
        if (!hero_ui_gtk_manager_offers(xd, "_NET_WM_STATE_ABOVE")) {
            return hero_ui_gtk_said_so(HERO_UI_UNSUPPORTED, "the window manager running here does not offer _NET_WM_STATE_ABOVE, which keeps a window above every other");
        }
        window->on_top = value == 1;
        hero_ui_gtk_settle(window);
        if (hero_ui_gtk_viewable(window)) {
            hero_ui_gtk_send_above(window);
            (void)hero_ui_gtk_spin(1000, hero_ui_gtk_above_now, window);
        }
        return HERO_UI_OK;
    case HERO_UI_WINDOW_SET_FRAMED:
        if (hero_ui_gtk_state_of(window) == HERO_UI_STATE_FULL_SCREEN) {
            return hero_ui_gtk_said_so(HERO_UI_OTHER, "a window in full screen has no frame to give or take");
        }
        hero_ui_gtk.window_set_decorated(window->widget, value == 1 ? 1 : 0);
        if (xd != NULL && hero_ui_gtk_manager_runs(xd) && hero_ui_gtk_viewable(window)) {
            /* The window manager draws the frame: waited for, so a frame
             * read next reads it as it now stands. */
            window->want_framed = value == 1;
            (void)hero_ui_gtk_spin(1000, hero_ui_gtk_framed_now, window);
        }
        return HERO_UI_OK;
    case HERO_UI_WINDOW_SET_OPACITY:
        hero_ui_gtk.widget_set_opacity(window->widget, (double)value / 255.0);
        return HERO_UI_OK;
    case HERO_UI_WINDOW_SET_BACKDROP:
        if (value == HERO_UI_BACKDROP_NONE) {
            return HERO_UI_OK;
        }
        return hero_ui_gtk_said_so(HERO_UI_UNSUPPORTED, "GTK 4 offers no translucent material behind a window: a see-through background drawn by CSS is not the system's blur");
    default:
        if (value == 1) {
            hero_ui_native *other = NULL;
            char words[HERO_UI_WORDS_MOST];

            if (hero_ui_gtk_modal != 0 && hero_ui_gtk_modal != id) {
                (void)snprintf(words, sizeof words, "window %lld is modal already, and one window is modal at a time", (long long)hero_ui_gtk_modal);
                return hero_ui_gtk_said_so(HERO_UI_OTHER, words);
            }
            for (size_t at = 0; at < hero_ui_map_room() && other == NULL; at += 1) {
                hero_ui_native *each = hero_ui_at(at);

                other = each != NULL && each->kind == HERO_UI_WINDOW && each->id != id && each->visible ? each : NULL;
            }
            hero_ui_gtk.window_set_transient_for(window->widget, other != NULL ? other->widget : NULL);
            hero_ui_gtk.window_set_modal(window->widget, 1);
            if (window->visible) {
                hero_ui_gtk.window_present(window->widget);
            }
            hero_ui_gtk_modal = id;
        } else if (hero_ui_gtk_modal == id) {
            hero_ui_gtk.window_set_modal(window->widget, 0);
            hero_ui_gtk.window_set_transient_for(window->widget, NULL);
            hero_ui_gtk_modal = 0;
        }
        return HERO_UI_OK;
    }
}

int64_t hero_ui_arm_set_icon(const uint8_t *rgba, int64_t width, int64_t height) {
    void *texture = NULL;

    if (width > 0 && height > 0) {
        void *bytes = hero_ui_gtk.bytes_new(rgba, (size_t)(width * height * 4));

        texture = bytes != NULL && width <= INT32_MAX / 4 && height <= INT32_MAX ? hero_ui_gtk.memory_texture_new((int)width, (int)height, HERO_GDK_MEMORY_R8G8B8A8, bytes, (size_t)width * 4) : NULL;
        if (bytes != NULL) {
            hero_ui_gtk.bytes_unref(bytes);
        }
        if (texture == NULL) {
            return HERO_UI_LIMIT;
        }
    }
    if (hero_ui_gtk_icon != NULL) {
        hero_ui_gtk.object_unref(hero_ui_gtk_icon);
    }
    hero_ui_gtk_icon = texture;
    for (size_t at = 0; at < hero_ui_map_room(); at += 1) {
        hero_ui_native *each = hero_ui_at(at);

        if (each != NULL && each->kind == HERO_UI_WINDOW) {
            hero_ui_gtk_give_icon(each);
        }
    }
    return HERO_UI_OK;
}

/* GTK's own loop serves while a window is modal: its modality is the grab
 * GTK holds, not a loop of its own. */
bool hero_ui_arm_modal_here(void) {
    return false;
}

int64_t hero_ui_arm_modal_pump(int64_t ms) {
    return hero_ui_arm_pump(ms);
}

/* -- A KEY PRESSED --------------------------------------------------------- */

/* Whether the X server gives window `data` the keys: its focus is the
 * window's X window or one inside it (GDK's focus window, where a window
 * manager gives the focus). GTK's `is-active` is no such answer: it reads
 * true before the X server mapped the window (measured under Xvfb, GTK
 * 4.18.6), and a key pressed then is lost. */
static bool hero_ui_gtk_keyed_window(void *data) {
    const hero_ui_native *window = data;
    void *xd = hero_ui_gtk_xdisplay();
    void *surface = hero_ui_gtk_surface(window);
    unsigned long xid;
    unsigned long at = 0;
    int revert = 0;

    if (xd == NULL || surface == NULL || hero_ui_gtk.x_get_input_focus == NULL || hero_ui_gtk.x_query_tree == NULL || !hero_ui_gtk.window_is_active(window->widget)) {
        return false;
    }
    xid = hero_ui_gtk.x11_surface_get_xid(surface);
    (void)hero_ui_gtk.x_get_input_focus(xd, &at, &revert);
    for (int depth = 0; at > 1 && depth < 16; depth += 1) {
        unsigned long root = 0;
        unsigned long parent = 0;
        unsigned long *children = NULL;
        unsigned count = 0;

        if (at == xid) {
            return true;
        }
        if (!hero_ui_gtk.x_query_tree(xd, at, &root, &parent, &children, &count)) {
            return false;
        }
        if (children != NULL) {
            (void)hero_ui_gtk.x_free(children);
        }
        at = parent == root ? 0 : parent;
    }
    return false;
}

int64_t hero_ui_arm_press_key(int64_t id, const uint8_t *key, int64_t count, int64_t modifiers) {
    hero_ui_native *widget = hero_ui_find(id);
    hero_ui_native *window;
    unsigned keyval = 0;
    unsigned held[3];
    int holding = 0;
    unsigned code;
    void *xd;
    int event = 0;
    int error = 0;
    int major = 0;
    int minor = 0;

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    window = hero_ui_gtk_window(widget->window);
    if (window == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if ((widget != window && !hero_ui_gtk_takes_keys(widget->kind)) || !hero_ui_gtk_key_of(key, count, &keyval)) {
        return HERO_UI_INVALID;
    }
    xd = hero_ui_gtk_xdisplay();
    if (xd == NULL) {
        return hero_ui_gtk_not_x11(hero_ui_gtk_wayland_key);
    }
    if (hero_ui_gtk.x_test_query_extension == NULL || hero_ui_gtk.x_test_fake_key_event == NULL || hero_ui_gtk.x_keysym_to_keycode == NULL) {
        return hero_ui_gtk_said_so(HERO_UI_UNSUPPORTED, HERO_UI_GTK_XTEST_LIBRARY " is not installed: X11 lets a program press a key as the keyboard does only through its XTest extension");
    }
    if (!hero_ui_gtk.x_test_query_extension(xd, &event, &error, &major, &minor)) {
        return hero_ui_gtk_said_so(HERO_UI_UNSUPPORTED, "this X server offers no XTEST extension, through which alone X11 lets a program press a key");
    }
    if (!window->visible) {
        return hero_ui_gtk_said_so(HERO_UI_OTHER, "the window is hidden, and a key reaches a window shown alone");
    }
    hero_ui_gtk_settle(window);
    hero_ui_gtk.window_present(window->widget);
    if (!hero_ui_gtk_manager_runs(xd) && hero_ui_gtk.x_set_input_focus != NULL && hero_ui_gtk_viewable(window)) {
        /* With no window manager the X server's focus follows the pointer
         * until a client sets it: given to the window, as GDK's own
         * present gives it where the window was viewable. */
        (void)hero_ui_gtk.x_set_input_focus(xd, hero_ui_gtk.x11_surface_get_xid(hero_ui_gtk_surface(window)), HERO_X_REVERT_TO_PARENT, 0);
        (void)hero_ui_gtk.x_sync(xd, 0);
    }
    if (!hero_ui_gtk_spin(2000, hero_ui_gtk_keyed_window, window)) {
        /* Another program's window in front is a kind of its own (defect
         * 3289); this program's own, or none X11 names, is the call's. */
        if (hero_ui_gtk_other_in_front(xd)) {
            return hero_ui_gtk_said_so(HERO_UI_BEHIND, "the window could not be given the keys within two seconds: the window manager keeps another program's window in front");
        }
        return hero_ui_gtk_said_so(HERO_UI_OTHER, "the window could not be given the keys within two seconds");
    }
    if (widget != window && hero_ui_gtk_focused(window) != widget) {
        /* Given the keys as the person's click gives them: a field's text
         * (an editable combo box's entry and a spin's field are fields) is
         * not chosen whole, as GTK's own focus by Tab chooses it. */
        void *text = widget->kind == HERO_UI_TEXT_FIELD || widget->kind == HERO_UI_EDITABLE_COMBO || widget->kind == HERO_UI_SPIN ? hero_ui_gtk.editable_get_delegate(hero_ui_gtk_key_target(widget)) : NULL;

        if (!widget->visible || !hero_ui_gtk.widget_get_visible(widget->widget) || !hero_ui_gtk.widget_is_sensitive(widget->widget)) {
            return HERO_UI_INVALID;
        }
        if (text != NULL ? !hero_ui_gtk.text_grab_focus_without_selecting(text) : hero_ui_arm_set_focus(id) != HERO_UI_OK) {
            return HERO_UI_INVALID;
        }
    }
    code = hero_ui_gtk.x_keysym_to_keycode(xd, keyval);
    if (code == 0) {
        return hero_ui_gtk_said_so(HERO_UI_OTHER, "this keyboard's layout has no key for it");
    }
    if ((modifiers & HERO_UI_PRIMARY) != 0) {
        held[holding++] = hero_ui_gtk.x_keysym_to_keycode(xd, HERO_GDK_KEY_CONTROL_L);
    }
    if ((modifiers & HERO_UI_SHIFT) != 0) {
        held[holding++] = hero_ui_gtk.x_keysym_to_keycode(xd, HERO_GDK_KEY_SHIFT_L);
    }
    if ((modifiers & HERO_UI_ALT) != 0) {
        held[holding++] = hero_ui_gtk.x_keysym_to_keycode(xd, HERO_GDK_KEY_ALT_L);
    }
    for (int i = 0; i < holding; i += 1) {
        (void)hero_ui_gtk.x_test_fake_key_event(xd, held[i], 1, 0);
    }
    (void)hero_ui_gtk.x_test_fake_key_event(xd, code, 1, 0);
    (void)hero_ui_gtk.x_test_fake_key_event(xd, code, 0, 0);
    for (int i = holding - 1; i >= 0; i -= 1) {
        (void)hero_ui_gtk.x_test_fake_key_event(xd, held[i], 0, 0);
    }
    /* The server has made the key's events once it answers; GTK then reads
     * and handles them in its loop's turns. */
    (void)hero_ui_gtk.x_sync(xd, 0);
    (void)hero_ui_gtk_spin(30, NULL, NULL);
    return HERO_UI_OK;
}

/* -- DIALOGS ANSWERED THROUGH THE QUEUE ----------------------------------------
 *
 * Every dialog of GTK 4 answers later by itself: GTK 4.10's `GtkAlertDialog`
 * and `GtkFileDialog` by a callback, GTK 4.0's `GtkMessageDialog` and
 * `GtkFileChooserNative` by their `response`. So each `show_*` shows its
 * dialog over its window and returns at once, and the callback queues the
 * person's answer (`hero_ui_tell_text`), the paths in its text. The arm keeps
 * each dialog shown, with a `GCancellable` of its own, until its callback
 * ran; one ended (its window going, or the app) is cancelled and marked so
 * its callback queues nothing. An answer given as the person's presses the
 * button of that label in the dialog's own window, which the arm found as
 * the toplevel the dialog added; a file or folder dialog is only cancelled
 * so, no program choosing in it. */

#define HERO_UI_GTK_DIALOG_MESSAGE 1
#define HERO_UI_GTK_DIALOG_ASK 2
#define HERO_UI_GTK_DIALOG_FILES 3
#define HERO_UI_GTK_DIALOG_FOLDERS 4

/* How a file or folder dialog chooses, which its callback finishes. */
#define HERO_UI_GTK_CHOOSE_OPEN 0
#define HERO_UI_GTK_CHOOSE_OPEN_MANY 1
#define HERO_UI_GTK_CHOOSE_SAVE 2
#define HERO_UI_GTK_CHOOSE_FOLDER 3
#define HERO_UI_GTK_CHOOSE_FOLDERS 4

/* A dialog shown and not yet answered. */
typedef struct hero_ui_gtk_dialog {
    int64_t dialog;
    int64_t window;
    int kind;
    int choose;
    /* A message box's and an ask's buttons in the order shown, and what each
     * answers; an ask's cancel button. */
    char **labels;
    int64_t answers[3];
    int64_t shown;
    int64_t cancel;
    void *cancellable;
    /* GTK 4.0's dialog object the arm holds (a `GtkMessageDialog`'s window,
     * a `GtkFileChooserNative`), and an alert's window, found as shown. */
    void *object;
    void *window_shown;
    bool ended;
    struct hero_ui_gtk_dialog *next;
} hero_ui_gtk_dialog;

/* The dialogs shown, in the order shown. */
static _Thread_local hero_ui_gtk_dialog *hero_ui_gtk_dialogs;

/* A dialog `dialog` over window `window`, kept at the end of the dialogs
 * shown; NULL where no memory is left. */
static hero_ui_gtk_dialog *hero_ui_gtk_dialog_new(int64_t dialog, int64_t window, int kind) {
    hero_ui_gtk_dialog *made = hero_layer_alloc_zero(1, sizeof *made);
    hero_ui_gtk_dialog **at = &hero_ui_gtk_dialogs;

    if (made == NULL) {
        return NULL;
    }
    made->dialog = dialog;
    made->window = window;
    made->kind = kind;
    made->cancel = -1;
    made->cancellable = hero_ui_gtk.cancellable_new();
    while (*at != NULL) {
        at = &(*at)->next;
    }
    *at = made;
    return made;
}

/* Takes dialog `gone` out of the dialogs shown and gives back what it held. */
static void hero_ui_gtk_dialog_free(hero_ui_gtk_dialog *gone) {
    for (hero_ui_gtk_dialog **at = &hero_ui_gtk_dialogs; *at != NULL; at = &(*at)->next) {
        if (*at == gone) {
            *at = gone->next;
            break;
        }
    }
    for (int64_t i = 0; gone->labels != NULL && i < gone->shown; i += 1) {
        hero_layer_free(gone->labels[i]);
    }
    hero_layer_free(gone->labels);
    if (gone->cancellable != NULL) {
        hero_ui_gtk.object_unref(gone->cancellable);
    }
    if (gone->object != NULL && gone->kind >= HERO_UI_GTK_DIALOG_FILES) {
        hero_ui_gtk.object_unref(gone->object);
    }
    hero_layer_free(gone);
}

/* Dialog `done` answered `value`, its paths `paths`: queued unless it was
 * ended, and given back. */
static void hero_ui_gtk_dialog_told(hero_ui_gtk_dialog *done, int64_t value, const uint8_t *paths, int64_t count) {
    if (!done->ended) {
        hero_ui_tell_text(HERO_UI_EVENT_DIALOG, done->dialog, value, 0, paths, count);
    }
    hero_ui_gtk_dialog_free(done);
}

/* What a message box's or an ask's button `index` answers. */
static int64_t hero_ui_gtk_pressed(const hero_ui_gtk_dialog *shown, int64_t index) {
    if (shown->kind == HERO_UI_GTK_DIALOG_MESSAGE) {
        return index >= 0 && index < shown->shown ? shown->answers[index] : HERO_UI_ANSWER_CANCEL;
    }
    return index >= 0 && index < shown->shown ? index : shown->cancel;
}

static void hero_ui_gtk_alert_done(void *dialog, void *result, void *data) {
    hero_ui_gerror *error = NULL;
    int index = hero_ui_gtk.alert_dialog_choose_finish(dialog, result, &error);

    if (error != NULL) {
        hero_ui_gtk.error_free(error);
        index = -1;
    }
    hero_ui_gtk_dialog_told(data, hero_ui_gtk_pressed(data, index), NULL, 0);
}

static void hero_ui_gtk_message_responded(void *dialog, int response, void *data) {
    hero_ui_gtk_dialog *shown = data;

    shown->object = NULL;
    hero_ui_gtk.window_destroy(dialog);
    hero_ui_gtk_dialog_told(shown, hero_ui_gtk_pressed(shown, response >= 0 ? response : -1), NULL, 0);
}

/* Queues the files GIO list or file `value` names, `many` for a list. */
static void hero_ui_gtk_dialog_chose(hero_ui_gtk_dialog *shown, void *value, bool many) {
    uint8_t *paths = NULL;
    int64_t count = 0;
    int64_t room = 0;
    int64_t made = 0;
    bool kept = true;

    if (value != NULL && many) {
        unsigned files = hero_ui_gtk.list_model_get_n_items(value);

        for (unsigned i = 0; i < files && kept; i += 1) {
            void *file = hero_ui_gtk.list_model_get_item(value, i);
            int64_t before = count;

            kept = hero_ui_gtk_keep_path(file, &paths, &count, &room);
            made += count > before ? 1 : 0;
            hero_ui_gtk.object_unref(file);
        }
    } else if (value != NULL) {
        int64_t before = count;

        kept = hero_ui_gtk_keep_path(value, &paths, &count, &room);
        made += count > before ? 1 : 0;
    }
    if (!kept) {
        /* No memory left for the paths: the choice is told as none rather
         * than as fewer than the person chose. */
        made = 0;
        count = 0;
    }
    hero_ui_gtk_dialog_told(shown, made, made > 0 ? paths : NULL, made > 0 ? count : 0);
    hero_layer_free(paths);
}

static void hero_ui_gtk_files_done(void *dialog, void *result, void *data) {
    hero_ui_gtk_dialog *shown = data;
    hero_ui_gerror *error = NULL;
    void *value;
    bool many = shown->choose == HERO_UI_GTK_CHOOSE_OPEN_MANY || shown->choose == HERO_UI_GTK_CHOOSE_FOLDERS;

    switch (shown->choose) {
    case HERO_UI_GTK_CHOOSE_OPEN_MANY:
        value = hero_ui_gtk.file_dialog_open_multiple_finish(dialog, result, &error);
        break;
    case HERO_UI_GTK_CHOOSE_SAVE:
        value = hero_ui_gtk.file_dialog_save_finish(dialog, result, &error);
        break;
    case HERO_UI_GTK_CHOOSE_FOLDER:
        value = hero_ui_gtk.file_dialog_select_folder_finish(dialog, result, &error);
        break;
    case HERO_UI_GTK_CHOOSE_FOLDERS:
        value = hero_ui_gtk.file_dialog_select_multiple_folders_finish(dialog, result, &error);
        break;
    default:
        value = hero_ui_gtk.file_dialog_open_finish(dialog, result, &error);
        break;
    }
    if (error != NULL) {
        hero_ui_gtk.error_free(error);
    }
    hero_ui_gtk_dialog_chose(shown, value, many);
    if (value != NULL) {
        hero_ui_gtk.object_unref(value);
    }
}

static void hero_ui_gtk_chooser_responded(void *chooser, int response, void *data) {
    hero_ui_gtk_dialog *shown = data;
    void *files = response == HERO_GTK_RESPONSE_ACCEPT ? hero_ui_gtk.file_chooser_get_files(chooser) : NULL;

    hero_ui_gtk_dialog_chose(shown, files, true);
    if (files != NULL) {
        hero_ui_gtk.object_unref(files);
    }
}

/* The toplevel window GTK lists now and not in `before`, `count` of them:
 * the window a dialog just shown added. */
static void *hero_ui_gtk_added_toplevel(void *const *before, unsigned count) {
    void *toplevels = hero_ui_gtk.window_get_toplevels();
    unsigned now = toplevels != NULL ? hero_ui_gtk.list_model_get_n_items(toplevels) : 0;
    void *added = NULL;

    for (unsigned i = 0; i < now && added == NULL; i += 1) {
        void *each = hero_ui_gtk.list_model_get_item(toplevels, i);
        bool known = false;

        for (unsigned j = 0; j < count && !known; j += 1) {
            known = before[j] == each;
        }
        added = known ? NULL : each;
        hero_ui_gtk.object_unref(each);
    }
    return added;
}

/* The toplevel windows GTK lists now, into `into`, at most `most`; how many. */
static unsigned hero_ui_gtk_toplevels(void **into, unsigned most) {
    void *toplevels = hero_ui_gtk.window_get_toplevels();
    unsigned now = toplevels != NULL ? hero_ui_gtk.list_model_get_n_items(toplevels) : 0;
    unsigned made = 0;

    for (unsigned i = 0; i < now && made < most; i += 1) {
        void *each = hero_ui_gtk.list_model_get_item(toplevels, i);

        into[made++] = each;
        hero_ui_gtk.object_unref(each);
    }
    return made;
}

/* The most toplevel windows a dialog's window is told apart from. */
#define HERO_UI_GTK_TOPLEVELS_MOST 512

/* Shows message box or ask `shown`, over window `owner`, its heading,
 * words and tone given: GTK 4.10's alert where the library has it. */
static int64_t hero_ui_gtk_show_box(hero_ui_gtk_dialog *shown, hero_ui_native *owner, int64_t tone, const char *heading, const char *said) {
    if (hero_ui_gtk.alert_dialog_new != NULL && hero_ui_gtk.alert_dialog_choose != NULL && hero_ui_gtk.alert_dialog_choose_finish != NULL && hero_ui_gtk.alert_dialog_set_buttons != NULL && hero_ui_gtk.alert_dialog_set_detail != NULL &&
        hero_ui_gtk.alert_dialog_set_cancel_button != NULL && hero_ui_gtk.alert_dialog_set_default_button != NULL && hero_ui_gtk.alert_dialog_set_modal != NULL) {
        void *alert = hero_ui_gtk.alert_dialog_new("%s", heading);
        void *before[HERO_UI_GTK_TOPLEVELS_MOST];
        unsigned count;

        if (alert == NULL) {
            return HERO_UI_LIMIT;
        }
        hero_ui_gtk.alert_dialog_set_detail(alert, said);
        hero_ui_gtk.alert_dialog_set_buttons(alert, (const char *const *)shown->labels);
        hero_ui_gtk.alert_dialog_set_cancel_button(alert, (int)(shown->kind == HERO_UI_GTK_DIALOG_ASK ? shown->cancel : (shown->answers[0] == HERO_UI_ANSWER_CANCEL ? 0 : -1)));
        hero_ui_gtk.alert_dialog_set_default_button(alert, (int)(shown->kind == HERO_UI_GTK_DIALOG_ASK ? 0 : shown->shown - 1));
        hero_ui_gtk.alert_dialog_set_modal(alert, 1);
        count = hero_ui_gtk_toplevels(before, HERO_UI_GTK_TOPLEVELS_MOST);
        hero_ui_gtk.alert_dialog_choose(alert, owner->widget, shown->cancellable, hero_ui_gtk_alert_done, shown);
        shown->window_shown = hero_ui_gtk_added_toplevel(before, count);
        hero_ui_gtk.object_unref(alert);
        return HERO_UI_OK;
    }
    {
        int type = tone == HERO_UI_TONE_ERROR ? HERO_GTK_MESSAGE_ERROR : (tone == HERO_UI_TONE_WARNING ? HERO_GTK_MESSAGE_WARNING : HERO_GTK_MESSAGE_INFO);
        void *dialog = hero_ui_gtk.message_dialog_new(owner->widget, HERO_GTK_DIALOG_MODAL | HERO_GTK_DIALOG_DESTROY_WITH_PARENT, type, HERO_GTK_BUTTONS_NONE, "%s", heading);

        if (dialog == NULL) {
            return HERO_UI_LIMIT;
        }
        hero_ui_gtk.message_dialog_format_secondary_text(dialog, "%s", said);
        for (int64_t i = 0; i < shown->shown; i += 1) {
            (void)hero_ui_gtk.dialog_add_button(dialog, shown->labels[i], (int)i);
        }
        hero_ui_gtk.dialog_set_default_response(dialog, (int)(shown->kind == HERO_UI_GTK_DIALOG_ASK ? 0 : shown->shown - 1));
        (void)hero_ui_gtk.signal_connect_data(dialog, "response", (hero_ui_gtk_callback)hero_ui_gtk_message_responded, shown, NULL, 0);
        shown->object = dialog;
        shown->window_shown = dialog;
        hero_ui_gtk.window_present(dialog);
        return HERO_UI_OK;
    }
}

int64_t hero_ui_arm_show_message(int64_t dialog, int64_t window, int64_t tone, int64_t buttons, const uint8_t *title, int64_t title_count, const uint8_t *text, int64_t text_count) {
    hero_ui_native *owner = hero_ui_gtk_window(window);
    char *heading = hero_ui_gtk_text(title, title_count, false);
    char *said = hero_ui_gtk_text(text, text_count, false);
    hero_ui_gtk_dialog *shown = owner != NULL ? hero_ui_gtk_dialog_new(dialog, window, HERO_UI_GTK_DIALOG_MESSAGE) : NULL;
    const char *msgids[3];
    int64_t answer = HERO_UI_LIMIT;

    if (owner == NULL) {
        hero_layer_free(heading);
        hero_layer_free(said);
        return hero_ui_find(window) == NULL ? HERO_UI_NOT_FOUND : HERO_UI_INVALID;
    }
    if (shown != NULL) {
        shown->labels = hero_layer_alloc_zero(4, sizeof *shown->labels);
    }
    if (heading != NULL && said != NULL && shown != NULL && shown->labels != NULL) {
        if (buttons == HERO_UI_BUTTONS_YES_NO_CANCEL || buttons == HERO_UI_BUTTONS_OK_CANCEL) {
            shown->answers[shown->shown] = HERO_UI_ANSWER_CANCEL;
            msgids[shown->shown++] = "_Cancel";
        }
        if (buttons == HERO_UI_BUTTONS_YES_NO || buttons == HERO_UI_BUTTONS_YES_NO_CANCEL) {
            shown->answers[shown->shown] = HERO_UI_ANSWER_NO;
            msgids[shown->shown++] = "_No";
            shown->answers[shown->shown] = HERO_UI_ANSWER_YES;
            msgids[shown->shown++] = "_Yes";
        } else {
            shown->answers[shown->shown] = HERO_UI_ANSWER_OK;
            msgids[shown->shown++] = "_OK";
        }
        answer = HERO_UI_OK;
        for (int64_t i = 0; i < shown->shown; i += 1) {
            char words[64];

            hero_ui_gtk_words_of(msgids[i], words, sizeof words);
            shown->labels[i] = hero_ui_gtk_text((const uint8_t *)words, (int64_t)strlen(words), false);
            answer = shown->labels[i] == NULL ? HERO_UI_LIMIT : answer;
        }
        if (answer == HERO_UI_OK) {
            answer = hero_ui_gtk_show_box(shown, owner, tone, heading, said);
        }
    }
    if (answer != HERO_UI_OK && shown != NULL) {
        hero_ui_gtk_dialog_free(shown);
    }
    hero_layer_free(heading);
    hero_layer_free(said);
    return answer;
}

int64_t hero_ui_arm_show_ask(int64_t dialog, int64_t window, int64_t tone, const uint8_t *title, int64_t title_count, const uint8_t *text, int64_t text_count, const uint8_t *buttons, int64_t buttons_count, int64_t cancel) {
    hero_ui_native *owner = hero_ui_gtk_window(window);
    char *heading = hero_ui_gtk_text(title, title_count, false);
    char *said = hero_ui_gtk_text(text, text_count, false);
    int64_t count = hero_ui_texts_in(buttons, buttons_count);
    hero_ui_gtk_dialog *shown = owner != NULL ? hero_ui_gtk_dialog_new(dialog, window, HERO_UI_GTK_DIALOG_ASK) : NULL;
    int64_t answer = HERO_UI_LIMIT;

    if (owner == NULL) {
        hero_layer_free(heading);
        hero_layer_free(said);
        return hero_ui_find(window) == NULL ? HERO_UI_NOT_FOUND : HERO_UI_INVALID;
    }
    if (shown != NULL) {
        shown->labels = hero_layer_alloc_zero((size_t)count + 1, sizeof *shown->labels);
        shown->cancel = cancel;
    }
    if (heading != NULL && said != NULL && shown != NULL && shown->labels != NULL) {
        answer = HERO_UI_OK;
        for (int64_t i = 0; i < count; i += 1) {
            int64_t length = 0;
            const uint8_t *label = hero_ui_text_at(buttons, buttons_count, i, &length);

            shown->labels[i] = hero_ui_gtk_text(label, length, false);
            shown->shown = i + 1;
            answer = shown->labels[i] == NULL ? HERO_UI_LIMIT : answer;
        }
        if (answer == HERO_UI_OK) {
            answer = hero_ui_gtk_show_box(shown, owner, tone, heading, said);
        }
    }
    if (answer != HERO_UI_OK && shown != NULL) {
        hero_ui_gtk_dialog_free(shown);
    }
    hero_layer_free(heading);
    hero_layer_free(said);
    return answer;
}

/* Shows file or folder dialog `shown` over window `owner`, titled
 * `heading`, its filters `store` (NULL for none) and its proposed name
 * `proposed` (empty for none): GTK 4.10's `GtkFileDialog` where the library
 * has it, else GTK 4.0's `GtkFileChooserNative`. */
static int64_t hero_ui_gtk_show_chooser(hero_ui_gtk_dialog *shown, hero_ui_native *owner, const char *heading, void *store, const char *proposed) {
    if (hero_ui_gtk.file_dialog_new != NULL && hero_ui_gtk.file_dialog_set_title != NULL && hero_ui_gtk.file_dialog_set_modal != NULL && hero_ui_gtk.file_dialog_set_initial_name != NULL && hero_ui_gtk.file_dialog_set_filters != NULL &&
        hero_ui_gtk.file_dialog_open != NULL && hero_ui_gtk.file_dialog_open_finish != NULL && hero_ui_gtk.file_dialog_open_multiple != NULL && hero_ui_gtk.file_dialog_open_multiple_finish != NULL && hero_ui_gtk.file_dialog_save != NULL &&
        hero_ui_gtk.file_dialog_save_finish != NULL && hero_ui_gtk.file_dialog_select_folder != NULL && hero_ui_gtk.file_dialog_select_folder_finish != NULL && hero_ui_gtk.file_dialog_select_multiple_folders != NULL &&
        hero_ui_gtk.file_dialog_select_multiple_folders_finish != NULL) {
        void *chooser = hero_ui_gtk.file_dialog_new();

        if (chooser == NULL) {
            return HERO_UI_LIMIT;
        }
        if (heading[0] != '\0') {
            hero_ui_gtk.file_dialog_set_title(chooser, heading);
        }
        hero_ui_gtk.file_dialog_set_modal(chooser, 1);
        if (store != NULL) {
            hero_ui_gtk.file_dialog_set_filters(chooser, store);
        }
        if (shown->choose == HERO_UI_GTK_CHOOSE_SAVE && proposed[0] != '\0') {
            hero_ui_gtk.file_dialog_set_initial_name(chooser, proposed);
        }
        switch (shown->choose) {
        case HERO_UI_GTK_CHOOSE_OPEN_MANY:
            hero_ui_gtk.file_dialog_open_multiple(chooser, owner->widget, shown->cancellable, hero_ui_gtk_files_done, shown);
            break;
        case HERO_UI_GTK_CHOOSE_SAVE:
            hero_ui_gtk.file_dialog_save(chooser, owner->widget, shown->cancellable, hero_ui_gtk_files_done, shown);
            break;
        case HERO_UI_GTK_CHOOSE_FOLDER:
            hero_ui_gtk.file_dialog_select_folder(chooser, owner->widget, shown->cancellable, hero_ui_gtk_files_done, shown);
            break;
        case HERO_UI_GTK_CHOOSE_FOLDERS:
            hero_ui_gtk.file_dialog_select_multiple_folders(chooser, owner->widget, shown->cancellable, hero_ui_gtk_files_done, shown);
            break;
        default:
            hero_ui_gtk.file_dialog_open(chooser, owner->widget, shown->cancellable, hero_ui_gtk_files_done, shown);
            break;
        }
        hero_ui_gtk.object_unref(chooser);
        return HERO_UI_OK;
    }
    {
        bool save = shown->choose == HERO_UI_GTK_CHOOSE_SAVE;
        bool folders = shown->choose == HERO_UI_GTK_CHOOSE_FOLDER || shown->choose == HERO_UI_GTK_CHOOSE_FOLDERS;
        char accept[64];
        char cancel[64];
        void *chooser;

        hero_ui_gtk_words_of(save ? "_Save" : (folders ? "_Select" : "_Open"), accept, sizeof accept);
        hero_ui_gtk_words_of("_Cancel", cancel, sizeof cancel);
        chooser = hero_ui_gtk.file_chooser_native_new(heading[0] != '\0' ? heading : NULL, owner->widget, save ? HERO_GTK_FILE_CHOOSER_ACTION_SAVE : (folders ? HERO_GTK_FILE_CHOOSER_ACTION_SELECT_FOLDER : HERO_GTK_FILE_CHOOSER_ACTION_OPEN), accept, cancel);
        if (chooser == NULL) {
            return HERO_UI_LIMIT;
        }
        hero_ui_gtk.native_dialog_set_modal(chooser, 1);
        hero_ui_gtk.file_chooser_set_select_multiple(chooser, shown->choose == HERO_UI_GTK_CHOOSE_OPEN_MANY || shown->choose == HERO_UI_GTK_CHOOSE_FOLDERS ? 1 : 0);
        if (save && proposed[0] != '\0') {
            hero_ui_gtk.file_chooser_set_current_name(chooser, proposed);
        }
        for (unsigned i = 0; store != NULL && i < hero_ui_gtk.list_model_get_n_items(store); i += 1) {
            void *filter = hero_ui_gtk.list_model_get_item(store, i);

            hero_ui_gtk.file_chooser_add_filter(chooser, filter);
            hero_ui_gtk.object_unref(filter);
        }
        (void)hero_ui_gtk.signal_connect_data(chooser, "response", (hero_ui_gtk_callback)hero_ui_gtk_chooser_responded, shown, NULL, 0);
        shown->object = chooser;
        hero_ui_gtk.native_dialog_show(chooser);
        return HERO_UI_OK;
    }
}

int64_t hero_ui_arm_show_files(int64_t dialog, int64_t window, int64_t save, int64_t multiple, const uint8_t *title, int64_t title_count, const uint8_t *name, int64_t name_count, const uint8_t *filters, int64_t filters_count) {
    hero_ui_native *owner = hero_ui_gtk_window(window);
    char *heading = hero_ui_gtk_text(title, title_count, false);
    char *proposed = hero_ui_gtk_text(name, name_count, false);
    int64_t made = 0;
    void *store = NULL;
    hero_ui_gtk_dialog *shown = NULL;
    int64_t answer = HERO_UI_LIMIT;

    if (owner == NULL) {
        hero_layer_free(heading);
        hero_layer_free(proposed);
        return hero_ui_find(window) == NULL ? HERO_UI_NOT_FOUND : HERO_UI_INVALID;
    }
    if (heading != NULL && proposed != NULL) {
        store = hero_ui_gtk_filters(filters, filters_count, &made);
        shown = hero_ui_gtk_dialog_new(dialog, window, HERO_UI_GTK_DIALOG_FILES);
    }
    if (shown != NULL) {
        shown->choose = save == 1 ? HERO_UI_GTK_CHOOSE_SAVE : (multiple == 1 ? HERO_UI_GTK_CHOOSE_OPEN_MANY : HERO_UI_GTK_CHOOSE_OPEN);
        answer = hero_ui_gtk_show_chooser(shown, owner, heading, made > 0 ? store : NULL, proposed);
        if (answer != HERO_UI_OK) {
            hero_ui_gtk_dialog_free(shown);
        }
    }
    if (store != NULL) {
        hero_ui_gtk.object_unref(store);
    }
    hero_layer_free(heading);
    hero_layer_free(proposed);
    return answer;
}

int64_t hero_ui_arm_show_folders(int64_t dialog, int64_t window, int64_t multiple, const uint8_t *title, int64_t title_count) {
    hero_ui_native *owner = hero_ui_gtk_window(window);
    char *heading = hero_ui_gtk_text(title, title_count, false);
    hero_ui_gtk_dialog *shown = NULL;
    int64_t answer = HERO_UI_LIMIT;

    if (owner == NULL) {
        hero_layer_free(heading);
        return hero_ui_find(window) == NULL ? HERO_UI_NOT_FOUND : HERO_UI_INVALID;
    }
    if (heading != NULL) {
        shown = hero_ui_gtk_dialog_new(dialog, window, HERO_UI_GTK_DIALOG_FOLDERS);
    }
    if (shown != NULL) {
        shown->choose = multiple == 1 ? HERO_UI_GTK_CHOOSE_FOLDERS : HERO_UI_GTK_CHOOSE_FOLDER;
        answer = hero_ui_gtk_show_chooser(shown, owner, heading, NULL, "");
        if (answer != HERO_UI_OK) {
            hero_ui_gtk_dialog_free(shown);
        }
    }
    hero_layer_free(heading);
    return answer;
}

/* The button labelled `label` in widget `root` and every widget inside it,
 * or NULL. */
static void *hero_ui_gtk_button_labelled(void *root, const char *label) {
    for (void *child = hero_ui_gtk.widget_get_first_child(root); child != NULL; child = hero_ui_gtk.widget_get_next_sibling(child)) {
        void *found;

        if (hero_ui_gtk.type_check_instance_is_a(child, hero_ui_gtk.button_get_type())) {
            const char *own = hero_ui_gtk.button_get_label(child);

            if (own != NULL && strcmp(own, label) == 0) {
                return child;
            }
        }
        found = hero_ui_gtk_button_labelled(child, label);
        if (found != NULL) {
            return found;
        }
    }
    return NULL;
}

/* Whether GTK still lists toplevel window `window`. */
static bool hero_ui_gtk_still_shown(void *window) {
    void *now[HERO_UI_GTK_TOPLEVELS_MOST];
    unsigned count = hero_ui_gtk_toplevels(now, HERO_UI_GTK_TOPLEVELS_MOST);

    for (unsigned i = 0; window != NULL && i < count; i += 1) {
        if (now[i] == window) {
            return true;
        }
    }
    return false;
}

int64_t hero_ui_arm_answer_dialog(int64_t dialog, int64_t value, const uint8_t *paths, int64_t count) {
    hero_ui_gtk_dialog *shown = hero_ui_gtk_dialogs;

    (void)paths;
    (void)count;
    while (shown != NULL && (shown->dialog != dialog || shown->ended)) {
        shown = shown->next;
    }
    if (shown == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (shown->kind == HERO_UI_GTK_DIALOG_FILES || shown->kind == HERO_UI_GTK_DIALOG_FOLDERS) {
        if (value != 0) {
            return hero_ui_gtk_said_so(HERO_UI_UNSUPPORTED, "GTK's file dialog takes its files from the person alone: no program chooses in it, though one may cancel it");
        }
        if (shown->object != NULL) {
            /* GTK 4.0's chooser, hidden: its response never comes. */
            hero_ui_gtk.native_dialog_hide(shown->object);
            hero_ui_gtk_dialog_told(shown, 0, NULL, 0);
        } else {
            hero_ui_gtk.cancellable_cancel(shown->cancellable);
        }
        return HERO_UI_OK;
    }
    {
        int64_t index = -1;
        void *button;

        for (int64_t i = 0; i < shown->shown; i += 1) {
            index = index < 0 && hero_ui_gtk_pressed(shown, i) == value ? i : index;
        }
        if (index < 0) {
            return HERO_UI_INVALID;
        }
        button = hero_ui_gtk_still_shown(shown->window_shown) ? hero_ui_gtk_button_labelled(shown->window_shown, shown->labels[index]) : NULL;
        if (button == NULL) {
            return hero_ui_gtk_said_so(HERO_UI_OTHER, "the dialog's window holds no button of that label");
        }
        /* Pressed as the person's click presses it. */
        (void)hero_ui_gtk.widget_activate(button);
        return HERO_UI_OK;
    }
}

/* Whether no dialog ended still waits for its callback. */
static bool hero_ui_gtk_ends_taken(void *data) {
    (void)data;
    for (hero_ui_gtk_dialog *each = hero_ui_gtk_dialogs; each != NULL; each = each->next) {
        if (each->ended) {
            return false;
        }
    }
    return true;
}

void hero_ui_arm_dialogs_end(int64_t window) {
    hero_ui_gtk_dialog *shown = hero_ui_gtk_dialogs;

    while (shown != NULL) {
        hero_ui_gtk_dialog *next = shown->next;

        if (!shown->ended && (window == 0 || shown->window == window)) {
            shown->ended = true;
            if (shown->kind <= HERO_UI_GTK_DIALOG_ASK && shown->object != NULL) {
                /* GTK 4.0's message box, destroyed: its response never
                 * comes. */
                hero_ui_gtk.window_destroy(shown->object);
                hero_ui_gtk_dialog_free(shown);
            } else if (shown->object != NULL) {
                hero_ui_gtk.native_dialog_hide(shown->object);
                hero_ui_gtk_dialog_free(shown);
            } else {
                /* Its callback comes once GTK took the cancel in. */
                hero_ui_gtk.cancellable_cancel(shown->cancellable);
            }
        }
        shown = next;
    }
    /* GTK's loop is given its turns until each callback came, a second at
     * most: a window destroyed before its alert took the cancel in is
     * destroyed twice by GTK 4.18.6 (its `gtk_window_destroy` assertion,
     * measured under Xvfb), and the window goes once this returns. */
    (void)hero_ui_gtk_spin(1000, hero_ui_gtk_ends_taken, NULL);
}

int64_t hero_ui_arm_dialogs_words(char *words, int64_t count) {
    return hero_ui_arm_windows_words(words, count);
}

/* -- A SET AND A MAILBOX IN THE APP'S WAIT ---------------------------------
 *
 * The common part hands `hero_ui_arm_watch_fd` the descriptor that stays
 * readable while an entry of a poll set is ready (an `epoll` or a `kqueue`),
 * and this arm has GLib's main context watch it by `g_unix_fd_add`, one
 * source for each watch; the source tells the common part once and removes
 * itself, and the common part arms it again at its next wait, so a set that
 * stays ready is told once per wait and never in a spin. The descriptor is
 * the set's own: never read, never closed, only waited on. */

#define HERO_UI_GTK_WATCHES_MOST 260

/* The UI thread's (defect 2632), as the common part's `hero_ui_watches`,
 * whose ids it holds, and `hero_ui_gtk_readied`, which the same callback
 * counts: GLib calls `hero_ui_gtk_watch_ready` on the thread that turns its
 * main context, the UI thread. */
static _Thread_local struct {
    int64_t id;
    unsigned tag;
} hero_ui_gtk_watches[HERO_UI_GTK_WATCHES_MOST];

/* The descriptor of watch `id` is readable: tell the common part, and let
 * the source go (`G_SOURCE_REMOVE`). */
static int hero_ui_gtk_watch_ready(int fd, unsigned condition, void *data) {
    int64_t id = (int64_t)(intptr_t)data;

    (void)fd;
    (void)condition;
    for (int i = 0; i < HERO_UI_GTK_WATCHES_MOST; i += 1) {
        if (hero_ui_gtk_watches[i].id == id) {
            hero_ui_gtk_watches[i].tag = 0;
        }
    }
    if (hero_ui_watch_told(id)) {
        hero_ui_gtk_readied += 1;
    }
    return 0;
}

int64_t hero_ui_arm_watch_fd(int64_t fd, int64_t id) {
    int found = -1;
    int free_place = -1;
    unsigned tag;

    if (fd < 0 || fd > INT32_MAX || id < 1) {
        return HERO_UI_INVALID;
    }
    for (int i = 0; i < HERO_UI_GTK_WATCHES_MOST; i += 1) {
        if (hero_ui_gtk_watches[i].id == id) {
            found = i;
        } else if (hero_ui_gtk_watches[i].id == 0 && free_place < 0) {
            free_place = i;
        }
    }
    if (found >= 0 && hero_ui_gtk_watches[found].tag != 0) {
        /* Armed already and not told yet. */
        return HERO_UI_OK;
    }
    if (found < 0) {
        found = free_place;
    }
    if (found < 0) {
        return HERO_UI_LIMIT;
    }
    tag = hero_ui_gtk.unix_fd_add((int)fd, 1u, hero_ui_gtk_watch_ready, (void *)(intptr_t)id);
    if (tag == 0) {
        return hero_ui_refused(HERO_UI_OTHER, "GLib's main context took no watch of the descriptor (g_unix_fd_add)");
    }
    hero_ui_gtk_watches[found].id = id;
    hero_ui_gtk_watches[found].tag = tag;
    return HERO_UI_OK;
}

void hero_ui_arm_unwatch_fd(int64_t id) {
    for (int i = 0; i < HERO_UI_GTK_WATCHES_MOST; i += 1) {
        if (hero_ui_gtk_watches[i].id != 0 && (id == 0 || hero_ui_gtk_watches[i].id == id)) {
            if (hero_ui_gtk_watches[i].tag != 0) {
                (void)hero_ui_gtk.source_remove(hero_ui_gtk_watches[i].tag);
            }
            hero_ui_gtk_watches[i].id = 0;
            hero_ui_gtk_watches[i].tag = 0;
        }
    }
}

/* -- THE PRINT AND PAGE-SETUP DIALOGS ---------------------------------------
 *
 * `hero_ui_print_gtk.c` is GTK 4.14's `GtkPrintDialog`; this part hands it
 * the window's or the web view's own GTK objects and the common part's queue
 * (`hero_ui_tell_text`), so each answer comes as `HERO_UI_EVENT_DIALOG`
 * through GTK's main loop. The member's kinds are `hero_ui.h`'s numbers,
 * its words the last refusal's, which the common part tells with the call's
 * name; a dialog or a print it cannot find is `NOT_FOUND`, which the common
 * part takes for a dialog of another family. */

int64_t hero_ui_arm_print_show(int64_t dialog, int64_t window, int64_t page, const uint8_t *settings, int64_t count) {
    hero_ui_native *owner = hero_ui_gtk_window(window);

    if (owner == NULL) {
        return hero_ui_find(window) == NULL ? HERO_UI_NOT_FOUND : HERO_UI_INVALID;
    }
    return hero_ui_print_gtk_show(owner->widget, dialog, page, settings, count, hero_ui_tell_text);
}

int64_t hero_ui_arm_print_web(int64_t dialog, int64_t view, int64_t ask, const uint8_t *settings, int64_t count) {
    hero_ui_native *web = hero_ui_find(view);
    hero_ui_native *owner = web != NULL && web->kind == HERO_UI_WEBVIEW ? hero_ui_gtk_window(web->window) : NULL;

    if (owner == NULL || web->widget == NULL) {
        return web == NULL ? HERO_UI_NOT_FOUND : HERO_UI_INVALID;
    }
    return hero_ui_print_gtk_web(web->widget, owner->widget, dialog, ask, settings, count, hero_ui_tell_text);
}

int64_t hero_ui_arm_print_answer(int64_t dialog, int64_t value, const uint8_t *settings, int64_t count) {
    return hero_ui_print_gtk_answer(dialog, value, settings, count);
}

void hero_ui_arm_print_end(int64_t window) {
    hero_ui_native *owner = window == 0 ? NULL : hero_ui_gtk_window(window);

    if (window == 0 || owner != NULL) {
        hero_ui_print_gtk_end(owner != NULL ? owner->widget : NULL);
    }
}

int64_t hero_ui_arm_print_words(char *words, int64_t count) {
    return hero_ui_print_gtk_words(words, count);
}

/* -- THE DOCK, A NOTIFICATION, THE APPEARANCE, ACCESSIBLE NAMES -------------
 *
 * GTK 4 keeps no window out of the task bar, but X11 does: EWMH's
 * `_NET_WM_STATE_SKIP_TASKBAR`, asked of the window manager for every
 * window and each new one as it maps. A notification goes to the desktop's
 * notification server, `org.freedesktop.Notifications` on the session bus,
 * as libnotify hands it, so no application id is needed (GTK's
 * `GNotification` asks one), and only where a session bus is named, so none
 * is launched (`hero_ui_gtk_bus_named`). The appearance is GTK's: 4.20's
 * `gtk-interface-color-scheme` where GTK has it, else the dark variant GTK
 * draws (`gtk-application-prefer-dark-theme`, or a theme named dark);
 * turning it sets `gtk-application-prefer-dark-theme`, and its turns are told
 * from `GtkSettings`' notifications. An accessible name is GTK's own
 * `GTK_ACCESSIBLE_PROPERTY_LABEL`, and a label ties to its field by
 * `GTK_ACCESSIBLE_RELATION_LABELLED_BY`; GTK reads neither back, so the
 * arm keeps the name the program gave. */

/* Asks the window manager to keep window `window` out of the task bar and
 * the pager, or not. */
static void hero_ui_gtk_send_docked(hero_ui_native *window) {
    void *xd = hero_ui_gtk_xdisplay();
    void *surface = hero_ui_gtk_surface(window);
    hero_ui_x_event event;

    if (xd == NULL || surface == NULL) {
        return;
    }
    memset(&event, 0, sizeof event);
    event.client.type = HERO_X_CLIENT_MESSAGE;
    event.client.send_event = 1;
    event.client.window = hero_ui_gtk.x11_surface_get_xid(surface);
    event.client.message_type = hero_ui_gtk_atom("_NET_WM_STATE");
    event.client.format = 32;
    event.client.data[0] = hero_ui_gtk_undocked ? 1 : 0;
    event.client.data[1] = (long)hero_ui_gtk_atom("_NET_WM_STATE_SKIP_TASKBAR");
    event.client.data[2] = (long)hero_ui_gtk_atom("_NET_WM_STATE_SKIP_PAGER");
    event.client.data[3] = 1;
    (void)hero_ui_gtk.x_send_event(xd, hero_ui_gtk.x11_display_get_xrootwindow(hero_ui_gtk.display_get_default()), 0, HERO_X_SUBSTRUCTURE_MASKS, &event);
    (void)hero_ui_gtk.x_sync(xd, 0);
}

int64_t hero_ui_arm_set_docked(int64_t on) {
    void *xd = hero_ui_gtk_xdisplay();

    if (xd == NULL) {
        return hero_ui_gtk_not_x11("Wayland lets no program keep its windows out of the task bar: xdg_toplevel has no such request, and GTK 4 removed skip-taskbar");
    }
    if (!hero_ui_gtk_manager_runs(xd)) {
        return hero_ui_gtk_said_so(HERO_UI_UNSUPPORTED, hero_ui_gtk_no_manager);
    }
    if (!hero_ui_gtk_manager_offers(xd, "_NET_WM_STATE_SKIP_TASKBAR")) {
        return hero_ui_gtk_said_so(HERO_UI_UNSUPPORTED, "the window manager running here does not offer _NET_WM_STATE_SKIP_TASKBAR, which keeps a window out of the task bar");
    }
    hero_ui_gtk_undocked = on == 0;
    for (size_t at = 0; at < hero_ui_map_room(); at += 1) {
        hero_ui_native *each = hero_ui_at(at);

        if (each != NULL && each->kind == HERO_UI_WINDOW && hero_ui_gtk_viewable(each)) {
            hero_ui_gtk_send_docked(each);
        }
    }
    return HERO_UI_OK;
}

/* The program's name, as the notification server shows it: GLib's, else
 * the executable's file name. */
static void hero_ui_gtk_program_name(char *into, size_t room) {
    const char *named = hero_ui_gtk.get_prgname();
    char path[4096];
    ssize_t length;

    if (named != NULL && named[0] != '\0') {
        (void)hero_ui_copy_text(into, room, named);
        return;
    }
    length = readlink("/proc/self/exe", path, sizeof path - 1);
    if (length <= 0) {
        (void)hero_ui_copy_text(into, room, "program");
        return;
    }
    path[length] = '\0';
    (void)hero_ui_copy_text(into, room, (strrchr)(path, '/') != NULL ? (strrchr)(path, '/') + 1 : path);
}

int64_t hero_ui_arm_notify(const uint8_t *title, int64_t title_count, const uint8_t *text, int64_t text_count) {
    char *heading = hero_ui_gtk_text(title, title_count, false);
    char *said = hero_ui_gtk_text(text, text_count, false);
    char name[256];
    char words[HERO_UI_WORDS_MOST];
    hero_ui_gerror *error = NULL;
    void *bus;
    void *reply;
    void *arguments;

    if (heading == NULL || said == NULL) {
        hero_layer_free(heading);
        hero_layer_free(said);
        return HERO_UI_LIMIT;
    }
    /* Asked before GIO is, which would launch a bus of its own that outlives
     * the program (defect 2717). */
    if (!hero_ui_gtk_bus_named()) {
        hero_layer_free(heading);
        hero_layer_free(said);
        return hero_ui_refused(HERO_UI_UNSUPPORTED, "no D-Bus session bus is named (neither DBUS_SESSION_BUS_ADDRESS nor XDG_RUNTIME_DIR's bus), and a notification reaches the desktop through org.freedesktop.Notifications on one");
    }
    bus = hero_ui_gtk.bus_get_sync(HERO_G_BUS_TYPE_SESSION, NULL, &error);
    if (bus == NULL) {
        (void)snprintf(words, sizeof words, "no D-Bus session bus answers (%s), and a notification reaches the desktop through org.freedesktop.Notifications on it", error != NULL && error->message != NULL ? error->message : "no words");
        if (error != NULL) {
            hero_ui_gtk.error_free(error);
        }
        hero_layer_free(heading);
        hero_layer_free(said);
        return hero_ui_refused(HERO_UI_UNSUPPORTED, words);
    }
    hero_ui_gtk_program_name(name, sizeof name);
    arguments = hero_ui_gtk.variant_new("(susss@as@a{sv}i)", name, 0u, "", heading, said, hero_ui_gtk.variant_new_strv(NULL, 0), hero_ui_gtk.variant_new_array("{sv}", NULL, 0), -1);
    reply = arguments != NULL ? hero_ui_gtk.dbus_connection_call_sync(bus, "org.freedesktop.Notifications", "/org/freedesktop/Notifications", "org.freedesktop.Notifications", "Notify", arguments, NULL, 0, 5000, NULL, &error) : NULL;
    hero_ui_gtk.object_unref(bus);
    hero_layer_free(heading);
    hero_layer_free(said);
    if (reply == NULL) {
        (void)snprintf(words, sizeof words, "the desktop's notification server did not take it (%s)", error != NULL && error->message != NULL ? error->message : "no words");
        if (error != NULL) {
            hero_ui_gtk.error_free(error);
        }
        return hero_ui_refused(HERO_UI_UNSUPPORTED, words);
    }
    hero_ui_gtk.variant_unref(reply);
    return HERO_UI_OK;
}

int64_t hero_ui_arm_system_words(char *words, int64_t count) {
    return hero_ui_arm_words(words, count);
}

/* GTK's settings' property `name`, where GTK has it. */
static bool hero_ui_gtk_has_setting(void *settings, const char *name) {
    /* An instance's first member is its class (`GTypeInstance`). */
    void *klass = *(void **)settings;

    return hero_ui_gtk.object_class_find_property(klass, name) != NULL;
}

/* The appearance GTK draws in now. */
static int64_t hero_ui_gtk_appearance_now(void) {
    void *settings = hero_ui_gtk.settings_get_default();
    int dark = 0;
    char *theme = NULL;
    bool named_dark = false;

    if (settings == NULL) {
        return HERO_UI_APPEARANCE_LIGHT;
    }
    if (hero_ui_gtk_has_setting(settings, "gtk-interface-color-scheme")) {
        int scheme = 0;

        hero_ui_gtk.object_get(settings, "gtk-interface-color-scheme", &scheme, NULL);
        if (scheme == HERO_GTK_INTERFACE_COLOR_SCHEME_DARK) {
            return HERO_UI_APPEARANCE_DARK;
        }
        if (scheme == HERO_GTK_INTERFACE_COLOR_SCHEME_LIGHT) {
            return HERO_UI_APPEARANCE_LIGHT;
        }
    }
    hero_ui_gtk.object_get(settings, "gtk-application-prefer-dark-theme", &dark, NULL);
    hero_ui_gtk.object_get(settings, "gtk-theme-name", &theme, NULL);
    for (const char *at = theme; at != NULL && *at != '\0' && !named_dark; at += 1) {
        named_dark = (at[0] == 'd' || at[0] == 'D') && strncmp(at + 1, "ark", 3) == 0;
    }
    hero_ui_gtk.g_free(theme);
    return dark || named_dark ? HERO_UI_APPEARANCE_DARK : HERO_UI_APPEARANCE_LIGHT;
}

/* The appearance told last, and whether the system's own dark preference
 * was read as the app opened, so the system's is given back. */
static _Thread_local int64_t hero_ui_gtk_appearance_told;
static _Thread_local int hero_ui_gtk_prefer_dark_first;
static _Thread_local bool hero_ui_gtk_appearance_watched;

static void hero_ui_gtk_appearance_turned(void *settings, void *spec, void *data) {
    int64_t now = hero_ui_gtk_appearance_now();

    (void)settings;
    (void)spec;
    (void)data;
    if (now != hero_ui_gtk_appearance_told) {
        hero_ui_gtk_appearance_told = now;
        hero_ui_tell(HERO_UI_EVENT_APPEARANCE, 0, now, 0);
    }
}

/* Watches GTK's settings for the appearance's turns, from the app's open. */
static void hero_ui_gtk_watch_appearance(void) {
    void *settings = hero_ui_gtk.settings_get_default();
    static const char *const watched[] = {"notify::gtk-application-prefer-dark-theme", "notify::gtk-theme-name", "notify::gtk-interface-color-scheme"};

    if (settings == NULL || hero_ui_gtk_appearance_watched) {
        return;
    }
    hero_ui_gtk.object_get(settings, "gtk-application-prefer-dark-theme", &hero_ui_gtk_prefer_dark_first, NULL);
    hero_ui_gtk_appearance_told = hero_ui_gtk_appearance_now();
    for (size_t i = 0; i < sizeof watched / sizeof watched[0]; i += 1) {
        if (i < 2 || hero_ui_gtk_has_setting(settings, "gtk-interface-color-scheme")) {
            (void)hero_ui_gtk.signal_connect_data(settings, watched[i], (hero_ui_gtk_callback)hero_ui_gtk_appearance_turned, NULL, NULL, 0);
        }
    }
    hero_ui_gtk_appearance_watched = true;
}

/* Lets go of GTK's settings as the app closes, the system's dark preference
 * given back. */
static void hero_ui_gtk_unwatch_appearance(void) {
    void *settings = hero_ui_gtk.settings_get_default();

    if (settings == NULL || !hero_ui_gtk_appearance_watched) {
        return;
    }
    (void)hero_ui_gtk.signal_handlers_disconnect_matched(settings, HERO_G_SIGNAL_MATCH_FUNC_DATA, 0, 0, NULL, (hero_ui_gtk_callback)hero_ui_gtk_appearance_turned, NULL);
    hero_ui_gtk.object_set(settings, "gtk-application-prefer-dark-theme", hero_ui_gtk_prefer_dark_first, NULL);
    hero_ui_gtk_appearance_watched = false;
}

int64_t hero_ui_arm_appearance(int64_t *appearance) {
    hero_ui_gtk_watch_appearance();
    *appearance = hero_ui_gtk_appearance_now();
    return HERO_UI_OK;
}

int64_t hero_ui_arm_appearance_set(int64_t appearance) {
    void *settings = hero_ui_gtk.settings_get_default();

    if (settings == NULL) {
        return hero_ui_refused(HERO_UI_UNSUPPORTED, "GTK holds no settings on this display");
    }
    hero_ui_gtk_watch_appearance();
    hero_ui_gtk.object_set(settings, "gtk-application-prefer-dark-theme", appearance == 0 ? hero_ui_gtk_prefer_dark_first : (appearance == HERO_UI_APPEARANCE_DARK ? 1 : 0), NULL);
    /* GTK notifies a setting changed as it is set; a turn it did not tell
     * (the theme's own name already dark) is told here. */
    hero_ui_gtk_appearance_turned(settings, NULL, NULL);
    return HERO_UI_OK;
}

/* The GTK widget a screen reader reads for `widget`, or NULL for a kind
 * GTK draws none of (a menu and its items, a context menu). */
static void *hero_ui_gtk_accessible_of(const hero_ui_native *widget) {
    switch (widget->kind) {
    case HERO_UI_TEXT_AREA:
    case HERO_UI_LIST:
    case HERO_UI_LIST_MULTIPLE:
    case HERO_UI_TABLE:
    case HERO_UI_TREE:
        return widget->inner;
    case HERO_UI_MENU:
    case HERO_UI_MENU_ITEM:
    case HERO_UI_MENU_SEPARATOR:
    case HERO_UI_CONTEXT_MENU:
        return NULL;
    default:
        return widget->widget;
    }
}

int64_t hero_ui_arm_set_accessible_name(int64_t id, const uint8_t *name, int64_t count) {
    hero_ui_native *widget = hero_ui_find(id);
    void *target;
    char *made;

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (widget->kind == HERO_UI_TRAY) {
        return hero_ui_gtk_tray_named(widget, name, count);
    }
    target = hero_ui_gtk_accessible_of(widget);
    if (target == NULL) {
        return HERO_UI_INVALID;
    }
    if (count == 0) {
        hero_ui_gtk.accessible_reset_property(target, HERO_GTK_ACCESSIBLE_PROPERTY_LABEL);
        hero_layer_free(widget->accessible);
        widget->accessible = NULL;
        if (widget->kind == HERO_UI_CANVAS) {
            hero_ui_parts_gtk_named(widget->widget, NULL);
        }
        return HERO_UI_OK;
    }
    made = hero_ui_gtk_text(name, count, false);
    if (made == NULL) {
        return HERO_UI_LIMIT;
    }
    hero_ui_gtk.accessible_update_property(target, HERO_GTK_ACCESSIBLE_PROPERTY_LABEL, made, -1);
    hero_layer_free(widget->accessible);
    widget->accessible = made;
    if (widget->kind == HERO_UI_CANVAS) {
        /* The image standing for an area with no parts carries its name. */
        hero_ui_parts_gtk_named(widget->widget, made);
    }
    return HERO_UI_OK;
}

int64_t hero_ui_arm_accessible_name(int64_t id, uint8_t *buffer, int64_t count, int64_t *length) {
    hero_ui_native *widget = hero_ui_find(id);
    size_t bytes;

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (widget->kind != HERO_UI_TRAY && hero_ui_gtk_accessible_of(widget) == NULL) {
        return HERO_UI_INVALID;
    }
    bytes = widget->accessible != NULL ? strlen(widget->accessible) : 0;
    *length = (int64_t)bytes;
    if (bytes > 0 && *length <= count) {
        memcpy(buffer, widget->accessible, bytes);
    }
    return HERO_UI_OK;
}

int64_t hero_ui_arm_set_label_for(int64_t id, int64_t label) {
    hero_ui_native *widget = hero_ui_find(id);
    hero_ui_native *caption = label != 0 ? hero_ui_find(label) : NULL;
    void *target;

    if (widget == NULL || (label != 0 && caption == NULL)) {
        return HERO_UI_NOT_FOUND;
    }
    target = hero_ui_gtk_accessible_of(widget);
    if (target == NULL || (caption != NULL && caption->kind != HERO_UI_LABEL)) {
        return HERO_UI_INVALID;
    }
    if (caption == NULL) {
        hero_ui_gtk.accessible_reset_relation(target, HERO_GTK_ACCESSIBLE_RELATION_LABELLED_BY);
    } else if (hero_ui_gtk.get_minor_version() >= 14) {
        /* GTK 4.14 on takes a relation's references as a list NULL ends
         * (measured on 4.18.6); before it, as a `GList` (its documentation,
         * unrun here). */
        hero_ui_gtk.accessible_update_relation(target, HERO_GTK_ACCESSIBLE_RELATION_LABELLED_BY, caption->widget, NULL, -1);
    } else {
        void *labels = hero_ui_gtk.list_append(NULL, caption->widget);

        hero_ui_gtk.accessible_update_relation(target, HERO_GTK_ACCESSIBLE_RELATION_LABELLED_BY, labels, -1);
        hero_ui_gtk.list_free(labels);
    }
    return HERO_UI_OK;
}

/* -- FILES DROPPED ON A WINDOW ----------------------------------------------------
 *
 * A window that takes dropped files holds a `GtkDropTarget` of
 * `GDK_TYPE_FILE_LIST`, for a copy, on its content, the overlay its widgets
 * stand in, so a drop's point is in its content's points and the menu bar
 * and a title bar GTK draws take none. The target runs in the capture phase,
 * before any widget of the content, so a drop on a text area is the
 * window's, as `hero_ui.h` says, rather than the text view's, which would
 * type the paths. Over a web view it declines (`motion` offers no action and
 * `drop` takes none), the drop the page's (unread whether WebKitGTK's own
 * target then takes one the capture phase declined). The paths come from
 * `gdk_file_list_get_files` (GTK 4.6), each file's local path, in the
 * person's order, a file with none passed over. `inject` emits the target's
 * own `drop` with a file list of the paths (`gdk_file_list_new_from_array`,
 * GTK 4.8), so a case runs the handler a person's drop runs; a drag by the
 * person's mouse is unrun under Xvfb. */

/* GDK's `GDK_ACTION_COPY`. */
#define HERO_GDK_ACTION_COPY 1

/* The window of number `data` while `target` is still its drop target. */
static hero_ui_native *hero_ui_gtk_drop_window(void *target, void *data) {
    hero_ui_native *window = hero_ui_gtk_window((int64_t)(intptr_t)data);

    return window != NULL && target != NULL && window->drop_target == target ? window : NULL;
}

/* Whether point `x`, `y` of window `window`'s content falls on one of its
 * web views: the widget GTK finds there, or one it stands in. */
static bool hero_ui_gtk_on_web(const hero_ui_native *window, double x, double y) {
    void *content = hero_ui_gtk.widget_get_parent(window->area);

    for (void *at = content != NULL ? hero_ui_gtk.widget_pick(content, x, y, 0) : NULL; at != NULL && at != content; at = hero_ui_gtk.widget_get_parent(at)) {
        for (size_t slot = 0; slot < hero_ui_map_room(); slot += 1) {
            const hero_ui_native *each = hero_ui_at(slot);

            if (each != NULL && each->kind == HERO_UI_WEBVIEW && each->window == window->id && each->widget == at) {
                return true;
            }
        }
    }
    return false;
}

/* Whether window `window` takes the person's drop at `x`, `y` now: none
 * on a web view, and none while another window is modal. */
static bool hero_ui_gtk_drop_taken(const hero_ui_native *window, double x, double y) {
    return (hero_ui_gtk_modal == 0 || hero_ui_gtk_modal == window->id) && !hero_ui_gtk_on_web(window, x, y);
}

static int hero_ui_gtk_drop_motion(void *target, double x, double y, void *data) {
    hero_ui_native *window = hero_ui_gtk_drop_window(target, data);

    return window != NULL && hero_ui_gtk_drop_taken(window, x, y) ? HERO_GDK_ACTION_COPY : 0;
}

/* The person dropped files at `x`, `y` of the content: told with their
 * paths, each followed by one zero byte. */
static int hero_ui_gtk_dropped(void *target, const hero_ui_gtk_value *value, double x, double y, void *data) {
    hero_ui_native *window = hero_ui_gtk_drop_window(target, data);
    void *list = window != NULL && hero_ui_gtk_drop_taken(window, x, y) ? hero_ui_gtk.value_get_boxed(value) : NULL;
    hero_ui_gtk_slist *files = list != NULL ? hero_ui_gtk.file_list_get_files(list) : NULL;
    uint8_t *paths = NULL;
    int64_t count = 0;
    int64_t room = 0;
    bool kept = true;

    for (hero_ui_gtk_slist *each = files; each != NULL && kept; each = each->next) {
        kept = hero_ui_gtk_keep_path(each->data, &paths, &count, &room);
    }
    hero_ui_gtk.slist_free(files);
    if (kept && count > 0) {
        hero_ui_tell_text(HERO_UI_EVENT_DROP, window->id, (int64_t)x, (int64_t)y, paths, count);
    }
    hero_layer_free(paths);
    return kept && count > 0 ? 1 : 0;
}

int64_t hero_ui_arm_set_drop(int64_t id, int64_t on) {
    hero_ui_native *window = hero_ui_find(id);
    void *content;
    void *target;

    if (window == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (window->kind != HERO_UI_WINDOW) {
        return HERO_UI_INVALID;
    }
    content = hero_ui_gtk.widget_get_parent(window->area);
    if (on == 0 || window->drop_target != NULL) {
        if (on == 0 && window->drop_target != NULL) {
            hero_ui_gtk.widget_remove_controller(content, window->drop_target);
            window->drop_target = NULL;
        }
        return HERO_UI_OK;
    }
    if (hero_ui_gtk.file_list_get_files == NULL) {
        return hero_ui_refused(HERO_UI_UNSUPPORTED, "GTK 4.6 reads the files of a drop (gdk_file_list_get_files), and this GTK lacks it");
    }
    target = content != NULL ? hero_ui_gtk.drop_target_new(hero_ui_gtk.file_list_get_type(), HERO_GDK_ACTION_COPY) : NULL;
    if (target == NULL) {
        return HERO_UI_LIMIT;
    }
    hero_ui_gtk.event_controller_set_propagation_phase(target, HERO_GTK_PHASE_CAPTURE);
    hero_ui_gtk_connect(target, "motion", (hero_ui_gtk_callback)hero_ui_gtk_drop_motion, id);
    hero_ui_gtk_connect(target, "drop", (hero_ui_gtk_callback)hero_ui_gtk_dropped, id);
    /* The content holds the target from here, and lets it go when it is
     * taken away or the window is destroyed. */
    hero_ui_gtk.widget_add_controller(content, target);
    window->drop_target = target;
    return HERO_UI_OK;
}

int64_t hero_ui_arm_drop(int64_t id, int64_t x, int64_t y, const uint8_t *paths, int64_t count) {
    hero_ui_native *window = hero_ui_find(id);
    hero_ui_gtk_value value;
    int64_t files = 0;
    void **made;
    void *list;
    int handled = 0;

    if (window == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (window->kind != HERO_UI_WINDOW || window->drop_target == NULL || x >= window->content_width || y >= window->content_height) {
        return HERO_UI_INVALID;
    }
    if (hero_ui_gtk.file_list_new_from_array == NULL) {
        return hero_ui_refused(HERO_UI_UNSUPPORTED, "GTK 4.8 makes the file list a drop holds (gdk_file_list_new_from_array), and this GTK lacks it");
    }
    for (int64_t at = 0; at < count; at += 1) {
        files += paths[at] == 0 ? 1 : 0;
    }
    made = hero_layer_alloc_zero((size_t)files, sizeof *made);
    if (made == NULL) {
        return HERO_UI_LIMIT;
    }
    for (int64_t at = 0, each = 0; at < count && each < files; each += 1) {
        made[each] = hero_ui_gtk.file_new_for_path((const char *)(paths + at));
        at += (int64_t)strlen((const char *)(paths + at)) + 1;
    }
    list = hero_ui_gtk.file_list_new_from_array(made, (size_t)files);
    for (int64_t each = 0; each < files; each += 1) {
        hero_ui_gtk.object_unref(made[each]);
    }
    hero_layer_free(made);
    if (list == NULL) {
        return HERO_UI_LIMIT;
    }
    memset(&value, 0, sizeof value);
    (void)hero_ui_gtk.value_init(&value, hero_ui_gtk.file_list_get_type());
    hero_ui_gtk.value_take_boxed(&value, list);
    hero_ui_gtk.signal_emit_by_name(window->drop_target, "drop", &value, (double)x, (double)y, &handled);
    hero_ui_gtk.value_unset(&value);
    return HERO_UI_OK;
}

/* -- AN ICON IN THE TRAY --------------------------------------------------------
 *
 * GTK 4 draws no tray icon (GTK 3's `GtkStatusIcon` is gone), so a tray icon
 * is the desktop's own protocol over the D-Bus session bus: a
 * StatusNotifierItem (`org.kde.StatusNotifierItem`) with its menu as a
 * `com.canonical.dbusmenu` beside it, which the desktop's tray, the host,
 * draws and opens itself. Each icon has a connection of its own, its item at
 * `/StatusNotifierItem`, the path the protocol names for an item registered
 * by its bus name, and its menu at `/MenuBar`: the StatusNotifierWatcher
 * forgets an item when its bus name goes, so closing the connection takes the
 * icon from the tray when it is destroyed or hidden, whatever the watcher.
 * Where no watcher owns `org.kde.StatusNotifierWatcher` the desktop draws no
 * such icon (GNOME without an extension), and making one is `UNSUPPORTED`
 * naming it; a watcher that comes back (its panel restarted) is told every
 * shown icon again.
 *
 * The menu is read from the arm's records each time a host asks, so it
 * cannot drift from what the program set: an item's id is its widget's
 * number, the menu's own 0, a change told as `LayoutUpdated` once per turn
 * of the loop. A host's `clicked` activates the item's action as a window
 * menu's click does, and `inject` sends that same `Event` to the icon through
 * the bus, so a case chooses an item by the path a host's click takes.
 *
 * Its words are the item's title and tip, and its label where it has no
 * image (`XAyatanaLabel`, Ayatana's, which the hosts that draw words read);
 * its image the item's `IconPixmap`, ARGB32 in the network's byte order. A
 * host that draws icons alone shows its own for an icon with no image.
 * Written from the StatusNotifierItem specification of freedesktop.org, the
 * dbusmenu interface's introspection and GIO's documentation. */

#define HERO_UI_GTK_TRAY_ITEM "org.kde.StatusNotifierItem"
#define HERO_UI_GTK_TRAY_WATCHER "org.kde.StatusNotifierWatcher"
#define HERO_UI_GTK_TRAY_MENU "com.canonical.dbusmenu"
#define HERO_UI_GTK_TRAY_ITEM_PATH "/StatusNotifierItem"
#define HERO_UI_GTK_TRAY_MENU_PATH "/MenuBar"
#define HERO_UI_GTK_DBUS_INVALID "org.freedesktop.DBus.Error.InvalidArgs"
/* GDBus's `G_DBUS_CONNECTION_FLAGS_AUTHENTICATION_CLIENT` with
 * `G_DBUS_CONNECTION_FLAGS_MESSAGE_BUS_CONNECTION`. */
#define HERO_G_DBUS_CONNECTION_FLAGS_BUS 9
/* The longest side of the icon an item serves, in pixels: a tray draws one
 * at 16 to 64, and the bus carries every pixel each time a host asks, so a
 * larger image is first drawn smaller by whole blocks. */
#define HERO_UI_GTK_TRAY_ICON_MOST 256

static const char hero_ui_gtk_tray_item_xml[] =
    "<node><interface name='org.kde.StatusNotifierItem'>"
    "<property name='Category' type='s' access='read'/>"
    "<property name='Id' type='s' access='read'/>"
    "<property name='Title' type='s' access='read'/>"
    "<property name='Status' type='s' access='read'/>"
    "<property name='WindowId' type='i' access='read'/>"
    "<property name='IconThemePath' type='s' access='read'/>"
    "<property name='IconName' type='s' access='read'/>"
    "<property name='IconPixmap' type='a(iiay)' access='read'/>"
    "<property name='OverlayIconName' type='s' access='read'/>"
    "<property name='OverlayIconPixmap' type='a(iiay)' access='read'/>"
    "<property name='AttentionIconName' type='s' access='read'/>"
    "<property name='AttentionIconPixmap' type='a(iiay)' access='read'/>"
    "<property name='AttentionMovieName' type='s' access='read'/>"
    "<property name='ToolTip' type='(sa(iiay)ss)' access='read'/>"
    "<property name='ItemIsMenu' type='b' access='read'/>"
    "<property name='Menu' type='o' access='read'/>"
    "<property name='XAyatanaLabel' type='s' access='read'/>"
    "<property name='XAyatanaLabelGuide' type='s' access='read'/>"
    "<method name='ContextMenu'><arg name='x' type='i' direction='in'/><arg name='y' type='i' direction='in'/></method>"
    "<method name='Activate'><arg name='x' type='i' direction='in'/><arg name='y' type='i' direction='in'/></method>"
    "<method name='SecondaryActivate'><arg name='x' type='i' direction='in'/><arg name='y' type='i' direction='in'/></method>"
    "<method name='Scroll'><arg name='delta' type='i' direction='in'/><arg name='orientation' type='s' direction='in'/></method>"
    "<signal name='NewTitle'/><signal name='NewIcon'/><signal name='NewAttentionIcon'/><signal name='NewOverlayIcon'/><signal name='NewToolTip'/>"
    "<signal name='NewStatus'><arg name='status' type='s'/></signal>"
    "<signal name='XAyatanaNewLabel'><arg name='label' type='s'/><arg name='guide' type='s'/></signal>"
    "</interface></node>";

static const char hero_ui_gtk_tray_menu_xml[] =
    "<node><interface name='com.canonical.dbusmenu'>"
    "<property name='Version' type='u' access='read'/>"
    "<property name='TextDirection' type='s' access='read'/>"
    "<property name='Status' type='s' access='read'/>"
    "<property name='IconThemePath' type='as' access='read'/>"
    "<method name='GetLayout'><arg name='parentId' type='i' direction='in'/><arg name='recursionDepth' type='i' direction='in'/>"
    "<arg name='propertyNames' type='as' direction='in'/><arg name='revision' type='u' direction='out'/><arg name='layout' type='(ia{sv}av)' direction='out'/></method>"
    "<method name='GetGroupProperties'><arg name='ids' type='ai' direction='in'/><arg name='propertyNames' type='as' direction='in'/>"
    "<arg name='properties' type='a(ia{sv})' direction='out'/></method>"
    "<method name='GetProperty'><arg name='id' type='i' direction='in'/><arg name='name' type='s' direction='in'/><arg name='value' type='v' direction='out'/></method>"
    "<method name='Event'><arg name='id' type='i' direction='in'/><arg name='eventId' type='s' direction='in'/><arg name='data' type='v' direction='in'/>"
    "<arg name='timestamp' type='u' direction='in'/></method>"
    "<method name='EventGroup'><arg name='events' type='a(isvu)' direction='in'/><arg name='idErrors' type='ai' direction='out'/></method>"
    "<method name='AboutToShow'><arg name='id' type='i' direction='in'/><arg name='needUpdate' type='b' direction='out'/></method>"
    "<method name='AboutToShowGroup'><arg name='ids' type='ai' direction='in'/><arg name='updatesNeeded' type='ai' direction='out'/>"
    "<arg name='idErrors' type='ai' direction='out'/></method>"
    "<signal name='ItemsPropertiesUpdated'><arg name='updatedProps' type='a(ia{sv})'/><arg name='removedProps' type='a(ias)'/></signal>"
    "<signal name='LayoutUpdated'><arg name='revision' type='u'/><arg name='parent' type='i'/></signal>"
    "<signal name='ItemActivationRequested'><arg name='id' type='i'/><arg name='timestamp' type='u'/></signal>"
    "</interface></node>";

/* The two interfaces as GIO reads them, the item's and the menu's, parsed
 * once by the UI thread, the one thread that makes a tray, and kept for its
 * life, as the library is. */
static _Thread_local void *hero_ui_gtk_tray_nodes[2];
static _Thread_local void *hero_ui_gtk_tray_interfaces[2];

static bool hero_ui_gtk_tray_described(void) {
    static const char *const xml[2] = {hero_ui_gtk_tray_item_xml, hero_ui_gtk_tray_menu_xml};
    static const char *const names[2] = {HERO_UI_GTK_TRAY_ITEM, HERO_UI_GTK_TRAY_MENU};

    for (size_t i = 0; i < 2; i += 1) {
        if (hero_ui_gtk_tray_nodes[i] == NULL) {
            hero_ui_gerror *error = NULL;

            hero_ui_gtk_tray_nodes[i] = hero_ui_gtk.dbus_node_info_new_for_xml(xml[i], &error);
            if (error != NULL) {
                hero_ui_gtk.error_free(error);
            }
            if (hero_ui_gtk_tray_nodes[i] == NULL) {
                return false;
            }
            hero_ui_gtk_tray_interfaces[i] = hero_ui_gtk.dbus_node_info_lookup_interface(hero_ui_gtk_tray_nodes[i], names[i]);
        }
        if (hero_ui_gtk_tray_interfaces[i] == NULL) {
            return false;
        }
    }
    return true;
}

/* The tray icon whose object or watch carried `data`, while `connection` is
 * still its own, else NULL. */
static hero_ui_native *hero_ui_gtk_tray_at(void *data, void *connection) {
    hero_ui_native *tray = hero_ui_find((int64_t)(intptr_t)data);

    return tray != NULL && tray->kind == HERO_UI_TRAY && connection != NULL && tray->bus == connection ? tray : NULL;
}

/* The tray icon whose menu `node` stands in, at any depth, or the icon
 * itself; else NULL. A menu's item, separator or inner menu stands in the
 * window, or the tray icon, its menu holds its actions for (`window`). */
static hero_ui_native *hero_ui_gtk_tray_of_node(const hero_ui_native *node) {
    hero_ui_native *top = node != NULL ? hero_ui_find(node->window) : NULL;

    return top != NULL && top->kind == HERO_UI_TRAY ? top : NULL;
}

/* What a host names `id` in tray icon `tray`'s menu into `*node`: 0 the menu
 * itself, NULL where the icon has none; else an item, a separator or a menu
 * inside it. False where the menu holds no such id. */
static bool hero_ui_gtk_tray_node(const hero_ui_native *tray, int32_t id, hero_ui_native **node) {
    hero_ui_native *found;

    if (id == 0) {
        *node = tray->context != 0 ? hero_ui_find(tray->context) : NULL;
        return true;
    }
    found = id > 0 ? hero_ui_find(id) : NULL;
    if (found == NULL || found->window != tray->id || (found->kind != HERO_UI_MENU && found->kind != HERO_UI_MENU_ITEM && found->kind != HERO_UI_MENU_SEPARATOR)) {
        return false;
    }
    *node = found;
    return true;
}

/* -- Its menu, as the host reads it -- */

/* Whether a host asking for `names` (none: every one) wants `name`. */
static bool hero_ui_gtk_tray_wanted(const char *const *names, const char *name) {
    if (names == NULL || names[0] == NULL) {
        return true;
    }
    for (size_t i = 0; names[i] != NULL; i += 1) {
        if (strcmp(names[i], name) == 0) {
            return true;
        }
    }
    return false;
}

static void hero_ui_gtk_tray_put(void *props, const char *name, void *value) {
    hero_ui_gtk.variant_builder_add_value(props, hero_ui_gtk.variant_new("{sv}", name, value));
}

/* Whether `node` and every menu above it, up to the tray icon, take the
 * person's choice. */
static bool hero_ui_gtk_tray_enabled(const hero_ui_native *node) {
    for (const hero_ui_native *at = node; at != NULL; at = hero_ui_find(at->parent)) {
        if (!at->enabled) {
            return false;
        }
        if (at->kind == HERO_UI_TRAY) {
            return true;
        }
    }
    return false;
}

/* Item `item`'s shortcut, as dbusmenu shows one: its keys held, then its
 * key, by GDK's names. */
static void hero_ui_gtk_tray_shortcut(void *props, const hero_ui_native *item) {
    const char *keys[4];
    size_t held = 0;
    const char *key = hero_ui_gtk.keyval_name(item->keyval);
    void *one;

    if (key == NULL) {
        return;
    }
    if ((item->held & HERO_GDK_CONTROL_MASK) != 0) {
        keys[held++] = "Control";
    }
    if ((item->held & HERO_GDK_ALT_MASK) != 0) {
        keys[held++] = "Alt";
    }
    if ((item->held & HERO_GDK_SHIFT_MASK) != 0) {
        keys[held++] = "Shift";
    }
    keys[held++] = key;
    one = hero_ui_gtk.variant_new_strv(keys, (long)held);
    hero_ui_gtk_tray_put(props, "shortcut", hero_ui_gtk.variant_new_array("as", &one, 1));
}

/* The properties of `node` a host asks by `names`, dbusmenu's: NULL or the
 * context menu is the menu itself. */
static void *hero_ui_gtk_tray_props(const hero_ui_native *node, const char *const *names) {
    void *props = hero_ui_gtk.variant_builder_new("a{sv}");
    void *made;

    if (node == NULL || node->kind == HERO_UI_CONTEXT_MENU) {
        if (hero_ui_gtk_tray_wanted(names, "children-display")) {
            hero_ui_gtk_tray_put(props, "children-display", hero_ui_gtk.variant_new_string("submenu"));
        }
    } else if (node->kind == HERO_UI_MENU_SEPARATOR) {
        if (hero_ui_gtk_tray_wanted(names, "type")) {
            hero_ui_gtk_tray_put(props, "type", hero_ui_gtk.variant_new_string("separator"));
        }
        if (hero_ui_gtk_tray_wanted(names, "visible")) {
            hero_ui_gtk_tray_put(props, "visible", hero_ui_gtk.variant_new_boolean(node->visible ? 1 : 0));
        }
    } else {
        if (hero_ui_gtk_tray_wanted(names, "label")) {
            /* dbusmenu reads `_` as a key's mark, as GTK's menus do. */
            char *label = hero_ui_gtk_marked(node->label);

            hero_ui_gtk_tray_put(props, "label", hero_ui_gtk.variant_new_string(label != NULL ? label : ""));
            hero_layer_free(label);
        }
        if (hero_ui_gtk_tray_wanted(names, "enabled")) {
            hero_ui_gtk_tray_put(props, "enabled", hero_ui_gtk.variant_new_boolean(hero_ui_gtk_tray_enabled(node) ? 1 : 0));
        }
        if (hero_ui_gtk_tray_wanted(names, "visible")) {
            hero_ui_gtk_tray_put(props, "visible", hero_ui_gtk.variant_new_boolean(node->visible ? 1 : 0));
        }
        if (node->kind == HERO_UI_MENU && hero_ui_gtk_tray_wanted(names, "children-display")) {
            hero_ui_gtk_tray_put(props, "children-display", hero_ui_gtk.variant_new_string("submenu"));
        }
        if (node->kind == HERO_UI_MENU_ITEM && node->check != HERO_UI_CHECK_NONE) {
            if (hero_ui_gtk_tray_wanted(names, "toggle-type")) {
                hero_ui_gtk_tray_put(props, "toggle-type", hero_ui_gtk.variant_new_string(node->check == HERO_UI_CHECK_RADIO ? "radio" : "checkmark"));
            }
            if (hero_ui_gtk_tray_wanted(names, "toggle-state")) {
                hero_ui_gtk_tray_put(props, "toggle-state", hero_ui_gtk.variant_new("i", node->checked ? 1 : 0));
            }
        }
        if (node->kind == HERO_UI_MENU_ITEM && node->keyval != 0 && hero_ui_gtk_tray_wanted(names, "shortcut")) {
            hero_ui_gtk_tray_shortcut(props, node);
        }
    }
    made = hero_ui_gtk.variant_builder_end(props);
    hero_ui_gtk.variant_builder_unref(props);
    return made;
}

/* `node`'s layout, `(ia{sv}av)`, its children `depth` deep (below 0 every
 * one): a menu's shown children, in their order; NULL the menu a tray icon
 * without one has, empty. */
static void *hero_ui_gtk_tray_layout(const hero_ui_native *node, int32_t depth, const char *const *names) {
    bool root = node == NULL || node->kind == HERO_UI_CONTEXT_MENU;
    void *children = hero_ui_gtk.variant_builder_new("av");
    void *props = hero_ui_gtk_tray_props(node, names);
    void *made;

    if (node != NULL && depth != 0 && (node->kind == HERO_UI_MENU || (root && node->visible))) {
        for (int64_t i = 0; i < node->order.count; i += 1) {
            hero_ui_native *child = hero_ui_find(node->order.at[i]);

            if (child != NULL && child->id <= INT32_MAX) {
                hero_ui_gtk.variant_builder_add_value(children, hero_ui_gtk.variant_new_variant(hero_ui_gtk_tray_layout(child, depth > 0 ? depth - 1 : -1, names)));
            }
        }
    }
    made = hero_ui_gtk.variant_new("(i@a{sv}@av)", root ? 0 : (int32_t)node->id, props, hero_ui_gtk.variant_builder_end(children));
    hero_ui_gtk.variant_builder_unref(children);
    return made;
}

/* Adds `(id, properties)` of `node` and of every node under it to `out`. */
static void hero_ui_gtk_tray_every(void *out, const hero_ui_native *node, const char *const *names) {
    bool root = node == NULL || node->kind == HERO_UI_CONTEXT_MENU;

    hero_ui_gtk.variant_builder_add_value(out, hero_ui_gtk.variant_new("(i@a{sv})", root ? 0 : (int32_t)node->id, hero_ui_gtk_tray_props(node, names)));
    for (int64_t i = 0; node != NULL && (root || node->kind == HERO_UI_MENU) && i < node->order.count; i += 1) {
        hero_ui_native *child = hero_ui_find(node->order.at[i]);

        if (child != NULL && child->id <= INT32_MAX) {
            hero_ui_gtk_tray_every(out, child, names);
        }
    }
}

/* What a host's event on `node` does: `clicked` on an item the person may
 * choose activates its action, as a window menu's click does. */
static void hero_ui_gtk_tray_event(hero_ui_native *node, const char *event) {
    if (node != NULL && node->kind == HERO_UI_MENU_ITEM && strcmp(event, "clicked") == 0 && hero_ui_gtk_usable(node)) {
        /* A radio item's action takes its target, as its menu hands it. */
        hero_ui_gtk.action_activate(node->action, node->check == HERO_UI_CHECK_RADIO ? hero_ui_gtk.variant_new_string(HERO_UI_GTK_RADIO_ON) : NULL);
    }
}

/* Argument `index` of a call's `parameters`, read as an `i`, a `u` or an
 * `s`: GIO checked each call's arguments against the interface. */
static int32_t hero_ui_gtk_tray_int(void *parameters, size_t index) {
    void *child = hero_ui_gtk.variant_get_child_value(parameters, index);
    int32_t value = hero_ui_gtk.variant_get_int32(child);

    hero_ui_gtk.variant_unref(child);
    return value;
}

static void hero_ui_gtk_tray_menu_call(void *connection, const char *sender, const char *path, const char *interface, const char *method, void *parameters, void *invocation, void *data) {
    hero_ui_native *tray = hero_ui_gtk_tray_at(data, connection);
    hero_ui_native *node = NULL;

    (void)sender;
    (void)path;
    (void)interface;
    if (tray == NULL) {
        hero_ui_gtk.dbus_method_invocation_return_dbus_error(invocation, "org.freedesktop.DBus.Error.UnknownObject", "this tray icon is gone");
        return;
    }
    if (strcmp(method, "GetLayout") == 0 || strcmp(method, "GetGroupProperties") == 0) {
        bool layout = method[3] == 'L';
        void *asked = hero_ui_gtk.variant_get_child_value(parameters, layout ? 2 : 1);
        const char **names = hero_ui_gtk.variant_get_strv(asked, NULL);

        if (layout && !hero_ui_gtk_tray_node(tray, hero_ui_gtk_tray_int(parameters, 0), &node)) {
            hero_ui_gtk.dbus_method_invocation_return_dbus_error(invocation, HERO_UI_GTK_DBUS_INVALID, "this tray icon's menu holds no item of that id");
        } else if (layout) {
            void *tree = hero_ui_gtk_tray_layout(node, hero_ui_gtk_tray_int(parameters, 1), names);

            hero_ui_gtk.dbus_method_invocation_return_value(invocation, hero_ui_gtk.variant_new("(u@(ia{sv}av))", tray->revision, tree));
        } else {
            void *wanted = hero_ui_gtk.variant_get_child_value(parameters, 0);
            size_t count = 0;
            const int32_t *ids = hero_ui_gtk.variant_get_fixed_array(wanted, &count, sizeof *ids);
            void *out = hero_ui_gtk.variant_builder_new("a(ia{sv})");

            if (count == 0) {
                /* No id asks every item's. */
                (void)hero_ui_gtk_tray_node(tray, 0, &node);
                hero_ui_gtk_tray_every(out, node, names);
            }
            for (size_t i = 0; i < count; i += 1) {
                if (hero_ui_gtk_tray_node(tray, ids[i], &node)) {
                    hero_ui_gtk.variant_builder_add_value(out, hero_ui_gtk.variant_new("(i@a{sv})", ids[i], hero_ui_gtk_tray_props(node, names)));
                }
            }
            hero_ui_gtk.dbus_method_invocation_return_value(invocation, hero_ui_gtk.variant_new("(@a(ia{sv}))", hero_ui_gtk.variant_builder_end(out)));
            hero_ui_gtk.variant_builder_unref(out);
            hero_ui_gtk.variant_unref(wanted);
        }
        hero_ui_gtk.g_free(names);
        hero_ui_gtk.variant_unref(asked);
        return;
    }
    if (strcmp(method, "GetProperty") == 0) {
        void *asked = hero_ui_gtk.variant_get_child_value(parameters, 1);
        const char *names[2] = {hero_ui_gtk.variant_get_string(asked, NULL), NULL};
        void *props = hero_ui_gtk_tray_node(tray, hero_ui_gtk_tray_int(parameters, 0), &node) ? hero_ui_gtk.variant_ref_sink(hero_ui_gtk_tray_props(node, names)) : NULL;

        if (props != NULL && hero_ui_gtk.variant_n_children(props) == 1) {
            void *entry = hero_ui_gtk.variant_get_child_value(props, 0);
            void *value = hero_ui_gtk.variant_get_child_value(entry, 1);

            hero_ui_gtk.dbus_method_invocation_return_value(invocation, hero_ui_gtk.variant_new("(@v)", value));
            hero_ui_gtk.variant_unref(value);
            hero_ui_gtk.variant_unref(entry);
        } else {
            hero_ui_gtk.dbus_method_invocation_return_dbus_error(invocation, HERO_UI_GTK_DBUS_INVALID, "this tray icon's menu holds no such item, or the item no such property");
        }
        if (props != NULL) {
            hero_ui_gtk.variant_unref(props);
        }
        hero_ui_gtk.variant_unref(asked);
        return;
    }
    if (strcmp(method, "Event") == 0 || strcmp(method, "AboutToShow") == 0) {
        if (!hero_ui_gtk_tray_node(tray, hero_ui_gtk_tray_int(parameters, 0), &node)) {
            hero_ui_gtk.dbus_method_invocation_return_dbus_error(invocation, HERO_UI_GTK_DBUS_INVALID, "this tray icon's menu holds no item of that id");
        } else if (method[0] == 'E') {
            void *event = hero_ui_gtk.variant_get_child_value(parameters, 1);

            hero_ui_gtk_tray_event(node, hero_ui_gtk.variant_get_string(event, NULL));
            hero_ui_gtk.variant_unref(event);
            hero_ui_gtk.dbus_method_invocation_return_value(invocation, NULL);
        } else {
            /* The menu is always read whole, so it needs no update first. */
            hero_ui_gtk.dbus_method_invocation_return_value(invocation, hero_ui_gtk.variant_new("(b)", 0));
        }
        return;
    }
    if (strcmp(method, "EventGroup") == 0 || strcmp(method, "AboutToShowGroup") == 0) {
        bool events = method[0] == 'E';
        void *asked = hero_ui_gtk.variant_get_child_value(parameters, 0);
        size_t count = hero_ui_gtk.variant_n_children(asked);
        size_t failed = 0;
        void *errors = hero_ui_gtk.variant_builder_new("ai");
        void *errors_made;

        for (size_t i = 0; i < count; i += 1) {
            void *each = hero_ui_gtk.variant_get_child_value(asked, i);
            int32_t id = events ? hero_ui_gtk_tray_int(each, 0) : hero_ui_gtk.variant_get_int32(each);

            if (!hero_ui_gtk_tray_node(tray, id, &node)) {
                hero_ui_gtk.variant_builder_add_value(errors, hero_ui_gtk.variant_new("i", id));
                failed += 1;
            } else if (events) {
                void *event = hero_ui_gtk.variant_get_child_value(each, 1);

                hero_ui_gtk_tray_event(node, hero_ui_gtk.variant_get_string(event, NULL));
                hero_ui_gtk.variant_unref(event);
            }
            hero_ui_gtk.variant_unref(each);
        }
        errors_made = hero_ui_gtk.variant_ref_sink(hero_ui_gtk.variant_builder_end(errors));
        hero_ui_gtk.variant_builder_unref(errors);
        if (events && count > 0 && failed == count) {
            hero_ui_gtk.dbus_method_invocation_return_dbus_error(invocation, HERO_UI_GTK_DBUS_INVALID, "this tray icon's menu holds no item of those ids");
        } else if (events) {
            hero_ui_gtk.dbus_method_invocation_return_value(invocation, hero_ui_gtk.variant_new("(@ai)", errors_made));
        } else {
            hero_ui_gtk.dbus_method_invocation_return_value(invocation, hero_ui_gtk.variant_new("(@ai@ai)", hero_ui_gtk.variant_new_array("i", NULL, 0), errors_made));
        }
        hero_ui_gtk.variant_unref(errors_made);
        hero_ui_gtk.variant_unref(asked);
        return;
    }
    hero_ui_gtk.dbus_method_invocation_return_dbus_error(invocation, "org.freedesktop.DBus.Error.UnknownMethod", "the menu has no such method");
}

static void *hero_ui_gtk_tray_menu_property(void *connection, const char *sender, const char *path, const char *interface, const char *property, hero_ui_gerror **error, void *data) {
    (void)connection;
    (void)sender;
    (void)path;
    (void)interface;
    (void)error;
    (void)data;
    if (strcmp(property, "Version") == 0) {
        return hero_ui_gtk.variant_new("u", 3u);
    }
    if (strcmp(property, "TextDirection") == 0) {
        return hero_ui_gtk.variant_new_string("ltr");
    }
    if (strcmp(property, "Status") == 0) {
        return hero_ui_gtk.variant_new_string("normal");
    }
    /* IconThemePath: none. */
    return hero_ui_gtk.variant_new_strv(NULL, 0);
}

/* -- The item, as the host reads it -- */

/* Tray icon `tray`'s image, `a(iiay)`: none where it has none, or for an
 * icon of the protocol's that this arm draws none of. */
static void *hero_ui_gtk_tray_pixmap(const hero_ui_native *tray) {
    void *icons = hero_ui_gtk.variant_builder_new("a(iiay)");
    void *made;

    if (tray != NULL && tray->argb != NULL) {
        void *bytes = hero_ui_gtk.variant_new_fixed_array("y", tray->argb, (size_t)(tray->image_width * tray->image_height * 4), 1);

        hero_ui_gtk.variant_builder_add_value(icons, hero_ui_gtk.variant_new("(ii@ay)", (int)tray->image_width, (int)tray->image_height, bytes));
    }
    made = hero_ui_gtk.variant_builder_end(icons);
    hero_ui_gtk.variant_builder_unref(icons);
    return made;
}

static void hero_ui_gtk_tray_item_call(void *connection, const char *sender, const char *path, const char *interface, const char *method, void *parameters, void *invocation, void *data) {
    (void)connection;
    (void)sender;
    (void)path;
    (void)interface;
    (void)method;
    (void)parameters;
    (void)data;
    /* The icon is its menu (`ItemIsMenu`): a click opens it in the host, and
     * neither a click, a secondary click nor a scroll is told. */
    hero_ui_gtk.dbus_method_invocation_return_value(invocation, NULL);
}

static void *hero_ui_gtk_tray_item_property(void *connection, const char *sender, const char *path, const char *interface, const char *property, hero_ui_gerror **error, void *data) {
    hero_ui_native *tray = hero_ui_gtk_tray_at(data, connection);
    const char *words = tray != NULL && tray->label != NULL ? tray->label : "";

    (void)sender;
    (void)path;
    (void)interface;
    (void)error;
    if (strcmp(property, "Category") == 0) {
        return hero_ui_gtk.variant_new_string("ApplicationStatus");
    }
    if (strcmp(property, "Id") == 0) {
        char name[256];
        char id[320];

        hero_ui_gtk_program_name(name, sizeof name);
        (void)snprintf(id, sizeof id, "%s-%lld", name, tray != NULL ? (long long)tray->id : 0LL);
        return hero_ui_gtk.variant_new_string(id);
    }
    if (strcmp(property, "Title") == 0) {
        /* What a screen reader names it by, where the program named it. */
        return hero_ui_gtk.variant_new_string(tray != NULL && tray->accessible != NULL ? tray->accessible : words);
    }
    if (strcmp(property, "Status") == 0) {
        return hero_ui_gtk.variant_new_string("Active");
    }
    if (strcmp(property, "WindowId") == 0) {
        return hero_ui_gtk.variant_new("i", 0);
    }
    if (strcmp(property, "IconPixmap") == 0) {
        return hero_ui_gtk_tray_pixmap(tray);
    }
    if (strcmp(property, "OverlayIconPixmap") == 0 || strcmp(property, "AttentionIconPixmap") == 0) {
        return hero_ui_gtk_tray_pixmap(NULL);
    }
    if (strcmp(property, "ToolTip") == 0) {
        return hero_ui_gtk.variant_new("(s@a(iiay)ss)", "", hero_ui_gtk_tray_pixmap(NULL), words, tray != NULL && tray->tip != NULL ? tray->tip : "");
    }
    if (strcmp(property, "ItemIsMenu") == 0) {
        return hero_ui_gtk.variant_new_boolean(1);
    }
    if (strcmp(property, "Menu") == 0) {
        return hero_ui_gtk.variant_new("o", HERO_UI_GTK_TRAY_MENU_PATH);
    }
    if (strcmp(property, "XAyatanaLabel") == 0) {
        return hero_ui_gtk.variant_new_string(tray != NULL && tray->argb == NULL ? words : "");
    }
    /* IconName, IconThemePath, OverlayIconName, AttentionIconName,
     * AttentionMovieName, XAyatanaLabelGuide: none. */
    return hero_ui_gtk.variant_new_string("");
}

static const hero_ui_gtk_dbus_vtable hero_ui_gtk_tray_item_vtable = {
    .method_call = hero_ui_gtk_tray_item_call,
    .get_property = hero_ui_gtk_tray_item_property,
};

static const hero_ui_gtk_dbus_vtable hero_ui_gtk_tray_menu_vtable = {
    .method_call = hero_ui_gtk_tray_menu_call,
    .get_property = hero_ui_gtk_tray_menu_property,
};

/* Tells the host tray icon `tray`'s words, name and image changed. */
static void hero_ui_gtk_tray_words(hero_ui_native *tray) {
    static const char *const changed[] = {"NewTitle", "NewIcon", "NewToolTip"};
    const char *words = tray->label != NULL ? tray->label : "";

    if (tray->bus == NULL) {
        return;
    }
    for (size_t i = 0; i < sizeof changed / sizeof changed[0]; i += 1) {
        (void)hero_ui_gtk.dbus_connection_emit_signal(tray->bus, NULL, HERO_UI_GTK_TRAY_ITEM_PATH, HERO_UI_GTK_TRAY_ITEM, changed[i], NULL, NULL);
    }
    (void)hero_ui_gtk.dbus_connection_emit_signal(tray->bus, NULL, HERO_UI_GTK_TRAY_ITEM_PATH, HERO_UI_GTK_TRAY_ITEM, "XAyatanaNewLabel", hero_ui_gtk.variant_new("(ss)", tray->argb == NULL ? words : "", ""), NULL);
}

/* Whether a layout's change waits for the loop's next turn to be told. */
static _Thread_local bool hero_ui_gtk_tray_due;

/* Tells each tray icon's host its menu changed: once a turn, however many
 * calls changed it. */
static int hero_ui_gtk_tray_tell(void *data) {
    (void)data;
    hero_ui_gtk_tray_due = false;
    for (size_t at = 0; at < hero_ui_map_room(); at += 1) {
        hero_ui_native *tray = hero_ui_at(at);

        if (tray != NULL && tray->kind == HERO_UI_TRAY && tray->layout_due) {
            tray->layout_due = false;
            tray->revision += 1u;
            if (tray->bus != NULL) {
                (void)hero_ui_gtk.dbus_connection_emit_signal(tray->bus, NULL, HERO_UI_GTK_TRAY_MENU_PATH, HERO_UI_GTK_TRAY_MENU, "LayoutUpdated", hero_ui_gtk.variant_new("(ui)", tray->revision, 0), NULL);
            }
        }
    }
    return 0;
}

static void hero_ui_gtk_tray_changed(const hero_ui_native *node) {
    hero_ui_native *tray = hero_ui_gtk_tray_of_node(node);

    if (tray == NULL) {
        return;
    }
    tray->layout_due = true;
    if (!hero_ui_gtk_tray_due) {
        hero_ui_gtk_tray_due = true;
        (void)hero_ui_gtk.idle_add(hero_ui_gtk_tray_tell, NULL);
    }
}

/* -- Shown, hidden, made and destroyed -- */

/* A call through the bus whose answer tells nothing: the registration with
 * the watcher and the injected click. */
static void hero_ui_gtk_tray_sent(void *source, void *result, void *data) {
    hero_ui_gerror *error = NULL;
    void *reply = hero_ui_gtk.dbus_connection_call_finish(source, result, &error);

    (void)data;
    if (reply != NULL) {
        hero_ui_gtk.variant_unref(reply);
    }
    if (error != NULL) {
        hero_ui_gtk.error_free(error);
    }
}

/* Registers tray icon `tray`'s item with the watcher by its bus name. Not
 * waited for: a watcher may read the item before it answers, and the item
 * answers on this thread. */
static void hero_ui_gtk_tray_register(hero_ui_native *tray) {
    const char *name = hero_ui_gtk.dbus_connection_get_unique_name(tray->bus);

    if (name != NULL) {
        hero_ui_gtk.dbus_connection_call(tray->bus, HERO_UI_GTK_TRAY_WATCHER, "/StatusNotifierWatcher", HERO_UI_GTK_TRAY_WATCHER, "RegisterStatusNotifierItem", hero_ui_gtk.variant_new("(s)", name), NULL, 0, -1, NULL,
                                         hero_ui_gtk_tray_sent, NULL);
    }
}

/* The watcher's name changed owner: a new watcher is told the icon again. */
static void hero_ui_gtk_tray_watcher_moved(void *connection, const char *sender, const char *path, const char *interface, const char *signal, void *parameters, void *data) {
    hero_ui_native *tray = hero_ui_gtk_tray_at(data, connection);
    void *owner;

    (void)sender;
    (void)path;
    (void)interface;
    (void)signal;
    if (tray == NULL || !hero_ui_gtk.variant_is_of_type(parameters, "(sss)")) {
        return;
    }
    owner = hero_ui_gtk.variant_get_child_value(parameters, 2);
    if (hero_ui_gtk.variant_get_string(owner, NULL)[0] != '\0') {
        hero_ui_gtk_tray_register(tray);
    }
    hero_ui_gtk.variant_unref(owner);
}

/* Takes tray icon `tray` from the desktop's tray: its connection closed, so
 * the watcher forgets its item. */
static void hero_ui_gtk_tray_hide(hero_ui_native *tray) {
    void *bus = tray->bus;

    if (bus == NULL) {
        return;
    }
    tray->bus = NULL;
    if (tray->watcher_watch != 0) {
        hero_ui_gtk.dbus_connection_signal_unsubscribe(bus, tray->watcher_watch);
    }
    if (tray->menu_object != 0) {
        (void)hero_ui_gtk.dbus_connection_unregister_object(bus, tray->menu_object);
    }
    if (tray->item_object != 0) {
        (void)hero_ui_gtk.dbus_connection_unregister_object(bus, tray->item_object);
    }
    tray->watcher_watch = 0;
    tray->menu_object = 0;
    tray->item_object = 0;
    (void)hero_ui_gtk.dbus_connection_close_sync(bus, NULL, NULL);
    hero_ui_gtk.object_unref(bus);
}

/* The machine's id as GIO reads it for `dbus-launch --autolaunch`, into
 * `id`, by GLib 2.84.4's `_g_dbus_get_machine_id` (`gio/gdbusprivate.c`,
 * read 2026-12-08 at the tag on GNOME's GitHub mirror): the first of
 * `/var/lib/dbus/machine-id` and `/etc/machine-id` that can be read, which
 * must hold thirty-two lowercase hexadecimal digits, not all zero, then one
 * newline and nothing after it. False where it does not, as GIO then fails
 * the lookup and launches nothing. */
static bool hero_ui_gtk_machine_id(char id[33]) {
    /* Automatic, two pointers made per call: the `runtime` suite's sweep of
     * what survives between calls reads a `T *const` as mutable on purpose. */
    const char *const places[] = {"/var/lib/dbus/machine-id", "/etc/machine-id"};

    for (size_t at = 0; at < sizeof places / sizeof places[0]; at++) {
        char read_in[64];
        ssize_t got;
        int fd;

        do {
            fd = open(places[at], O_RDONLY | O_CLOEXEC);
        } while (fd < 0 && errno == EINTR);
        if (fd < 0) {
            continue;
        }
        do {
            got = read(fd, read_in, sizeof read_in);
        } while (got < 0 && errno == EINTR);
        (void)close(fd);
        if (got < 0) {
            continue;
        }
        /* This file is the one GIO reads: a wrong one is not passed over. */
        bool whole = got == 33 && read_in[32] == '\n';
        bool nonzero = false;

        for (size_t i = 0; i < 32 && whole; i++) {
            char c = read_in[i];

            whole = (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f');
            nonzero = nonzero || c != '0';
        }
        if (!whole || !nonzero) {
            return false;
        }
        memcpy(id, read_in, 32);
        id[32] = '\0';
        return true;
    }
    return false;
}

/* Whether the X display GTK opened holds an owner of the selection
 * `dbus-launch --autolaunch` owns for this user on this machine,
 * `_DBUS_SESSION_BUS_SELECTION_<user>_<machine id>`, the user's name being
 * the one `getpwuid` gives the real user id, as `dbus-launch` asks it. False
 * where the display is not X11, Xlib's call was not found, or the user's
 * name or the machine's id cannot be read. Only the owner is asked: no
 * property of a window of another client is read, so no X error, which GDK
 * ends the process on where nothing traps it, can arise here. */
static bool hero_ui_gtk_bus_autolaunched(void) {
    void *xd = hero_ui_gtk_xdisplay();
    struct passwd entry;
    struct passwd *found = NULL;
    char words[4096];
    char id[33];
    char selection[512];

    if (xd == NULL || hero_ui_gtk.x_get_selection_owner == NULL || !hero_ui_gtk_machine_id(id)) {
        return false;
    }
    if (getpwuid_r(getuid(), &entry, words, sizeof words, &found) != 0 || found == NULL || found->pw_name == NULL || found->pw_name[0] == '\0') {
        return false;
    }
    int wrote = snprintf(selection, sizeof selection, "_DBUS_SESSION_BUS_SELECTION_%s_%s", found->pw_name, id);

    if (wrote <= 0 || (size_t)wrote >= sizeof selection) {
        return false;
    }
    return hero_ui_gtk.x_get_selection_owner(xd, hero_ui_gtk_atom(selection)) != 0;
}

/* Whether a D-Bus session bus is named, so that GIO finds it without
 * launching one of its own (`dbus-launch`'s autolaunch): a bus it launched
 * would hold no watcher, no session manager and no notification server, and
 * it outlives the program, one `dbus-daemon` left per process under Xvfb
 * (defect 2717, measured 2026-11-23). Every lookup of the arm's own asks this
 * first: the tray's, the session's end's, the documents' and the
 * notification's.
 *
 * GTK'S OWN LOOKUPS DO NOT, and the arm cannot keep them from launching one.
 * Read in GTK 4.18.6's and GLib 2.84.4's sources, 2026-12-03: on X11 GTK asks
 * the session bus for the accessibility bus's address before X11's
 * `AT_SPI_BUS` property, at the first accessible a widget makes
 * (`gtk/a11y/gtkatspicontext.c`, `get_bus_address`), and GDK asks it for the
 * file transfer portal at a drop (`gdk/filetransferportal.c`) and for each
 * portal it weighs (`gdk/gdk.c`, `check_portal_interface`); GIO finds the bus
 * in the environment alone, `DBUS_SESSION_BUS_ADDRESS` read at every lookup
 * and a launch where it is unset and XDG_RUNTIME_DIR holds no `bus`
 * (`gio/gdbusaddress.c`, `g_dbus_address_get_for_bus_sync`). So the one lever
 * is that variable set before `gtk_init_check`, for the program's life, a
 * write of the process's environment, which the runtime's doors refuse
 * (`hero_os.h`, `hero_sys.h`): in C a write beside another thread's read is
 * undefined, and design.md §1.12 puts that before a daemon left behind, which
 * corrupts nothing of the program's. GTK's switches are
 * the environment's too (`GTK_A11Y`, `GDK_DEBUG=no-portals`), and 4.18's
 * `gtk_disable_portals` is for portal implementations alone, its documentation
 * says, and leaves the accessibility bus's lookup. A program run on X11 with
 * no session bus named meets the launch every GTK 4 program meets there;
 * `dbus-run-session` names one for it, as the CI's Linux legs do.
 *
 * AND A BUS ALREADY AUTOLAUNCHED FOR THE DISPLAY (defect 3071). Where neither
 * the variable nor the socket names one, GIO hands the lookup to
 * `dbus-launch --autolaunch=<machine id>`, which keeps the bus it launches
 * on the X display as the owner of the selection
 * `_DBUS_SESSION_BUS_SELECTION_<user>_<machine id>` (a prefix its binary
 * holds beside `_DBUS_SESSION_BUS_ADDRESS`), and reuses it rather than
 * launching again.
 * Measured in Linux arm64 under Xvfb (Debian 13, dbus-x11 1.16.2): on
 * 2026-12-04 a second GTK program on the display reused the bus the first
 * autolaunched, the same `dbus-daemon` (lane b41-plat); on 2026-12-08, after
 * one `dbus-launch --autolaunch`, the selection by that name had an owner,
 * and none for another user. So an owner of that selection is a bus GIO
 * reaches with no launch, and the guard took it for none, refusing a tray, a
 * notification or the session's end `unsupported`. The selection is asked on
 * the X display GTK opened, as `dbus-launch` asks `DISPLAY`'s; a display that
 * is not X11 is told no, as before. Unrun: an owner whose address property
 * `dbus-launch` cannot read, which the guard takes for a bus all the same. */
static bool hero_ui_gtk_bus_named(void) {
    const char *runtime = getenv("XDG_RUNTIME_DIR");
    char path[4096];

    if (hero_ui_gtk_named("DBUS_SESSION_BUS_ADDRESS")) {
        return true;
    }
    if (runtime != NULL && runtime[0] == '/' && snprintf(path, sizeof path, "%s/bus", runtime) < (int)sizeof path && access(path, F_OK) == 0) {
        return true;
    }
    return hero_ui_gtk_bus_autolaunched();
}

/* Shows tray icon `tray` in the desktop's tray: a connection of its own, its
 * item and menu served there, registered with the watcher. */
static int64_t hero_ui_gtk_tray_show(hero_ui_native *tray) {
    char words[HERO_UI_WORDS_MOST];
    hero_ui_gerror *error = NULL;
    void *data = (void *)(intptr_t)tray->id;
    void *bus = NULL;
    void *reply;
    char *address;
    bool watched = false;

    if (tray->bus != NULL) {
        return HERO_UI_OK;
    }
    if (!hero_ui_gtk_bus_named()) {
        return hero_ui_refused(HERO_UI_UNSUPPORTED, "no D-Bus session bus is named (neither DBUS_SESSION_BUS_ADDRESS nor XDG_RUNTIME_DIR's bus), and a tray icon reaches the desktop's tray through a StatusNotifierWatcher on one");
    }
    if (!hero_ui_gtk_tray_described()) {
        return hero_ui_refused(HERO_UI_OTHER, "GIO could not read the D-Bus interfaces of a StatusNotifierItem and its menu");
    }
    address = hero_ui_gtk.dbus_address_get_for_bus_sync(HERO_G_BUS_TYPE_SESSION, NULL, &error);
    if (address != NULL) {
        bus = hero_ui_gtk.dbus_connection_new_for_address_sync(address, HERO_G_DBUS_CONNECTION_FLAGS_BUS, NULL, NULL, &error);
        hero_ui_gtk.g_free(address);
    }
    if (bus == NULL) {
        (void)snprintf(words, sizeof words, "no D-Bus session bus answers (%s), and a tray icon reaches the desktop's tray through a StatusNotifierWatcher on it", error != NULL && error->message != NULL ? error->message : "no words");
        if (error != NULL) {
            hero_ui_gtk.error_free(error);
        }
        return hero_ui_refused(HERO_UI_UNSUPPORTED, words);
    }
    reply = hero_ui_gtk.dbus_connection_call_sync(bus, "org.freedesktop.DBus", "/org/freedesktop/DBus", "org.freedesktop.DBus", "NameHasOwner", hero_ui_gtk.variant_new("(s)", HERO_UI_GTK_TRAY_WATCHER), "(b)", 0, 5000, NULL, &error);
    if (reply != NULL) {
        void *owned = hero_ui_gtk.variant_get_child_value(reply, 0);

        watched = hero_ui_gtk.variant_get_boolean(owned) != 0;
        hero_ui_gtk.variant_unref(owned);
        hero_ui_gtk.variant_unref(reply);
    }
    if (error != NULL) {
        hero_ui_gtk.error_free(error);
        error = NULL;
    }
    if (!watched) {
        (void)hero_ui_gtk.dbus_connection_close_sync(bus, NULL, NULL);
        hero_ui_gtk.object_unref(bus);
        return hero_ui_refused(HERO_UI_UNSUPPORTED, "no StatusNotifierWatcher (org.kde.StatusNotifierWatcher) answers on the D-Bus session bus, so the desktop draws no StatusNotifierItem (GNOME draws one only with an extension), and GTK 4 has no tray icon of its own (GTK 3's GtkStatusIcon is gone)");
    }
    tray->item_object = hero_ui_gtk.dbus_connection_register_object(bus, HERO_UI_GTK_TRAY_ITEM_PATH, hero_ui_gtk_tray_interfaces[0], &hero_ui_gtk_tray_item_vtable, data, NULL, &error);
    if (tray->item_object != 0) {
        tray->menu_object = hero_ui_gtk.dbus_connection_register_object(bus, HERO_UI_GTK_TRAY_MENU_PATH, hero_ui_gtk_tray_interfaces[1], &hero_ui_gtk_tray_menu_vtable, data, NULL, &error);
    }
    if (tray->item_object == 0 || tray->menu_object == 0) {
        (void)snprintf(words, sizeof words, "GIO could not serve a tray icon on the D-Bus session bus (%s)", error != NULL && error->message != NULL ? error->message : "no words");
        if (error != NULL) {
            hero_ui_gtk.error_free(error);
        }
        tray->bus = bus;
        hero_ui_gtk_tray_hide(tray);
        return hero_ui_refused(HERO_UI_OTHER, words);
    }
    tray->watcher_watch = hero_ui_gtk.dbus_connection_signal_subscribe(bus, "org.freedesktop.DBus", "org.freedesktop.DBus", "NameOwnerChanged", "/org/freedesktop/DBus", HERO_UI_GTK_TRAY_WATCHER, 0, hero_ui_gtk_tray_watcher_moved, data, NULL);
    tray->bus = bus;
    hero_ui_gtk_tray_register(tray);
    return HERO_UI_OK;
}

static int64_t hero_ui_gtk_tray_shown(hero_ui_native *tray, bool shown) {
    int64_t answer = HERO_UI_OK;

    if (!shown) {
        hero_ui_gtk_tray_hide(tray);
    } else {
        answer = hero_ui_gtk_tray_show(tray);
        tray->visible = answer == HERO_UI_OK;
    }
    return answer;
}

static int64_t hero_ui_gtk_tray_make(hero_ui_native *made) {
    int64_t answer = hero_ui_gtk_tray_show(made);

    if (answer != HERO_UI_OK) {
        hero_ui_gtk_drop(made);
    }
    return answer;
}

static void hero_ui_gtk_tray_drop(hero_ui_native *tray) {
    hero_ui_gtk_tray_hide(tray);
    hero_layer_free(tray->argb);
    tray->argb = NULL;
    if (tray->actions != NULL) {
        hero_ui_gtk.object_unref(tray->actions);
        tray->actions = NULL;
    }
}

static int64_t hero_ui_gtk_tray_named(hero_ui_native *tray, const uint8_t *name, int64_t count) {
    char *made = NULL;

    if (count > 0) {
        made = hero_ui_gtk_text(name, count, false);
        if (made == NULL) {
            return HERO_UI_LIMIT;
        }
    }
    hero_layer_free(tray->accessible);
    tray->accessible = made;
    hero_ui_gtk_tray_words(tray);
    return HERO_UI_OK;
}

/* Keeps `rgba`, `width` by `height`, as tray icon `tray`'s image: ARGB32 in
 * the network's byte order, as the protocol reads it, unpremultiplied; a
 * side past `HERO_UI_GTK_TRAY_ICON_MOST` drawn smaller by the mean of whole
 * blocks, each colour weighed by its alpha. 0 by 0 takes it away. */
static int64_t hero_ui_gtk_tray_image(hero_ui_native *tray, const uint8_t *rgba, int64_t width, int64_t height) {
    int64_t block;
    int64_t made_width;
    int64_t made_height;
    uint8_t *argb = NULL;

    if (width > 0 && height > 0) {
        block = (width > height ? width : height) <= HERO_UI_GTK_TRAY_ICON_MOST ? 1 : ((width > height ? width : height) + HERO_UI_GTK_TRAY_ICON_MOST - 1) / HERO_UI_GTK_TRAY_ICON_MOST;
        made_width = (width + block - 1) / block;
        made_height = (height + block - 1) / block;
        argb = hero_layer_alloc((size_t)(made_width * made_height * 4));
        if (argb == NULL) {
            return HERO_UI_LIMIT;
        }
        for (int64_t y = 0; y < made_height; y += 1) {
            for (int64_t x = 0; x < made_width; x += 1) {
                uint64_t sum[4] = {0, 0, 0, 0};
                uint64_t pixels = 0;
                uint8_t *out = argb + (y * made_width + x) * 4;

                for (int64_t dy = 0; dy < block && y * block + dy < height; dy += 1) {
                    for (int64_t dx = 0; dx < block && x * block + dx < width; dx += 1) {
                        const uint8_t *in = rgba + ((y * block + dy) * width + x * block + dx) * 4;

                        sum[0] += (uint64_t)in[0] * in[3];
                        sum[1] += (uint64_t)in[1] * in[3];
                        sum[2] += (uint64_t)in[2] * in[3];
                        sum[3] += in[3];
                        pixels += 1;
                    }
                }
                out[0] = (uint8_t)(sum[3] / pixels);
                for (size_t c = 0; c < 3; c += 1) {
                    out[c + 1] = (uint8_t)(sum[3] > 0 ? sum[c] / sum[3] : 0);
                }
            }
        }
    } else {
        made_width = 0;
        made_height = 0;
    }
    hero_layer_free(tray->argb);
    tray->argb = argb;
    tray->image_width = made_width;
    tray->image_height = made_height;
    hero_ui_gtk_tray_words(tray);
    return HERO_UI_OK;
}

static int64_t hero_ui_gtk_tray_click(hero_ui_native *tray, const hero_ui_native *item) {
    const char *name = tray->bus != NULL ? hero_ui_gtk.dbus_connection_get_unique_name(tray->bus) : NULL;

    /* A hidden icon's menu is chosen by no one. */
    if (name != NULL) {
        hero_ui_gtk.dbus_connection_call(tray->bus, name, HERO_UI_GTK_TRAY_MENU_PATH, HERO_UI_GTK_TRAY_MENU, "Event", hero_ui_gtk.variant_new("(isvu)", (int32_t)item->id, "clicked", hero_ui_gtk.variant_new("i", 0), 0u), NULL, 0, 5000,
                                         NULL, hero_ui_gtk_tray_sent, NULL);
    }
    return HERO_UI_OK;
}

/* -- THE SESSION'S END ASKING THE PROGRAM ---------------------------------------
 *
 * GTK 4 hears the session's end through `GtkApplication` alone, which this
 * arm opens none of, so the arm speaks the protocol `GtkApplication` speaks
 * outside a sandbox: while an app is open it is a client of
 * `org.gnome.SessionManager` (GNOME's, and the desktops serving that name),
 * registered at `open` and unregistered at `close`. The manager's
 * `QueryEndSession` queues `HERO_UI_EVENT_QUIT` 1 and holds the logout by an
 * inhibitor of the app's (`Inhibit`, its logout flag) before the client
 * answers that it may end, as GTK's `query-end` handlers do, so the logout's
 * dialog names the program until it answers. `answer_quit` 1 takes the
 * inhibitor away and the session's end goes on; 0 keeps it while a
 * `QueryEndSession` of the manager's waits, since the protocol gives a
 * client no way to cancel one, and the person's Cancel in that dialog ends
 * it (`CancelEndSession`). `EndSession` and `CancelEndSession` end every
 * hold, and `close` answers as ending. Where no manager owns that name (a
 * sandbox's or KDE's XDG portal session monitor, X11's XSMP, which GTK 4
 * left, or none at all), no session's end reaches the app, and `ask_quit`
 * refuses `UNSUPPORTED` naming it; elsewhere `ask_quit` 1 runs the handler of
 * `QueryEndSession` itself, its inhibitor a real one. No quit but the
 * session's end is asked of an app on Linux: a desktop's Quit closes its
 * windows, each told as its close, so `ask_quit` 0 refuses `UNSUPPORTED`. */

#define HERO_UI_GTK_SM "org.gnome.SessionManager"
#define HERO_UI_GTK_SM_PATH "/org/gnome/SessionManager"
#define HERO_UI_GTK_SM_CLIENT "org.gnome.SessionManager.ClientPrivate"
/* `GSM_INHIBITOR_FLAG_LOGOUT`. */
#define HERO_UI_GTK_SM_LOGOUT 1u

/* The session bus while the open app is the manager's client, its client's
 * path and its watch of the client's signals; the inhibitor holding the
 * session's end, 0 for none; the asks held; and whether a `QueryEndSession`
 * of the manager's waits on the app. */
static _Thread_local void *hero_ui_gtk_session_bus;
static _Thread_local char *hero_ui_gtk_session_client;
static _Thread_local unsigned hero_ui_gtk_session_watch_id;
static _Thread_local uint32_t hero_ui_gtk_session_cookie;
static _Thread_local int64_t hero_ui_gtk_session_held;
static _Thread_local bool hero_ui_gtk_session_asking;
/* The manager's startup id, `DESKTOP_AUTOSTART_ID`, names one start of the
 * process: the first app that registers with it spends it, and a later app
 * of the process registers as a new client. Kept here, for the process and
 * not the thread, and never taken out of the environment, which the runtime
 * never writes (`hero_sys.h`, NO DOOR WRITES THE ENVIRONMENT; defect 3061):
 * an `unsetenv` beside another thread's `getenv` is undefined in C. */
static _Atomic bool hero_ui_gtk_startup_spent;

/* A call to the session manager, waited for: it answers each of these at
 * once and calls nothing of the app's. Its answer, or NULL. */
static void *hero_ui_gtk_session_call(const char *path, const char *interface, const char *method, void *arguments, const char *reply) {
    hero_ui_gerror *error = NULL;
    void *answer = hero_ui_gtk.dbus_connection_call_sync(hero_ui_gtk_session_bus, HERO_UI_GTK_SM, path, interface, method, arguments, reply, 0, 5000, NULL, &error);

    if (error != NULL) {
        hero_ui_gtk.error_free(error);
    }
    return answer;
}

static void hero_ui_gtk_session_release(void) {
    if (hero_ui_gtk_session_cookie != 0 && hero_ui_gtk_session_bus != NULL) {
        void *answer = hero_ui_gtk_session_call(HERO_UI_GTK_SM_PATH, HERO_UI_GTK_SM, "Uninhibit", hero_ui_gtk.variant_new("(u)", hero_ui_gtk_session_cookie), NULL);

        if (answer != NULL) {
            hero_ui_gtk.variant_unref(answer);
        }
    }
    hero_ui_gtk_session_cookie = 0;
}

static void hero_ui_gtk_session_hold(void) {
    char name[256];
    void *answer;

    if (hero_ui_gtk_session_cookie != 0 || hero_ui_gtk_session_bus == NULL) {
        return;
    }
    hero_ui_gtk_program_name(name, sizeof name);
    answer = hero_ui_gtk_session_call(HERO_UI_GTK_SM_PATH, HERO_UI_GTK_SM, "Inhibit", hero_ui_gtk.variant_new("(susu)", name, 0u, "the program asks the person before it ends", HERO_UI_GTK_SM_LOGOUT), "(u)");
    if (answer != NULL) {
        void *cookie = hero_ui_gtk.variant_get_child_value(answer, 0);

        hero_ui_gtk_session_cookie = hero_ui_gtk.variant_get_uint32(cookie);
        hero_ui_gtk.variant_unref(cookie);
        hero_ui_gtk.variant_unref(answer);
    }
}

/* The app is asked to end at the session's end: told, and held. */
static void hero_ui_gtk_session_ask(void) {
    hero_ui_tell(HERO_UI_EVENT_QUIT, 0, 1, 0);
    hero_ui_gtk_session_held += 1;
    hero_ui_gtk_session_hold();
}

/* Answers the manager that the client may end, the app's hold being its
 * inhibitor; not waited for, as the manager expects no reply. */
static void hero_ui_gtk_session_respond(void) {
    hero_ui_gtk.dbus_connection_call(hero_ui_gtk_session_bus, HERO_UI_GTK_SM, hero_ui_gtk_session_client, HERO_UI_GTK_SM_CLIENT, "EndSessionResponse", hero_ui_gtk.variant_new("(bs)", 1, ""), NULL, 0, -1, NULL, NULL, NULL);
}

static void hero_ui_gtk_session_told(void *connection, const char *sender, const char *path, const char *interface, const char *signal, void *parameters, void *data) {
    (void)sender;
    (void)interface;
    (void)parameters;
    (void)data;
    if (connection != hero_ui_gtk_session_bus || hero_ui_gtk_session_client == NULL || path == NULL || strcmp(path, hero_ui_gtk_session_client) != 0) {
        return;
    }
    if (strcmp(signal, "QueryEndSession") == 0) {
        hero_ui_gtk_session_asking = true;
        hero_ui_gtk_session_ask();
        hero_ui_gtk_session_respond();
    } else if (strcmp(signal, "EndSession") == 0 || strcmp(signal, "CancelEndSession") == 0) {
        /* The session ends now, or the person cancelled its end: no hold
         * keeps it any longer, and a cancelled one answers every ask held
         * as staying. */
        hero_ui_gtk_session_asking = false;
        hero_ui_gtk_session_release();
        if (signal[0] == 'C') {
            hero_ui_gtk_session_held = 0;
        } else {
            hero_ui_gtk_session_respond();
        }
    }
}

/* Makes the open app the session manager's client, where one answers. */
static void hero_ui_gtk_session_watch(void) {
    hero_ui_gerror *error = NULL;
    const char *startup = NULL;
    char name[256];
    void *answer = NULL;
    void *registered = NULL;
    bool managed = false;
    bool spent = true;

    if (hero_ui_gtk_session_bus != NULL || !hero_ui_gtk_bus_named()) {
        return;
    }
    hero_ui_gtk_session_bus = hero_ui_gtk.bus_get_sync(HERO_G_BUS_TYPE_SESSION, NULL, &error);
    if (error != NULL) {
        hero_ui_gtk.error_free(error);
        error = NULL;
    }
    if (hero_ui_gtk_session_bus == NULL) {
        return;
    }
    answer = hero_ui_gtk.dbus_connection_call_sync(hero_ui_gtk_session_bus, "org.freedesktop.DBus", "/org/freedesktop/DBus", "org.freedesktop.DBus", "NameHasOwner", hero_ui_gtk.variant_new("(s)", HERO_UI_GTK_SM), "(b)", 0, 5000, NULL, &error);
    if (error != NULL) {
        hero_ui_gtk.error_free(error);
    }
    if (answer != NULL) {
        void *owned = hero_ui_gtk.variant_get_child_value(answer, 0);

        managed = hero_ui_gtk.variant_get_boolean(owned) != 0;
        hero_ui_gtk.variant_unref(owned);
        hero_ui_gtk.variant_unref(answer);
    }
    hero_ui_gtk_program_name(name, sizeof name);
    if (managed) {
        /* The startup id claimed by the one app that may spend it, read as
         * the environment stands, and given back where the manager refuses
         * the registration, so a later app may spend it. Its answer is
         * `registered`, never `answer`, whose reply was let go above: read
         * again where no manager answers, it was a freed variant (the fault
         * defect 3061's first repair, db57ee118, brought, every native case
         * of `ui` failing on Linux with GLib's two criticals). */
        spent = atomic_exchange(&hero_ui_gtk_startup_spent, true);
        startup = spent ? NULL : getenv("DESKTOP_AUTOSTART_ID");
        registered = hero_ui_gtk_session_call(HERO_UI_GTK_SM_PATH, HERO_UI_GTK_SM, "RegisterClient", hero_ui_gtk.variant_new("(ss)", name, startup != NULL ? startup : ""), "(o)");
        if (registered == NULL && !spent) {
            atomic_store(&hero_ui_gtk_startup_spent, false);
        }
    }
    if (registered != NULL) {
        void *path = hero_ui_gtk.variant_get_child_value(registered, 0);
        const char *client = hero_ui_gtk.variant_get_string(path, NULL);
        size_t bytes = strlen(client);

        hero_ui_gtk_session_client = hero_layer_alloc(bytes + 1);
        if (hero_ui_gtk_session_client != NULL) {
            memcpy(hero_ui_gtk_session_client, client, bytes + 1);
        }
        hero_ui_gtk.variant_unref(path);
        hero_ui_gtk.variant_unref(registered);
    }
    if (hero_ui_gtk_session_client == NULL) {
        hero_ui_gtk.object_unref(hero_ui_gtk_session_bus);
        hero_ui_gtk_session_bus = NULL;
        return;
    }
    hero_ui_gtk_session_watch_id = hero_ui_gtk.dbus_connection_signal_subscribe(hero_ui_gtk_session_bus, HERO_UI_GTK_SM, HERO_UI_GTK_SM_CLIENT, NULL, hero_ui_gtk_session_client, NULL, 0, hero_ui_gtk_session_told, NULL, NULL);
}

/* Answers every ask held as ending and leaves the session manager. */
static void hero_ui_gtk_session_unwatch(void) {
    hero_ui_gtk_session_held = 0;
    hero_ui_gtk_session_asking = false;
    hero_ui_gtk_session_release();
    if (hero_ui_gtk_session_bus == NULL) {
        return;
    }
    if (hero_ui_gtk_session_watch_id != 0) {
        hero_ui_gtk.dbus_connection_signal_unsubscribe(hero_ui_gtk_session_bus, hero_ui_gtk_session_watch_id);
        hero_ui_gtk_session_watch_id = 0;
    }
    if (hero_ui_gtk_session_client != NULL) {
        void *answer = hero_ui_gtk_session_call(HERO_UI_GTK_SM_PATH, HERO_UI_GTK_SM, "UnregisterClient", hero_ui_gtk.variant_new("(o)", hero_ui_gtk_session_client), NULL);

        if (answer != NULL) {
            hero_ui_gtk.variant_unref(answer);
        }
        hero_layer_free(hero_ui_gtk_session_client);
        hero_ui_gtk_session_client = NULL;
    }
    hero_ui_gtk.object_unref(hero_ui_gtk_session_bus);
    hero_ui_gtk_session_bus = NULL;
}

int64_t hero_ui_arm_answer_quit(int64_t go) {
    if (hero_ui_gtk_session_held == 0) {
        return HERO_UI_OK;
    }
    hero_ui_gtk_session_held = 0;
    if (go == 1 || !hero_ui_gtk_session_asking) {
        hero_ui_gtk_session_release();
    }
    return HERO_UI_OK;
}

int64_t hero_ui_arm_ask_quit(int64_t session_end) {
    if (session_end == 0) {
        return hero_ui_refused(HERO_UI_UNSUPPORTED, "no quit but the session's end is asked of an app on Linux: a desktop's Quit closes the app's windows, each told as the window's close");
    }
    if (hero_ui_gtk_session_client == NULL) {
        return hero_ui_refused(HERO_UI_UNSUPPORTED, "no session manager answers on the D-Bus session bus (org.gnome.SessionManager, which GTK 4 speaks outside a sandbox), so no session's end asks this app, and the arm reads neither the XDG portal's session monitor nor X11's XSMP");
    }
    hero_ui_gtk_session_ask();
    return HERO_UI_OK;
}

/* -- THE APP'S IDENTITY, ONE INSTANCE, AND DOCUMENTS FROM THE SYSTEM --------
 *
 * The identity is GLib's program name (`g_set_prgname`, which GTK writes as
 * a window's X11 class name and a Wayland window's app id) and application
 * name, given before the first window; the arm opens no `GtkApplication`,
 * whose id would be fixed at its creation.
 *
 * The one instance is a lock file and a local socket in the user's own
 * runtime folder (`XDG_RUNTIME_DIR`, else a folder of the user's alone in
 * `/tmp`), both named by a hash of the identity, since a socket's path holds
 * 108 bytes, with no session bus needed. The first process to lock the file
 * holds the claim and listens, the listener a watch of GLib's main context
 * the loop's `pump` runs; a later one connects and hands its arguments over,
 * the first answering one byte once it has them. Each connection is read on
 * a thread of its own with a deadline, so a peer that stalls never holds the
 * user interface, from a process of the same user alone (`SO_PEERCRED`), and
 * is queued from the main context as `HERO_UI_EVENT_OPEN`. A hand-over read
 * after the claim ended is dropped. */

/* The hand-over's first bytes, and the seconds a peer has for each read and
 * write. */
static const char hero_ui_gtk_hand_magic[8] = {'H', 'E', 'R', 'O', 'U', 'I', '1', '\0'};
#define HERO_UI_GTK_HAND_SECONDS 5

/* The claim, the UI thread's own: its lock file, its listener, GLib's watch
 * of the listener, the identity it is for and its era, counted up at each
 * claim's end so a hand-over read for an earlier claim is dropped. */
static _Thread_local int hero_ui_gtk_instance_lock = -1;
static _Thread_local int hero_ui_gtk_instance_listener = -1;
static _Thread_local unsigned hero_ui_gtk_instance_watch;
static _Thread_local uint64_t hero_ui_gtk_instance_era;
static _Thread_local char hero_ui_gtk_instance_identity[HERO_UI_IDENTITY_MOST + 1];

/* One hand-over being read by a thread: the connection, the identity it must
 * name, the claim's era, and what was read. */
typedef struct hero_ui_gtk_hand {
    int socket;
    uint64_t era;
    char identity[HERO_UI_IDENTITY_MOST + 1];
    uint8_t *arguments;
    uint32_t count;
} hero_ui_gtk_hand;

/* The folder the claim's files live in, into `dir` (`most` bytes): the
 * runtime folder where it is the user's alone, else a folder of the user's
 * alone made in `/tmp`; false where neither is. */
static bool hero_ui_gtk_instance_dir(char *dir, size_t most) {
    const char *run = getenv("XDG_RUNTIME_DIR");
    struct stat info;
    int written;

    if (run != NULL && run[0] == '/' && stat(run, &info) == 0 && S_ISDIR(info.st_mode) && info.st_uid == geteuid() && (info.st_mode & 077) == 0) {
        written = snprintf(dir, most, "%s", run);
        return written > 0 && (size_t)written < most;
    }
    written = snprintf(dir, most, "/tmp/hero-ui-%lu", (unsigned long)geteuid());
    if (written <= 0 || (size_t)written >= most) {
        return false;
    }
    if (mkdir(dir, 0700) != 0 && errno != EEXIST) {
        return false;
    }
    return lstat(dir, &info) == 0 && S_ISDIR(info.st_mode) && info.st_uid == geteuid() && (info.st_mode & 077) == 0;
}

/* The path of the claim's file ending `suffix` for `identity` into `path`
 * (`most` bytes); false where the folder is unknown or the path too long. */
static bool hero_ui_gtk_instance_path(const char *identity, const char *suffix, char *path, size_t most) {
    char folder[256];
    uint64_t hash = 14695981039346656037ULL;
    int written;

    if (!hero_ui_gtk_instance_dir(folder, sizeof folder)) {
        return false;
    }
    for (const char *at = identity; *at != '\0'; at += 1) {
        hash = (hash ^ (uint8_t)*at) * 1099511628211ULL;
    }
    written = snprintf(path, most, "%s/hero-ui-%016llx%s", folder, (unsigned long long)hash, suffix);
    return written > 0 && (size_t)written < most;
}

/* Reads or writes all `count` bytes at `bytes` on `socket`, its deadline its
 * own; false at its end, a failure or the deadline. */
static bool hero_ui_gtk_whole(int socket_id, void *bytes, size_t count, bool writing) {
    uint8_t *at = bytes;

    while (count > 0) {
        ssize_t done = writing ? send(socket_id, at, count, MSG_NOSIGNAL) : recv(socket_id, at, count, 0);

        if (done < 0 && errno == EINTR) {
            continue;
        }
        if (done <= 0) {
            return false;
        }
        at += done;
        count -= (size_t)done;
    }
    return true;
}

/* Gives `socket_id` a deadline of `HERO_UI_GTK_HAND_SECONDS` for each read
 * and write, and no life in a child process. */
static void hero_ui_gtk_hand_socket(int socket_id) {
    struct timeval limit = {HERO_UI_GTK_HAND_SECONDS, 0};

    (void)fcntl(socket_id, F_SETFD, FD_CLOEXEC);
    (void)setsockopt(socket_id, SOL_SOCKET, SO_RCVTIMEO, &limit, sizeof limit);
    (void)setsockopt(socket_id, SOL_SOCKET, SO_SNDTIMEO, &limit, sizeof limit);
}

/* Connects to the claim's socket at `path` and hands `arguments` over, named
 * for `identity`: true once the first process answered it has them. Tries
 * for two seconds, the first process perhaps not listening yet. */
static bool hero_ui_gtk_hand_to(const char *path, const char *identity, const uint8_t *arguments, uint32_t count) {
    struct sockaddr_un address;
    uint8_t length[4] = {(uint8_t)count, (uint8_t)(count >> 8), (uint8_t)(count >> 16), (uint8_t)(count >> 24)};
    uint8_t answer = 0;

    memset(&address, 0, sizeof address);
    address.sun_family = AF_UNIX;
    (void)snprintf(address.sun_path, sizeof address.sun_path, "%s", path);
    for (int tries = 0; tries < 20; tries += 1) {
        int socket_id = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
        bool handed;

        if (socket_id < 0) {
            return false;
        }
        hero_ui_gtk_hand_socket(socket_id);
        if (connect(socket_id, (struct sockaddr *)&address, sizeof address) != 0) {
            (void)close(socket_id);
            (void)usleep(100000);
            continue;
        }
        handed = hero_ui_gtk_whole(socket_id, (void *)hero_ui_gtk_hand_magic, sizeof hero_ui_gtk_hand_magic, true) && hero_ui_gtk_whole(socket_id, (void *)identity, strlen(identity) + 1, true) && hero_ui_gtk_whole(socket_id, length, sizeof length, true) &&
                 (count == 0 || hero_ui_gtk_whole(socket_id, (void *)arguments, count, true)) && hero_ui_gtk_whole(socket_id, &answer, 1, false) && answer == '1';
        (void)close(socket_id);
        return handed;
    }
    return false;
}

/* On the main context: queues a hand-over read, for the claim still held. */
static int hero_ui_gtk_hand_told(void *data) {
    hero_ui_gtk_hand *hand = data;

    if (hand->era == hero_ui_gtk_instance_era && hero_ui_gtk_instance_listener >= 0) {
        int64_t items = 0;

        for (uint32_t at = 0; at < hand->count; at += 1) {
            if (hand->arguments[at] == 0) {
                items += 1;
            }
        }
        hero_ui_tell_text(HERO_UI_EVENT_OPEN, 0, items, HERO_UI_OPEN_ARGUMENTS, hand->arguments, (int64_t)hand->count);
    }
    hero_layer_free(hand->arguments);
    hero_layer_free(hand);
    return 0;
}

/* On a thread of its own: reads one hand-over, answers its peer, and hands it
 * to the main context where it holds a list of UTF-8 arguments for this
 * identity. */
static void *hero_ui_gtk_hand_read(void *data) {
    hero_ui_gtk_hand *hand = data;
    char magic[sizeof hero_ui_gtk_hand_magic];
    char named[HERO_UI_IDENTITY_MOST + 1];
    uint8_t length[4];
    size_t at = 0;
    bool good = hero_ui_gtk_whole(hand->socket, magic, sizeof magic, false) && memcmp(magic, hero_ui_gtk_hand_magic, sizeof magic) == 0;

    while (good && at < sizeof named) {
        good = hero_ui_gtk_whole(hand->socket, named + at, 1, false);
        if (good && named[at] == '\0') {
            break;
        }
        at += 1;
    }
    good = good && at < sizeof named && strcmp(named, hand->identity) == 0 && hero_ui_gtk_whole(hand->socket, length, sizeof length, false);
    if (good) {
        hand->count = (uint32_t)length[0] | ((uint32_t)length[1] << 8) | ((uint32_t)length[2] << 16) | ((uint32_t)length[3] << 24);
        good = hand->count <= HERO_UI_TEXT_MOST;
    }
    if (good && hand->count > 0) {
        hand->arguments = hero_layer_alloc(hand->count);
        good = hand->arguments != NULL && hero_ui_gtk_whole(hand->socket, hand->arguments, hand->count, false);
        if (good) {
            uint32_t start = 0;

            good = hand->arguments[hand->count - 1] == 0;
            for (uint32_t i = 0; good && i < hand->count; i += 1) {
                if (hand->arguments[i] == 0) {
                    good = hero_ui_is_utf8(hand->arguments + start, i - start);
                    start = i + 1;
                }
            }
        }
    }
    if (good) {
        uint8_t answer = '1';

        good = hero_ui_gtk_whole(hand->socket, &answer, 1, true);
    }
    (void)close(hand->socket);
    if (!good) {
        hero_layer_free(hand->arguments);
        hero_layer_free(hand);
        return NULL;
    }
    (void)hero_ui_gtk.idle_add(hero_ui_gtk_hand_told, hand);
    return NULL;
}

/* Runs `function` on a detached thread of its own; false where none was made. */
static bool hero_ui_gtk_thread(void *(*function)(void *), void *data) {
    pthread_t thread;

    if (pthread_create(&thread, NULL, function, data) != 0) {
        return false;
    }
    (void)pthread_detach(thread);
    return true;
}

/* On the main context, the listener readable: takes each connection waiting
 * from a process of this user, and reads it on a thread of its own. */
static int hero_ui_gtk_instance_accept(int fd, unsigned condition, void *data) {
    (void)condition;
    (void)data;
    for (;;) {
        int socket_id = accept4(fd, NULL, NULL, SOCK_CLOEXEC);
        hero_ui_gtk_ucred peer;
        socklen_t size = sizeof peer;
        hero_ui_gtk_hand *hand;

        if (socket_id < 0) {
            return 1;
        }
        hero_ui_gtk_hand_socket(socket_id);
        (void)fcntl(socket_id, F_SETFL, fcntl(socket_id, F_GETFL) & ~O_NONBLOCK);
        hand = hero_layer_alloc_zero(1, sizeof *hand);
        if (hand == NULL || getsockopt(socket_id, SOL_SOCKET, SO_PEERCRED, &peer, &size) != 0 || peer.uid != geteuid()) {
            hero_layer_free(hand);
            (void)close(socket_id);
            continue;
        }
        hand->socket = socket_id;
        hand->era = hero_ui_gtk_instance_era;
        (void)snprintf(hand->identity, sizeof hand->identity, "%s", hero_ui_gtk_instance_identity);
        if (!hero_ui_gtk_thread(hero_ui_gtk_hand_read, hand)) {
            (void)close(socket_id);
            hero_layer_free(hand);
        }
    }
}

static void hero_ui_gtk_app_serve(const char *identity);
static void hero_ui_gtk_app_unserve(void);

int64_t hero_ui_arm_set_identity(const uint8_t *identifier, int64_t identifier_count, const uint8_t *name, int64_t name_count) {
    char *id = hero_ui_gtk_text(identifier, identifier_count, false);
    char *shown = hero_ui_gtk_text(name, name_count, false);

    if (id == NULL || shown == NULL) {
        hero_layer_free(id);
        hero_layer_free(shown);
        return HERO_UI_LIMIT;
    }
    hero_ui_gtk.set_prgname(id);
    /* GLib warns of a second call, so a name it holds already is left. */
    if (strcmp(hero_ui_gtk.get_application_name(), shown) != 0) {
        hero_ui_gtk.set_application_name(shown);
    }
    if (hero_ui_gtk.set_program_class != NULL) {
        hero_ui_gtk.set_program_class(id);
    }
    hero_layer_free(id);
    hero_layer_free(shown);
    return HERO_UI_OK;
}

int64_t hero_ui_arm_claim_instance(const uint8_t *identifier, int64_t identifier_count, const uint8_t *arguments, int64_t count, int64_t *first) {
    char identity[HERO_UI_IDENTITY_MOST + 1];
    char lock_path[256];
    struct sockaddr_un address;
    int lock;
    int listener;

    if (hero_ui_gtk_instance_listener >= 0) {
        *first = 1;
        return HERO_UI_OK;
    }
    memcpy(identity, identifier, (size_t)identifier_count);
    identity[identifier_count] = '\0';
    memset(&address, 0, sizeof address);
    address.sun_family = AF_UNIX;
    if (!hero_ui_gtk_instance_path(identity, ".lock", lock_path, sizeof lock_path) || !hero_ui_gtk_instance_path(identity, ".sock", address.sun_path, sizeof address.sun_path)) {
        return hero_ui_refused(HERO_UI_UNSUPPORTED, "no folder of the user's alone holds the claim: XDG_RUNTIME_DIR names none, /tmp holds none of this user's, or the socket's path leaves a local socket's 108 bytes no room");
    }
    lock = open(lock_path, O_RDWR | O_CREAT | O_CLOEXEC | O_NOFOLLOW, 0600);
    if (lock < 0) {
        return hero_ui_refused(HERO_UI_OTHER, "the claim's lock file could not be opened in the user's runtime folder");
    }
    if (flock(lock, LOCK_EX | LOCK_NB) != 0) {
        (void)close(lock);
        if (errno != EWOULDBLOCK) {
            return hero_ui_refused(HERO_UI_OTHER, "the claim's lock file could not be locked");
        }
        if (!hero_ui_gtk_hand_to(address.sun_path, identity, arguments, (uint32_t)count)) {
            return hero_ui_refused(HERO_UI_OTHER, "another process holds this identity's claim and took no hand-over within its deadline");
        }
        *first = 0;
        return HERO_UI_OK;
    }
    (void)unlink(address.sun_path);
    listener = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
    if (listener < 0 || bind(listener, (struct sockaddr *)&address, sizeof address) != 0 || listen(listener, 16) != 0 || fcntl(listener, F_SETFL, O_NONBLOCK) != 0) {
        if (listener >= 0) {
            (void)close(listener);
        }
        (void)close(lock);
        return hero_ui_refused(HERO_UI_OTHER, "the claim's local socket could not listen in the user's runtime folder");
    }
    hero_ui_gtk_instance_lock = lock;
    hero_ui_gtk_instance_listener = listener;
    (void)snprintf(hero_ui_gtk_instance_identity, sizeof hero_ui_gtk_instance_identity, "%s", identity);
    hero_ui_gtk_instance_watch = hero_ui_gtk.unix_fd_add(listener, 1u, hero_ui_gtk_instance_accept, NULL);
    hero_ui_gtk_app_serve(identity);
    *first = 1;
    return HERO_UI_OK;
}

/* On a thread of its own: hands this process's own claim the arguments a
 * later launch would, for `hero_ui_inject`. */
typedef struct hero_ui_gtk_own_hand {
    char path[sizeof(((struct sockaddr_un *)0)->sun_path)];
    char identity[HERO_UI_IDENTITY_MOST + 1];
    uint8_t *arguments;
    uint32_t count;
} hero_ui_gtk_own_hand;

static void *hero_ui_gtk_hand_own(void *data) {
    hero_ui_gtk_own_hand *own = data;

    (void)hero_ui_gtk_hand_to(own->path, own->identity, own->arguments, own->count);
    hero_layer_free(own->arguments);
    hero_layer_free(own);
    return NULL;
}

int64_t hero_ui_arm_hand_over(const uint8_t *arguments, int64_t count) {
    hero_ui_gtk_own_hand *own;

    if (hero_ui_gtk_instance_listener < 0) {
        return HERO_UI_INVALID;
    }
    own = hero_layer_alloc_zero(1, sizeof *own);
    if (own == NULL || (count > 0 && (own->arguments = hero_layer_alloc((size_t)count)) == NULL)) {
        hero_layer_free(own);
        return HERO_UI_LIMIT;
    }
    if (!hero_ui_gtk_instance_path(hero_ui_gtk_instance_identity, ".sock", own->path, sizeof own->path)) {
        hero_layer_free(own->arguments);
        hero_layer_free(own);
        return hero_ui_refused(HERO_UI_OTHER, "the claim's local socket has no path");
    }
    (void)snprintf(own->identity, sizeof own->identity, "%s", hero_ui_gtk_instance_identity);
    if (count > 0) {
        memcpy(own->arguments, arguments, (size_t)count);
    }
    own->count = (uint32_t)count;
    if (!hero_ui_gtk_thread(hero_ui_gtk_hand_own, own)) {
        hero_layer_free(own->arguments);
        hero_layer_free(own);
        return hero_ui_refused(HERO_UI_OTHER, "no thread could be made to hand the arguments over");
    }
    return HERO_UI_OK;
}

/* DOCUMENTS FROM THE SYSTEM: a desktop opens the files of an app whose
 * desktop entry says `DBusActivatable=true` by `org.freedesktop.Application`
 * on the app's own name on the session bus, its object path the identity with
 * each dot a slash and each hyphen an underscore (the interface GApplication
 * serves). The claim's first process serves it on a connection of its own,
 * its methods run by the loop's `pump` on the UI thread: `Open` queues the
 * files (`file:` addresses of this host, as paths) and then the other
 * addresses as `HERO_UI_EVENT_OPEN`, `Activate` a launch with no arguments.
 * A system with no session bus, or one where another process holds the name,
 * offers the app no such request, and its refusal says so. */

static const char hero_ui_gtk_app_xml[] =
    "<node><interface name='org.freedesktop.Application'>"
    "<method name='Activate'><arg type='a{sv}' direction='in'/></method>"
    "<method name='Open'><arg type='as' direction='in'/><arg type='a{sv}' direction='in'/></method>"
    "<method name='ActivateAction'><arg type='s' direction='in'/><arg type='av' direction='in'/><arg type='a{sv}' direction='in'/></method>"
    "</interface></node>";

/* The connection serving the interface, its registered object, and the words
 * of why none does. */
static _Thread_local void *hero_ui_gtk_app_bus;
static _Thread_local unsigned hero_ui_gtk_app_object;
static _Thread_local char hero_ui_gtk_app_why[HERO_UI_WORDS_MOST];

/* Appends `text` and its zero byte to `*items` (`*length` bytes in `*room`);
 * false where memory fails. */
static bool hero_ui_gtk_items_add(uint8_t **items, size_t *length, size_t *room, const char *text) {
    size_t more = strlen(text) + 1;

    if (*length + more > *room) {
        size_t wanted = (*length + more) * 2;
        uint8_t *grown = hero_layer_grow(*items, wanted);

        if (grown == NULL) {
            return false;
        }
        *items = grown;
        *room = wanted;
    }
    memcpy(*items + *length, text, more);
    *length += more;
    return true;
}

/* Queues `count` items held in `length` bytes at `items` as an opening of
 * kind `what`, none where `count` is 0. */
static void hero_ui_gtk_opened(int64_t what, uint8_t *items, size_t length, int64_t count) {
    if (count > 0 && length <= (size_t)HERO_UI_TEXT_MOST) {
        hero_ui_tell_text(HERO_UI_EVENT_OPEN, 0, count, what, items, (int64_t)length);
    }
}

/* `Open`'s addresses: the files of this host as paths, queued first, and the
 * rest as addresses. */
static void hero_ui_gtk_app_open(void *uris) {
    uint8_t *files = NULL;
    uint8_t *urls = NULL;
    size_t files_length = 0;
    size_t files_room = 0;
    size_t urls_length = 0;
    size_t urls_room = 0;
    int64_t files_count = 0;
    size_t total = hero_ui_gtk.variant_n_children(uris);

    for (size_t at = 0; at < total; at += 1) {
        void *child = hero_ui_gtk.variant_get_child_value(uris, at);
        const char *uri = hero_ui_gtk.variant_get_string(child, NULL);
        char *path = NULL;
        hero_ui_gerror *error = NULL;

        if (strncmp(uri, "file:", 5) == 0) {
            path = hero_ui_gtk.filename_from_uri(uri, NULL, &error);
            if (error != NULL) {
                hero_ui_gtk.error_free(error);
            }
        }
        if (path != NULL) {
            if (path[0] != '\0' && hero_ui_is_utf8((const uint8_t *)path, strlen(path)) && hero_ui_gtk_items_add(&files, &files_length, &files_room, path)) {
                files_count += 1;
            }
            hero_ui_gtk.g_free(path);
        } else if (uri[0] != '\0' && hero_ui_is_utf8((const uint8_t *)uri, strlen(uri))) {
            (void)hero_ui_gtk_items_add(&urls, &urls_length, &urls_room, uri);
        }
        hero_ui_gtk.variant_unref(child);
    }
    hero_ui_gtk_opened(HERO_UI_OPEN_FILES, files, files_length, files_count);
    /* Each address is an opening of its own. */
    for (size_t from = 0; from < urls_length; from += strlen((const char *)urls + from) + 1) {
        hero_ui_gtk_opened(HERO_UI_OPEN_URLS, urls + from, strlen((const char *)urls + from) + 1, 1);
    }
    hero_layer_free(files);
    hero_layer_free(urls);
}

/* The interface's methods, on the UI thread. */
static void hero_ui_gtk_app_call(void *connection, const char *sender, const char *path, const char *interface, const char *method, void *parameters, void *invocation, void *data) {
    (void)connection;
    (void)sender;
    (void)path;
    (void)interface;
    (void)data;
    if (strcmp(method, "Open") == 0) {
        void *uris = hero_ui_gtk.variant_get_child_value(parameters, 0);

        hero_ui_gtk_app_open(uris);
        hero_ui_gtk.variant_unref(uris);
        hero_ui_gtk.dbus_method_invocation_return_value(invocation, NULL);
    } else if (strcmp(method, "Activate") == 0) {
        hero_ui_tell_text(HERO_UI_EVENT_OPEN, 0, 0, HERO_UI_OPEN_ARGUMENTS, NULL, 0);
        hero_ui_gtk.dbus_method_invocation_return_value(invocation, NULL);
    } else {
        hero_ui_gtk.dbus_method_invocation_return_dbus_error(invocation, "org.freedesktop.DBus.Error.NotSupported", "this app offers no actions to the desktop");
    }
}

static const hero_ui_gtk_dbus_vtable hero_ui_gtk_app_vtable = {
    .method_call = hero_ui_gtk_app_call,
};

/* The object path of `identity`: `/org/example/my_app` for `org.example.my-app`. */
static void hero_ui_gtk_app_path(const char *identity, char *path, size_t most) {
    size_t at = 0;

    path[at++] = '/';
    for (const char *c = identity; *c != '\0' && at + 1 < most; c += 1) {
        path[at++] = *c == '.' ? '/' : (*c == '-' ? '_' : *c);
    }
    path[at] = '\0';
}

/* Serves `org.freedesktop.Application` for `identity` on the session bus, as
 * the name's owner; where it cannot, keeps why in `hero_ui_gtk_app_why`. */
static void hero_ui_gtk_app_serve(const char *identity) {
    hero_ui_gerror *error = NULL;
    void *info;
    void *bus = NULL;
    void *reply;
    char *address;
    char path[HERO_UI_IDENTITY_MOST + 2];
    uint32_t got = 0;

    hero_ui_gtk_app_why[0] = '\0';
    if (!hero_ui_gtk_bus_named()) {
        (void)hero_ui_copy_text(hero_ui_gtk_app_why, sizeof hero_ui_gtk_app_why, "no D-Bus session bus is named (neither DBUS_SESSION_BUS_ADDRESS nor XDG_RUNTIME_DIR's bus), and a desktop opens an app's documents through org.freedesktop.Application on the app's name on one");
        return;
    }
    info = hero_ui_gtk.dbus_node_info_new_for_xml(hero_ui_gtk_app_xml, &error);
    address = info != NULL ? hero_ui_gtk.dbus_address_get_for_bus_sync(HERO_G_BUS_TYPE_SESSION, NULL, &error) : NULL;
    if (address != NULL) {
        bus = hero_ui_gtk.dbus_connection_new_for_address_sync(address, HERO_G_DBUS_CONNECTION_FLAGS_BUS, NULL, NULL, &error);
        hero_ui_gtk.g_free(address);
    }
    if (bus == NULL) {
        (void)snprintf(hero_ui_gtk_app_why, sizeof hero_ui_gtk_app_why, "no D-Bus session bus answers (%s), and a desktop opens an app's documents through org.freedesktop.Application on the app's name on it", error != NULL && error->message != NULL ? error->message : "no words");
        if (error != NULL) {
            hero_ui_gtk.error_free(error);
        }
        if (info != NULL) {
            hero_ui_gtk.dbus_node_info_unref(info);
        }
        return;
    }
    hero_ui_gtk_app_path(identity, path, sizeof path);
    hero_ui_gtk_app_object = hero_ui_gtk.dbus_connection_register_object(bus, path, hero_ui_gtk.dbus_node_info_lookup_interface(info, "org.freedesktop.Application"), &hero_ui_gtk_app_vtable, NULL, NULL, &error);
    reply = hero_ui_gtk_app_object != 0 ? hero_ui_gtk.dbus_connection_call_sync(bus, "org.freedesktop.DBus", "/org/freedesktop/DBus", "org.freedesktop.DBus", "RequestName", hero_ui_gtk.variant_new("(su)", identity, 4u), "(u)", 0, 5000, NULL, &error) : NULL;
    if (reply != NULL) {
        void *code = hero_ui_gtk.variant_get_child_value(reply, 0);

        got = hero_ui_gtk.variant_get_uint32(code);
        hero_ui_gtk.variant_unref(code);
        hero_ui_gtk.variant_unref(reply);
    }
    if (error != NULL) {
        hero_ui_gtk.error_free(error);
    }
    if (info != NULL) {
        hero_ui_gtk.dbus_node_info_unref(info);
    }
    /* 1 is the primary owner, 4 already the owner. */
    if (got != 1u && got != 4u) {
        if (hero_ui_gtk_app_object != 0) {
            (void)hero_ui_gtk.dbus_connection_unregister_object(bus, hero_ui_gtk_app_object);
            hero_ui_gtk_app_object = 0;
        }
        (void)hero_ui_gtk.dbus_connection_close_sync(bus, NULL, NULL);
        hero_ui_gtk.object_unref(bus);
        (void)hero_ui_copy_text(hero_ui_gtk_app_why, sizeof hero_ui_gtk_app_why, "another process holds the app's name on the D-Bus session bus, so the desktop's open requests reach it and not this one");
        return;
    }
    hero_ui_gtk_app_bus = bus;
}

/* Gives up the name and the connection. */
static void hero_ui_gtk_app_unserve(void) {
    if (hero_ui_gtk_app_bus == NULL) {
        return;
    }
    (void)hero_ui_gtk.dbus_connection_unregister_object(hero_ui_gtk_app_bus, hero_ui_gtk_app_object);
    (void)hero_ui_gtk.dbus_connection_close_sync(hero_ui_gtk_app_bus, NULL, NULL);
    hero_ui_gtk.object_unref(hero_ui_gtk_app_bus);
    hero_ui_gtk_app_bus = NULL;
    hero_ui_gtk_app_object = 0;
}

int64_t hero_ui_arm_open_items(int64_t what, const uint8_t *items, int64_t count) {
    char path[HERO_UI_IDENTITY_MOST + 2];
    const char *list[256];
    char *made[256];
    int64_t listed = 0;
    void *params;
    void *uris;
    void *builder;
    void *none;

    if (hero_ui_gtk_instance_listener < 0 || hero_ui_gtk_app_bus == NULL) {
        return hero_ui_refused(HERO_UI_UNSUPPORTED, hero_ui_gtk_app_why[0] != '\0' ? hero_ui_gtk_app_why : "a desktop opens an app's documents through org.freedesktop.Application on the app's name on the D-Bus session bus, which the app serves once it holds its one instance (the claim)");
    }
    for (int64_t at = 0; at < count && listed < 256; listed += 1) {
        const char *item = (const char *)items + at;

        made[listed] = NULL;
        if (what == HERO_UI_OPEN_FILES) {
            hero_ui_gerror *error = NULL;

            made[listed] = hero_ui_gtk.filename_to_uri(item, NULL, &error);
            if (error != NULL) {
                hero_ui_gtk.error_free(error);
            }
            list[listed] = made[listed] != NULL ? made[listed] : item;
        } else {
            list[listed] = item;
        }
        at += (int64_t)strlen(item) + 1;
    }
    uris = hero_ui_gtk.variant_new_strv(list, (long)listed);
    builder = hero_ui_gtk.variant_builder_new("a{sv}");
    none = hero_ui_gtk.variant_builder_end(builder);
    hero_ui_gtk.variant_builder_unref(builder);
    params = hero_ui_gtk.variant_new("(@as@a{sv})", uris, none);
    hero_ui_gtk_app_path(hero_ui_gtk_instance_identity, path, sizeof path);
    hero_ui_gtk.dbus_connection_call(hero_ui_gtk_app_bus, hero_ui_gtk_instance_identity, path, "org.freedesktop.Application", "Open", params, NULL, 0, -1, NULL, NULL, NULL);
    for (int64_t i = 0; i < listed; i += 1) {
        hero_ui_gtk.g_free(made[i]);
    }
    return HERO_UI_OK;
}

void hero_ui_arm_instance_end(void) {
    char path[sizeof(((struct sockaddr_un *)0)->sun_path)];

    if (hero_ui_gtk_instance_listener < 0) {
        return;
    }
    hero_ui_gtk_instance_era += 1;
    hero_ui_gtk_app_unserve();
    if (hero_ui_gtk_instance_path(hero_ui_gtk_instance_identity, ".sock", path, sizeof path)) {
        (void)unlink(path);
    }
    (void)hero_ui_gtk.source_remove(hero_ui_gtk_instance_watch);
    (void)close(hero_ui_gtk_instance_listener);
    hero_ui_gtk_instance_listener = -1;
    (void)close(hero_ui_gtk_instance_lock);
    hero_ui_gtk_instance_lock = -1;
}

/* -- UNDO AND THE SELECTION IN TEXT WIDGETS ---------------------------------
 *
 * A text area is a `GtkTextBuffer`, which keeps the edits made since the
 * program's last text (`set_text` is an irreversible action, each injected
 * edit one user action) and says whether it can undo or redo. A text field
 * is a `GtkEntry` over a `GtkText`, whose history is its own: the person's
 * Ctrl+Z is its `text.undo` action, no call says whether that action would
 * do anything, and the editable interface's edits (the program's text, an
 * injected edit) are not in the history, so only what is typed is. A field's
 * `can_undo` is therefore asked by doing the undo and the redo that puts the
 * text and the selection back, muted, in one turn of the loop.
 *
 * Positions are bytes of the UTF-8 text; GTK's are characters. */

/* The character index of byte `bytes` of `text`, or -1 where it is past the
 * text or inside a character. */
static int64_t hero_ui_gtk_chars_before(const char *text, int64_t bytes) {
    int64_t length = (int64_t)strlen(text);
    int64_t chars = 0;

    if (bytes < 0 || bytes > length || (bytes < length && ((uint8_t)text[bytes] & 0xC0u) == 0x80u)) {
        return -1;
    }
    for (int64_t at = 0; at < bytes; at += 1) {
        if (((uint8_t)text[at] & 0xC0u) != 0x80u) {
            chars += 1;
        }
    }
    return chars;
}

/* The byte where character `chars` of `text` starts, or its length where
 * `chars` is the text's end or past it. */
static int64_t hero_ui_gtk_bytes_before(const char *text, int64_t chars) {
    int64_t at = 0;

    while (text[at] != '\0' && chars > 0) {
        at += 1;
        while (((uint8_t)text[at] & 0xC0u) == 0x80u) {
            at += 1;
        }
        chars -= 1;
    }
    return at;
}

/* Text area `area`'s whole text in GLib's memory, NULL where it has none to
 * give; `hero_ui_arm_text`'s own reading. */
static char *hero_ui_gtk_area_read(const hero_ui_native *area) {
    hero_ui_gtk_iter start;
    hero_ui_gtk_iter end;

    hero_ui_gtk.text_buffer_get_start_iter(area->buffer, &start);
    hero_ui_gtk.text_buffer_get_end_iter(area->buffer, &end);
    return hero_ui_gtk.text_buffer_get_text(area->buffer, &start, &end, 1);
}

/* Runs `action` ("text.undo" or "text.redo") on text field `field`'s text,
 * muted, and says whether its text changed. */
static bool hero_ui_gtk_field_acts(const hero_ui_native *field, const char *action) {
    void *text = hero_ui_gtk.editable_get_delegate(field->widget);
    const char *now = hero_ui_gtk.editable_get_text(field->widget);
    char *before = hero_ui_gtk_text((const uint8_t *)(now != NULL ? now : ""), (int64_t)strlen(now != NULL ? now : ""), false);
    bool changed;

    if (before == NULL || text == NULL) {
        hero_layer_free(before);
        return false;
    }
    hero_ui_mute(1);
    (void)hero_ui_gtk.widget_activate_action_variant(text, action, NULL);
    hero_ui_mute(-1);
    now = hero_ui_gtk.editable_get_text(field->widget);
    changed = strcmp(before, now != NULL ? now : "") != 0;
    hero_layer_free(before);
    return changed;
}

/* Whether text field `field` can undo (`redo` false) or redo, by doing it and
 * its reverse; its selection is put back as it was. */
static bool hero_ui_gtk_field_can(const hero_ui_native *field, bool redo) {
    int from = 0;
    int to = 0;
    bool can;

    (void)hero_ui_gtk.editable_get_selection_bounds(field->widget, &from, &to);
    can = hero_ui_gtk_field_acts(field, redo ? "text.redo" : "text.undo");
    if (can) {
        (void)hero_ui_gtk_field_acts(field, redo ? "text.undo" : "text.redo");
    }
    hero_ui_mute(1);
    hero_ui_gtk.editable_select_region(field->widget, from, to);
    hero_ui_mute(-1);
    return can;
}

int64_t hero_ui_arm_undo(int64_t id, int64_t which, int64_t *done) {
    hero_ui_native *widget = hero_ui_find(id);

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    *done = 0;
    if (widget->kind == HERO_UI_TEXT_AREA) {
        bool can = which == HERO_UI_UNDO ? hero_ui_gtk.text_buffer_get_can_undo(widget->buffer) != 0 : hero_ui_gtk.text_buffer_get_can_redo(widget->buffer) != 0;

        if (can) {
            hero_ui_mute(1);
            if (which == HERO_UI_UNDO) {
                hero_ui_gtk.text_buffer_undo(widget->buffer);
            } else {
                hero_ui_gtk.text_buffer_redo(widget->buffer);
            }
            hero_ui_mute(-1);
        }
        *done = can ? 1 : 0;
        return HERO_UI_OK;
    }
    if (widget->kind == HERO_UI_TEXT_FIELD) {
        *done = hero_ui_gtk_field_acts(widget, which == HERO_UI_UNDO ? "text.undo" : "text.redo") ? 1 : 0;
        return HERO_UI_OK;
    }
    return HERO_UI_INVALID;
}

int64_t hero_ui_arm_can_undo(int64_t id, int64_t which, int64_t *can) {
    hero_ui_native *widget = hero_ui_find(id);

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    *can = 0;
    if (widget->kind == HERO_UI_TEXT_AREA) {
        *can = (which == HERO_UI_UNDO ? hero_ui_gtk.text_buffer_get_can_undo(widget->buffer) : hero_ui_gtk.text_buffer_get_can_redo(widget->buffer)) != 0 ? 1 : 0;
        return HERO_UI_OK;
    }
    if (widget->kind == HERO_UI_TEXT_FIELD) {
        *can = hero_ui_gtk_field_can(widget, which == HERO_UI_REDO) ? 1 : 0;
        return HERO_UI_OK;
    }
    return HERO_UI_INVALID;
}

int64_t hero_ui_arm_set_text_selection(int64_t id, int64_t start, int64_t end) {
    hero_ui_native *widget = hero_ui_find(id);
    char *held;
    const char *text;
    int64_t first;
    int64_t last;

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (widget->kind != HERO_UI_TEXT_AREA && widget->kind != HERO_UI_TEXT_FIELD) {
        return HERO_UI_INVALID;
    }
    if (widget->kind == HERO_UI_TEXT_FIELD && (!widget->visible || !hero_ui_gtk.widget_get_visible(widget->widget) || !hero_ui_gtk.widget_is_sensitive(widget->widget))) {
        return HERO_UI_INVALID;
    }
    held = widget->kind == HERO_UI_TEXT_AREA ? hero_ui_gtk_area_read(widget) : NULL;
    text = widget->kind == HERO_UI_TEXT_AREA ? held : hero_ui_gtk.editable_get_text(widget->widget);
    if (text == NULL) {
        return HERO_UI_LIMIT;
    }
    first = hero_ui_gtk_chars_before(text, start);
    last = hero_ui_gtk_chars_before(text, end);
    if (held != NULL) {
        hero_ui_gtk.g_free(held);
    }
    if (first < 0 || last < 0) {
        return HERO_UI_INVALID;
    }
    hero_ui_mute(1);
    if (widget->kind == HERO_UI_TEXT_AREA) {
        hero_ui_gtk_iter from;
        hero_ui_gtk_iter to;

        hero_ui_gtk.text_buffer_get_iter_at_offset(widget->buffer, &from, (int)first);
        hero_ui_gtk.text_buffer_get_iter_at_offset(widget->buffer, &to, (int)last);
        hero_ui_gtk.text_buffer_select_range(widget->buffer, &to, &from);
        (void)hero_ui_gtk.text_view_scroll_to_iter(widget->inner, &to, 0.0, 0, 0.0, 0.0);
    } else {
        /* The field takes the keys, as the person's click gives them (its
         * text not chosen whole), and shows its selection by them. */
        (void)hero_ui_gtk.text_grab_focus_without_selecting(hero_ui_gtk.editable_get_delegate(widget->widget));
        hero_ui_gtk.editable_select_region(widget->widget, (int)first, (int)last);
    }
    hero_ui_mute(-1);
    return HERO_UI_OK;
}

int64_t hero_ui_arm_text_selection(int64_t id, int64_t *start, int64_t *end) {
    hero_ui_native *widget = hero_ui_find(id);
    char *held = NULL;
    const char *text;
    int from = 0;
    int to = 0;

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (widget->kind == HERO_UI_TEXT_AREA) {
        hero_ui_gtk_iter first;
        hero_ui_gtk_iter last;

        (void)hero_ui_gtk.text_buffer_get_selection_bounds(widget->buffer, &first, &last);
        from = hero_ui_gtk.text_iter_get_offset(&first);
        to = hero_ui_gtk.text_iter_get_offset(&last);
        held = hero_ui_gtk_area_read(widget);
        text = held;
    } else if (widget->kind == HERO_UI_TEXT_FIELD) {
        /* A field holds its selection while it has not the keys, as the
         * system keeps it. */
        (void)hero_ui_gtk.editable_get_selection_bounds(widget->widget, &from, &to);
        text = hero_ui_gtk.editable_get_text(widget->widget);
    } else {
        return HERO_UI_INVALID;
    }
    if (text == NULL) {
        return HERO_UI_LIMIT;
    }
    *start = hero_ui_gtk_bytes_before(text, from);
    *end = hero_ui_gtk_bytes_before(text, to);
    if (held != NULL) {
        hero_ui_gtk.g_free(held);
    }
    return HERO_UI_OK;
}

/* -- A TIP OVER A WIDGET ---------------------------------------------------- */

/* The GTK widget that shows widget `widget`'s tip, NULL for a kind that
 * has none (a window, a menu and its separators, a context menu): a page's
 * is its tab's label, every other widget's the widget itself; a menu item
 * and a tray icon are told apart by the callers. */
static void *hero_ui_gtk_tip_target(const hero_ui_native *widget) {
    hero_ui_native *tabs;

    switch (widget->kind) {
    case HERO_UI_WINDOW:
    case HERO_UI_MENU:
    case HERO_UI_MENU_SEPARATOR:
    case HERO_UI_CONTEXT_MENU:
    case HERO_UI_MENU_ITEM:
    case HERO_UI_TRAY:
        return NULL;
    case HERO_UI_PAGE:
        tabs = hero_ui_find(widget->parent);
        return tabs != NULL ? hero_ui_gtk.notebook_get_tab_label(tabs->widget, widget->widget) : NULL;
    default:
        return widget->widget;
    }
}

/* What a menu item's tip is refused with: measured on GTK 4.18.6, a
 * `GtkPopoverMenu` built from a `GMenu` gave the item's button no tooltip
 * for a `tooltip` attribute on the item. */
static const char hero_ui_gtk_menu_tip_words[] = "GTK 4's menus show no tip for an item: a GtkPopoverMenu draws a GMenu item as a label, an icon and an accelerator, and a tooltip attribute on the item left its button with none (measured on GTK 4.18.6)";

int64_t hero_ui_arm_set_tip(int64_t id, const uint8_t *text, int64_t count) {
    hero_ui_native *widget = hero_ui_find(id);
    void *target;
    char *made = NULL;

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (widget->kind == HERO_UI_MENU_ITEM) {
        return hero_ui_refused(HERO_UI_UNSUPPORTED, hero_ui_gtk_menu_tip_words);
    }
    target = hero_ui_gtk_tip_target(widget);
    if (target == NULL && widget->kind != HERO_UI_TRAY) {
        return HERO_UI_INVALID;
    }
    if (count > 0) {
        made = hero_ui_gtk_text(text, count, false);
        if (made == NULL) {
            return HERO_UI_LIMIT;
        }
    }
    if (widget->kind == HERO_UI_TRAY) {
        hero_layer_free(widget->tip);
        widget->tip = made;
        hero_ui_gtk_tray_words(widget);
        return HERO_UI_OK;
    }
    hero_ui_gtk.widget_set_tooltip_text(target, made);
    hero_layer_free(made);
    return HERO_UI_OK;
}

int64_t hero_ui_arm_tip(int64_t id, uint8_t *buffer, int64_t count, int64_t *length) {
    hero_ui_native *widget = hero_ui_find(id);
    void *target;
    const char *text;
    size_t bytes;

    if (widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (widget->kind == HERO_UI_MENU_ITEM) {
        return hero_ui_refused(HERO_UI_UNSUPPORTED, hero_ui_gtk_menu_tip_words);
    }
    target = hero_ui_gtk_tip_target(widget);
    if (target == NULL && widget->kind != HERO_UI_TRAY) {
        return HERO_UI_INVALID;
    }
    /* GTK 4 owns the text it gives back: a tray icon's is the record's. */
    text = widget->kind == HERO_UI_TRAY ? widget->tip : hero_ui_gtk.widget_get_tooltip_text(target);
    bytes = text != NULL ? strlen(text) : 0;
    *length = (int64_t)bytes;
    if (bytes > 0 && *length <= count) {
        memcpy(buffer, text, bytes);
    }
    return HERO_UI_OK;
}

/* -- A DRAWING AREA ---------------------------------------------------------
 *
 * The area and its drawing are `hero_ui_canvas_gtk.c`'s: these calls find
 * the widget and its window, hand the member its record, and keep the
 * words of a refusal for `hero_ui.c`. */

/* Drawing area `id`, or NULL with `*answer` the refusal. */
static hero_ui_native *hero_ui_gtk_canvas(int64_t id, int64_t *answer) {
    hero_ui_native *widget = hero_ui_find(id);

    if (widget == NULL) {
        *answer = HERO_UI_NOT_FOUND;
        return NULL;
    }
    if (widget->kind != HERO_UI_CANVAS || widget->canvas == NULL) {
        *answer = HERO_UI_INVALID;
        return NULL;
    }
    return widget;
}

/* Whether drawing area `data` is mapped and laid out with a size, which
 * GTK's hit test reads. */
static bool hero_ui_gtk_canvas_laid(void *data) {
    const hero_ui_native *widget = data;

    return hero_ui_gtk.widget_get_mapped(widget->widget) && hero_ui_gtk.widget_get_width(widget->widget) > 0 && hero_ui_gtk.widget_get_height(widget->widget) > 0;
}

int64_t hero_ui_arm_set_drawing(int64_t id, const uint8_t *list, int64_t count) {
    char words[HERO_UI_WORDS_MOST] = "";
    int64_t answer = HERO_UI_OK;
    hero_ui_native *widget = hero_ui_gtk_canvas(id, &answer);

    if (widget == NULL) {
        return answer;
    }
    answer = hero_ui_canvas_gtk_set_drawing(widget->canvas, list, count, words, sizeof words);
    return answer == HERO_UI_OK ? HERO_UI_OK : hero_ui_refused(answer, words);
}

/* The area's size is the one the layer placed it at, which GTK lays out at
 * its next turn: a snapshot taken at once reads the size the program
 * asked, as the person will see it. */
int64_t hero_ui_arm_snapshot(int64_t id, uint8_t *rgba, int64_t count, int64_t *width, int64_t *height) {
    char words[HERO_UI_WORDS_MOST] = "";
    int64_t answer = HERO_UI_OK;
    hero_ui_native *widget = hero_ui_gtk_canvas(id, &answer);
    int64_t columns;
    int64_t rows;

    if (widget == NULL) {
        return answer;
    }
    columns = widget->placed ? widget->width : 0;
    rows = widget->placed ? widget->height : 0;
    answer = hero_ui_canvas_gtk_snapshot(widget->canvas, columns, rows, rgba, count, words, sizeof words);
    if (answer != HERO_UI_OK) {
        return hero_ui_refused(answer, words);
    }
    *width = columns;
    *height = rows;
    return HERO_UI_OK;
}

int64_t hero_ui_arm_pointer(int64_t id, int64_t x, int64_t y, int64_t phase, int64_t button, int64_t clicks, int64_t modifiers) {
    char words[HERO_UI_WORDS_MOST] = "";
    int64_t answer = HERO_UI_OK;
    hero_ui_native *widget = hero_ui_gtk_canvas(id, &answer);
    hero_ui_native *window;

    if (widget == NULL) {
        return answer;
    }
    window = hero_ui_gtk_window(widget->window);
    if (window == NULL || window->widget == NULL) {
        return HERO_UI_NOT_FOUND;
    }
    if (!window->visible || !widget->visible) {
        return hero_ui_refused(HERO_UI_OTHER, "the drawing area stands in no window the system has shown");
    }
    if (phase == HERO_UI_POINTER_DOWN || phase == HERO_UI_POINTER_UP || phase == HERO_UI_POINTER_DRAG) {
        /* GTK's hit test reads the window as GTK has laid it out, so the
         * area is given the time to be shown at its size first, as a
         * person sees it before pressing. */
        hero_ui_gtk_settle(window);
        if (!hero_ui_gtk_spin(2000, hero_ui_gtk_canvas_laid, widget)) {
            return hero_ui_refused(HERO_UI_OTHER, "the drawing area was not drawn on the screen at a size within two seconds, so no press can reach it");
        }
    }
    answer = hero_ui_canvas_gtk_pointer(widget->canvas, window->widget, x, y, phase, button, clicks, modifiers, words, sizeof words);
    return answer == HERO_UI_OK ? HERO_UI_OK : hero_ui_refused(answer, words);
}

/* -- A DRAWING AREA'S PARTS ------------------------------------------------
 *
 * The parts and what GTK offers a screen reader of them are
 * `hero_ui_parts_gtk.c`'s: these calls find the area and keep the words of
 * a refusal for `hero_ui.c`. */

int64_t hero_ui_arm_set_parts(int64_t id, const uint8_t *list, int64_t count) {
    char words[HERO_UI_WORDS_MOST] = "";
    int64_t answer = HERO_UI_OK;
    hero_ui_native *widget = hero_ui_gtk_canvas(id, &answer);

    if (widget == NULL) {
        return answer;
    }
    answer = hero_ui_parts_gtk_set(widget->widget, list, count, words, sizeof words);
    return answer == HERO_UI_OK ? HERO_UI_OK : hero_ui_refused(answer, words);
}

int64_t hero_ui_arm_parts(int64_t id, uint8_t *buffer, int64_t count, int64_t *length) {
    char words[HERO_UI_WORDS_MOST] = "";
    int64_t answer = HERO_UI_OK;
    hero_ui_native *widget = hero_ui_gtk_canvas(id, &answer);

    if (widget == NULL) {
        return answer;
    }
    answer = hero_ui_parts_gtk_read(widget->widget, buffer, count, length, words, sizeof words);
    return answer == HERO_UI_OK ? HERO_UI_OK : hero_ui_refused(answer, words);
}

int64_t hero_ui_arm_part_act(int64_t id, int64_t part, int64_t act) {
    char words[HERO_UI_WORDS_MOST] = "";
    int64_t answer = HERO_UI_OK;
    hero_ui_native *widget = hero_ui_gtk_canvas(id, &answer);

    if (widget == NULL) {
        return answer;
    }
    answer = hero_ui_parts_gtk_act(widget->widget, part, act, words, sizeof words);
    return answer == HERO_UI_OK ? HERO_UI_OK : hero_ui_refused(answer, words);
}

/* -- WHAT THIS ARM DRAWS --------------------------------------------------- */

/* Every kind of `hero_ui.h` and every act of it is
 * drawn here, so neither switch refuses one before `create` and `inject`,
 * which check each. */
bool hero_ui_arm_makes(int64_t kind, int64_t parent) {
    (void)parent;
    /* No kind past the month calendar is drawn here: one the contract gains
     * is refused by name until this arm makes it. */
    return kind <= HERO_UI_CALENDAR;
}

bool hero_ui_arm_acts(int64_t act) {
    (void)act;
    return true;
}

/* What this part keeps for the app, given back as it closes. */
static void hero_ui_gtk_close_more(void) {
    /* Every dialog ended, its callback given GTK's turns to come. */
    hero_ui_arm_dialogs_end(0);
    hero_ui_gtk_unwatch_appearance();
    /* Every ask to end the app still held is answered as ending. */
    hero_ui_gtk_session_unwatch();
    hero_ui_gtk_undocked = false;
    hero_ui_gtk_modal = 0;
    hero_layer_free(hero_ui_gtk_clip);
    hero_ui_gtk_clip = NULL;
    hero_ui_gtk_clip_count = 0;
    hero_ui_gtk_clip_kept = false;
    if (hero_ui_gtk_icon != NULL) {
        hero_ui_gtk.object_unref(hero_ui_gtk_icon);
        hero_ui_gtk_icon = NULL;
    }
    if (hero_ui_gtk_xevents) {
        (void)hero_ui_gtk.signal_handlers_disconnect_matched(hero_ui_gtk.display_get_default(), HERO_G_SIGNAL_MATCH_FUNC_DATA, 0, 0, NULL, (hero_ui_gtk_callback)hero_ui_gtk_x_event, NULL);
        hero_ui_gtk_xevents = false;
    }
    hero_ui_gtk_places_due = false;
    hero_ui_gtk_said[0] = '\0';
}

#endif
