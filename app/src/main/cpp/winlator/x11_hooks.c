/*
 * fd49-r10: unversioned X11 hook library.
 *
 * Android bionic resolves the *unversioned* imports of libX11 (xcb_parse_display,
 * xcb_connect, ...) and winex11.so (XOpenDisplay, XInitThreads) only against
 * unversioned definitions in the global group. This library is built without a
 * version script so its exports are unversioned.
 */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>

int wInitThreads(void);
void *wOpenDisplay(const char *name);
int wcb_parse_display(const char *name, char **host, int *display, int *screen);
void *wcb_connect(const char *displayname, int *screenp);

static void *get_x11_handle(void)
{
    static void *handle;
    if (!handle) {
        handle = dlopen("libX11.so.6", RTLD_NOW | RTLD_NOLOAD);
        if (!handle) handle = dlopen("/data/user/0/com.winlator.cmod/files/imagefs/usr/lib/libX11.so.6", RTLD_NOW | RTLD_NOLOAD);
        if (!handle) handle = dlopen("/data/data/com.winlator.cmod/files/imagefs/usr/lib/libX11.so.6", RTLD_NOW | RTLD_NOLOAD);
        if (!handle) handle = dlopen("/data/user/0/com.winlator.cmod/files/imagefs/usr/lib/libX11.so.6.4.0", RTLD_NOW | RTLD_NOLOAD);
        if (!handle) handle = dlopen("/data/data/com.winlator.cmod/files/imagefs/usr/lib/libX11.so.6.4.0", RTLD_NOW | RTLD_NOLOAD);
    }
    return handle;
}

static void *get_xcb_handle(void)
{
    static void *handle;
    if (!handle) {
        handle = dlopen("libxcb.so.1", RTLD_NOW | RTLD_NOLOAD);
        if (!handle) handle = dlopen("/data/user/0/com.winlator.cmod/files/imagefs/usr/lib/libxcb.so.1", RTLD_NOW | RTLD_GLOBAL);
        if (!handle) handle = dlopen("/data/data/com.winlator.cmod/files/imagefs/usr/lib/libxcb.so.1", RTLD_NOW | RTLD_GLOBAL);
    }
    return handle;
}

int wInitThreads(void)
{
    int (*real_fn)(void) = (int (*)(void))dlsym(get_x11_handle(), "XInitThreads");
    return real_fn ? real_fn() : -1;
}

void *wOpenDisplay(const char *name)
{
    void *(*real_fn)(const char *) = (void *(*)(const char *))dlsym(get_x11_handle(), "XOpenDisplay");
    if (!real_fn) { errno = ELIBBAD; return NULL; }
    return real_fn(name);
}

int wcb_parse_display(const char *name, char **host, int *display, int *screen)
{
    int (*real_fn)(const char *, char **, int *, int *) =
            (int (*)(const char *, char **, int *, int *))dlsym(get_xcb_handle(), "xcb_parse_display");
    return real_fn ? real_fn(name, host, display, screen) : 0;
}

void *wcb_connect_to_display_with_auth_info(const char *displayname, void *auth_info, int *screenp)
{
    void *(*real_fn)(const char *, void *, int *) =
            (void *(*)(const char *, void *, int *))dlsym(get_xcb_handle(), "xcb_connect_to_display_with_auth_info");
    return real_fn ? real_fn(displayname, auth_info, screenp) : NULL;
}

void *wcb_connect(const char *displayname, int *screenp)
{
    void *(*real_fn)(const char *, int *) =
            (void *(*)(const char *, int *))dlsym(get_xcb_handle(), "xcb_connect");
    return real_fn ? real_fn(displayname, screenp) : NULL;
}
