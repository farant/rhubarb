/* ductus.c - vide ductus.h */

#include "ductus.h"

constans DuctusLittera*
ductus_invenire (
    i32 runa)
{
    i32 a = ZEPHYRUM;
    i32 b = ductus_litterarum;

    dum (a < b)
    {
        i32 m = a + (b - a) / II;

        si (ductus_litterae[m].runa < runa)
        {
            a = m + I;
        }
        alioquin
        {
            b = m;
        }
    }
    redde a < ductus_litterarum && ductus_litterae[a].runa == runa
        ? &ductus_litterae[a] : NIHIL;
}

constans DuctusLittera*
ductus_textus (
    chorda textus)
{
    constans i8* o = textus.datum;

    /* litterae nostrae omnes tribus octetis scribuntur */
    si (!o || textus.mensura < III || (o[ZEPHYRUM] & 0xF0u) != 0xE0u)
    {
        redde NIHIL;
    }
    redde ductus_invenire(((i32)(o[ZEPHYRUM] & 0x0Fu) << XII)
        | ((i32)(o[I] & 0x3Fu) << VI) | (i32)(o[II] & 0x3Fu));
}

vacuum
ductus_punctum (
    constans DuctusTractus* tractus,
                       i32  k,
                       f32* x,
                       f32* y)
{
    constans s16* p = &ductus_puncta[(tractus->primum + k) * II];

    *x = (f32)p[ZEPHYRUM] / (f32)DUCTUS_CENTESIMAE;
    *y = (f32)p[I] / (f32)DUCTUS_CENTESIMAE;
}
