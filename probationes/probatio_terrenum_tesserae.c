/* probatio_terrenum_tesserae.c - Probationes tesserarum soli
 * generati (terrenum_tesserae.h): quae struuntur, quae dimittuntur,
 * fenestra gressus, sumptus per vocatum.
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "ambulator_silva.h"
#include "statua.h"
#include "statua_pictura.h"
#include "mundus_solum.h"
#include "mundus.h"
#include "terrenum.h"
#include "terrenum_petra.h"
#include "terrenum_tofus.h"
#include "terrenum_tofi_solum.h"
#include "terrenum_tesserae.h"
#include "statua_structor.h"
#include "stereometria.h"
#include "opifices.h"
#include "stamen.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define LATUS TERRENUM_TESSERAE_LATUS

/* quid dimissio audivit (contextus dimissionis) */
nomen structura {
    i32 auditae;
    i32 sine_statua;
} Auditor;

interior vacuum
_dimissio (
             vacuum* ctx,
    constans Statua* statua)
{
    Auditor* a = (Auditor*)ctx;

    a->auditae++;
    /* statua adhuc viva et integra esse debet */
    si (!statua || statua->nodorum == ZEPHYRUM || !statua->positiones)
    {
        a->sine_statua++;
    }
}

interior f32
_absolutum (
    f32 v)
{
    redde v < 0.0f ? -v : v;
}


    /* ==================================================
     * INDEX et argumenta
     * ================================================== */

interior vacuum
_sectio_index (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("tesserae",
        (memoriae_index)IV * MXXIV * MXXIV);
    TerrenumRegio r = ambulator_regio(II, TERRENUM_PLAGA_PINETUM);

    (vacuum)c;
    CREDO_AEQUALIS_S32 (terrenum_tesserae_index(0.0f), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (terrenum_tesserae_index(31.9f), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (terrenum_tesserae_index(32.0f), I);
    CREDO_AEQUALIS_S32 (terrenum_tesserae_index(-0.1f), -I);
    CREDO_AEQUALIS_S32 (terrenum_tesserae_index(-32.0f), -I);
    CREDO_AEQUALIS_S32 (terrenum_tesserae_index(-32.1f), -II);

    CREDO_VERUM (terrenum_tesserae_creare(NIHIL, II, I, piscina)
        == NIHIL);
    CREDO_VERUM (terrenum_tesserae_creare(&r, ZEPHYRUM, ZEPHYRUM,
        piscina) == NIHIL);
    CREDO_VERUM (terrenum_tesserae_creare(&r,
        TERRENUM_TESSERAE_RADIUS_MAXIMUS + I, I, piscina) == NIHIL);
    CREDO_VERUM (terrenum_tesserae_creare(&r, I, II, piscina)
        == NIHIL);
    CREDO_VERUM (terrenum_tesserae_creare(&r, II, I, NIHIL) == NIHIL);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare(NIHIL, 0.0f, 0.0f,
        X), ZEPHYRUM);
    piscina_destruere(piscina);
}


    /* ==================================================
     * STRUERE: sumptus, ordo, fenestra
     * ================================================== */

interior vacuum
_sectio_struere (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("tesserae",
        (memoriae_index)IV * MXXIV * MXXIV);
       TerrenumRegio  r = ambulator_regio(II, TERRENUM_PLAGA_PINETUM);
    TerrenumTesserae* t = terrenum_tesserae_creare(&r, II, I,
        piscina);
    TerrenumTesseraeNumeri  n;
                   Auditor  auditor;
              StatuaLocata  locatae[TERRENUM_TESSERAE_MAXIMAE];
               MundusSolum* solum;
    /* punctum in tessera (3, 3) */
    f32 x = 3.0f * LATUS + 10.0f;
    f32 z = 3.0f * LATUS + 20.0f;
    i32 k;

    (vacuum)c;
    CREDO_VERUM (t != NIHIL);
    si (!t)
    {
        piscina_destruere(piscina);
        redde;
    }
    memset(&auditor, ZEPHYRUM, magnitudo(auditor));
    terrenum_tesserae_dimissionem_ponere(t, _dimissio, &auditor);

    /* sumptus 0: nihil struitur, fenestra nulla */
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare(t, x, z, ZEPHYRUM),
        ZEPHYRUM);
    CREDO_VERUM (terrenum_tesserae_solum(t) == NIHIL);

    /* sumptus I: media prima */
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare(t, x, z, I), I);
    CREDO_VERUM (terrenum_tesserae_vivit(t, III, III));
    CREDO_FALSUM (terrenum_tesserae_vivit(t, II, III));
    CREDO_VERUM (terrenum_tesserae_solum(t) == NIHIL);

    /* sumptus IV: quattuor proximae (latera, non anguli) */
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare(t, x, z, IV), IV);
    CREDO_VERUM (terrenum_tesserae_vivit(t, II, III));
    CREDO_VERUM (terrenum_tesserae_vivit(t, IV, III));
    CREDO_VERUM (terrenum_tesserae_vivit(t, III, II));
    CREDO_VERUM (terrenum_tesserae_vivit(t, III, IV));
    CREDO_FALSUM (terrenum_tesserae_vivit(t, II, II));
    /* fenestra III x III nondum plena */
    CREDO_VERUM (terrenum_tesserae_solum(t) == NIHIL);

    /* reliquae: XXV in toto, non plus */
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare(t, x, z, C), XX);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare(t, x, z, C),
        ZEPHYRUM);
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, XXV);
    CREDO_AEQUALIS_I32 (n.structae, XXV);
    CREDO_AEQUALIS_I32 (n.dimissae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.fenestrae, I);
    CREDO_VERUM (terrenum_tesserae_vivit(t, I, I));
    CREDO_VERUM (terrenum_tesserae_vivit(t, V, V));
    CREDO_FALSUM (terrenum_tesserae_vivit(t, VI, III));
    CREDO_AEQUALIS_I32 (terrenum_tesserae_locatas(t, locatae,
        TERRENUM_TESSERAE_MAXIMAE), XXV);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_locatas(t, locatae, VII),
        VII);
    per (k = ZEPHYRUM; k < VII; k++)
    {
        CREDO_VERUM (locatae[k].statua != NIHIL
            && locatae[k].matrices != NIHIL
            && locatae[k].sphaerae != NIHIL);
    }

    /* fenestra: tesserae (2..4, 2..4), valores generatoris */
    solum = terrenum_tesserae_solum(t);
    CREDO_VERUM (solum != NIHIL);
    si (solum)
    {
        i32 prava    = ZEPHYRUM;
        i32 aquae    = ZEPHYRUM;
        i32 vada     = ZEPHYRUM;
        i32 solidae  = ZEPHYRUM;
        f32 saltus   = 0.0f;
        i32 i;
        i32 j;

        CREDO_AEQUALIS_I32 (solum->latitudo,
            III * TERRENUM_TESSERAE_CELLAE);
        CREDO_AEQUALIS_I32 (solum->altitudo,
            III * TERRENUM_TESSERAE_CELLAE);
        CREDO_VERUM (solum->origo_x == 2.0f * LATUS);
        CREDO_VERUM (solum->origo_z == 2.0f * LATUS);
        per (j = ZEPHYRUM; j < solum->altitudo; j++)
        {
            per (i = ZEPHYRUM; i < solum->latitudo; i++)
            {
                memoriae_index q = (memoriae_index)j * solum->latitudo
                    + i;
                /* facies picta inter angulos suos iacet: altitudo
                 * cellae inter minimum et maximum quattuor angulorum */
                f32 fx = (f32)(i / IV) + solum->origo_x;
                f32 f_z = (f32)(j / IV) + solum->origo_z;
                f32 h0 = terrenum_altitudo(&r, fx, f_z);
                f32 h1 = terrenum_altitudo(&r, fx + 1.0f, f_z);
                f32 h2 = terrenum_altitudo(&r, fx, f_z + 1.0f);
                f32 h3 = terrenum_altitudo(&r, fx + 1.0f, f_z + 1.0f);
                f32 infima = h0;
                f32 summa = h0;

                si (h1 < infima)
                { infima = h1;
                }
                si (h2 < infima)
                { infima = h2;
                }
                si (h3 < infima)
                { infima = h3;
                }
                si (h1 > summa)
                { summa = h1;
                }
                si (h2 > summa)
                { summa = h2;
                }
                si (h3 > summa)
                { summa = h3;
                }

                si (solum->genera[q] == MUNDUS_SOLUM_AQUA)
                {
                    aquae++;
                    /* aqua ALTA sola AQUA est; fundus eius notus */
                    si (   !(infima < r.aqua - MUNDUS_VADUM)
                        || solum->altitudines[q] != r.aqua
                        || solum->fundi[q] < infima - 0.001f
                        || solum->fundi[q] > summa + 0.001f
                        || !(solum->fundi[q]
                            < r.aqua - MUNDUS_VADUM))
                    {
                        prava++;
                    }
                }
                alioquin si (solum->genera[q]
                             == MUNDUS_SOLUM_GRESSIBILE)
                {
                    si (   solum->altitudines[q] < infima - 0.001f
                        || solum->altitudines[q] > summa + 0.001f
                        || solum->fundi[q] != solum->altitudines[q])
                    {
                        prava++;
                    }
                    /* vadum: gressibile sub superficie, non altius
                     * quam MUNDUS_VADUM */
                    si (solum->altitudines[q] < r.aqua)
                    {
                        vada++;
                        si (solum->altitudines[q]
                            < r.aqua - MUNDUS_VADUM)
                        {
                            prava++;
                        }
                    }
                    /* trans margines tesserarum quoque continuum */
                    si (   i > ZEPHYRUM
                        && solum->genera[q - I]
                            == MUNDUS_SOLUM_GRESSIBILE)
                    {
                        f32 d = _absolutum(solum->altitudines[q]
                            - solum->altitudines[q - I]);

                        si (d > saltus)
                        {
                            saltus = d;
                        }
                    }
                }
                alioquin si (solum->genera[q] == MUNDUS_SOLUM_SOLIDUM)
                {
                    solidae++;
                }
                alioquin
                {
                    prava++;
                }
            }
        }
        CREDO_AEQUALIS_I32 (prava, ZEPHYRUM);
        CREDO_VERUM (aquae > C);
        CREDO_VERUM (vada > X);
        CREDO_VERUM (solum->aquae_altitudo == r.aqua);
        CREDO_VERUM (solidae > X);
        /* gradus terrae ardui sunt; scissura multo maior esset */
        CREDO_VERUM (saltus < 2.0f);
    }

    /* descensus ex alto (tormentum): ex generatore, ubivis */
    {
        TerrenumRes res;
                f32 y   = -999.0f;
                f32 h;
                s32 cx;
                s32 c_z;
                i32 arbores  = ZEPHYRUM;
                i32 aquae    = ZEPHYRUM;
                i32 sicca    = ZEPHYRUM;

        CREDO_FALSUM (terrenum_tesserae_descensus(NIHIL, 0.0f, 0.0f,
            &y));
        CREDO_FALSUM (terrenum_tesserae_descensus(t, 0.0f, 0.0f,
            NIHIL));
        /* longe extra tesseras structas quoque respondet */
        per (c_z = -CC; c_z < CC; c_z += VII)
        {
            per (cx = -CC; cx < CC; cx += VII)
            {
                f32 px   = (f32)cx * TERRENUM_CELLA + 0.3f;
                f32 p_z  = (f32)c_z * TERRENUM_CELLA + 0.3f;

                si (   terrenum_res_cellae(&r, cx, c_z, &res)
                    && (   res.genus == TERRENUM_RES_ARBOR
                        || res.genus == TERRENUM_RES_SAXUM))
                {
                    /* in ipso trunco aut saxo: non licet */
                    CREDO_FALSUM (terrenum_tesserae_descensus(t,
                        res.x, res.z, &y));
                    arbores++;
                    perge;
                }
                si (!terrenum_tesserae_descensus(t, px, p_z, &y))
                {
                    perge;
                }
                h = terrenum_altitudo(&r, px, p_z);
                si (h < r.aqua - MUNDUS_VADUM)
                {
                    /* aqua alta: superficies */
                    CREDO_F32_PROXIMUS (y, r.aqua, 0.0001f);
                    aquae++;
                }
                alioquin
                {
                    CREDO_F32_PROXIMUS (y, h, 0.0001f);
                    sicca++;
                }
            }
        }
        CREDO_VERUM (arbores > X);
        CREDO_VERUM (aquae > X);
        CREDO_VERUM (sicca > C);
    }
    /* destruere: omnes dimittuntur, quaeque audita, statua viva */
    terrenum_tesserae_destruere(t);
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.dimissae, XXV);
    CREDO_AEQUALIS_I32 (auditor.auditae, XXV);
    CREDO_AEQUALIS_I32 (auditor.sine_statua, ZEPHYRUM);
    CREDO_VERUM (terrenum_tesserae_solum(t) == NIHIL);
    piscina_destruere(piscina);
}


/* media picturae et gressus seiunctae (tormentum dirigens) */
interior vacuum
_sectio_circa (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("tesserae_circa",
        (memoriae_index)IV * MXXIV * MXXIV);
       TerrenumRegio  r = ambulator_regio(II, TERRENUM_PLAGA_PINETUM);
    TerrenumTesserae* t = terrenum_tesserae_creare(&r, II, I,
        piscina);
    TerrenumTesseraeNumeri ante;
    TerrenumTesseraeNumeri post;
                       f32 x = 3.0f * LATUS + 10.0f;
                       f32 z = 3.0f * LATUS + 20.0f;

    (vacuum)c;
    CREDO_VERUM (t != NIHIL);
    si (!t)
    {
        piscina_destruere(piscina);
        redde;
    }
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare(t, x, z, C), XXV);
    CREDO_VERUM (terrenum_tesserae_solum(t) != NIHIL);
    terrenum_tesserae_numeri(t, &ante);
    /* pictura una tessera versus +x: quinque novae; fenestra
     * gressus circa (x, z) manet, non iterum scribitur */
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare_circa(t, x + LATUS, z,
        x, z, C), V);
    terrenum_tesserae_numeri(t, &post);
    CREDO_AEQUALIS_I32 (post.fenestrae, ante.fenestrae);
    CREDO_VERUM (terrenum_tesserae_vivit(t, VI, III));
    /* gressus quoque motus: fenestra iterum scribitur */
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare_circa(t, x + LATUS, z,
        x + LATUS, z, C), ZEPHYRUM);
    terrenum_tesserae_numeri(t, &post);
    CREDO_AEQUALIS_I32 (post.fenestrae, ante.fenestrae + I);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare_circa(NIHIL, 0.0f,
        0.0f, 0.0f, 0.0f, I), ZEPHYRUM);
    terrenum_tesserae_destruere(t);
    piscina_destruere(piscina);
}


    /* ==================================================
     * MOVERI: quae novae, quae dimissae, fenestra expectat
     * ================================================== */

interior vacuum
_sectio_moveri (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("tesserae",
        (memoriae_index)IV * MXXIV * MXXIV);
       TerrenumRegio  r = ambulator_regio(II, TERRENUM_PLAGA_PINETUM);
    TerrenumTesserae* t = terrenum_tesserae_creare(&r, II, I,
        piscina);
    TerrenumTesseraeNumeri  n;
                   Auditor  auditor;
               MundusSolum* solum;
               MundusSolum* idem;

    (vacuum)c;
    CREDO_VERUM (t != NIHIL);
    si (!t)
    {
        piscina_destruere(piscina);
        redde;
    }
    memset(&auditor, ZEPHYRUM, magnitudo(auditor));
    terrenum_tesserae_dimissionem_ponere(t, _dimissio, &auditor);
    /* tessera (0, 0); coordinatae negativae in vicinis */
    (vacuum)terrenum_tesserae_curare(t, 5.0f, 5.0f, C);
    solum = terrenum_tesserae_solum(t);
    CREDO_VERUM (solum != NIHIL && solum->origo_x == -LATUS);
    CREDO_VERUM (terrenum_tesserae_vivit(t, -II, -II));

    /* intra eandem tesseram: nihil fit */
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare(t, 30.0f, 1.0f, C),
        ZEPHYRUM);
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.fenestrae, I);

    /* in tesseram (1, 0), sumptu 0: nihil struitur; fenestra nova
     * iam tota vivit (radius picturae II eam tegit): scribitur */
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare(t, 33.0f, 1.0f,
        ZEPHYRUM), ZEPHYRUM);
    idem = terrenum_tesserae_solum(t);
    CREDO_VERUM (idem == solum);
    CREDO_VERUM (solum != NIHIL && solum->origo_x == 0.0f);
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.fenestrae, II);
    /* columna vetus (-2) intra radium + I manet: nulla dimissa */
    CREDO_AEQUALIS_I32 (n.dimissae, ZEPHYRUM);
    CREDO_VERUM (terrenum_tesserae_vivit(t, -II, ZEPHYRUM));
    /* columna nova (3): V tesserae */
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare(t, 33.0f, 1.0f, C),
        V);
    CREDO_VERUM (terrenum_tesserae_vivit(t, III, II));

    /* duae tesserae ultra: columna -2 nunc ultra radium + I */
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare(t, 70.0f, 1.0f, C),
        V);
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.dimissae, V);
    CREDO_AEQUALIS_I32 (auditor.auditae, V);
    CREDO_FALSUM (terrenum_tesserae_vivit(t, -II, ZEPHYRUM));
    CREDO_AEQUALIS_I32 (n.vivae, XXX);

    /* saltus longinquus sumptu 0: omnes veteres dimissae, fenestra
     * vetus MANET donec nova vivit */
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare(t, 1000.0f, -500.0f,
        ZEPHYRUM), ZEPHYRUM);
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (auditor.auditae, XXXV);
    solum = terrenum_tesserae_solum(t);
    CREDO_VERUM (solum != NIHIL && solum->origo_x == LATUS);
    /* VIII structae: fenestra (IX tesserae) nondum plena */
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare(t, 1000.0f, -500.0f,
        VIII), VIII);
    CREDO_VERUM (solum->origo_x == LATUS);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare(t, 1000.0f, -500.0f,
        I), I);
    /* 1000 / 32 = 31; -500 / 32 = -16 (pavimentum) */
    CREDO_VERUM (solum->origo_x == 30.0f * LATUS);
    CREDO_VERUM (solum->origo_z == -17.0f * LATUS);

    terrenum_tesserae_destruere(t);
    piscina_destruere(piscina);
}


    /* ==================================================
     * ORDO NON REFERT: tessera eadem quovis itinere
     * ================================================== */

interior vacuum
_sectio_ordo (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("tesserae",
        (memoriae_index)VIII * MXXIV * MXXIV);
       TerrenumRegio  r = ambulator_regio(II, TERRENUM_PLAGA_PALUS);
    TerrenumTesserae* a = terrenum_tesserae_creare(&r, I, ZEPHYRUM,
        piscina);
    TerrenumTesserae* b = terrenum_tesserae_creare(&r, II, ZEPHYRUM,
        piscina);
    MundusSolum* sa;
    MundusSolum* sb;
            i32  diversae = ZEPHYRUM;
            i32  k;

    (vacuum)c;
    CREDO_VERUM (a != NIHIL && b != NIHIL);
    si (!a || !b)
    {
        piscina_destruere(piscina);
        redde;
    }
    /* a: recta ad (4, 4); b: per iter longum eodem */
    (vacuum)terrenum_tesserae_curare(a, 4.5f * LATUS, 4.5f * LATUS, C);
    (vacuum)terrenum_tesserae_curare(b, -3.0f * LATUS, 9.0f * LATUS,
        C);
    (vacuum)terrenum_tesserae_curare(b, 2.5f * LATUS, 5.5f * LATUS, C);
    (vacuum)terrenum_tesserae_curare(b, 4.5f * LATUS, 4.5f * LATUS, C);
    sa = terrenum_tesserae_solum(a);
    sb = terrenum_tesserae_solum(b);
    CREDO_VERUM (sa != NIHIL && sb != NIHIL);
    si (sa && sb)
    {
        CREDO_AEQUALIS_I32 (sa->latitudo, TERRENUM_TESSERAE_CELLAE);
        CREDO_AEQUALIS_I32 (sb->latitudo, TERRENUM_TESSERAE_CELLAE);
        per (k = ZEPHYRUM; k < sa->latitudo * sa->altitudo; k++)
        {
            si (   sa->genera[k]      != sb->genera[k]
                || sa->altitudines[k] != sb->altitudines[k])
            {
                diversae++;
            }
        }
        CREDO_AEQUALIS_I32 (diversae, ZEPHYRUM);
    }
    {
        Statua* v = terrenum_tesserae_locus_vacuus(a);

        CREDO_VERUM (v != NIHIL && v->nodorum == I
            && v->verticum == ZEPHYRUM);
        CREDO_VERUM (terrenum_tesserae_locus_vacuus(a) == v);
    }
    terrenum_tesserae_destruere(a);
    terrenum_tesserae_destruere(b);
    piscina_destruere(piscina);
}


    /* ==================================================
     * RUPES: cellae scandibiles et materia rupis
     * ================================================== */

interior vacuum
_sectio_rupes (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("tesserae rupes",
        (memoriae_index)IV * MXXIV * MXXIV);
           TerrenumRegio r = ambulator_regio(II,
               TERRENUM_PLAGA_PINETUM);
        TerrenumTesserae* t;
    TerrenumRupesMateria  rupes;
                   Imago  color;
                      i8  pixela[IV * IV * IV];
            StatuaLocata  locatae[TERRENUM_TESSERAE_MAXIMAE];
             MundusSolum* solum;
             MundusMurus  murus;
                     f32  x         = 0.0f;
                     f32  z         = 0.0f;
                     f32  infra     = 0.0f;
                     b32  inventum  = FALSUM;
                     s32  ix;
                     s32  i_z;
                     i32  k;
                     i32  n;
                     i32  scandibiles  = ZEPHYRUM;
                     i32  humiles      = ZEPHYRUM;
                     i32  cum_tegula   = ZEPHYRUM;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    /* paries rectus secundum z: duae costae vicinae, ambae saltu
     * saltem V ad x crescentem */
    per (i_z = XL; i_z < CCC && !inventum; i_z += III)
    {
        per (ix = XL; ix < CCC; ix++)
        {
            f32 a   = terrenum_altitudo(&r, (f32)ix, (f32)i_z);
            f32 b   = terrenum_altitudo(&r, (f32)ix + 1.0f, (f32)i_z);
            f32 a1  = terrenum_altitudo(&r, (f32)ix, (f32)i_z + 1.0f);
            f32 b1 = terrenum_altitudo(&r, (f32)ix + 1.0f,
                (f32)i_z + 1.0f);
            f32 a0 = terrenum_altitudo(&r, (f32)ix - 1.0f, (f32)i_z);

            si (   b - a >= 5.0f && b1 - a1 >= 5.0f
                && a - a0 < 0.5f && a0 - a < 0.5f && a > r.aqua + 1.0f)
            {
                x         = (f32)ix;
                z         = (f32)i_z;
                infra     = a;
                inventum  = VERUM;
                frange;
            }
        }
    }
    CREDO_NECESSE (inventum);

    memset(pixela, 0x80, magnitudo(pixela));
    color.pixela    = pixela;
    color.latitudo  = IV;
    color.altitudo  = IV;
    rupes.color     = &color;
    rupes.normales  = NIHIL;
    rupes.physica   = NIHIL;
    rupes.tegula    = 2.0f;
    rupes.mixtio    = 0.0f;

    t = terrenum_tesserae_creare(&r, I, I, piscina);
    CREDO_NECESSE (t != NIHIL);
    /* NIHIL tolerantur */
    terrenum_tesserae_rupem_ponere(NIHIL, &rupes);
    terrenum_tesserae_rupem_ponere(t, &rupes);
    (vacuum)terrenum_tesserae_curare(t, x, z, IX);
    solum = terrenum_tesserae_solum(t);
    CREDO_NECESSE (solum != NIHIL);

    CREDO_GRADUS("cellae parietis scandibiles, planities non");
    CREDO_NECESSE (solum->scandibilia != NIHIL);
    per (k = ZEPHYRUM; k < solum->latitudo * solum->altitudo; k++)
    {
        si (solum->scandibilia[k])
        {
            scandibiles++;
        }
    }
    CREDO_VERUM (scandibiles > XVI);
    CREDO_VERUM (scandibiles < solum->latitudo * solum->altitudo / II);
    /* cellae in facie inter costas inventas scandibiles; cellae
     * unitatem ante parietem non */
    per (k = ZEPHYRUM; k < IV; k++)
    {
        i32 cx = (i32)((x + 0.125f + 0.25f * (f32)k - solum->origo_x)
            * 4.0f);
        i32 c_z = (i32)((z + 0.5f - solum->origo_z) * 4.0f);
        i32 ante = (i32)((x - 0.875f + 0.25f * (f32)k - solum->origo_x)
            * 4.0f);

        si (!solum->scandibilia[c_z * solum->latitudo + cx])
        {
            humiles++;
        }
        si (solum->scandibilia[c_z * solum->latitudo + ante])
        {
            humiles++;
        }
    }
    CREDO_AEQUALIS_I32 (humiles, ZEPHYRUM);

    CREDO_GRADUS("corpus ad pedem parietis murum scandibilem attingit");
    memset(&murus, ZEPHYRUM, magnitudo(murus));
    CREDO_VERUM (mundus_solum_murus(solum, x - 0.2f, z + 0.5f, 0.4f,
        infra, 1.0f, 0.0f, &murus));
    /* normalis a muro ad corpus: contra x */
    CREDO_VERUM (murus.normalis_x < -0.7f);
    CREDO_VERUM (murus.summum > infra + MUNDUS_ASCENSUS_MAXIMUS);
    /* a pariete aversum: murus non valet */
    CREDO_FALSUM (mundus_solum_murus(solum, x - 0.2f, z + 0.5f, 0.4f,
        infra, -1.0f, 0.0f, &murus));
    /* procul a pariete: nullus */
    CREDO_FALSUM (mundus_solum_murus(solum, x - 0.2f, z + 0.5f, 0.4f,
        infra + 40.0f, 1.0f, 0.0f, &murus));

    CREDO_GRADUS("corpus rupem terrae scandit et in summo stat");
    {
              Mundus mundus;
        MundusCorpus corpus;
                 f32 ab_x    = 0.0f;
                 f32 ab_z    = 0.0f;
                 f32 pes     = 0.0f;
                 f32 summum  = 0.0f;
                 b32 locus   = FALSUM;
                 s32 px;
                 s32 p_z;

        memset(&mundus, ZEPHYRUM, magnitudo(mundus));
        memset(&corpus, ZEPHYRUM, magnitudo(corpus));
        mundus.solum            = solum;
        mundus.corpora          = &corpus;
        mundus.corporum         = I;
        corpus.radius           = MUNDUS_CORPORIS_RADIUS;
        corpus.scandere_potest  = VERUM;
        /* locus in fenestra ubi corpus stat et paries saltem IV
         * unitatum ad x crescentem ante eum est */
        per (p_z = VIII; p_z < CLXXX && !locus; p_z++)
        {
            per (px = VIII; px < CLXXX; px++)
            {
                f32 qx   = solum->origo_x + (f32)px * 0.5f;
                f32 q_z  = solum->origo_z + (f32)p_z * 0.5f;

                si (   mundus_solum_stare(solum, qx, q_z,
                           MUNDUS_CORPORIS_RADIUS)
                    && mundus_solum_altitudo(solum, qx, q_z, &pes)
                    && mundus_solum_murus(solum, qx, q_z,
                           MUNDUS_CORPORIS_RADIUS, pes, 1.0f, 0.0f,
                           &murus)
                    && murus.normalis_x < -0.9f
                    && murus.summum > pes + 4.0f)
                {
                    ab_x    = qx;
                    ab_z    = q_z;
                    summum  = murus.summum;
                    locus   = VERUM;
                    frange;
                }
            }
        }
        CREDO_NECESSE (locus);
        CREDO_NECESSE (mundus_corpus_ponere(&mundus, &corpus, ab_x,
            ab_z));
        pes                    = corpus.y;
        corpus.intendit        = VERUM;
        corpus.intentum_x      = 1.0f;
        corpus.intentum_z      = 0.0f;
        corpus.saltum_dimisit  = FALSUM;
        /* ad parietem it et salit donec prehendit */
        per (k = ZEPHYRUM; k < CCC && !corpus.scandit; k++)
        {
            si (!corpus.in_aere)
            {
                corpus.salire_vult = VERUM;
            }
            mundus_gradi(&mundus, 1.0f / 60.0f);
        }
        CREDO_VERUM (corpus.scandit);
        per (k = ZEPHYRUM; k < MD && (corpus.scandit || corpus.in_aere);
            k++)
        {
            mundus_gradi(&mundus, 1.0f / 60.0f);
        }
        printf("    scansio: ab x %.2f y %.2f ad x %.2f y %.2f"
            " (summum %.2f)\n", (f64)ab_x, (f64)pes, (f64)corpus.x,
            (f64)corpus.y, (f64)summum);
        CREDO_FALSUM (corpus.scandit);
        CREDO_FALSUM (corpus.in_aere);
        /* in summo quod murus promisit stat, ultra parietem */
        CREDO_VERUM (corpus.y > pes + 4.0f);
        CREDO_F32_PROXIMUS (corpus.y, summum, 1.0f);
        CREDO_VERUM (corpus.x > ab_x + 1.0f);
    }

    CREDO_GRADUS("materia rupis: tesserae praeruptae tegulam ferunt");
    n = terrenum_tesserae_locatas(t, locatae,
        TERRENUM_TESSERAE_MAXIMAE);
    CREDO_VERUM (n >= IX);
    per (k = ZEPHYRUM; k < n; k++)
    {
        si (locatae[k].statua->texturarum == II)
        {
            cum_tegula++;
        }
    }
    CREDO_VERUM (cum_tegula >= I);
    terrenum_tesserae_destruere(t);

    /* sine materia: nulla tessera texturam alteram habet */
    t = terrenum_tesserae_creare(&r, I, I, piscina);
    CREDO_NECESSE (t != NIHIL);
    (vacuum)terrenum_tesserae_curare(t, x, z, IX);
    n = terrenum_tesserae_locatas(t, locatae,
        TERRENUM_TESSERAE_MAXIMAE);
    cum_tegula = ZEPHYRUM;
    per (k = ZEPHYRUM; k < n; k++)
    {
        si (locatae[k].statua->texturarum != I)
        {
            cum_tegula++;
        }
    }
    CREDO_AEQUALIS_I32 (cum_tegula, ZEPHYRUM);
    /* materia posita deinde sublata: iterum nulla */
    terrenum_tesserae_destruere(t);
    t = terrenum_tesserae_creare(&r, I, I, piscina);
    CREDO_NECESSE (t != NIHIL);
    terrenum_tesserae_rupem_ponere(t, &rupes);
    terrenum_tesserae_rupem_ponere(t, NIHIL);
    (vacuum)terrenum_tesserae_curare(t, x, z, IX);
    n = terrenum_tesserae_locatas(t, locatae,
        TERRENUM_TESSERAE_MAXIMAE);
    per (k = ZEPHYRUM; k < n; k++)
    {
        si (locatae[k].statua->texturarum != I)
        {
            cum_tegula++;
        }
    }
    CREDO_AEQUALIS_I32 (cum_tegula, ZEPHYRUM);
    terrenum_tesserae_destruere(t);
    piscina_destruere(piscina);
}

/* quod copia vestita post structionem plenam monstrat */
nomen structura {
    i32 vestitae;
    i32 verticum;    /* summa verticum molium */
    i32 indicum;     /* summa indicum molium */
    i32 nota_molium; /* nota statuarum totarum, ordine tesserarum */
    i32 nota_soli;   /* nota tabulae gressus */
    i32 vocatus;     /* quot vocatus donec omnia parata */
    i32 pendentes_maximae;
    b32 parata;
} Vestigium;

interior i32
_notam_addere (
                i32  nota,
    constans vacuum* data,
     memoriae_index  octeti)
{
       constans i8* p = (constans i8*)data;
    memoriae_index  k;

    per (k = ZEPHYRUM; k < octeti; k++)
    {
        nota = (nota ^ p[k]) * 16777619u;
    }
    redde nota;
}

/* statua tota quam pictor videt: series omnes, materiae, imagines,
 * positura, sphaerae (indices memoriae non: ubi iaceat nihil refert) */
interior i32
_notam_statuae (
                       i32  nota,
     constans StatuaLocata* l)
{
        constans Statua* s = l->statua;
         memoriae_index  n = (memoriae_index)s->verticum
             * magnitudo(f32);
                    i32 k;

    nota = _notam_addere(nota, s->positiones, n * III);
    nota = _notam_addere(nota, s->normales, n * III);
    nota = _notam_addere(nota, s->coordinatae, n * II);
    nota = _notam_addere(nota, s->indices,
        (memoriae_index)s->indicum * magnitudo(i32));
    nota = _notam_addere(nota, s->partes,
        (memoriae_index)s->partium * magnitudo(StatuaPars));
    nota = _notam_addere(nota, s->materiae,
        (memoriae_index)s->materiarum * magnitudo(StatuaMateria));
    per (k = ZEPHYRUM; k < s->texturarum; k++)
    {
        constans Imago* i = &s->texturae[k];

        nota = _notam_addere(nota, &i->latitudo, magnitudo(i32));
        nota = _notam_addere(nota, &i->altitudo, magnitudo(i32));
        nota = _notam_addere(nota, i->pixela,
            (memoriae_index)i->latitudo * i->altitudo * IV);
    }
    nota = _notam_addere(nota, l->matrices,
        (memoriae_index)s->nodorum * magnitudo(StereometriaMatrix));
    nota = _notam_addere(nota, l->sphaerae,
        (memoriae_index)s->partium * magnitudo(StatuaSphaera));
    nota = _notam_addere(nota, &s->centrum,
        magnitudo(StereometriaVector));
    redde _notam_addere(nota, &s->radius, magnitudo(f32));
}

/* mundus vestigii: ex qua petra */
#define PETRA_GRANITUM  ZEPHYRUM
#define PETRA_SCHISTUS  I
#define PETRA_TOFUS     II
#define PETRAE_MUNDI    III

/* superficies petrarum: imagines parvae sed diversae, ut materia
 * falsa notam mutet */
interior vacuum
_petram_vestire (
           TerrenumTesserae* t,
                        i32  petra,
    constans TerrenumPetrae* petrae,
     constans TerrenumTofus* tofus)
{
           hic_manens i8 pixela[XV][IV];
        hic_manens Imago imagines[XV];
    TerrenumRupesMateria materiae[V];
                     i32 k;

    per (k = ZEPHYRUM; k < XV; k++)
    {
        pixela[k][ZEPHYRUM]   = (i8)(X * k + V);
        pixela[k][I]          = CXXVII;
        pixela[k][II]         = CCLV;
        pixela[k][III]        = CCLV;
        imagines[k].pixela    = pixela[k];
        imagines[k].latitudo  = I;
        imagines[k].altitudo  = I;
    }
    per (k = ZEPHYRUM; k < V; k++)
    {
        materiae[k].color     = &imagines[k * III];
        materiae[k].normales  = &imagines[k * III + I];
        materiae[k].physica   = &imagines[k * III + II];
        materiae[k].tegula    = 2.0f + (f32)k;
        materiae[k].mixtio    = 5.0f;
    }
    terrenum_tesserae_rupem_ponere(t, &materiae[ZEPHYRUM]);
    si (petra == PETRA_SCHISTUS)
    {
        terrenum_tesserae_petras_ponere(t, petrae, &materiae[I],
            &materiae[II]);
    }
    si (petra == PETRA_TOFUS)
    {
        terrenum_tesserae_tofum_ponere(t, tofus, &materiae[III],
            &materiae[IV], &materiae[III]);
    }
}

/* copiam vestitam circa locum rupis struere donec fenestra gressus
 * adest et nullum opus pendet. @modus: 0 sine ordine; aliter ordo
 * cum (modus - 1) operariis. @dormire: inter vocatus paulum dormire
 * (operarii veri laborant). @petra: PETRA_* */
interior vacuum
_vestigium (
      Piscina* piscina,
          i32  petra,
          s32  modus,
          i32  limes,
    Vestigium* v)
{
             TerrenumRegio r = ambulator_regio(VII,
                 TERRENUM_PLAGA_PINETUM);
            TerrenumPetrae  petrae  = terrenum_petrae_ordinariae(VII);
             TerrenumTofus  tofus   = terrenum_tofus_ordinarius(VII);
          TerrenumTesserae* t;
    TerrenumTesseraeNumeri  numeri;
              StatuaLocata  locatae[TERRENUM_TESSERAE_MAXIMAE];
                  Opifices* o       = NIHIL;
                StamenSera* sera    = stamen_sera_creare();
              StamenSignum* signum  = stamen_signum_creare();
      constans MundusSolum* solum;
                       i32  k;
                       i32  n;

    memset(v, ZEPHYRUM, magnitudo(*v));
    petrae.schistus  = 1.0f;
    tofus.pars       = 1.0f;
    si (petra == PETRA_SCHISTUS)
    {
        terrenum_petrae_regioni_dare(&petrae, &r);
    }
    si (petra == PETRA_TOFUS)
    {
        terrenum_tofi_regioni_dare(&tofus, &r);
    }
    t = terrenum_tesserae_creare(&r, I, I, piscina);
    si (!t || !sera || !signum)
    {
        redde;
    }
    _petram_vestire(t, petra, &petrae, &tofus);
    si (modus > ZEPHYRUM)
    {
        o = opifices_creare(modus - I, piscina);
        si (!o)
        {
            redde;
        }
        terrenum_tesserae_opifices_ponere(t, o);
        terrenum_tesserae_molium_limitem_ponere(t, limes);
    }
    terrenum_tesserae_vestitum_ponere(t, VERUM);
    (vacuum)terrenum_tesserae_curare(t, -35.0f, -70.0f, IX);
    per (k = ZEPHYRUM; k < 4000; k++)
    {
        terrenum_tesserae_numeri(t, &numeri);
        si (numeri.pendentes > v->pendentes_maximae)
        {
            v->pendentes_maximae = numeri.pendentes;
        }
        si (   terrenum_tesserae_solum(t)
            && numeri.pendentes == ZEPHYRUM
            && k                >= XII)
        {
            v->parata = VERUM;
            frange;
        }
        si (modus > I)
        {
            stamen_sera_claudere(sera);
            (vacuum)stamen_signum_exspectare(signum, sera, II);
            stamen_sera_aperire(sera);
        }
        (vacuum)terrenum_tesserae_curare(t, -35.0f, -70.0f, I);
    }
    v->vocatus   = k;
    terrenum_tesserae_numeri(t, &numeri);
    v->vestitae  = numeri.vestitae;
    n = terrenum_tesserae_moles_locatas(t, locatae,
        TERRENUM_TESSERAE_MAXIMAE);
    /* ordo locatarum ordo sedium est, et sedes ordine structionis
     * soli implentur (idem in omni modo) */
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans Statua* s = locatae[k].statua;

        v->verticum     += s->verticum;
        v->indicum      += s->indicum;
        v->nota_molium  = _notam_statuae(v->nota_molium, &locatae[k]);
    }
    solum = terrenum_tesserae_solum(t);
    si (solum)
    {
        memoriae_index cellae = (memoriae_index)solum->latitudo
            * solum->altitudo;

        v->nota_soli = _notam_addere(v->nota_soli, solum->genera,
            cellae);
        v->nota_soli = _notam_addere(v->nota_soli, solum->scandibilia,
            cellae);
        v->nota_soli = _notam_addere(v->nota_soli, solum->altitudines,
            cellae * magnitudo(f32));
    }
    /* copia ANTE ordinem destruitur (opera pendentia abicit) */
    terrenum_tesserae_destruere(t);
    opifices_destruere(o);
    stamen_signum_destruere(signum);
    stamen_sera_destruere(sera);
}

/* moles PER ORDINEM OPERUM: exitus idem ac in vocatu ipso */
interior vacuum
_sectio_opifices (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("tesserae opifices",
        (memoriae_index)IV * MXXIV * MXXIV);
             TerrenumRegio r = ambulator_regio(VII,
                 TERRENUM_PLAGA_PINETUM);
          TerrenumTesserae* t;
    TerrenumTesseraeNumeri  numeri;
                  Opifices* o;
            OpificesNumeri  operum;
                 Vestigium  sine;
                 Vestigium  in_vocatu;
                 Vestigium  unus;
                 Vestigium  tres;
                 Vestigium  petrae_sine;
                       i32  k;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);

    CREDO_GRADUS("sine ordine: vestigium");
    _vestigium(piscina, PETRA_GRANITUM, ZEPHYRUM, ZEPHYRUM, &sine);
    CREDO_VERUM (sine.parata);
    CREDO_VERUM (sine.vestitae >= III);
    CREDO_VERUM (sine.verticum > C);
    CREDO_AEQUALIS_I32 (sine.pendentes_maximae, ZEPHYRUM);

    CREDO_GRADUS("ordo sine filis: idem ad octetum");
    _vestigium(piscina, PETRA_GRANITUM, I, ZEPHYRUM, &in_vocatu);
    CREDO_VERUM (in_vocatu.parata);
    CREDO_AEQUALIS_I32 (in_vocatu.vestitae, sine.vestitae);
    CREDO_AEQUALIS_I32 (in_vocatu.verticum, sine.verticum);
    CREDO_AEQUALIS_I32 (in_vocatu.indicum, sine.indicum);
    CREDO_AEQUALIS_I32 (in_vocatu.nota_molium, sine.nota_molium);
    CREDO_AEQUALIS_I32 (in_vocatu.nota_soli, sine.nota_soli);

    CREDO_GRADUS("operarius unus: idem ad octetum");
    _vestigium(piscina, PETRA_GRANITUM, II, ZEPHYRUM, &unus);
    CREDO_VERUM (unus.parata);
    CREDO_AEQUALIS_I32 (unus.vestitae, sine.vestitae);
    CREDO_AEQUALIS_I32 (unus.verticum, sine.verticum);
    CREDO_AEQUALIS_I32 (unus.indicum, sine.indicum);
    CREDO_AEQUALIS_I32 (unus.nota_molium, sine.nota_molium);
    CREDO_AEQUALIS_I32 (unus.nota_soli, sine.nota_soli);
    CREDO_AEQUALIS_I32 (unus.pendentes_maximae, I);

    CREDO_GRADUS("tres operarii: idem ad octetum, tria simul");
    _vestigium(piscina, PETRA_GRANITUM, IV, ZEPHYRUM, &tres);
    CREDO_VERUM (tres.parata);
    CREDO_AEQUALIS_I32 (tres.vestitae, sine.vestitae);
    CREDO_AEQUALIS_I32 (tres.verticum, sine.verticum);
    CREDO_AEQUALIS_I32 (tres.indicum, sine.indicum);
    CREDO_AEQUALIS_I32 (tres.nota_molium, sine.nota_molium);
    CREDO_AEQUALIS_I32 (tres.nota_soli, sine.nota_soli);
    CREDO_AEQUALIS_I32 (tres.pendentes_maximae, III);

    CREDO_GRADUS("limes: tres operarii, moles una simul, idem");
    _vestigium(piscina, PETRA_GRANITUM, IV, I, &tres);
    CREDO_VERUM (tres.parata);
    CREDO_AEQUALIS_I32 (tres.pendentes_maximae, I);
    CREDO_AEQUALIS_I32 (tres.vestitae, sine.vestitae);
    CREDO_AEQUALIS_I32 (tres.nota_molium, sine.nota_molium);
    CREDO_AEQUALIS_I32 (tres.nota_soli, sine.nota_soli);
    terrenum_tesserae_molium_limitem_ponere(NIHIL, I);

    CREDO_GRADUS("schistus et tofus: idem ad octetum in filis");
    per (k = PETRA_SCHISTUS; k < PETRAE_MUNDI; k++)
    {
        _vestigium(piscina, k, ZEPHYRUM, ZEPHYRUM, &petrae_sine);
        CREDO_VERUM (petrae_sine.parata);
        CREDO_VERUM (petrae_sine.vestitae >= I);
        CREDO_VERUM (petrae_sine.nota_molium != sine.nota_molium);
        _vestigium(piscina, k, II, ZEPHYRUM, &unus);
        CREDO_AEQUALIS_I32 (unus.nota_molium, petrae_sine.nota_molium);
        CREDO_AEQUALIS_I32 (unus.nota_soli, petrae_sine.nota_soli);
        _vestigium(piscina, k, IV, ZEPHYRUM, &tres);
        CREDO_AEQUALIS_I32 (tres.vestitae, petrae_sine.vestitae);
        CREDO_AEQUALIS_I32 (tres.nota_molium, petrae_sine.nota_molium);
        CREDO_AEQUALIS_I32 (tres.nota_soli, petrae_sine.nota_soli);
    }

    CREDO_GRADUS("fenestra gressus opera pendentia exspectat");
    o = opifices_creare(I, piscina);
    CREDO_NECESSE (o != NIHIL);
    t = terrenum_tesserae_creare(&r, I, I, piscina);
    CREDO_NECESSE (t != NIHIL);
    terrenum_tesserae_opifices_ponere(NIHIL, o);
    terrenum_tesserae_opifices_ponere(t, o);
    terrenum_tesserae_vestitum_ponere(t, VERUM);
    (vacuum)terrenum_tesserae_curare(t, -35.0f, -70.0f, IX);
    terrenum_tesserae_numeri(t, &numeri);
    CREDO_AEQUALIS_I32 (numeri.pendentes, I);
    CREDO_VERUM (terrenum_tesserae_solum(t) == NIHIL);

    CREDO_GRADUS("tessera dimissa opus suum abicit");
    /* procul: omnes tesserae dimittuntur, opus pendens abicitur */
    (vacuum)terrenum_tesserae_curare(t, 5000.0f, 5000.0f, ZEPHYRUM);
    terrenum_tesserae_numeri(t, &numeri);
    CREDO_AEQUALIS_I32 (numeri.vivae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (numeri.pendentes, ZEPHYRUM);
    opifices_numeri(o, &operum);
    CREDO_VERUM (operum.abiecta >= I);

    CREDO_GRADUS("ordo sublatus: opera abiecta, moles in vocatu ipso");
    (vacuum)terrenum_tesserae_curare(t, -35.0f, -70.0f, IX);
    terrenum_tesserae_numeri(t, &numeri);
    CREDO_AEQUALIS_I32 (numeri.pendentes, I);
    terrenum_tesserae_opifices_ponere(t, NIHIL);
    terrenum_tesserae_numeri(t, &numeri);
    CREDO_AEQUALIS_I32 (numeri.pendentes, ZEPHYRUM);
    per (k = ZEPHYRUM; k < XII; k++)
    {
        (vacuum)terrenum_tesserae_curare(t, -35.0f, -70.0f, I);
    }
    terrenum_tesserae_numeri(t, &numeri);
    CREDO_AEQUALIS_I32 (numeri.pendentes, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (numeri.vestitae, sine.vestitae);
    CREDO_VERUM (terrenum_tesserae_solum(t) != NIHIL);

    CREDO_GRADUS("fenestra unius tesserae opus pendens exspectat");
    {
        /* fenestra gressus tessera UNA: opus eius primum mittitur
         * (operarius unus: unum simul). Dum pendet, tessera temptata
         * est sed fenestra scribi non debet */
        TerrenumTesserae* una = terrenum_tesserae_creare(&r, I,
            ZEPHYRUM, piscina);

        CREDO_NECESSE (una != NIHIL);
        terrenum_tesserae_opifices_ponere(una, o);
        terrenum_tesserae_vestitum_ponere(una, VERUM);
        (vacuum)terrenum_tesserae_curare(una, -35.0f, -70.0f, IX);
        terrenum_tesserae_numeri(una, &numeri);
        si (numeri.pendentes == I)
        {
            CREDO_VERUM (terrenum_tesserae_solum(una) == NIHIL);
            CREDO_AEQUALIS_I32 (numeri.fenestrae, ZEPHYRUM);
        }
        terrenum_tesserae_destruere(una);
    }

    CREDO_GRADUS("copia cum operibus pendentibus destruitur");
    terrenum_tesserae_opifices_ponere(t, o);
    (vacuum)terrenum_tesserae_curare(t, 5000.0f, 5000.0f, IX);
    terrenum_tesserae_numeri(t, &numeri);
    CREDO_AEQUALIS_I32 (numeri.pendentes, I);
    terrenum_tesserae_destruere(t);
    opifices_destruere(o);

    piscina_destruere(piscina);
}

/* rupes VESTITAE: moles una per vocatum postquam solum structum est */
interior vacuum
_sectio_vestitae (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("tesserae vestitae",
        (memoriae_index)IV * MXXIV * MXXIV);
             TerrenumRegio r = ambulator_regio(VII,
                 TERRENUM_PLAGA_PINETUM);
          TerrenumTesserae* t;
    TerrenumTesseraeNumeri  numeri;
      TerrenumRupesMateria  rupes;
                     Imago  color;
                        i8  pixela[IV * IV * IV];
              StatuaLocata  locatae[TERRENUM_TESSERAE_MAXIMAE];
                   Auditor  auditor;
          TerrenumTesserae* nuda;
      constans MundusSolum* solum;
      constans MundusSolum* solum_nudum;
                       i32  k;
                       i32  n;
                       i32  ante;
                       i32  altiores  = ZEPHYRUM;
                       i32  mali      = ZEPHYRUM;
                       i32  alti      = ZEPHYRUM;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    memset(&auditor, ZEPHYRUM, magnitudo(auditor));
    memset(pixela, 0x80, magnitudo(pixela));
    color.pixela    = pixela;
    color.latitudo  = IV;
    color.altitudo  = IV;
    rupes.color     = &color;
    rupes.normales  = NIHIL;
    rupes.physica   = NIHIL;
    rupes.tegula    = 2.0f;
    rupes.mixtio    = 0.0f;

    CREDO_GRADUS("sine signo nulla moles");
    t = terrenum_tesserae_creare(&r, I, I, piscina);
    CREDO_NECESSE (t != NIHIL);
    terrenum_tesserae_vestitum_ponere(NIHIL, VERUM);
    (vacuum)terrenum_tesserae_curare(t, -35.0f, -70.0f, IX);
    per (k = ZEPHYRUM; k < XII; k++)
    {
        (vacuum)terrenum_tesserae_curare(t, -35.0f, -70.0f, I);
    }
    terrenum_tesserae_numeri(t, &numeri);
    CREDO_AEQUALIS_I32 (numeri.vestitae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_moles_locatas(t, locatae,
        TERRENUM_TESSERAE_MAXIMAE), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_moles_locatas(NIHIL, locatae,
        TERRENUM_TESSERAE_MAXIMAE), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_moles_locatas(t, NIHIL,
        TERRENUM_TESSERAE_MAXIMAE), ZEPHYRUM);
    terrenum_tesserae_destruere(t);

    CREDO_GRADUS("cum signo: una per vocatum, solum prius");
    t = terrenum_tesserae_creare(&r, I, I, piscina);
    CREDO_NECESSE (t != NIHIL);
    terrenum_tesserae_dimissionem_ponere(t, _dimissio, &auditor);
    terrenum_tesserae_rupem_ponere(t, &rupes);
    terrenum_tesserae_vestitum_ponere(t, VERUM);
    /* vocatus primus: solum, et moles UNA (tesserae fenestrae) */
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare(t, -35.0f, -70.0f,
        IX), IX);
    terrenum_tesserae_numeri(t, &numeri);
    CREDO_VERUM (numeri.vestitae <= I);
    /* fenestra gressus moles exspectat */
    CREDO_VERUM (terrenum_tesserae_solum(t) == NIHIL);
    CREDO_AEQUALIS_I32 (numeri.fenestrae, ZEPHYRUM);
    ante = ZEPHYRUM;
    per (k = ZEPHYRUM; k < XII; k++)
    {
        CREDO_AEQUALIS_I32 (terrenum_tesserae_curare(t, -35.0f, -70.0f,
            I), ZEPHYRUM);
        terrenum_tesserae_numeri(t, &numeri);
        CREDO_VERUM (numeri.vestitae <= ante + I);
        ante = numeri.vestitae;
    }
    /* rupes alta ibi est: pleraeque tesserae molem habent, et post
     * novem vocatus omnes temptatae sunt */
    CREDO_VERUM (numeri.vestitae >= III);
    CREDO_VERUM (numeri.vestitae <= IX);
    n = terrenum_tesserae_moles_locatas(t, locatae,
        TERRENUM_TESSERAE_MAXIMAE);
    CREDO_AEQUALIS_I32 (n, numeri.vestitae);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_moles_locatas(t, locatae, I),
        I);
    per (k = ZEPHYRUM; k < n; k++)
    {
        CREDO_VERUM (locatae[k].statua != NIHIL);
        CREDO_VERUM (locatae[k].matrices != NIHIL);
        CREDO_VERUM (locatae[k].sphaerae != NIHIL);
        CREDO_VERUM (locatae[k].statua->partium >= I);
        /* materia rupis data: tegula proiecta */
        CREDO_AEQUALIS_I32 (locatae[k].statua->texturarum, I);
        /* imago COMMUNIS, non transcripta: una textura in machina */
        CREDO_VERUM (locatae[k].statua->texturae[ZEPHYRUM].pixela
            == color.pixela);
        CREDO_VERUM (locatae[k].statua->materiae[ZEPHYRUM].proiecta
            > 0.0f);
    }
    /* tesserae soli non mutatae */
    CREDO_AEQUALIS_I32 (terrenum_tesserae_locatas(t, locatae,
        TERRENUM_TESSERAE_MAXIMAE), IX);

    CREDO_GRADUS("moles in tabula gressus: summa ambulantur");
    CREDO_AEQUALIS_I32 (numeri.fenestrae, I);
    solum = terrenum_tesserae_solum(t);
    CREDO_NECESSE (solum != NIHIL);
    nuda = terrenum_tesserae_creare(&r, I, I, piscina);
    CREDO_NECESSE (nuda != NIHIL);
    (vacuum)terrenum_tesserae_curare(nuda, -35.0f, -70.0f, IX);
    solum_nudum = terrenum_tesserae_solum(nuda);
    CREDO_NECESSE (solum_nudum != NIHIL);
    CREDO_AEQUALIS_I32 (solum->latitudo, solum_nudum->latitudo);
    CREDO_F32_PROXIMUS (solum->origo_x, solum_nudum->origo_x, 0.001f);
    per (k = ZEPHYRUM; k < solum->latitudo * solum->altitudo; k++)
    {
        f32 d = solum->altitudines[k] - solum_nudum->altitudines[k];

        si (d == 0.0f)
        {
            /* cella non mutata: omnia eadem */
            si (   solum->genera[k]      != solum_nudum->genera[k]
                || solum->scandibilia[k] != solum_nudum->scandibilia[k])
            {
                mali++;
            }
            perge;
        }
        altiores++;
        si (d > 2.0f)
        {
            alti++;
        }
        /* cella mutata: altior, gressibilis, scandibilis, numquam
         * truncus arboris; non altior quam rupes alta tota
         * (ter novem) */
        si (   d < 0.05f || !solum->scandibilia[k]
            || solum->genera[k]       != (i8)MUNDUS_SOLUM_GRESSIBILE
            || solum_nudum->genera[k] == (i8)MUNDUS_SOLUM_SOLIDUM
            || d > 28.0f)
        {
            mali++;
        }
    }
    printf("    cellae a mole elevatae %u (plus II unitatibus %u)\n",
        (insignatus)altiores, (insignatus)alti);
    CREDO_VERUM (altiores > M);
    CREDO_VERUM (alti > C);
    CREDO_AEQUALIS_I32 (mali, ZEPHYRUM);
    terrenum_tesserae_destruere(nuda);

    CREDO_GRADUS("dimissio statuam molis quoque nuntiat");
    ante = numeri.vestitae;
    terrenum_tesserae_destruere(t);
    CREDO_AEQUALIS_I32 (auditor.auditae, IX + ante);
    CREDO_AEQUALIS_I32 (auditor.sine_statua, ZEPHYRUM);
    terrenum_tesserae_numeri(t, &numeri);
    CREDO_AEQUALIS_I32 (numeri.vestitae, ZEPHYRUM);

    CREDO_GRADUS("moles fenestrae ante solum longinquum");
    /* radius picturae II (XXV tesserae), una tessera soli per
     * vocatum: post XX vocatus solum nondum totum est, sed fenestra
     * gressus (IX tesserae cum molibus temptatis) iam scripta */
    t = terrenum_tesserae_creare(&r, II, I, piscina);
    CREDO_NECESSE (t != NIHIL);
    terrenum_tesserae_vestitum_ponere(t, VERUM);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        (vacuum)terrenum_tesserae_curare(t, -35.0f, -70.0f, I);
    }
    terrenum_tesserae_numeri(t, &numeri);
    CREDO_AEQUALIS_I32 (numeri.vivae, XX);
    CREDO_VERUM (terrenum_tesserae_solum(t) != NIHIL);
    terrenum_tesserae_destruere(t);

    CREDO_GRADUS("sine materia: color unus");
    t = terrenum_tesserae_creare(&r, I, I, piscina);
    CREDO_NECESSE (t != NIHIL);
    terrenum_tesserae_vestitum_ponere(t, VERUM);
    (vacuum)terrenum_tesserae_curare(t, -35.0f, -70.0f, IX);
    per (k = ZEPHYRUM; k < XII; k++)
    {
        (vacuum)terrenum_tesserae_curare(t, -35.0f, -70.0f, I);
    }
    n = terrenum_tesserae_moles_locatas(t, locatae,
        TERRENUM_TESSERAE_MAXIMAE);
    CREDO_VERUM (n >= III);
    per (k = ZEPHYRUM; k < n; k++)
    {
        CREDO_AEQUALIS_I32 (locatae[k].statua->texturarum, ZEPHYRUM);
    }
    terrenum_tesserae_destruere(t);
    piscina_destruere(piscina);
}

/* viae ostiorum: moles in eis nulla, sive ante tesseras sive post
 * structas dantur */
interior vacuum
_sectio_aperturae (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("tesserae aperturae",
        (memoriae_index)IV * MXXIV * MXXIV);
             TerrenumRegio r = ambulator_regio(VII,
                 TERRENUM_PLAGA_PINETUM);
          TerrenumTesserae* t[III];
          TerrenumApertura  via;
    TerrenumTesseraeNumeri  numeri;
      constans MundusSolum* solum;
      constans MundusSolum* nudum;
      constans MundusSolum* primum;
                       f32  maxima  = 0.0f;
                       i32  electa  = ZEPHYRUM;
                       i32  intra   = ZEPHYRUM;
                       i32  mali    = ZEPHYRUM;
                       i32  moles   = ZEPHYRUM;
                       i32  dimissae;
                       i32  j;
                       i32  k;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    memset(&via, ZEPHYRUM, magnitudo(via));
    /* 0 vestita, via postea; I via ante; II nuda */
    per (j = ZEPHYRUM; j < III; j++)
    {
        t[j] = terrenum_tesserae_creare(&r, I, I, piscina);
        CREDO_NECESSE (t[j] != NIHIL);
        terrenum_tesserae_vestitum_ponere(t[j], j < II);
    }
    CREDO_AEQUALIS_I32 (terrenum_tesserae_aperturas_mutare(NIHIL, &via,
        I), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_aperturas_mutare(t[ZEPHYRUM],
        NIHIL, I), ZEPHYRUM);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        (vacuum)terrenum_tesserae_curare(t[ZEPHYRUM], -35.0f, -70.0f,
            IX);
        (vacuum)terrenum_tesserae_curare(t[II], -35.0f, -70.0f, IX);
    }
    solum = terrenum_tesserae_solum(t[ZEPHYRUM]);
    nudum = terrenum_tesserae_solum(t[II]);
    CREDO_NECESSE (solum != NIHIL && nudum != NIHIL);

    /* via per cellam quam moles maxime tollit */
    per (k = ZEPHYRUM; k < solum->latitudo * solum->altitudo; k++)
    {
        f32 d = solum->altitudines[k] - nudum->altitudines[k];

        si (d > maxima)
        {
            maxima = d;
            electa = k;
        }
    }
    CREDO_VERUM (maxima > 2.0f);
    via.x = solum->origo_x + ((f32)(electa % solum->latitudo) + 0.5f)
        / (f32)MUNDUS_CELLAE_PER_UNITATEM;
    via.z = solum->origo_z + ((f32)(electa / solum->latitudo) + 0.5f)
        / (f32)MUNDUS_CELLAE_PER_UNITATEM;
    via.foras_x    = 1.0f;
    via.retro      = 3.0f;
    via.longitudo  = 3.0f;
    via.dimidium   = 2.0f;

    CREDO_GRADUS("via post tesseras data: tactae denuo struuntur");
    CREDO_AEQUALIS_I32 (terrenum_tesserae_aperturas_mutare(t[ZEPHYRUM],
        &via, I), I);
    terrenum_tesserae_numeri(t[ZEPHYRUM], &numeri);
    dimissae = numeri.dimissae;
    CREDO_VERUM (dimissae >= I);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_aperturas_mutare(t[I], &via,
        I), I);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        (vacuum)terrenum_tesserae_curare(t[ZEPHYRUM], -35.0f, -70.0f,
            IX);
        (vacuum)terrenum_tesserae_curare(t[I], -35.0f, -70.0f, IX);
    }
    solum   = terrenum_tesserae_solum(t[ZEPHYRUM]);
    primum  = terrenum_tesserae_solum(t[I]);
    CREDO_NECESSE (solum != NIHIL && primum != NIHIL);
    per (k = ZEPHYRUM; k < solum->latitudo * solum->altitudo; k++)
    {
        f32 x = solum->origo_x + ((f32)(k % solum->latitudo) + 0.5f)
            / (f32)MUNDUS_CELLAE_PER_UNITATEM;
        f32 z = solum->origo_z + ((f32)(k / solum->latitudo) + 0.5f)
            / (f32)MUNDUS_CELLAE_PER_UNITATEM;

        mali   += solum->altitudines[k] != primum->altitudines[k];
        moles  += solum->altitudines[k] > nudum->altitudines[k] + 0.5f;
        si (terrenum_aperturae_altitudo(&via, x, z) > 0.4f)
        {
            intra++;
            mali += solum->altitudines[k] != nudum->altitudines[k];
        }
    }
    CREDO_VERUM (intra > C);
    CREDO_AEQUALIS_I32 (mali, ZEPHYRUM);
    /* rupes circa viam vestita manet */
    CREDO_VERUM (moles > M);

    CREDO_GRADUS("eadem via iterum: nihil dimittitur");
    CREDO_AEQUALIS_I32 (terrenum_tesserae_aperturas_mutare(t[ZEPHYRUM],
        &via, I), I);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_aperturas_mutare(t[ZEPHYRUM],
        NIHIL, ZEPHYRUM), ZEPHYRUM);
    terrenum_tesserae_numeri(t[ZEPHYRUM], &numeri);
    CREDO_AEQUALIS_I32 (numeri.dimissae, dimissae);
    per (j = ZEPHYRUM; j < III; j++)
    {
        terrenum_tesserae_destruere(t[j]);
    }
    piscina_destruere(piscina);
}

/* forma saxi probationis: pyramis, basis latere 2 * radius in humo,
 * apex in medio altitudine data */
interior Statua*
_pyramis (
    Piscina* piscina,
        f32  radius,
        f32  altitudo)
{
        StatuaStructor* s = statua_structor_creare(piscina);
                   s32  materia;
    StereometriaVector  intus;
    StereometriaVector  apex;
    StereometriaVector  basis[IV];
                   i32  k;

    si (!s)
    {
        redde NIHIL;
    }
    materia = statua_structor_materia(s, 128.0f, 128.0f, 128.0f,
        FALSUM);
    intus            = stereometria_vector(0.0f, altitudo * 0.2f, 0.0f);
    apex             = stereometria_vector(0.0f, altitudo, 0.0f);
    basis[ZEPHYRUM]  = stereometria_vector(-radius, 0.0f, -radius);
    basis[I]         = stereometria_vector(radius, 0.0f, -radius);
    basis[II]        = stereometria_vector(radius, 0.0f, radius);
    basis[III]       = stereometria_vector(-radius, 0.0f, radius);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        statua_structor_triangulum(s, materia, basis[k],
            basis[(k + I) % IV], apex, intus, NIHIL);
    }
    statua_structor_triangulum(s, materia, basis[ZEPHYRUM], basis[I],
        basis[II], intus, NIHIL);
    statua_structor_triangulum(s, materia, basis[ZEPHYRUM], basis[II],
        basis[III], intus, NIHIL);
    redde statua_structor_finire(s);
}

/* saxa terreni cuius pes in tesseris vivis stat */
interior i32
_saxa_numerare (
    constans TerrenumTesserae* t,
       constans TerrenumRegio* r,
                          f32  x,
                          f32  z)
{
    s32 cella_x0 = (s32)floor((f64)((x - 2.0f * LATUS)
        / TERRENUM_CELLA));
    s32 cella_z0 = (s32)floor((f64)((z - 2.0f * LATUS)
        / TERRENUM_CELLA));
    s32 cellae   = (s32)(4.0f * LATUS / TERRENUM_CELLA) + II;
    i32 numerus  = ZEPHYRUM;
    s32 i;
    s32 j;

    per (j = cella_z0; j < cella_z0 + cellae; j++)
    {
        per (i = cella_x0; i < cella_x0 + cellae; i++)
        {
            TerrenumRes res;

            si (   terrenum_res_cellae(r, i, j, &res)
                && res.genus == TERRENUM_RES_SAXUM
                && terrenum_tesserae_vivit(t,
                       terrenum_tesserae_index(res.x),
                       terrenum_tesserae_index(res.z)))
            {
                numerus++;
            }
        }
    }
    redde numerus;
}

/* summa triangulorum statuarum soli */
interior i32
_indices_soli (
    constans TerrenumTesserae* t)
{
    StatuaLocata locatae[TERRENUM_TESSERAE_MAXIMAE];
             i32 n = terrenum_tesserae_locatas(t, locatae,
                 TERRENUM_TESSERAE_MAXIMAE);
             i32 summa = ZEPHYRUM;
             i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        summa += locatae[k].statua->indicum;
    }
    redde summa;
}

#define SAXA_PROBATIONIS  DXII
#define SAXA_X            (-45.0f)
#define SAXA_Z            (-95.0f)

/* formae saxorum pro saxis terreni: locatae, statua soli sine saxis,
 * tabula gressus superficiem saxi fert */
interior vacuum
_sectio_saxa (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("tesserae saxa",
        (memoriae_index)IV * MXXIV * MXXIV);
           TerrenumRegio r = ambulator_regio(VII,
               TERRENUM_PLAGA_PINETUM);
        TerrenumTesserae* t;
        TerrenumTesserae* nuda;
         constans Statua* formae[XX];
            StatuaLocata* locatae;
            StatuaLocata* iterum;
    constans MundusSolum* solum;
    constans MundusSolum* solum_nudum;
                     i32  k;
                     i32  n;
                     i32  expectata;
                     i32  mali    = ZEPHYRUM;
                     i32  alti    = ZEPHYRUM;
                     i32  solida  = ZEPHYRUM;
                     i32  primae  = ZEPHYRUM;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    locatae = (StatuaLocata*)piscina_allocare(piscina,
        (memoriae_index)SAXA_PROBATIONIS * magnitudo(StatuaLocata));
    iterum = (StatuaLocata*)piscina_allocare(piscina,
        (memoriae_index)SAXA_PROBATIONIS * magnitudo(StatuaLocata));
    CREDO_NECESSE (locatae != NIHIL && iterum != NIHIL);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        formae[k] = _pyramis(piscina, 1.0f + 0.1f * (f32)(k % II),
            1.5f);
        CREDO_NECESSE (formae[k] != NIHIL);
    }

    CREDO_GRADUS("argumenta prava; sine formis nulla saxa locata");
    nuda = terrenum_tesserae_creare(&r, I, I, piscina);
    CREDO_NECESSE (nuda != NIHIL);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_saxa_ponere(NIHIL, formae,
        II), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_saxa_ponere(nuda, NIHIL, II),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_saxa_locatas(NIHIL, locatae,
        SAXA_PROBATIONIS), ZEPHYRUM);
    (vacuum)terrenum_tesserae_curare(nuda, SAXA_X, SAXA_Z, IX);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_saxa_locatas(nuda, locatae,
        SAXA_PROBATIONIS), ZEPHYRUM);
    expectata = _saxa_numerare(nuda, &r, SAXA_X, SAXA_Z);
    CREDO_MAIOR_I32 (expectata, X);

    CREDO_GRADUS("formae: NIHIL omittitur, non plus maximo");
    t = terrenum_tesserae_creare(&r, I, I, piscina);
    CREDO_NECESSE (t != NIHIL);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_saxa_ponere(t, formae, XX),
        TERRENUM_TESSERAE_SAXA_MAXIMA);
    formae[I] = NIHIL;
    CREDO_AEQUALIS_I32 (terrenum_tesserae_saxa_ponere(t, formae, III),
        II);
    formae[I] = formae[III];

    CREDO_GRADUS("quodque saxum terreni semel locatur, loco suo");
    (vacuum)terrenum_tesserae_curare(t, SAXA_X, SAXA_Z, IX);
    n = terrenum_tesserae_saxa_locatas(t, locatae, SAXA_PROBATIONIS);
    CREDO_AEQUALIS_I32 (n, expectata);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_saxa_locatas(t, iterum, III),
        III);
    solum        = terrenum_tesserae_solum(t);
    solum_nudum  = terrenum_tesserae_solum(nuda);
    CREDO_NECESSE (solum != NIHIL && solum_nudum != NIHIL);
    CREDO_NECESSE (solum->scandibilia != NIHIL);
    per (k = ZEPHYRUM; k < n; k++)
    {
        StereometriaVector p = stereometria_punctum_transformare(
            locatae[k].locatio, stereometria_vector(0.0f, 0.0f, 0.0f),
            NIHIL);
               TerrenumRes res;
                       f32 humus = terrenum_altitudo(&r, p.x, p.z);
                       s32 i = (s32)floor((f64)((p.x - solum->origo_x)
                           * (f32)MUNDUS_CELLAE_PER_UNITATEM));
                       s32 j = (s32)floor((f64)((p.z - solum->origo_z)
                           * (f32)MUNDUS_CELLAE_PER_UNITATEM));
            memoriae_index q;

        si (   !terrenum_res_cellae(&r,
                   (s32)floor((f64)(p.x / TERRENUM_CELLA)),
                   (s32)floor((f64)(p.z / TERRENUM_CELLA)), &res)
            || res.genus != TERRENUM_RES_SAXUM
            || fabs((f64)(res.x - p.x)) > 0.001
            || fabs((f64)(res.z - p.z)) > 0.001
            || p.y > humus || p.y < humus - 1.0f
            || (   locatae[k].statua != formae[ZEPHYRUM]
                && locatae[k].statua != formae[II])
            || !locatae[k].matrices || !locatae[k].sphaerae)
        {
            mali++;
        }
        primae += locatae[k].statua == formae[ZEPHYRUM] ? I : ZEPHYRUM;
        si (   i < ZEPHYRUM || j < ZEPHYRUM || i >= (s32)solum->latitudo
            || j >= (s32)solum->altitudo)
        {
            perge;
        }
        q = (memoriae_index)j * solum->latitudo + (memoriae_index)i;
        /* sub apice: superficies saxi, gressibilis et scandibilis */
        si (   solum->genera[q] == (i8)MUNDUS_SOLUM_GRESSIBILE
            && solum->scandibilia[q]
            && solum->altitudines[q] > humus + 0.05f)
        {
            alti++;
        }
        solida += solum_nudum->genera[q] == (i8)MUNDUS_SOLUM_SOLIDUM
            ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32 (mali, ZEPHYRUM);
    /* ambae formae adhibentur */
    CREDO_MAIOR_I32 (primae, ZEPHYRUM);
    CREDO_MINOR_I32 (primae, n);
    /* arbor vicina cellam solidam tenere potest: fere omnia */
    CREDO_MAIOR_I32 (alti * X, n * VIII);
    CREDO_MAIOR_I32 (solida * X, n * VIII);

    CREDO_GRADUS("statua soli saxa sua non fert");
    CREDO_MINOR_I32 (_indices_soli(t), _indices_soli(nuda));

    CREDO_GRADUS("iterum structa: locationes eaedem");
    terrenum_tesserae_destruere(t);
    t = terrenum_tesserae_creare(&r, I, I, piscina);
    CREDO_NECESSE (t != NIHIL);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_saxa_ponere(t, formae, III),
        III);
    (vacuum)terrenum_tesserae_curare(t, SAXA_X, SAXA_Z, IX);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_saxa_locatas(t, iterum,
        SAXA_PROBATIONIS), n);
    mali = ZEPHYRUM;
    per (k = ZEPHYRUM; k < n; k++)
    {
        /* tres formae nunc: forma alia esse potest, locus idem */
        StereometriaVector a = stereometria_punctum_transformare(
            locatae[k].locatio, stereometria_vector(0.0f, 0.0f, 0.0f),
            NIHIL);
        StereometriaVector b = stereometria_punctum_transformare(
            iterum[k].locatio, stereometria_vector(0.0f, 0.0f, 0.0f),
            NIHIL);

        mali += a.x != b.x || a.z != b.z ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32 (mali, ZEPHYRUM);

    CREDO_GRADUS("formae sublatae: tesserae novae ut initio");
    terrenum_tesserae_destruere(t);
    t = terrenum_tesserae_creare(&r, I, I, piscina);
    CREDO_NECESSE (t != NIHIL);
    (vacuum)terrenum_tesserae_saxa_ponere(t, formae, III);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_saxa_ponere(t, formae,
        ZEPHYRUM), ZEPHYRUM);
    (vacuum)terrenum_tesserae_curare(t, SAXA_X, SAXA_Z, IX);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_saxa_locatas(t, iterum,
        SAXA_PROBATIONIS), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_indices_soli(t), _indices_soli(nuda));

    terrenum_tesserae_destruere(t);
    terrenum_tesserae_destruere(nuda);
    piscina_destruere(piscina);
}

#define ARBORES_PROBATIONIS  MMXLVIII

/* arbores latae terreni quarum pes in tessera viva stat */
interior i32
_latas_numerare (
    constans TerrenumTesserae* t,
       constans TerrenumRegio* r,
                          f32  x,
                          f32  z)
{
    s32 cella_x0 = (s32)floor((f64)((x - 2.0f * LATUS)
        / TERRENUM_CELLA));
    s32 cella_z0 = (s32)floor((f64)((z - 2.0f * LATUS)
        / TERRENUM_CELLA));
    s32 cellae   = (s32)(4.0f * LATUS / TERRENUM_CELLA) + II;
    i32 numerus  = ZEPHYRUM;
    s32 i;
    s32 j;

    per (j = cella_z0; j < cella_z0 + cellae; j++)
    {
        per (i = cella_x0; i < cella_x0 + cellae; i++)
        {
            TerrenumRes res;

            si (   terrenum_res_cellae(r, i, j, &res)
                && res.genus == TERRENUM_RES_ARBOR
                && res.arbor == AMBULATOR_ARBOR_BETULA
                && terrenum_tesserae_vivit(t,
                       terrenum_tesserae_index(res.x),
                       terrenum_tesserae_index(res.z)))
            {
                numerus++;
            }
        }
    }
    redde numerus;
}
#define ARBORUM_X            (-90.0f)
#define ARBORUM_Z            40.0f

/* quot plantae locatae plus quam XXI gradus a +x aversae sint */
interior s32
_aversas_numerare (
    constans StatuaLocata* locatae,
                      i32  numerus)
{
    s32 aversae = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        StereometriaVector v = stereometria_directionem_transformare(
            locatae[k].locatio, stereometria_vector(1.0f, 0.0f, 0.0f));
        f64 longitudo = sqrt((f64)(v.x * v.x + v.y * v.y + v.z * v.z));

        aversae += (f64)v.x < 0.93 * longitudo ? I : ZEPHYRUM;
    }
    redde aversae;
}

/* ARBORES POSITAE: formae ex aetate, loco suo, truncus solidus */
interior vacuum
_sectio_arbores (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("tesserae arbores",
        (memoriae_index)VIII * MXXIV * MXXIV);
           TerrenumRegio r = ambulator_regio(VII,
               TERRENUM_PLAGA_PINETUM);
        TerrenumTesserae* t;
        TerrenumTesserae* nuda;
    TerrenumArborisForma  formae[XX];
            StatuaLocata* locatae;
    constans MundusSolum* solum;
                     i32  k;
                     i32  n;
                     i32  mali           = ZEPHYRUM;
                     i32  solida         = ZEPHYRUM;
                     i32  intra          = ZEPHYRUM;
                     i32  iuvenum        = ZEPHYRUM;
                     i32  veterum        = ZEPHYRUM;
                     f64  aetas_iuvenum  = 0.0;
                     f64  aetas_veterum  = 0.0;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    locatae = (StatuaLocata*)piscina_allocare(piscina,
        (memoriae_index)ARBORES_PROBATIONIS * magnitudo(StatuaLocata));
    CREDO_NECESSE (locatae != NIHIL);
    /* betulae luteae hic sublatae: gradus de betulis albis numeros
     * priores tenent; luteae infra regione propria probantur */
    r.formula.partes[AMBULATOR_ARBOR_LUTEA] = 0.0f;
    per (k = ZEPHYRUM; k < r.minorum_numerus; k++)
    {
        r.minores[k].formula.partes[AMBULATOR_ARBOR_LUTEA] = 0.0f;
    }
    per (k = ZEPHYRUM; k < XX; k++)
    {
        formae[k].statua   = _pyramis(piscina, 0.5f, 3.0f + (f32)k);
        formae[k].truncus  = 0.4f;
        formae[k].ventosa  = FALSUM;
        CREDO_NECESSE (formae[k].statua != NIHIL);
    }

    CREDO_GRADUS("argumenta prava; sine formis nullae arbores locatae");
    nuda = terrenum_tesserae_creare(&r, I, I, piscina);
    CREDO_NECESSE (nuda != NIHIL);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_ponere(NIHIL,
        AMBULATOR_ARBOR_BETULA, formae, II), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_ponere(nuda,
        AMBULATOR_SPECIERUM, formae, II), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_ponere(nuda,
        AMBULATOR_ARBOR_BETULA, NIHIL, II), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_locatas(NIHIL,
        locatae, ARBORES_PROBATIONIS), ZEPHYRUM);
    (vacuum)terrenum_tesserae_curare(nuda, ARBORUM_X, ARBORUM_Z, IX);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_locatas(nuda,
        locatae, ARBORES_PROBATIONIS), ZEPHYRUM);

    CREDO_GRADUS("formae: prava omittitur, non plus maximo");
    t = terrenum_tesserae_creare(&r, I, I, piscina);
    CREDO_NECESSE (t != NIHIL);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_ponere(t,
        AMBULATOR_ARBOR_BETULA, formae, XX),
        TERRENUM_TESSERAE_ARBORES_MAXIMAE);
    formae[I].truncus = -0.1f;
    CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_ponere(t,
        AMBULATOR_ARBOR_BETULA, formae, III), II);
    formae[I].truncus = 0.4f;
    CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_ponere(t,
        AMBULATOR_ARBOR_BETULA, formae, VI), VI);
    /* formae eaedem iterum (tempus anni rediens): nihil allocatur */
    {
        memoriae_index usus = piscina_summa_usus(piscina);

        CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_ponere(t,
            AMBULATOR_ARBOR_BETULA, formae, VI), VI);
        CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_ponere(t,
            AMBULATOR_ARBOR_BETULA, formae, III), III);
        CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_ponere(t,
            AMBULATOR_ARBOR_BETULA, formae, VI), VI);
        CREDO_VERUM (piscina_summa_usus(piscina) == usus);
    }

    CREDO_GRADUS("quaeque arbor lata semel locatur, loco suo");
    (vacuum)terrenum_tesserae_curare(t, ARBORUM_X, ARBORUM_Z, IX);
    n = terrenum_tesserae_arbores_locatas(t, locatae,
        ARBORES_PROBATIONIS);
    CREDO_MAIOR_I32 (n, X);
    /* nec bis (arbor tesserae vicinae) nec omissa */
    CREDO_AEQUALIS_I32 (n, _latas_numerare(t, &r, ARBORUM_X,
        ARBORUM_Z));
    CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_locatas(t, locatae,
        III), III);
    n = terrenum_tesserae_arbores_locatas(t, locatae,
        ARBORES_PROBATIONIS);
    /* gyrus: planta a vento figurata ad +x fere spectat, ceterae in
     * partem quamlibet */
    CREDO_VERUM (_aversas_numerare(locatae, n) > ZEPHYRUM);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        formae[k].ventosa = VERUM;
    }
    CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_ponere(t,
        AMBULATOR_ARBOR_BETULA, formae, VI), VI);
    (vacuum)terrenum_tesserae_curare(t, ARBORUM_X + 400.0f, ARBORUM_Z,
        IX);
    (vacuum)terrenum_tesserae_curare(t, ARBORUM_X, ARBORUM_Z, IX);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_locatas(t, locatae,
        ARBORES_PROBATIONIS), n);
    CREDO_AEQUALIS_S32 (_aversas_numerare(locatae, n), ZEPHYRUM);
    solum = terrenum_tesserae_solum(t);
    CREDO_NECESSE (solum != NIHIL);
    per (k = ZEPHYRUM; k < n; k++)
    {
        StereometriaVector p = stereometria_punctum_transformare(
            locatae[k].locatio, stereometria_vector(0.0f, 0.0f, 0.0f),
            NIHIL);
               TerrenumRes res;
                       f32 humus = terrenum_altitudo(&r, p.x, p.z);
                       s32 i = (s32)floor((f64)((p.x - solum->origo_x)
                           * (f32)MUNDUS_CELLAE_PER_UNITATEM));
                       s32 j = (s32)floor((f64)((p.z - solum->origo_z)
                           * (f32)MUNDUS_CELLAE_PER_UNITATEM));

        si (   !terrenum_res_cellae(&r,
                   (s32)floor((f64)(p.x / TERRENUM_CELLA)),
                   (s32)floor((f64)(p.z / TERRENUM_CELLA)), &res)
            || res.genus != TERRENUM_RES_ARBOR
            || res.arbor != AMBULATOR_ARBOR_BETULA
            || fabs((f64)(res.x - p.x)) > 0.001
            || fabs((f64)(res.z - p.z)) > 0.001
            || p.y > humus || p.y < humus - 0.5f
            || !locatae[k].matrices || !locatae[k].sphaerae)
        {
            mali++;
            perge;
        }
        /* formae ordine aetatis: tres primae iuvenes, tres
         * ultimae veteres */
        si (   locatae[k].statua == formae[ZEPHYRUM].statua
            || locatae[k].statua == formae[I].statua
            || locatae[k].statua == formae[II].statua)
        {
            iuvenum++;
            aetas_iuvenum += (f64)res.aetas;
        }
        alioquin
        {
            veterum++;
            aetas_veterum += (f64)res.aetas;
        }
        si (   i < ZEPHYRUM || j < ZEPHYRUM || i >= (s32)solum->latitudo
            || j >= (s32)solum->altitudo)
        {
            perge;
        }
        si (   i < I || j < I || i + I >= (s32)solum->latitudo
            || j + I >= (s32)solum->altitudo)
        {
            perge;
        }
        intra++;
        {
            /* truncus radii 0.35 aut plus: cella pedis ET saltem
             * una vicina solida */
            i32 cellae_solidae = ZEPHYRUM;
            s32 di;
            s32 dj;

            per (dj = -I; dj <= I; dj++)
            {
                per (di = -I; di <= I; di++)
                {
                    cellae_solidae += solum->genera[
                        (memoriae_index)(j + dj) * solum->latitudo
                        + (memoriae_index)(i + di)]
                        == (i8)MUNDUS_SOLUM_SOLIDUM ? I : ZEPHYRUM;
                }
            }
            solida += cellae_solidae >= II ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_I32 (mali, ZEPHYRUM);
    CREDO_MAIOR_I32 (intra, V);
    /* truncus solidus sub quaque arbore */
    CREDO_AEQUALIS_I32 (solida, intra);
    CREDO_MAIOR_I32 (iuvenum, ZEPHYRUM);
    CREDO_MAIOR_I32 (veterum, ZEPHYRUM);
    CREDO_VERUM (aetas_veterum / (f64)veterum
        > aetas_iuvenum / (f64)iuvenum + 0.2);

    CREDO_GRADUS("truncus 0: planta locatur, corpus transit");
    {
              TerrenumTesserae* molles = terrenum_tesserae_creare(&r,
                  I, I, piscina);
                           i32 liberae = ZEPHYRUM;
                           i32 m;

        CREDO_NECESSE (molles != NIHIL);
        per (k = ZEPHYRUM; k < VI; k++)
        {
            formae[k].truncus = 0.0f;
        }
        CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_ponere(molles,
            AMBULATOR_ARBOR_BETULA, formae, VI), VI);
        per (k = ZEPHYRUM; k < VI; k++)
        {
            formae[k].truncus = 0.4f;
        }
        (vacuum)terrenum_tesserae_curare(molles, ARBORUM_X, ARBORUM_Z,
            IX);
        m = terrenum_tesserae_arbores_locatas(molles, locatae,
            ARBORES_PROBATIONIS);
        CREDO_AEQUALIS_I32 (m, n);
        solum = terrenum_tesserae_solum(molles);
        CREDO_NECESSE (solum != NIHIL);
        per (k = ZEPHYRUM; k < m; k++)
        {
            StereometriaVector p = stereometria_punctum_transformare(
                locatae[k].locatio,
                stereometria_vector(0.0f, 0.0f, 0.0f), NIHIL);
            s32 i = (s32)floor((f64)((p.x - solum->origo_x)
                * (f32)MUNDUS_CELLAE_PER_UNITATEM));
            s32 j = (s32)floor((f64)((p.z - solum->origo_z)
                * (f32)MUNDUS_CELLAE_PER_UNITATEM));

            si (   i >= ZEPHYRUM && j >= ZEPHYRUM
                && i < (s32)solum->latitudo && j < (s32)solum->altitudo
                && solum->genera[(memoriae_index)j * solum->latitudo
                    + (memoriae_index)i] != (i8)MUNDUS_SOLUM_SOLIDUM)
            {
                liberae++;
            }
        }
        /* paucae iuxta truncum aut rupem alienam stare possunt */
        CREDO_MAIOR_I32 (liberae * X, intra * IX);
        terrenum_tesserae_destruere(molles);
    }

    CREDO_GRADUS("acera: gradus aperturae formam eligunt");
    {
        TerrenumTesserae* acera = terrenum_tesserae_creare(&r, I, I,
            piscina);
                     i32 densae   = ZEPHYRUM;
                     i32 apertae  = ZEPHYRUM;
                     i32 pravae   = ZEPHYRUM;
                     i32 m;

        CREDO_NECESSE (acera != NIHIL);
        /* sine formis, genus pravum, gradus 0, non divisus: FALSUM */
        CREDO_FALSUM (terrenum_tesserae_arborum_gradus_ponere(acera,
            AMBULATOR_ARBOR_ACER, II));
        CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_ponere(acera,
            AMBULATOR_ARBOR_ACER, formae, VI), VI);
        CREDO_FALSUM (terrenum_tesserae_arborum_gradus_ponere(NIHIL,
            AMBULATOR_ARBOR_ACER, II));
        CREDO_FALSUM (terrenum_tesserae_arborum_gradus_ponere(acera,
            VII, II));
        CREDO_FALSUM (terrenum_tesserae_arborum_gradus_ponere(acera,
            AMBULATOR_ARBOR_ACER, ZEPHYRUM));
        CREDO_FALSUM (terrenum_tesserae_arborum_gradus_ponere(acera,
            AMBULATOR_ARBOR_ACER, IV));
        CREDO_VERUM (terrenum_tesserae_arborum_gradus_ponere(acera,
            AMBULATOR_ARBOR_ACER, II));
        (vacuum)terrenum_tesserae_curare(acera, ARBORUM_X, ARBORUM_Z,
            IX);
        m = terrenum_tesserae_arbores_locatas(acera, locatae,
            ARBORES_PROBATIONIS);
        CREDO_MAIOR_I32 (m, X);
        per (k = ZEPHYRUM; k < m; k++)
        {
            StereometriaVector p = stereometria_punctum_transformare(
                locatae[k].locatio,
                stereometria_vector(0.0f, 0.0f, 0.0f), NIHIL);
                   TerrenumRes res;
                           b32 silvae =
                                  locatae[k].statua
                                      == formae[ZEPHYRUM].statua
                               || locatae[k].statua == formae[I].statua
                               || locatae[k].statua
                                   == formae[II].statua;

            si (   !terrenum_res_cellae(&r,
                       (s32)floor((f64)(p.x / TERRENUM_CELLA)),
                       (s32)floor((f64)(p.z / TERRENUM_CELLA)), &res)
                || res.genus != TERRENUM_RES_ARBOR
                || res.arbor != AMBULATOR_ARBOR_ACER)
            {
                pravae++;
                perge;
            }
            /* sors gradum 0.15 movet: fines lati */
            si (res.apertura < 0.3f)
            {
                densae++;
                pravae += silvae ? ZEPHYRUM : I;
            }
            alioquin si (res.apertura > 0.7f)
            {
                apertae++;
                pravae += silvae ? I : ZEPHYRUM;
            }
        }
        CREDO_AEQUALIS_I32 (pravae, ZEPHYRUM);
        CREDO_MAIOR_I32 (densae, ZEPHYRUM);
        CREDO_MAIOR_I32 (apertae, ZEPHYRUM);
        /* arbores_ponere gradus ad unum reducit */
        terrenum_tesserae_destruere(acera);
    }

    CREDO_GRADUS("betulae luteae: genus proprium, formis propriis");
    {
           TerrenumRegio plena = ambulator_regio(VII,
               TERRENUM_PLAGA_PINETUM);
        TerrenumTesserae* luteae = terrenum_tesserae_creare(&plena, I,
            I, piscina);
                     i32 pravae = ZEPHYRUM;
                     i32 m;

        CREDO_NECESSE (luteae != NIHIL);
        /* formae albis solis datae: luteae non locantur */
        CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_ponere(luteae,
            AMBULATOR_ARBOR_BETULA, formae, III), III);
        (vacuum)terrenum_tesserae_curare(luteae, ARBORUM_X, ARBORUM_Z,
            IX);
        m = terrenum_tesserae_arbores_locatas(luteae, locatae,
            ARBORES_PROBATIONIS);
        per (k = ZEPHYRUM; k < m; k++)
        {
            StereometriaVector p = stereometria_punctum_transformare(
                locatae[k].locatio,
                stereometria_vector(0.0f, 0.0f, 0.0f), NIHIL);
                   TerrenumRes res;

            si (   !terrenum_res_cellae(&plena,
                       (s32)floor((f64)(p.x / TERRENUM_CELLA)),
                       (s32)floor((f64)(p.z / TERRENUM_CELLA)), &res)
                || res.arbor != AMBULATOR_ARBOR_BETULA)
            {
                pravae++;
            }
        }
        CREDO_AEQUALIS_I32 (pravae, ZEPHYRUM);
        terrenum_tesserae_destruere(luteae);
        /* formae luteis datae: luteae solae locantur, plures X */
        luteae = terrenum_tesserae_creare(&plena, I, I, piscina);
        CREDO_NECESSE (luteae != NIHIL);
        CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_ponere(luteae,
            AMBULATOR_ARBOR_LUTEA, formae + III, III), III);
        (vacuum)terrenum_tesserae_curare(luteae, ARBORUM_X, ARBORUM_Z,
            IX);
        m = terrenum_tesserae_arbores_locatas(luteae, locatae,
            ARBORES_PROBATIONIS);
        imprimere("    betulae luteae locatae: %u\n", m);
        CREDO_MAIOR_I32 (m, X);
        per (k = ZEPHYRUM; k < m; k++)
        {
            StereometriaVector p = stereometria_punctum_transformare(
                locatae[k].locatio,
                stereometria_vector(0.0f, 0.0f, 0.0f), NIHIL);
                   TerrenumRes res;

            si (   !terrenum_res_cellae(&plena,
                       (s32)floor((f64)(p.x / TERRENUM_CELLA)),
                       (s32)floor((f64)(p.z / TERRENUM_CELLA)), &res)
                || res.genus != TERRENUM_RES_ARBOR
                || res.arbor != AMBULATOR_ARBOR_LUTEA
                || (   locatae[k].statua != formae[III].statua
                    && locatae[k].statua != formae[IV].statua
                    && locatae[k].statua != formae[V].statua))
            {
                pravae++;
            }
        }
        CREDO_AEQUALIS_I32 (pravae, ZEPHYRUM);
        terrenum_tesserae_destruere(luteae);
    }

    CREDO_GRADUS("statua soli arbores latas non fert; pinus fert");
    CREDO_MINOR_I32 (_indices_soli(t), _indices_soli(nuda));
    CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_ponere(t,
        AMBULATOR_ARBOR_PINUS, formae, II), II);

    CREDO_GRADUS("formae sublatae: tesserae novae ut initio");
    terrenum_tesserae_destruere(t);
    t = terrenum_tesserae_creare(&r, I, I, piscina);
    CREDO_NECESSE (t != NIHIL);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_ponere(t,
        AMBULATOR_ARBOR_BETULA, formae, III), III);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_ponere(t,
        AMBULATOR_ARBOR_BETULA, NIHIL, ZEPHYRUM), ZEPHYRUM);
    (vacuum)terrenum_tesserae_curare(t, ARBORUM_X, ARBORUM_Z, IX);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_arbores_locatas(t, locatae,
        ARBORES_PROBATIONIS), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_indices_soli(t), _indices_soli(nuda));

    terrenum_tesserae_destruere(t);
    terrenum_tesserae_destruere(nuda);
    piscina_destruere(piscina);
}


    /* ==================================================
     * GRAMEN: statua tertia circa mediam
     * ================================================== */

/* radius picturae vivo mutatus: tesserae abeunt et redeunt, gressus
 * manet */
interior vacuum
_sectio_radius (
    CredoContextus* c)
{
             Piscina* piscina = piscina_generare_dynamicum(
                 "tesserae radius", (memoriae_index)IV * MXXIV * MXXIV);
       TerrenumRegio  r = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
    TerrenumTesserae* t = terrenum_tesserae_creare(&r, III, I,
        piscina);
    TerrenumTesseraeNumeri n;
               GramenMores mores = gramen_mores_ordinarii();
                       i32 k;

    (vacuum)c;
    CREDO_NECESSE (t != NIHIL);
    (vacuum)terrenum_tesserae_gramen_ponere(t, &mores, II);
    per (k = ZEPHYRUM; k < XXX; k++)
    {
        (vacuum)terrenum_tesserae_curare(t, -44.0f, 25.0f, C);
    }
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, XLIX);

    CREDO_GRADUS ("extra fines negatur");
    CREDO_FALSUM (terrenum_tesserae_radium_ponere(NIHIL, I));
    CREDO_FALSUM (terrenum_tesserae_radium_ponere(t, ZEPHYRUM));
    CREDO_FALSUM (terrenum_tesserae_radium_ponere(t,
        TERRENUM_TESSERAE_RADIUS_MAXIMUS + I));

    CREDO_GRADUS ("minutus: ultra radium + I dimittuntur");
    CREDO_VERUM (terrenum_tesserae_radium_ponere(t, I));
    (vacuum)terrenum_tesserae_curare(t, -44.0f, 25.0f, C);
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, XXV);
    CREDO_MINOR_AUT_AEQUALIS_I32 (n.herbosae, XXV);

    CREDO_GRADUS ("auctus: omnes redeunt");
    CREDO_VERUM (terrenum_tesserae_radium_ponere(t, III));
    per (k = ZEPHYRUM; k < XII; k++)
    {
        (vacuum)terrenum_tesserae_curare(t, -44.0f, 25.0f, C);
    }
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, XLIX);
    terrenum_tesserae_destruere(t);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_gramen (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("tesserae gramen",
        (memoriae_index)IV * MXXIV * MXXIV);
       TerrenumRegio  r = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
    TerrenumTesserae* t = terrenum_tesserae_creare(&r, III, I,
        piscina);
    TerrenumTesseraeNumeri n;
               GramenMores mores = gramen_mores_ordinarii();
               GramenMores prava;
                   Auditor auditor;
              StatuaLocata locatae[XVI];
                       i32 numerus;
                       i32 herbosae;
                       i32 triangula;
                       i32 auditae;
                       i32 k;
                       i32 extra  = ZEPHYRUM;
                       s32 tx     = terrenum_tesserae_index(-44.0f);

    (vacuum)c;
    CREDO_VERUM (t != NIHIL);
    si (!t)
    {
        piscina_destruere(piscina);
        redde;
    }
    memset(&auditor, ZEPHYRUM, magnitudo(auditor));
    terrenum_tesserae_dimissionem_ponere(t, _dimissio, &auditor);

    CREDO_GRADUS ("argumenta; sine gramine nihil struitur");
    CREDO_FALSUM (terrenum_tesserae_gramen_ponere(NIHIL, &mores, I));
    prava           = mores;
    prava.densitas  = 99.0f;
    CREDO_FALSUM (terrenum_tesserae_gramen_ponere(t, &prava, I));
    prava          = mores;
    prava.laminae  = ZEPHYRUM;
    CREDO_FALSUM (terrenum_tesserae_gramen_ponere(t, &prava, I));
    CREDO_AEQUALIS_I32 (terrenum_tesserae_gramen_locatas(NIHIL,
        locatae, XVI), ZEPHYRUM);
    (vacuum)terrenum_tesserae_curare(t, -44.0f, 25.0f, C);
    per (k = ZEPHYRUM; k < XII; k++)
    {
        (vacuum)terrenum_tesserae_curare(t, -44.0f, 25.0f, C);
    }
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, XLIX);
    CREDO_AEQUALIS_I32 (n.herbosae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_gramen_locatas(t, locatae,
        XVI), ZEPHYRUM);

    CREDO_GRADUS ("radius I: una per vocatum, summum IX circa mediam");
    CREDO_VERUM (terrenum_tesserae_gramen_ponere(t, &mores, I));
    (vacuum)terrenum_tesserae_curare(t, -44.0f, 25.0f, C);
    terrenum_tesserae_numeri(t, &n);
    CREDO_MINOR_AUT_AEQUALIS_I32 (n.herbosae, I);
    per (k = ZEPHYRUM; k < XII; k++)
    {
        (vacuum)terrenum_tesserae_curare(t, -44.0f, 25.0f, C);
    }
    terrenum_tesserae_numeri(t, &n);
    herbosae = n.herbosae;
    imprimere("    herbosae %u, triangula %u\n", n.herbosae,
        n.graminis_triangula);
    CREDO_MAIOR_I32 (herbosae, II);
    CREDO_MINOR_AUT_AEQUALIS_I32 (herbosae, IX);
    numerus = terrenum_tesserae_gramen_locatas(t, locatae, XVI);
    CREDO_AEQUALIS_I32 (numerus, herbosae);
    triangula = ZEPHYRUM;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans Statua* s = locatae[k].statua;

        CREDO_VERUM (s && locatae[k].matrices && locatae[k].sphaerae);
        si (!s)
        {
            perge;
        }
        triangula += s->indicum / III;
        si (   s->materiarum                 != I
            || s->materiae[ZEPHYRUM].herbosa != LATUS
            || !s->texturae[ZEPHYRUM].pixela
            || s->positiones[ZEPHYRUM] < (f32)(tx - I) * LATUS - 0.5f
            || s->positiones[ZEPHYRUM] > (f32)(tx + II) * LATUS + 0.5f)
        {
            extra++;
        }
    }
    CREDO_AEQUALIS_I32 (extra, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (triangula, n.graminis_triangula);
    /* capacitas minor: non plus scribitur */
    CREDO_AEQUALIS_I32 (terrenum_tesserae_gramen_locatas(t, locatae,
        II), II);
    /* iterum eodem loco: nihil novi, nihil dimissum */
    (vacuum)terrenum_tesserae_curare(t, -44.0f, 25.0f, C);
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.herbosae, herbosae);
    CREDO_AEQUALIS_I32 (auditor.auditae, ZEPHYRUM);

    /* gramen intra radium + I manet (ut tesserae soli): quattuor
     * tesserae ultra omne vetus ultra id ponunt */
    CREDO_GRADUS ("quattuor tesserae ultra: gramen vetus dimittitur");
    (vacuum)terrenum_tesserae_curare(t, -44.0f + 4.0f * LATUS, 25.0f,
        C);
    terrenum_tesserae_numeri(t, &n);
    /* XXI tesserae soli (tres columnae) et omne gramen vetus */
    CREDO_AEQUALIS_I32 (n.dimissae, XXI);
    CREDO_AEQUALIS_I32 (auditor.auditae, XXI + herbosae);
    CREDO_AEQUALIS_I32 (auditor.sine_statua, ZEPHYRUM);
    CREDO_MINOR_AUT_AEQUALIS_I32 (n.herbosae, I);
    per (k = ZEPHYRUM; k < XII; k++)
    {
        (vacuum)terrenum_tesserae_curare(t, -44.0f + 4.0f * LATUS,
            25.0f, C);
    }
    terrenum_tesserae_numeri(t, &n);
    CREDO_MAIOR_I32 (n.herbosae, ZEPHYRUM);
    CREDO_MINOR_AUT_AEQUALIS_I32 (n.herbosae, IX);
    numerus = terrenum_tesserae_gramen_locatas(t, locatae, XVI);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        CREDO_VERUM (locatae[k].statua->positiones[ZEPHYRUM]
            > (f32)(tx + III) * LATUS - 0.5f);
    }

    CREDO_GRADUS ("gramen sublatum: omnia dimissa, solum manet");
    herbosae  = n.herbosae;
    auditae   = auditor.auditae;
    CREDO_VERUM (terrenum_tesserae_gramen_ponere(t, NIHIL, I));
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.herbosae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.graminis_triangula, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (auditor.auditae, auditae + herbosae);
    /* XLIX et columna una intra radium + I */
    CREDO_AEQUALIS_I32 (n.vivae, LVI);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_gramen_locatas(t, locatae,
        XVI), ZEPHYRUM);
    (vacuum)terrenum_tesserae_curare(t, -44.0f + 4.0f * LATUS, 25.0f,
        C);
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.herbosae, ZEPHYRUM);

    CREDO_GRADUS ("destructio gramen vivum quoque dimittit");
    CREDO_VERUM (terrenum_tesserae_gramen_ponere(t, &mores, IX));
    per (k = ZEPHYRUM; k < IV; k++)
    {
        (vacuum)terrenum_tesserae_curare(t, -44.0f + 4.0f * LATUS,
            25.0f, C);
    }
    terrenum_tesserae_numeri(t, &n);
    CREDO_MAIOR_I32 (n.herbosae, ZEPHYRUM);
    CREDO_MINOR_AUT_AEQUALIS_I32 (n.herbosae, IV);
    auditae = auditor.auditae;
    terrenum_tesserae_destruere(t);
    CREDO_AEQUALIS_I32 (auditor.auditae, auditae + LVI + n.herbosae);
    CREDO_AEQUALIS_I32 (auditor.sine_statua, ZEPHYRUM);
    piscina_destruere(piscina);
}

/* quod copia cum gramine post structionem plenam monstrat */
nomen structura {
    i32 vivae;
    i32 herbosae;
    i32 nota_soli;       /* positiones statuarum soli, ordine sedium */
    i32 nota_graminis;   /* positiones statuarum graminis */
    i32 nota_gressus;    /* tabula gressus */
    i32 primae_vivae;    /* post vocatum primum */
    i32 primae_pendentes;
    i32 soli_maximae;    /* opera soli simul pendentia, maxime */
    i32 graminis_maximae;
    b32 parata;
} VestigiumSoli;

/* copiam (radius II, gramen radio I) struere donec omnia vivunt et
 * nullum opus pendet. @modus: 0 sine ordine; aliter ordo cum
 * (modus - 1) operariis */
interior vacuum
_vestigium_soli (
          Piscina* piscina,
              s32  modus,
    VestigiumSoli* v)
{
             TerrenumRegio r = ambulator_regio(VII,
                 TERRENUM_PLAGA_PINETUM);
          TerrenumTesserae* t = terrenum_tesserae_creare(&r, II, I,
              piscina);
               GramenMores  mores = gramen_mores_ordinarii();
    TerrenumTesseraeNumeri  numeri;
              StatuaLocata  locatae[XXXII];
                  Opifices* o       = NIHIL;
                StamenSera* sera    = stamen_sera_creare();
              StamenSignum* signum  = stamen_signum_creare();
      constans MundusSolum* solum;
                       i32  k;
                       i32  n;

    memset(v, ZEPHYRUM, magnitudo(*v));
    si (!t || !sera || !signum)
    {
        redde;
    }
    si (modus > ZEPHYRUM)
    {
        o = opifices_creare(modus - I, piscina);
        si (!o)
        {
            redde;
        }
        terrenum_tesserae_opifices_ponere(t, o);
    }
    (vacuum)terrenum_tesserae_gramen_ponere(t, &mores, I);
    (vacuum)terrenum_tesserae_curare(t, -44.0f, 25.0f, IX);
    terrenum_tesserae_numeri(t, &numeri);
    v->primae_vivae      = numeri.vivae;
    v->primae_pendentes  = numeri.soli_pendentes;
    per (k = ZEPHYRUM; k < 4000; k++)
    {
        terrenum_tesserae_numeri(t, &numeri);
        si (numeri.soli_pendentes > v->soli_maximae)
        {
            v->soli_maximae = numeri.soli_pendentes;
        }
        si (numeri.graminis_pendentes > v->graminis_maximae)
        {
            v->graminis_maximae = numeri.graminis_pendentes;
        }
        si (   numeri.vivae              == XXV
            && numeri.soli_pendentes     == ZEPHYRUM
            && numeri.graminis_pendentes == ZEPHYRUM
            && k                         >= LX)
        {
            v->parata = VERUM;
            frange;
        }
        si (modus > I)
        {
            stamen_sera_claudere(sera);
            (vacuum)stamen_signum_exspectare(signum, sera, II);
            stamen_sera_aperire(sera);
        }
        (vacuum)terrenum_tesserae_curare(t, -44.0f, 25.0f, I);
    }
    terrenum_tesserae_numeri(t, &numeri);
    v->vivae     = numeri.vivae;
    v->herbosae  = numeri.herbosae;
    /* ordo locatarum ordo sedium est; sedes ordine quo tesserae
     * eliguntur implentur (idem in omni modo) */
    n = terrenum_tesserae_locatas(t, locatae, XXXII);
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans Statua* s = locatae[k].statua;

        v->nota_soli = _notam_addere(v->nota_soli, s->positiones,
            (memoriae_index)s->verticum * III * magnitudo(f32));
    }
    n = terrenum_tesserae_gramen_locatas(t, locatae, XXXII);
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans Statua* s = locatae[k].statua;

        v->nota_graminis = _notam_addere(v->nota_graminis,
            s->positiones,
            (memoriae_index)s->verticum * III * magnitudo(f32));
    }
    solum = terrenum_tesserae_solum(t);
    si (solum)
    {
        memoriae_index cellae = (memoriae_index)solum->latitudo
            * solum->altitudo;

        v->nota_gressus = _notam_addere(v->nota_gressus,
            solum->genera, cellae);
        v->nota_gressus = _notam_addere(v->nota_gressus,
            solum->scandibilia, cellae);
        v->nota_gressus = _notam_addere(v->nota_gressus,
            solum->altitudines, cellae * magnitudo(f32));
        v->nota_gressus = _notam_addere(v->nota_gressus,
            solum->fundi, cellae * magnitudo(f32));
    }
    terrenum_tesserae_destruere(t);
    opifices_destruere(o);
    stamen_signum_destruere(signum);
    stamen_sera_destruere(sera);
}

/* SOLUM LENE (terrenum_statuam_lenis_struere): color solus mutatur */
nomen structura {
    i32 gressus;      /* tabula gressus */
    i32 moles;        /* rupes vestitae */
    i32 gramen;
    i32 facies;       /* positiones triangulorum soli et arborum */
    i32 praeruptae;   /* triangula tegulae proiectae (petra) */
    b32 parata;
} VestigiumLene;

interior vacuum
_vestigium_lene (
          Piscina* piscina,
              b32  lene,
    VestigiumLene* v)
{
             TerrenumRegio r = ambulator_regio(VII,
                 TERRENUM_PLAGA_PINETUM);
            TerrenumPetrae  petrae  = terrenum_petrae_ordinariae(VII);
             TerrenumTofus  tofus   = terrenum_tofus_ordinarius(VII);
               GramenMores  mores   = gramen_mores_ordinarii();
          TerrenumTesserae* t;
              StatuaLocata  locatae[TERRENUM_TESSERAE_MAXIMAE];
      constans MundusSolum* solum;
            memoriae_index  cellae;
                       i32  n;
                       i32  k;
                       i32  j;
                       i32  q;

    memset(v, ZEPHYRUM, magnitudo(*v));
    petrae.schistus     = 1.0f;
    petrae.rupes_lenes  = lene;
    terrenum_petrae_regioni_dare(&petrae, &r);
    t = terrenum_tesserae_creare(&r, I, I, piscina);
    si (!t)
    {
        redde;
    }
    _petram_vestire(t, PETRA_SCHISTUS, &petrae, &tofus);
    terrenum_tesserae_vestitum_ponere(t, VERUM);
    (vacuum)terrenum_tesserae_gramen_ponere(t, &mores, I);
    per (k = ZEPHYRUM; k < LX; k++)
    {
        (vacuum)terrenum_tesserae_curare(t, -35.0f, -70.0f, IX);
    }
    n = terrenum_tesserae_moles_locatas(t, locatae,
        TERRENUM_TESSERAE_MAXIMAE);
    per (k = ZEPHYRUM; k < n; k++)
    {
        v->moles = _notam_statuae(v->moles, &locatae[k]);
    }
    n = terrenum_tesserae_gramen_locatas(t, locatae,
        TERRENUM_TESSERAE_MAXIMAE);
    per (k = ZEPHYRUM; k < n; k++)
    {
        /* locus laminarum solus: color ex textura SOLI venit */
        v->gramen = _notam_addere(v->gramen,
            locatae[k].statua->positiones,
            (memoriae_index)locatae[k].statua->verticum * III
                * magnitudo(f32));
    }
    /* triangula ab acervo in acervum migrant: summa ordine libera */
    n = terrenum_tesserae_locatas(t, locatae,
        TERRENUM_TESSERAE_MAXIMAE);
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans Statua* s = locatae[k].statua;

        per (j = ZEPHYRUM; j < s->partium; j++)
        {
            constans StatuaPars* p = &s->partes[j];

            per (q = ZEPHYRUM; q < p->indicum; q++)
            {
                v->facies += _notam_addere(k + I,
                    &s->positiones[s->indices[p->index_primus + q]
                        * III], III * magnitudo(f32));
            }
            v->praeruptae += p->materia >= ZEPHYRUM
                && s->materiae[p->materia].proiecta > 0.0f
                ? p->indicum / III : ZEPHYRUM;
        }
    }
    solum = terrenum_tesserae_solum(t);
    si (solum)
    {
        cellae      = (memoriae_index)solum->latitudo * solum->altitudo;
        v->gressus  = _notam_addere(v->gressus, solum->genera, cellae);
        v->gressus = _notam_addere(v->gressus, solum->scandibilia,
            cellae);
        v->gressus = _notam_addere(v->gressus, solum->altitudines,
            cellae * magnitudo(f32));
        v->parata = VERUM;
    }
    terrenum_tesserae_destruere(t);
}

interior vacuum
_sectio_solum_lene (
    CredoContextus* c)
{
          Piscina* piscina =
              piscina_generare_dynamicum("tesserae lenes",
              (memoriae_index)IV * MXXIV * MXXIV);
    VestigiumLene durum;
    VestigiumLene lene;

    (vacuum)c;
    CREDO_GRADUS ("gressus, moles, gramen, arbores: eadem");
    _vestigium_lene(piscina, FALSUM, &durum);
    _vestigium_lene(piscina, VERUM, &lene);
    CREDO_VERUM (durum.parata);
    CREDO_VERUM (lene.parata);
    CREDO_VERUM (durum.moles != ZEPHYRUM);
    CREDO_VERUM (durum.gramen != ZEPHYRUM);
    CREDO_AEQUALIS_I32 (lene.gressus, durum.gressus);
    CREDO_AEQUALIS_I32 (lene.moles, durum.moles);
    CREDO_AEQUALIS_I32 (lene.gramen, durum.gramen);
    CREDO_AEQUALIS_I32 (lene.facies, durum.facies);
    CREDO_GRADUS ("alia triangula petram induunt");
    CREDO_MAIOR_I32 (durum.praeruptae, ZEPHYRUM);
    CREDO_VERUM (lene.praeruptae != durum.praeruptae);
    piscina_destruere(piscina);
}

/* SOLUM ET GRAMEN PER ORDINEM OPERUM: exitus idem ac sine ordine
 * (opifices.h R8); tesserae fenestrae gressus in vocatu ipso; opera
 * pendentia exspectantur ubi oportet */
interior vacuum
_sectio_opera_soli (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("tesserae opera",
        (memoriae_index)IV * MXXIV * MXXIV);
             TerrenumRegio r = ambulator_regio(VII,
                 TERRENUM_PLAGA_PINETUM);
               GramenMores  mores = gramen_mores_ordinarii();
             VestigiumSoli  sine;
             VestigiumSoli  nullis;
             VestigiumSoli  tribus;
          TerrenumTesserae* t;
                  Opifices* o;
    TerrenumTesseraeNumeri  n;
                   Auditor  auditor;
                StamenSera* sera    = stamen_sera_creare();
              StamenSignum* signum  = stamen_signum_creare();
                       i32  ante;
                       i32  k;

    (vacuum)c;
    CREDO_VERUM (sera != NIHIL && signum != NIHIL);
    si (!sera || !signum)
    {
        piscina_destruere(piscina);
        redde;
    }
    CREDO_GRADUS ("exitus idem: sine ordine, 0 operarii, III operarii");
    _vestigium_soli(piscina, ZEPHYRUM, &sine);
    _vestigium_soli(piscina, I, &nullis);
    _vestigium_soli(piscina, IV, &tribus);
    CREDO_VERUM (sine.parata);
    CREDO_VERUM (nullis.parata);
    CREDO_VERUM (tribus.parata);
    CREDO_AEQUALIS_I32 (sine.vivae, XXV);
    CREDO_VERUM (sine.herbosae > ZEPHYRUM);
    CREDO_VERUM (sine.nota_soli != ZEPHYRUM);
    CREDO_VERUM (sine.nota_graminis != ZEPHYRUM);
    CREDO_VERUM (sine.nota_gressus != ZEPHYRUM);
    CREDO_AEQUALIS_I32 (nullis.herbosae, sine.herbosae);
    CREDO_AEQUALIS_I32 (tribus.herbosae, sine.herbosae);
    CREDO_AEQUALIS_I32 (nullis.nota_soli, sine.nota_soli);
    CREDO_AEQUALIS_I32 (tribus.nota_soli, sine.nota_soli);
    CREDO_AEQUALIS_I32 (nullis.nota_graminis, sine.nota_graminis);
    CREDO_AEQUALIS_I32 (tribus.nota_graminis, sine.nota_graminis);
    CREDO_AEQUALIS_I32 (nullis.nota_gressus, sine.nota_gressus);
    CREDO_AEQUALIS_I32 (tribus.nota_gressus, sine.nota_gressus);

    CREDO_GRADUS ("fenestra gressus in vocatu ipso, ceterae missae");
    CREDO_AEQUALIS_I32 (sine.primae_vivae, IX);
    CREDO_AEQUALIS_I32 (sine.primae_pendentes, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (sine.soli_maximae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (sine.graminis_maximae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (nullis.primae_vivae, IX);
    CREDO_AEQUALIS_I32 (nullis.primae_pendentes, I);
    CREDO_AEQUALIS_I32 (tribus.primae_vivae, IX);
    CREDO_AEQUALIS_I32 (tribus.primae_pendentes, III);
    CREDO_AEQUALIS_I32 (tribus.soli_maximae, III);
    CREDO_VERUM (tribus.graminis_maximae >= I);
    CREDO_VERUM (tribus.graminis_maximae <= III);

    CREDO_GRADUS ("ponens opera pendentia exspectat et recipit");
    o = opifices_creare(II, piscina);
    t = terrenum_tesserae_creare(&r, II, I, piscina);
    CREDO_VERUM (o != NIHIL && t != NIHIL);
    si (!o || !t)
    {
        piscina_destruere(piscina);
        redde;
    }
    memset(&auditor, ZEPHYRUM, magnitudo(auditor));
    terrenum_tesserae_dimissionem_ponere(t, _dimissio, &auditor);
    terrenum_tesserae_opifices_ponere(t, o);
    (vacuum)terrenum_tesserae_gramen_ponere(t, &mores, I);
    (vacuum)terrenum_tesserae_curare(t, -44.0f, 25.0f, IX);
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, IX);
    CREDO_AEQUALIS_I32 (n.soli_pendentes, II);
    terrenum_tesserae_rupem_ponere(t, NIHIL);
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.soli_pendentes, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.graminis_pendentes, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.vivae, XI);

    CREDO_GRADUS ("ordo sublatus: pendentia recepta, deinde sine eo");
    (vacuum)terrenum_tesserae_curare(t, -44.0f, 25.0f, I);
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.soli_pendentes, II);
    ante = n.vivae;
    terrenum_tesserae_opifices_ponere(t, NIHIL);
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.soli_pendentes, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.vivae, ante + II);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare(t, -44.0f, 25.0f, I),
        I);
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, ante + III);
    CREDO_AEQUALIS_I32 (n.soli_pendentes, ZEPHYRUM);

    CREDO_GRADUS ("procul motum: opera loci prioris non vivunt");
    terrenum_tesserae_opifices_ponere(t, o);
    (vacuum)terrenum_tesserae_curare(t, -44.0f, 25.0f, I);
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.soli_pendentes, II);
    ante = n.structae;
    per (k = ZEPHYRUM; k < 4000; k++)
    {
        (vacuum)terrenum_tesserae_curare(t, 5000.0f, 5000.0f, I);
        /* operarii veri laborant: paulum dormire */
        stamen_sera_claudere(sera);
        (vacuum)stamen_signum_exspectare(signum, sera, II);
        stamen_sera_aperire(sera);
        terrenum_tesserae_numeri(t, &n);
        CREDO_VERUM (n.vivae + n.soli_pendentes
            <= TERRENUM_TESSERAE_MAXIMAE);
        si (   n.vivae == XXV && n.soli_pendentes == ZEPHYRUM
            && n.graminis_pendentes == ZEPHYRUM && k >= XL)
        {
            frange;
        }
    }
    CREDO_AEQUALIS_I32 (n.vivae, XXV);
    CREDO_AEQUALIS_I32 (n.vivae, n.structae - n.dimissae);
    /* opera loci prioris destructa sunt, non structa numerata */
    CREDO_AEQUALIS_I32 (n.structae, ante + XXV);
    per (k = ZEPHYRUM; k < XXV; k++)
    {
        CREDO_VERUM (terrenum_tesserae_vivit(t,
            terrenum_tesserae_index(5000.0f) - II + (s32)(k % V),
            terrenum_tesserae_index(5000.0f) - II + (s32)(k / V)));
    }

    CREDO_GRADUS ("destructio cum operibus pendentibus");
    (vacuum)terrenum_tesserae_curare(t, -44.0f, 25.0f, IX);
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.soli_pendentes, II);
    terrenum_tesserae_destruere(t);
    terrenum_tesserae_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.soli_pendentes, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.graminis_pendentes, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.herbosae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (auditor.sine_statua, ZEPHYRUM);
    opifices_destruere(o);
    stamen_signum_destruere(signum);
    stamen_sera_destruere(sera);
    piscina_destruere(piscina);
}


    /* ==================================================
     * GRAMEN circa lacunas fontium: semel denuo struitur
     * ================================================== */

nomen structura {
    TerrenumTesseraeNumeri numeri;
                       i32 nota;            /* graminum paratorum */
                       i32 auditae;
                       i32 herbosae_ante;   /* cum moles permissae */
                       i32 herbosae_minimae;
                       i32 bis;     /* gramina eiusdem tesserae */
                       b32 quieta;
} Renovatio;

nomen structura {
    Auditor auditor;
        s32 tx[C];
        s32 t_z[C];
        i32 bis;
} GraminaDimissa;

/* gramen dimissum: cuius tesserae fuerit (media verticum) */
interior vacuum
_dimissio_graminis (
             vacuum* ctx,
    constans Statua* statua)
{
    GraminaDimissa* d = (GraminaDimissa*)ctx;
               f64  x = 0.0;
               f64  z = 0.0;
               s32  tx;
               s32  t_z;
               i32  k;

    _dimissio(&d->auditor, statua);
    si (   !statua || statua->verticum == ZEPHYRUM
        || d->auditor.auditae > C)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < statua->verticum; k++)
    {
        x += (f64)statua->positiones[k * III] / (f64)statua->verticum;
        z += (f64)statua->positiones[k * III + II]
            / (f64)statua->verticum;
    }
    tx   = terrenum_tesserae_index((f32)x);
    t_z  = terrenum_tesserae_index((f32)z);
    per (k = ZEPHYRUM; k + I < d->auditor.auditae; k++)
    {
        d->bis += d->tx[k] == tx && d->t_z[k] == t_z ? I : ZEPHYRUM;
    }
    d->tx[d->auditor.auditae - I]   = tx;
    d->t_z[d->auditor.auditae - I]  = t_z;
}

#define RENOVATIO_VOCATUS  4000
/* rupes multis fontibus: tesserae quaedam lacunas vicinarum duarum
 * tangunt, et sine mora (_vicinae_paratae) bis renovarentur */
#define LACUNAE_X  1213.0f
#define LACUNAE_Z  (-70.0f)

/* vocare donec nihil novi fit per XL vocatus. @r: minimum herbosarum */
interior b32
_quiescere (
    TerrenumTesserae* t,
                 f32  x,
                 f32  z,
                 b32  dormire,
           Renovatio* r)
{
      StamenSera* sera    = stamen_sera_creare();
    StamenSignum* signum  = stamen_signum_creare();
             i32  idem    = ZEPHYRUM;
             i32  prior   = ZEPHYRUM;
             i32  k;

    per (k = ZEPHYRUM; sera && signum && k < RENOVATIO_VOCATUS
        && idem < XL; k++)
    {
        TerrenumTesseraeNumeri n;
                           i32 summa;

        (vacuum)terrenum_tesserae_curare(t, x, z, IX);
        terrenum_tesserae_numeri(t, &n);
        r->herbosae_minimae = n.herbosae < r->herbosae_minimae
            ? n.herbosae : r->herbosae_minimae;
        summa = n.structae + n.vestitae * C + n.herbosae * M
            + n.graminis_renovata * C * C;
        idem = summa == prior && n.pendentes == ZEPHYRUM
            && n.graminis_pendentes == ZEPHYRUM ? idem + I : ZEPHYRUM;
        prior = summa;
        si (dormire && idem == ZEPHYRUM)
        {
            stamen_sera_claudere(sera);
            (vacuum)stamen_signum_exspectare(signum, sera, II);
            stamen_sera_aperire(sera);
        }
    }
    stamen_signum_destruere(signum);
    stamen_sera_destruere(sera);
    redde idem >= XL;
}

/* @serae: gramen prius, moles postea; aliter moles prius */
interior vacuum
_renovationem_experiri (
                   Piscina* piscina,
    constans TerrenumRegio* regio,
           TerrenumPetrae*  petrae,
                       f32  x,
                       f32  z,
                       b32  serae,
                       s32  operarii,
                 Renovatio* r)
{
       hic_manens StatuaLocata  locatae[TERRENUM_TESSERAE_MAXIMAE];
                 TerrenumTofus  tofus = terrenum_tofus_ordinarius(VII);
                   GramenMores  mores = gramen_mores_ordinarii();
              TerrenumTesserae* t;
                      Opifices* o      = NIHIL;
                GraminaDimissa  auditor;
                           i32  n;
                           i32  k;

    memset(r, ZEPHYRUM, magnitudo(*r));
    memset(&auditor, ZEPHYRUM, magnitudo(auditor));
    r->herbosae_minimae = M;
    t = terrenum_tesserae_creare(regio, I, I, piscina);
    CREDO_NECESSE (t != NIHIL);
    _petram_vestire(t, PETRA_SCHISTUS, petrae, &tofus);
    terrenum_tesserae_dimissionem_ponere(t, _dimissio_graminis,
        &auditor);
    si (operarii > ZEPHYRUM)
    {
        o = opifices_creare(operarii, piscina);
        CREDO_NECESSE (o != NIHIL);
        terrenum_tesserae_opifices_ponere(t, o);
    }
    si (serae)
    {
        CREDO_VERUM (terrenum_tesserae_gramen_ponere(t, &mores, I));
    }
    alioquin
    {
        terrenum_tesserae_vestitum_ponere(t, VERUM);
    }
    r->quieta = _quiescere(t, x, z, o != NIHIL, r);
    terrenum_tesserae_numeri(t, &r->numeri);
    r->herbosae_ante = r->numeri.herbosae;
    CREDO_AEQUALIS_I32 (r->numeri.graminis_renovata, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (auditor.auditor.auditae, ZEPHYRUM);
    si (serae)
    {
        CREDO_AEQUALIS_I32 (r->numeri.lacunae, ZEPHYRUM);
        r->herbosae_minimae = r->herbosae_ante;
        terrenum_tesserae_vestitum_ponere(t, VERUM);
    }
    alioquin
    {
        CREDO_VERUM (terrenum_tesserae_gramen_ponere(t, &mores, I));
    }
    r->quieta = _quiescere(t, x, z, o != NIHIL, r) && r->quieta;
    terrenum_tesserae_numeri(t, &r->numeri);
    r->auditae  = auditor.auditor.auditae;
    r->bis      = auditor.bis;
    CREDO_AEQUALIS_I32 (auditor.auditor.sine_statua, ZEPHYRUM);
    n = terrenum_tesserae_gramen_locatas(t, locatae,
        TERRENUM_TESSERAE_MAXIMAE);
    per (k = ZEPHYRUM; k < n; k++)
    {
        /* ordo sedium variat: summa, non catena */
        r->nota += _notam_statuae(ZEPHYRUM, &locatae[k]);
    }
    terrenum_tesserae_destruere(t);
    opifices_destruere(o);
}

interior vacuum
_sectio_gramen_lacunae (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("gramen lacunae",
        (memoriae_index)IV * MXXIV * MXXIV);
     TerrenumRegio r       = ambulator_regio(VII,
         TERRENUM_PLAGA_PINETUM);
    TerrenumPetrae petrae  = terrenum_petrae_ordinariae(VII);
         Renovatio prius;
         Renovatio sero;
         Renovatio filis;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    petrae.schistus        = 1.0f;
    petrae.fontes_obscuri  = VERUM;
    terrenum_petrae_regioni_dare(&petrae, &r);

    CREDO_GRADUS ("moles prius: gramen semel struitur");
    _renovationem_experiri(piscina, &r, &petrae, LACUNAE_X, LACUNAE_Z,
        FALSUM, ZEPHYRUM, &prius);
    CREDO_VERUM (prius.numeri.lacunae >= II);
    CREDO_MAIOR_I32 (prius.numeri.herbosae, ZEPHYRUM);
    CREDO_VERUM (prius.quieta);
    CREDO_AEQUALIS_I32 (prius.numeri.graminis_renovata, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (prius.auditae, ZEPHYRUM);

    CREDO_GRADUS ("gramen prius: tesserae lacunae semel renovantur");
    _renovationem_experiri(piscina, &r, &petrae, LACUNAE_X, LACUNAE_Z,
        VERUM,
        ZEPHYRUM, &sero);
    imprimere("    renovata %u, dimissa %u, herbosae %u -> %u\n",
        sero.numeri.graminis_renovata, sero.auditae,
        sero.herbosae_ante, sero.numeri.herbosae);
    CREDO_VERUM (sero.quieta);
    CREDO_AEQUALIS_I32 (sero.numeri.lacunae, prius.numeri.lacunae);
    CREDO_MAIOR_I32 (sero.numeri.graminis_renovata, ZEPHYRUM);
    /* lacuna una summum IV tesseras tangit */
    CREDO_MINOR_AUT_AEQUALIS_I32 (sero.numeri.graminis_renovata,
        IV * sero.numeri.lacunae);
    /* quidquid renovatum est vetus semel dimisit, nec plus */
    CREDO_AEQUALIS_I32 (sero.auditae, sero.numeri.graminis_renovata);
    /* tot tesserae quot renovationes: nulla bis */
    CREDO_AEQUALIS_I32 (sero.bis, ZEPHYRUM);

    CREDO_GRADUS ("gramen vetus manet dum novum paratur; finis idem");
    CREDO_AEQUALIS_I32 (sero.herbosae_minimae, sero.herbosae_ante);
    CREDO_AEQUALIS_I32 (sero.numeri.herbosae, prius.numeri.herbosae);
    CREDO_AEQUALIS_I32 (sero.numeri.graminis_triangula,
        prius.numeri.graminis_triangula);
    CREDO_AEQUALIS_I32 (sero.nota, prius.nota);

    CREDO_GRADUS ("in filis: idem, et semel");
    _renovationem_experiri(piscina, &r, &petrae, LACUNAE_X, LACUNAE_Z,
        VERUM, III,
        &filis);
    CREDO_VERUM (filis.quieta);
    CREDO_AEQUALIS_I32 (filis.numeri.graminis_renovata,
        sero.numeri.graminis_renovata);
    CREDO_AEQUALIS_I32 (filis.auditae, sero.auditae);
    CREDO_AEQUALIS_I32 (filis.bis, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (filis.herbosae_minimae, filis.herbosae_ante);
    CREDO_AEQUALIS_I32 (filis.nota, prius.nota);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "indicem", _sectio_index, NIHIL, NIHIL, NIHIL, NIHIL },
    { "structionem", _sectio_struere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "circa", _sectio_circa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "motum", _sectio_moveri, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ordinem", _sectio_ordo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rupes", _sectio_rupes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vestitas", _sectio_vestitae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aperturas", _sectio_aperturae, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "opifices", _sectio_opifices, NIHIL, NIHIL, NIHIL, NIHIL },
    { "saxa", _sectio_saxa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "arbores", _sectio_arbores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "radius", _sectio_radius, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gramen", _sectio_gramen, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gramen_lacunae", _sectio_gramen_lacunae, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "solum lene", _sectio_solum_lene, NIHIL, NIHIL, NIHIL, NIHIL },
    { "opera_soli", _sectio_opera_soli, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("terrenum_tesserae", SECTIONES);
}
