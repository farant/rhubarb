/* genitor_turris.c - vide genitor_turris.h */
#include "genitor_turris.h"
#include "muri_statua.h"
#include "muri.h"
#include "statua_structor.h"
#include <string.h>

enumeratio {
    PAR_AETAS = ZEPHYRUM,
    PAR_RADIUS,
    PAR_ORDINES,
    PAR_AQUA,
    PAR_RAPINA,
    PAR_RUINAE,
    PAR_RUDERA,
    PAR_FASCIAE,
    PAR_LAPIS,
    PARAMETRA
};

hic_manens constans GenitorParametrum PARAMETRA_TURRIS[PARAMETRA] = {
    { "aetas", "rounds of decay (0 new .. 16; each about a generation)",
        0.0f, 16.0f, 10.0f, 1.0f },
    { "radius", "outer radius of the tower", 4.0f, 11.0f, 7.0f, 0.5f },
    { "ordines", "courses of stone above the ground",
        8.0f, 30.0f, 21.0f, 1.0f },
    { "aqua", "weather (0 dry .. 100 wet)", 0.0f, 100.0f, 45.0f, 5.0f },
    { "rapina", "stone robbing by neighbours (0 .. 100)",
        0.0f, 100.0f, 30.0f, 5.0f },
    { "ruinae", "big collapses over the tower's life",
        0.0f, 8.0f, 4.0f, 1.0f },
    { "rudera", "how much rubble is left lying (0 .. 100)",
        0.0f, 100.0f, 55.0f, 5.0f },
    { "fasciae", "level bands (0 none, 1 brick, 2 slabs of the stone)",
        0.0f, 2.0f, 1.0f, 1.0f },
    { "lapis", "stone (0 granite, 1 sandstone, 2 limestone)",
        0.0f, 2.0f, 0.0f, 1.0f }
};

interior s32
_integer (
    f32 valor)
{
    redde (s32)(valor + 0.5f);
}

/* humus plana: statua in y = 0 stat */
interior f64
_humus (
    vacuum* datum,
       f64  x,
       f64  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 0.0;
}

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
              constans f32* v = petitio->valores;
            StatuaStructor* s = statua_structor_creare(piscina);
        MuriStatuaMateriae  materiae;
               MuriColores  colores;
             MuriConsilium  consilium;
             MuriPraecepta  praecepta = muri_praecepta_ordinaria();
                     Murus* m;
                       s32  lapis    = _integer(v[PAR_LAPIS]);
                       s32  fasciae  = _integer(v[PAR_FASCIAE]);
                       s32  aetas    = _integer(v[PAR_AETAS]);
                       s32  t;

    si (!s)
    {
        redde NIHIL;
    }
    memset(&consilium, ZEPHYRUM, magnitudo(consilium));
    consilium.clausus        = VERUM;
    consilium.rotundum       = VERUM;
    consilium.turris.radius  = (f64)v[PAR_RADIUS];
    si (lapis == MURI_LAPIS_ARENARIUS)
    {
        praecepta.lapis = muri_lapis_arenarius();
    }
    alioquin si (lapis == MURI_LAPIS_CALCARIUS)
    {
        praecepta.lapis = muri_lapis_calcarius();
    }
    praecepta.ordines  = _integer(v[PAR_ORDINES]);
    praecepta.turris   = (f64)v[PAR_RADIUS];
    praecepta.crassitudo  = (f64)v[PAR_RADIUS] * 0.5 < 4.0
        ? (f64)v[PAR_RADIUS] * 0.5 : 4.0;
    praecepta.fasciae = fasciae != ZEPHYRUM;
    praecepta.lateres = fasciae == I;
    praecepta.aqua = _integer(v[PAR_AQUA]);
    praecepta.rapina = _integer(v[PAR_RAPINA]);
    praecepta.ruinae = _integer(v[PAR_RUINAE]);
    praecepta.semen = petitio->semen;
    m = muri_struere(piscina, &consilium, &praecepta, _humus, NIHIL);
    si (!m || !muri_incipere(m))
    {
        redde NIHIL;
    }
    per (t = I; t <= aetas && t <= MURI_AETATES; t++)
    {
        si (!muri_aetatem_agere(m))
        {
            redde NIHIL;
        }
    }
    si (   !muri_statua_colores(lapis, &colores)
        || !muri_statua_materias_parare(s, &colores, fasciae == I,
            NIHIL, &materiae)
        || !muri_statua_murum_addere(piscina, s, &materiae, m,
            _integer(v[PAR_RUDERA]), (f64)v[PAR_RADIUS], _humus, NIHIL,
            NIHIL))
    {
        redde NIHIL;
    }
    redde statua_structor_finire(s);
}

constans Genitor*
genitor_turris (vacuum)
{
    hic_manens constans Genitor TURRIS = {
        "turris", "ruined lone tower (castle masonry in flat colours)",
        PARAMETRA_TURRIS, PARAMETRA, _gignere, NIHIL, NIHIL, VERUM
    };

    redde &TURRIS;
}
