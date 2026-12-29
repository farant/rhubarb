/* probatio_acta_ludi.c - acta inscripta, scripta, lecta, iterata */
#include "latina.h"
#include "acta_ludi.h"
#include "chorda.h"
#include "credo.h"
#include <string.h>

hic_manens constans character* constans TITULI[] = {
    "saltus", "deorsum", NIHIL
};
hic_manens constans ActaLudiForma FORMA = { II, TITULI };

interior ActaLudiVoluntas
_voluntas (
    s32 x,
    s32 y,
    i32 actiones)
{
    ActaLudiVoluntas v;

    memset(&v, ZEPHYRUM, magnitudo(v));
    v.axes[ZEPHYRUM]  = x;
    v.axes[I]         = y;
    v.actiones        = actiones;
    redde v;
}

interior vacuum
_addere (
     ActaLudi* acta,
          i32  quot,
          s32  x,
          s32  y,
          i32  actiones)
{
    ActaLudiVoluntas v = _voluntas(x, y, actiones);
                 i32 k;

    per (k = ZEPHYRUM; k < quot; k++)
    {
        CREDO_VERUM(acta_ludi_addere(acta, &v));
    }
}

interior vacuum
_sectio_iterare (
    CredoContextus* c)
{
             ActaLudi a;
             ActaLudi b;
     ActaLudiVoluntas v;
               chorda textus;
                  i32 linea;
                  i32 k;

    CREDO_NECESSE(acta_ludi_creare(&a, &FORMA, C, c->piscina));
    CREDO_NECESSE(acta_ludi_creare(&b, &FORMA, C, c->piscina));
    _addere(&a, III, 100, ZEPHYRUM, ZEPHYRUM);
    _addere(&a, II, 100, -40, III);
    CREDO_VERUM(acta_ludi_iussum_addere(&a, "move tabula 3"));
    _addere(&a, I, 100, -40, III);

    CREDO_GRADUS("linea una dum voluntas eadem; iussum eam secat");
    textus = acta_ludi_scribere(&a, c->piscina);
    CREDO_CHORDA_AEQUALIS_LITERIS(textus, "3 100 0\n"
        "2 100 -40 saltus deorsum\n! move tabula 3\n"
        "1 100 -40 saltus deorsum\n");

    CREDO_GRADUS("lecta et iterum scripta eadem sunt");
    CREDO_VERUM(acta_ludi_legere(&b, textus, &linea));
    CREDO_AEQUALIS_I32(b.gradus, VI);
    CREDO_VERUM(chorda_aequalis(textus,
        acta_ludi_scribere(&b, c->piscina)));

    CREDO_GRADUS("iteratio: gradus ordine suo, iussum suo loco");
    per (k = ZEPHYRUM; k < V; k++)
    {
        CREDO_NIHIL(acta_ludi_iussum(&b));
        CREDO_VERUM(acta_ludi_proxima(&b, &v));
        CREDO_AEQUALIS_S32(v.axes[ZEPHYRUM], 100);
        CREDO_AEQUALIS_S32(v.axes[I], k < III ? ZEPHYRUM : -40);
        CREDO_AEQUALIS_I32(v.actiones, k < III ? ZEPHYRUM : III);
    }
    CREDO_AEQUALIS_I32((i32)strcmp(acta_ludi_iussum(&b),
        "move tabula 3"), ZEPHYRUM);
    CREDO_NIHIL(acta_ludi_iussum(&b));
    CREDO_VERUM(acta_ludi_proxima(&b, &v));
    CREDO_FALSUM(acta_ludi_proxima(&b, &v));
    CREDO_AEQUALIS_S32(v.axes[ZEPHYRUM], ZEPHYRUM);
}

interior b32
_legitur (
         CredoContextus* c,
               ActaLudi* a,
     constans character* textus,
                    i32* linea)
{
    redde acta_ludi_legere(a, chorda_ex_literis(textus, c->piscina),
        linea);
}

interior vacuum
_sectio_recusare (
    CredoContextus* c)
{
    ActaLudiForma prava;
         ActaLudi a;
              i32 linea;

    CREDO_NECESSE(acta_ludi_creare(&a, &FORMA, II, c->piscina));
    CREDO_GRADUS("commentum, linea vacua, CRLF accipiuntur");
    CREDO_VERUM(_legitur(c, &a, "# nota\r\n\r\n5 0 0 saltus\r\n",
        &linea));
    CREDO_AEQUALIS_I32(a.numerus, I);

    CREDO_GRADUS("quod legi nequit lineam suam nominat");
    CREDO_FALSUM(_legitur(c, &a, "5 0 0\n5 0 0 volat\n", &linea));
    CREDO_AEQUALIS_I32(linea, II);
    CREDO_FALSUM(_legitur(c, &a, "5 0\n", &linea));
    CREDO_FALSUM(_legitur(c, &a, "0 0 0\n", &linea));
    CREDO_FALSUM(_legitur(c, &a, "5 101 0\n", &linea));
    CREDO_FALSUM(_legitur(c, &a, "5 1x 0\n", &linea));

    CREDO_GRADUS("ultra capacitatem recusatur");
    CREDO_FALSUM(_legitur(c, &a, "1 0 0\n1 1 0\n1 2 0\n", &linea));
    CREDO_AEQUALIS_I32(linea, III);
    CREDO_FALSUM(acta_ludi_iussum_addere(&a, "nihil"));

    CREDO_GRADUS("iussum lineam novam non continet");
    CREDO_VERUM(_legitur(c, &a, "", &linea));
    CREDO_FALSUM(acta_ludi_iussum_addere(&a, "a\nb"));

    prava        = FORMA;
    prava.axium  = ACTA_LUDI_AXES + I;
    CREDO_FALSUM(acta_ludi_creare(&a, &prava, II, c->piscina));
}

interior vacuum
_sectio_centesimae (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_AEQUALIS_S32(acta_ludi_centesimae(0.504f), L);
    CREDO_AEQUALIS_S32(acta_ludi_centesimae(-0.506f), -51);
    CREDO_AEQUALIS_S32(acta_ludi_centesimae(-7.0f), -100);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "iterare", _sectio_iterare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusare", _sectio_recusare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "centesimae", _sectio_centesimae, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("acta_ludi", SECTIONES);
}
