#ifndef IOG_NOTICE_H
#define IOG_NOTICE_H

/* Short on-screen notices about mods that stood down or were changed by
 * another mod ("Wide view is off while ..."). Queued at activation, shown one
 * at a time a few seconds into play, after the boot logos and
 * RetroAchievements' own start message. Each distinct text shows once per
 * session. */
void IogNoticePush(const char *text);

#endif
