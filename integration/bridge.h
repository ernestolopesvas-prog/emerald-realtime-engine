#ifndef RT_BRIDGE_H
#define RT_BRIDGE_H
#include "combat.h"

/* The caller owns this state and a dedicated diagnostic callback.
 * Call once per frame. The caller also owns rendering and teardown. */
enum RtEvent { RT_OFF, RT_STEP, RT_EXIT, RT_RESULT };
enum RtEvent RtTick(struct Duel *duel, int enabled);
#endif
