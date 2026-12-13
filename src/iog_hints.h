#ifndef IOG_HINTS_H
#define IOG_HINTS_H

#include <stddef.h>
#include <stdint.h>

/*
 * "Where do I go next?" hints, asked for on the area map.
 *
 * A checkpoint table (iog_hints_data.inc) lists, from the start of the story
 * to its end, the conditions under which each hint applies: event flags set
 * or clear, the current scene, items held. The hint shown is the LAST entry
 * whose conditions all hold. Level 1 is a gentle direction, level 2 says
 * plainly what to do. The texts are our own wording, never the game's.
 */

/* The hint for this RAM at `level` (1 or 2), in Spanish when `spanish`.
 * Returns the entry's index, or -1 when no entry applies (no game running).
 * `out` gets the text with '|' as forced line breaks. */
int IogHintFind(const uint8_t *ram, int level, int spanish, char *out, size_t cap);

/* Number of checkpoint entries, and the id of one (for tests and logs). */
int IogHintCount(void);
const char *IogHintId(int index);

/* Whether an entry's condition string parses. Tests check the whole table. */
int IogHintConditionsValid(const char *conditions);

/* On when the "Hints" feature of iog.enhancements is on (the default). */
int IogHintsEnabled(void);

#endif
