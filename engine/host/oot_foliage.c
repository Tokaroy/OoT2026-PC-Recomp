/* (hookshot) Foliage impostors fade between their atlas views again above 30 fps. The game's performance path forces every
   change of impostor view to finish in one update (bit 16 of the foliage quality flags), so whole clusters of leaves changed
   outline in one frame as branches swayed (the Graveyard, Kokiri Forest, Hyrule Field, against the sky). nx2/oot_patches.py
   calls this right after f_80587c80 sets that bit (w9: the performance flags, w8: the scene's), before the game picks one:
   the bit is the scene's own again, so a scene that asks to skip the fade still does. HOS_OOT_FOLIAGE_FADE=0: as before. */
#include "hos.h"
#include <stdlib.h>

void hos_oot_foliage_flags(Ctx *c) {
    static int on = -1;
    if (on < 0) on = !getenv("HOS_OOT_FOLIAGE_FADE") || atoi(getenv("HOS_OOT_FOLIAGE_FADE")) != 0;
    if (!on) return;
    const uint32_t skip_fade = 1u << 16, scene = (uint32_t)c->x[8], performance = (uint32_t)c->x[9];
    c->x[9] = (performance & ~skip_fade) | (scene & skip_fade);
}
