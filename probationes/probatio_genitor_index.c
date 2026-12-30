/* probatio_genitor_index.c - index ordinum eligendorum: impletio,
 * praecisio, electio circumiens, mensura et scala, pictura per
 * mandata. */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "internamentum.h"
#include "mandatum.h"
#include "genitor_index.h"
#include <stdio.h>
#include <string.h>

interior vacuum
_sectio_ordines (
    CredoContextus* c)
{
    GenitorIndex x;
             i32 k;

    (vacuum)c;
    memset(&x, 0xFF, magnitudo(x));
    x.apertus = VERUM;
    genitor_index_vacare(&x, "projects");
    CREDO_VERUM (strcmp(x.titulus, "projects") == ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)x.numerus, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (x.electus, ZEPHYRUM);
    /* apertus manet */
    CREDO_VERUM (x.apertus);
    CREDO_AEQUALIS_S32 (genitor_index_addere(&x, "unus"), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (genitor_index_addere(&x, "duo"), I);
    CREDO_AEQUALIS_S32 (genitor_index_addere(&x, "tres"), II);
    CREDO_AEQUALIS_S32 ((s32)x.numerus, III);
    CREDO_VERUM (strcmp(x.ordines[I], "duo") == ZEPHYRUM);
    CREDO_AEQUALIS_S32 (genitor_index_addere(NIHIL, "x"), -I);
    CREDO_AEQUALIS_S32 (genitor_index_addere(&x, NIHIL), -I);
    CREDO_AEQUALIS_S32 ((s32)x.numerus, III);
    /* electio circumit */
    genitor_index_movere(&x, I);
    CREDO_AEQUALIS_S32 (x.electus, I);
    genitor_index_movere(&x, II);
    CREDO_AEQUALIS_S32 (x.electus, ZEPHYRUM);
    genitor_index_movere(&x, -I);
    CREDO_AEQUALIS_S32 (x.electus, II);
    genitor_index_movere(&x, -VII);
    CREDO_AEQUALIS_S32 (x.electus, I);
    /* clausus non movetur */
    x.apertus = FALSUM;
    genitor_index_movere(&x, I);
    CREDO_AEQUALIS_S32 (x.electus, I);
    genitor_index_movere(NIHIL, I);
    /* vacare electum et ordines tollit; clausus manet */
    genitor_index_vacare(&x, NIHIL);
    CREDO_AEQUALIS_S32 ((s32)x.numerus, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (x.electus, ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)x.titulus[ZEPHYRUM], ZEPHYRUM);
    CREDO_FALSUM (x.apertus);
    /* vacuus apertus non movetur */
    x.apertus = VERUM;
    genitor_index_movere(&x, I);
    CREDO_AEQUALIS_S32 (x.electus, ZEPHYRUM);
    /* longiora praeciduntur */
    genitor_index_vacare(&x,
        "0123456789012345678901234567890123456789ABCDEFGH");
    CREDO_AEQUALIS_S32 ((s32)strlen(x.titulus),
        (s32)GENITOR_INDEX_COLUMNAE);
    CREDO_AEQUALIS_S32 (genitor_index_addere(&x,
        "0123456789012345678901234567890123456789ABCDEFGH"),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)strlen(x.ordines[ZEPHYRUM]),
        (s32)GENITOR_INDEX_COLUMNAE);
    /* plenus recusat */
    per (k = I; k < GENITOR_INDEX_ORDINES; k++)
    {
        CREDO_AEQUALIS_S32 (genitor_index_addere(&x, "x"), (s32)k);
    }
    CREDO_AEQUALIS_S32 (genitor_index_addere(&x, "y"), -I);
    CREDO_AEQUALIS_S32 ((s32)x.numerus, (s32)GENITOR_INDEX_ORDINES);
    genitor_index_vacare(NIHIL, "x");
}

interior vacuum
_sectio_pictura (
    CredoContextus* c)
{
                Piscina* piscina = piscina_generare_dynamicum(
                    "probatio_genitor_index",
                    (memoriae_index)IV * MXXIV * MXXIV);
    InternamentumChorda* intern  = internamentum_creare(piscina);
                Mandata* md      = mandata_creare(piscina, intern);
           GenitorIndex  x;
                    s32  latitudo  = ZEPHYRUM;
                    s32  altitudo  = ZEPHYRUM;
                    s32  lata_ii   = ZEPHYRUM;
                    s32  alta_ii   = ZEPHYRUM;
                    s32  alta_v    = ZEPHYRUM;
                    i32  n;
                    i32  k;
                    i32  textus   = ZEPHYRUM;
                    i32  impleta  = ZEPHYRUM;
               Mandatum* fascia   = NIHIL;
               Mandatum* electi   = NIHIL;

    (vacuum)c;
    memset(&x, ZEPHYRUM, magnitudo(x));
    genitor_index_vacare(&x, "birch tree");
    (vacuum)genitor_index_addere(&x, "parameters");
    (vacuum)genitor_index_addere(&x, "world: grove");
    (vacuum)genitor_index_addere(&x, "back");
    /* mensura: XL columnae senum pixelorum et limbi; ordines et tres
     * lineae, undenum pixelorum, et limbi */
    genitor_index_mensura(&x, I, &latitudo, &altitudo);
    CREDO_AEQUALIS_S32 (latitudo, CCLII);
    CREDO_AEQUALIS_S32 (altitudo, LXXVIII);
    genitor_index_mensura(&x, II, &lata_ii, &alta_ii);
    CREDO_AEQUALIS_S32 (lata_ii, latitudo * II);
    CREDO_AEQUALIS_S32 (alta_ii, altitudo * II);
    /* scala minor quam I: I */
    genitor_index_mensura(&x, ZEPHYRUM, &lata_ii, NIHIL);
    CREDO_AEQUALIS_S32 (lata_ii, latitudo);
    /* ordo additus: linea una altior */
    (vacuum)genitor_index_addere(&x, "quintus");
    genitor_index_mensura(&x, I, NIHIL, &alta_v);
    CREDO_AEQUALIS_S32 (alta_v, altitudo + XI);
    x.numerus--;
    genitor_index_mensura(NIHIL, I, &lata_ii, &alta_ii);
    CREDO_AEQUALIS_S32 (lata_ii, latitudo);
    CREDO_AEQUALIS_S32 (alta_ii, XLV);
    /* scala: quam maxima quae cum marginibus intrat, summum IV */
    CREDO_AEQUALIS_S32 ((s32)genitor_index_scala(&x, M, VIII), IV);
    CREDO_AEQUALIS_S32 ((s32)genitor_index_scala(&x, LXXVIII * IV
        + XVI, VIII), IV);
    CREDO_AEQUALIS_S32 ((s32)genitor_index_scala(&x, LXXVIII * IV
        + XV, VIII), III);
    CREDO_AEQUALIS_S32 ((s32)genitor_index_scala(&x, LXXVIII * II
        + XVI, VIII), II);
    CREDO_AEQUALIS_S32 ((s32)genitor_index_scala(&x, L, VIII), I);
    /* clausus nihil pingit */
    genitor_index_pingere(&x, md, C, L, II);
    CREDO_AEQUALIS_S32 ((s32)mandata_numerus(md), ZEPHYRUM);
    x.apertus = VERUM;
    genitor_index_pingere(NIHIL, md, C, L, II);
    genitor_index_pingere(&x, NIHIL, C, L, II);
    CREDO_AEQUALIS_S32 ((s32)mandata_numerus(md), ZEPHYRUM);
    genitor_index_movere(&x, I);
    genitor_index_pingere(&x, md, C, L, II);
    n = mandata_numerus(md);
    per (k = ZEPHYRUM; k < n; k++)
    {
        Mandatum* m = mandata_obtinere(md, k);

        si (m->genus == MANDATUM_TEXTUS)
        {
            textus++;
            si (chorda_aequalis_literis(m->textus, "world: grove"))
            {
                electi = m;
            }
        }
        si (m->genus == MANDATUM_RECTANGULUM && m->impletum)
        {
            impleta++;
            si (impleta == II)
            {
                fascia = m;
            }
        }
    }
    /* titulus, ordines tres, auxilium; fundus et fascia electi */
    CREDO_AEQUALIS_S32 ((s32)textus, V);
    CREDO_AEQUALIS_S32 ((s32)impleta, II);
    {
        Mandatum* coetus = mandata_obtinere(md, ZEPHYRUM);
        Mandatum* fundus = mandata_obtinere(md, I);

        CREDO_AEQUALIS_S32 ((s32)coetus->genus, (s32)MANDATUM_COETUS);
        CREDO_AEQUALIS_S32 (coetus->fines.x, C);
        CREDO_AEQUALIS_S32 (coetus->fines.y, L);
        CREDO_AEQUALIS_S32 (coetus->fines.latitudo, latitudo * II);
        CREDO_AEQUALIS_S32 (coetus->fines.altitudo, altitudo * II);
        CREDO_AEQUALIS_S32 ((s32)coetus->scala, II);
        CREDO_AEQUALIS_S32 (fundus->fines.x, ZEPHYRUM);
        CREDO_AEQUALIS_S32 (fundus->fines.latitudo, latitudo);
        CREDO_AEQUALIS_S32 (fundus->fines.altitudo, altitudo);
    }
    /* fascia sub ordine electo (secundo): titulus XI + V et linea
     * una infra limbum VI, duobus pixelis supra textum */
    CREDO_NON_NIHIL (fascia);
    CREDO_NON_NIHIL (electi);
    si (fascia && electi)
    {
        CREDO_AEQUALIS_S32 (electi->fines.y, VI + XI + V + XI);
        CREDO_AEQUALIS_S32 (electi->fines.x, VI);
        CREDO_AEQUALIS_S32 (fascia->fines.y, electi->fines.y - II);
        CREDO_AEQUALIS_S32 (fascia->fines.altitudo, XI);
        CREDO_AEQUALIS_S32 (fascia->fines.x, IV);
        CREDO_AEQUALIS_S32 (fascia->fines.latitudo, latitudo - VIII);
    }
    piscina_destruere(piscina);
}

/* quot textus picti hoc dicant */
interior i32
_picti (
               Mandata* md,
    constans character* textus)
{
    i32 n = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < mandata_numerus(md); k++)
    {
        Mandatum* m = mandata_obtinere(md, k);

        si (   m->genus == MANDATUM_TEXTUS
            && chorda_aequalis_literis(m->textus, textus))
        {
            n++;
        }
    }
    redde n;
}

/* index longus: volvitur, electus et reditus semper picti */
interior vacuum
_sectio_volubilis (
    CredoContextus* c)
{
    hic_manens constans s32 ALTITUDINES[] = {
        93, 240, 540, 900, 1440
    };
    GenitorIndex x;
             i32 j;
             i32 k;

    (vacuum)c;
    memset(&x, ZEPHYRUM, magnitudo(x));
    CREDO_AEQUALIS_I32 (genitor_index_aptare(NIHIL, M, VIII, II), I);
    CREDO_AEQUALIS_I32 (genitor_index_primus(NIHIL), ZEPHYRUM);

    CREDO_GRADUS ("brevis totus videtur, scala non supra summam");
    x.apertus = VERUM;
    genitor_index_vacare(&x, "projects");
    (vacuum)genitor_index_addere(&x, "unus");
    (vacuum)genitor_index_addere(&x, "duo");
    CREDO_AEQUALIS_I32 (genitor_index_aptare(&x, M, VIII, II), II);
    CREDO_AEQUALIS_I32 (genitor_index_primus(&x), ZEPHYRUM);

    CREDO_GRADUS ("longus: quisque electus et reditus picti, index"
        " in pictura manet");
    genitor_index_vacare(&x, "projects");
    per (k = ZEPHYRUM; k < L; k++)
    {
        character linea[XVI];

        sprintf(linea, "ordo %u", (insignatus integer)k);
        (vacuum)genitor_index_addere(&x, linea);
    }
    (vacuum)genitor_index_addere(&x, "back to the world");
    x.fixi = I;
    per (j = ZEPHYRUM; j < V; j++)
    {
        i32 scala  = genitor_index_aptare(&x, ALTITUDINES[j], II, IV);
        s32 alta   = ZEPHYRUM;

        genitor_index_mensura(&x, scala, NIHIL, &alta);
        CREDO_VERUM (alta + IV <= ALTITUDINES[j]);
        per (k = ZEPHYRUM; k < x.numerus; k++)
        {
            Piscina* piscina = piscina_generare_dynamicum("volubilis",
                (memoriae_index)MXXIV * MXXIV);
            Mandata* md = mandata_creare(piscina,
                internamentum_creare(piscina));

            CREDO_AEQUALIS_S32 (x.electus, (s32)k);
            genitor_index_pingere(&x, md, ZEPHYRUM, ZEPHYRUM, scala);
            CREDO_AEQUALIS_I32 (_picti(md, x.ordines[k]), I);
            CREDO_AEQUALIS_I32 (_picti(md, "back to the world"), I);
            genitor_index_movere(&x, I);
            piscina_destruere(piscina);
        }
        CREDO_AEQUALIS_S32 (x.electus, ZEPHYRUM);
    }
    /* sursum a primo: statim ad reditum */
    genitor_index_movere(&x, -I);
    CREDO_AEQUALIS_S32 (x.electus, (s32)x.numerus - I);
}

/* nota: textus fractus, auxilium proprium, nullus electus */
interior vacuum
_sectio_nota (
    CredoContextus* c)
{
                Piscina* piscina = piscina_generare_dynamicum(
                    "probatio_genitor_index",
                    (memoriae_index)IV * MXXIV * MXXIV);
    InternamentumChorda* intern  = internamentum_creare(piscina);
                Mandata* md      = mandata_creare(piscina, intern);
           GenitorIndex  x;
                    i32  n;
                    i32  k;
                    i32  impleta   = ZEPHYRUM;
                    b32  auxilium  = FALSUM;
                    b32  vetus     = FALSUM;

    (vacuum)c;
    memset(&x, ZEPHYRUM, magnitudo(x));
    genitor_index_vacare(&x, "saved");
    CREDO_VERUM (strcmp(x.auxilium, "A choose   B back") == ZEPHYRUM);
    /* brevis: linea una */
    CREDO_AEQUALIS_S32 ((s32)genitor_index_textum_addere(&x,
        "favourite 1"), I);
    CREDO_VERUM (strcmp(x.ordines[ZEPHYRUM], "favourite 1")
        == ZEPHYRUM);
    /* longus: ad spatia frangitur, nulla linea ultra XL, nihil
     * perditur, spatia initialia non manent */
    CREDO_AEQUALIS_S32 ((s32)genitor_index_textum_addere(&x,
        "line 3: <res> names an unknown or unreadable favourite"
        " 'electum_009'"), II);
    CREDO_VERUM (strcmp(x.ordines[I],
        "line 3: <res> names an unknown or") == ZEPHYRUM);
    CREDO_VERUM (strcmp(x.ordines[II],
        "unreadable favourite 'electum_009'") == ZEPHYRUM);
    /* verbum longius quam linea: praeciditur in XL et pergit */
    CREDO_AEQUALIS_S32 ((s32)genitor_index_textum_addere(&x,
        "0123456789012345678901234567890123456789ABC"), II);
    CREDO_AEQUALIS_S32 ((s32)strlen(x.ordines[III]),
        (s32)GENITOR_INDEX_COLUMNAE);
    CREDO_VERUM (strcmp(x.ordines[IV], "ABC") == ZEPHYRUM);
    /* linea exacte XL characterum integra manet */
    CREDO_AEQUALIS_S32 ((s32)genitor_index_textum_addere(&x,
        "genitores/betula/electa/electum_001.stml"), I);
    CREDO_VERUM (strcmp(x.ordines[V],
        "genitores/betula/electa/electum_001.stml") == ZEPHYRUM);
    /* nihil: vacuus, NIHIL, spatia sola */
    CREDO_AEQUALIS_S32 ((s32)genitor_index_textum_addere(&x, ""),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)genitor_index_textum_addere(&x, NIHIL),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)genitor_index_textum_addere(&x, "   "),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)genitor_index_textum_addere(NIHIL, "x"),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)x.numerus, VI);
    /* sine electo: non movetur, fascia non pingitur; auxilium
     * proprium pingitur, vetus non */
    x.electus = -I;
    x.apertus = VERUM;
    genitor_index_movere(&x, I);
    CREDO_AEQUALIS_S32 (x.electus, -I);
    strcpy(x.auxilium, "gone in a moment");
    genitor_index_pingere(&x, md, ZEPHYRUM, ZEPHYRUM, I);
    n = mandata_numerus(md);
    per (k = ZEPHYRUM; k < n; k++)
    {
        Mandatum* m = mandata_obtinere(md, k);

        si (m->genus == MANDATUM_RECTANGULUM && m->impletum)
        {
            impleta++;
        }
        si (m->genus == MANDATUM_TEXTUS)
        {
            auxilium = auxilium || chorda_aequalis_literis(m->textus,
                "gone in a moment");
            vetus = vetus || chorda_aequalis_literis(m->textus,
                "A choose   B back");
        }
    }
    CREDO_AEQUALIS_S32 ((s32)impleta, I);
    CREDO_VERUM (auxilium);
    CREDO_FALSUM (vetus);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "ordines", _sectio_ordines, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pictura", _sectio_pictura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "volubilis", _sectio_volubilis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nota", _sectio_nota, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("genitor_index", SECTIONES);
}
