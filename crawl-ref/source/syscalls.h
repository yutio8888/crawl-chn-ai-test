/**
 * @file
 * @brief Wrappers for sys/libc calls, mostly for charset purposes.
**/

#pragma once

#include <sys/types.h>

#include "config.h"

bool lock_file(int fd, bool write, bool wait = false);
bool unlock_file(int fd);

bool read_urandom(char *buf, int len);

#if defined(UNIX) && !defined(__ANDROID__)
bool ensure_utf8_ctype();
#endif

#ifdef TARGET_OS_WINDOWS
# ifndef UNIX
void alarm(unsigned int seconds);
#  ifndef CRAWL_HAVE_MKSTEMP
int mkstemp(char *dummy);
#  endif
# endif
#endif

#ifdef __ANDROID__
// Physical Surface pixels. Values match SDLActivity's control modes.
struct AndroidLayoutEnv
{
    enum Mode { NONE, BOTTOM_DOCK, SIDE_WINGS, OVERLAY_FULL_KB };
    bool window_landscape;
    int control_mode;
    int left_w, left_h, right_w, right_h, overlay_bottom_px;
    int context_direct_slots;
};
const AndroidLayoutEnv& android_layout_env();
bool android_take_layout_change();
string jni_action_label(int screen, int slot, int key);
int jni_ref_display_size();
bool jni_keyboard_control(int toggle);
namespace ui { struct InputDescriptor; }
void jni_input_context(const ui::InputDescriptor& descriptor, bool entering_game = false);
float jni_get_display_density();
float jni_get_reading_font_pixels();
time_t jni_package_last_update_time();
// Runs a save parked by SDLActivity.onPause. Game thread only, and only from
// a point where the game thread is waiting for input.
void android_run_pending_save();
#endif

#ifndef CRAWL_HAVE_FDATASYNC
int fdatasync(int fd);
#endif

#ifndef CRAWL_HAVE_USLEEP
void usleep(unsigned long time);
#endif

int rename_u(const char *oldpath, const char *newpath);
int unlink_u(const char *pathname);
FILE *fopen_u(const char *path, const char *mode);
int mkdir_u(const char *pathname, mode_t mode);
int open_u(const char *pathname, int flags, mode_t mode);
