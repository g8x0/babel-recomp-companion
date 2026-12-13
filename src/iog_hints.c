/*
 * "Where do I go next?" hints: the checkpoint table and its conditions.
 * See iog_hints.h. Conditions are a space-separated list, all must hold:
 *   F:0A5  / !F:0A5     event flag 0x0A5 set / clear (bit n&7 of $0A00+n/8)
 *   S:79   / S:70-7F    current scene ($0644) is 0x79 / in that range
 *   !S:70-7F            current scene outside that range
 *   I:0C   / !I:0C      item 0x0C is / is not in the 16 inventory slots
 */

#include "iog_hints.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef IOG_HINTS_NO_MODS
int snes_mod_runtime_feature_enabled_c(const char *package, const char *feature);
#include <stdbool.h>
bool IogRandomizerActive(void);
#endif

typedef struct HintEntry {
    const char *id, *when, *en1, *en2, *es1, *es2;
} HintEntry;

static const HintEntry kHints[] = {
#include "iog_hints_data.inc"
};
enum { kHintCount = (int)(sizeof(kHints) / sizeof(kHints[0])) };

static int Hex(const char **s, unsigned *value)
{
    unsigned v = 0;
    int digits = 0;
    for (;; (*s)++) {
        const char c = **s;
        const int d = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 :
                      c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
        if (d < 0)
            break;
        if (++digits > 4)
            return 0;
        v = v * 16 + (unsigned)d;
    }
    *value = v;
    return digits > 0;
}

/* One token at *s: returns 1 and advances past it, with *holds its truth
 * against `ram` (when ram is NULL only the syntax is checked); 0 on a
 * malformed token. */
static int Token(const char **s, const uint8_t *ram, int *holds)
{
    const char *p = *s;
    const int negate = *p == '!';
    if (negate)
        p++;
    const char kind = *p;
    if ((kind != 'F' && kind != 'S' && kind != 'I') || p[1] != ':')
        return 0;
    p += 2;
    unsigned a = 0, b = 0;
    if (!Hex(&p, &a))
        return 0;
    b = a;
    if (kind == 'S' && *p == '-') {
        p++;
        if (!Hex(&p, &b) || b < a)
            return 0;
    }
    if (*p && *p != ' ')
        return 0;
    if ((kind == 'F' && a > 0x7FF) || (kind != 'F' && b > 0xFF))
        return 0;
    int value = 0;
    if (ram) {
        if (kind == 'F') {
            value = (ram[0x0A00 + (a >> 3)] >> (a & 7)) & 1;
        } else if (kind == 'S') {
            const unsigned scene = ram[0x0644];
            value = scene >= a && scene <= b;
        } else {
            for (int i = 0; i < 16 && !value; i++)
                value = ram[0x0AB4 + i] == a;
        }
    }
    *holds = negate ? !value : value;
    *s = p;
    return 1;
}

static int Holds(const char *when, const uint8_t *ram, int *ok)
{
    int all = 1;
    *ok = 1;
    const char *s = when ? when : "";
    for (;;) {
        while (*s == ' ')
            s++;
        if (!*s)
            break;
        int holds = 1;
        if (!Token(&s, ram, &holds)) {
            *ok = 0;
            return 0;
        }
        all &= holds;
    }
    return all;
}

int IogHintConditionsValid(const char *conditions)
{
    int ok;
    (void)Holds(conditions, NULL, &ok);
    return ok;
}

int IogHintCount(void) { return kHintCount; }

const char *IogHintId(int index)
{
    return index >= 0 && index < kHintCount ? kHints[index].id : NULL;
}

int IogHintFind(const uint8_t *ram, int level, int spanish, char *out, size_t cap)
{
    if (out && cap)
        out[0] = 0;
    /* No game: the title screen and file select ($09AA clear). */
    if (!ram || !(ram[0x09AA] | ram[0x09AB]))
        return -1;
    int found = -1;
    for (int i = 0; i < kHintCount; i++) {
        int ok;
        if (Holds(kHints[i].when, ram, &ok) && ok)
            found = i;
    }
    if (found < 0 || !out || !cap)
        return found;
    const HintEntry *e = &kHints[found];
    const char *text = spanish ? (level >= 2 ? e->es2 : e->es1) : (level >= 2 ? e->en2 : e->en1);
    if (!text || !*text)
        text = level >= 2 ? e->en2 : e->en1;
    snprintf(out, cap, "%s", text ? text : "");
    return found;
}

int IogHintsEnabled(void)
{
#ifdef IOG_HINTS_NO_MODS
    return 1;
#else
    /* The table follows the stock story; a randomizer seed shuffles it. */
    return !IogRandomizerActive() &&
           snes_mod_runtime_feature_enabled_c("iog.enhancements", "hints") != 0;
#endif
}
