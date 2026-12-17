/* clavis_brevitatis.c - vide clavis_brevitatis.h */

#include "clavis_brevitatis.h"

BrevitasMos
clavis_brevitatis_mos (vacuum)
{
#ifdef _WIN32
    redde BREVITAS_PER_IMPERIUM;
#else
    redde BREVITAS_PER_SUPER;
#endif
}

b32
clavis_brevitatis_more (
            i32 modificantes,
    BrevitasMos mos)
{
    si (modificantes & MOD_SUPER)
    {
        redde VERUM;
    }
    redde mos == BREVITAS_PER_IMPERIUM
        && (modificantes & (MOD_IMPERIUM | MOD_ALT)) == MOD_IMPERIUM;
}

b32
clavis_brevitatis_tenta (
    i32 modificantes)
{
    redde clavis_brevitatis_more(modificantes, clavis_brevitatis_mos());
}
