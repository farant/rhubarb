/* probatio_infixum_instrumentum.c - quae bin/ferramenta infigere agit:
 * octeti ut corpus seriei C (infixum_instrumentum.h). Forma exacta
 * probatur, quia plagulae generatae commissae ea constant. */
#include "latina.h"
#include "infixum_instrumentum.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

interior vacuum
_sectio_forma (
    CredoContextus* c)
{
     chorda  introitus;
     chorda  exitus;
    Piscina* p;

    p = c->piscina;
    /* vacuus: linea finalis sola */
    introitus.datum    = NIHIL;
    introitus.mensura  = ZEPHYRUM;
    CREDO_VERUM(infixum_instrumentum_octeti(introitus, &exitus, p));
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus, "   \n");

    introitus = chorda_ex_literis("A\n\xff", p);
    CREDO_VERUM(infixum_instrumentum_octeti(introitus, &exitus, p));
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus,
        "    0x41, 0x0a, 0xff,\n"
        "   \n");

    /* linea plena exacte: nulla linea vacua sequitur */
    introitus = chorda_ex_literis("0123456789abcdef", p);
    CREDO_VERUM(infixum_instrumentum_octeti(introitus, &exitus, p));
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus,
        "    0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,"
        " 0x38, 0x39, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66,\n"
        "   \n");

    /* octetus XVII lineam novam incipit */
    introitus = chorda_ex_literis("0123456789abcdefg", p);
    CREDO_VERUM(infixum_instrumentum_octeti(introitus, &exitus, p));
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus,
        "    0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,"
        " 0x38, 0x39, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66,\n"
        "    0x67,\n"
        "   \n");
}

/* omnes CCLVI valores, etiam NUL: quisque suo loco et valore redit */
interior vacuum
_sectio_omnes_octeti (
    CredoContextus* c)
{
     chorda introitus;
     chorda exitus;
         i8 octeti[CCLVI];
        i32 i;
        i32 mali;

    per (i = ZEPHYRUM; i < CCLVI; i++)
    {
        octeti[i] = (i8)i;
    }
    introitus.datum    = octeti;
    introitus.mensura  = CCLVI;
    CREDO_VERUM(infixum_instrumentum_octeti(introitus, &exitus,
        c->piscina));
    /* XVI lineae (margo + XVI octeti + linea nova) + finalis */
    CREDO_AEQUALIS_I32(exitus.mensura, XVI * C + IV);
    mali = ZEPHYRUM;
    per (i = ZEPHYRUM; i < CCLVI; i++)
    {
        character speratum[VIII];
              i32 locus;

        sprintf(speratum, " 0x%02x,", (insignatus integer)i);
        locus = (i / XVI) * C + III + (i % XVI) * VI;
        si (memcmp(exitus.datum + locus, speratum,
                (memoriae_index)VI) != ZEPHYRUM)
        {
            mali++;
        }
    }
    CREDO_AEQUALIS_I32(mali, ZEPHYRUM);
}

interior vacuum
_sectio_nimis_magnus (
    CredoContextus* c)
{
    chorda introitus;
    chorda exitus;
        i8 octetus;

    /* mensura sola iudicatur: datum non legitur */
    octetus            = ZEPHYRUM;
    introitus.datum    = &octetus;
    introitus.mensura  = INFIXUM_INTROITUS_MAXIMUS + I;
    CREDO_FALSUM(infixum_instrumentum_octeti(introitus, &exitus,
        c->piscina));
    CREDO_AEQUALIS_I32(exitus.mensura, ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "forma", _sectio_forma, NIHIL, NIHIL, NIHIL, NIHIL },
    { "omnes octeti", _sectio_omnes_octeti, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "nimis magnus", _sectio_nimis_magnus, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("infixum_instrumentum", SECTIONES);
}
