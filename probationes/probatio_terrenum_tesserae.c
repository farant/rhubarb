/* probatio_terrenum_tesserae.c - Probationes tesserarum soli
 * generati (terrenum_tesserae.h): quae struuntur, quae dimittuntur,
 * fenestra gressus, sumptus per vocatum.
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "statua.h"
#include "statua_pictura.h"
#include "mundus_solum.h"
#include "mundus.h"
#include "terrenum.h"
#include "terrenum_tesserae.h"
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
    TerrenumRegio r = terrenum_regio(II, TERRENUM_PLAGA_PINETUM);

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
       TerrenumRegio  r = terrenum_regio(II, TERRENUM_PLAGA_PINETUM);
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
       TerrenumRegio  r = terrenum_regio(II, TERRENUM_PLAGA_PINETUM);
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
       TerrenumRegio  r = terrenum_regio(II, TERRENUM_PLAGA_PINETUM);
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
       TerrenumRegio  r = terrenum_regio(II, TERRENUM_PLAGA_PALUS);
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
           TerrenumRegio r = terrenum_regio(II,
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

/* rupes VESTITAE: moles una per vocatum postquam solum structum est */
interior vacuum
_sectio_vestitae (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("tesserae vestitae",
        (memoriae_index)IV * MXXIV * MXXIV);
             TerrenumRegio r = terrenum_regio(VII,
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

hic_manens constans CredoSectio SECTIONES[] = {
    { "indicem", _sectio_index, NIHIL, NIHIL, NIHIL, NIHIL },
    { "structionem", _sectio_struere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "circa", _sectio_circa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "motum", _sectio_moveri, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ordinem", _sectio_ordo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rupes", _sectio_rupes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vestitas", _sectio_vestitae, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("terrenum_tesserae", SECTIONES);
}
