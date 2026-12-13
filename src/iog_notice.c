/* See iog_notice.h. */

#include "iog_notice.h"

#include <stdio.h>
#include <string.h>

#include "mod_runtime.h"
#include "snes_osd.h"

enum { kMax = 8, kLen = 96, kFirst = 240, kGap = 300, kShowMs = 5000 };

static char s_text[kMax][kLen];
static int s_count, s_shown, s_frame;
static int s_registered;

static void NoticeFrame(void)
{
    if (s_shown >= s_count)
        return;
    ++s_frame;
    if (s_frame >= kFirst + s_shown * kGap) {
        snes_osd_push(s_text[s_shown], kShowMs);
        s_shown++;
    }
}

void IogNoticePush(const char *text)
{
    if (!text || !*text)
        return;
    for (int i = 0; i < s_count; i++)
        if (!strncmp(s_text[i], text, kLen - 1))
            return;
    if (s_count >= kMax)
        return;
    snprintf(s_text[s_count++], kLen, "%s", text);
    fprintf(stderr, "[notice] %s\n", text);
    if (!s_registered) {
        s_registered = 1;
        snes_mod_register_frame_callback(NoticeFrame);
    }
}
