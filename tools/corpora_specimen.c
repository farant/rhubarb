/* tools/corpora_specimen.c - bin/corpora_specimen: duae formae et
 * tactus earum in pictura
 *
 * Demonstratio corporum rigidorum: corpora_forma.h (formae et moles) et
 * corpora_tactus.h (puncta, normalis, profunditas). Forma A in origine
 * stat, B quolibet loco et angulo ponitur. Fructus ut textus
 * imprimitur et, si petitur, ut PNG scribitur: solida pallida, costae
 * et tactus super ea ut per vitrum.
 *
 * Cum -scaena mundus totus (corpora.h) movetur: strues, acervus, saxa,
 * capsae. -series picturas octo per cursum scribit, -mensura tempus
 * graduum imprimit. -scaena clivus: saxa et dolia per latus collis quem
 * terrenum.h dat devolvuntur (corpora_clivus.h). -scaena articuli:
 * genera quinque articulorum (corpora_articuli.h), unus rumpitur.
 * -scaena regimen: fines, elastrum, impulsores eorum.
 * -scaena catenae: catena cum onere centuplo et pluteus, a laeva
 * iterati, a dextra exacte soluti (corpora_articuli.h, CURA MAIOR).
 *
 * Colores: A caerulea, B aurantia, puncta rubra, normalis (ab A ad B)
 * viridis.
 *
 * Usus: bin/corpora_specimen -usus. Fenestra nulla.
 */

/* <aedilis obiectum="build/fabrica/provenientia/corpora_specimen.c"/> */

#include "latina.h"
#include "corpora.h"
#include "corpora_articuli.h"
#include "corpora_clivus.h"
#include "corpora_forma.h"
#include "corpora_tactus.h"
#include "imago_png.h"
#include "imago_typus.h"
#include "opifices.h"
#include "piscina.h"
#include "provenientia.h"
#include "sors.h"
#include "statua.h"
#include "statua_pictura.h"
#include "statua_structor.h"
#include "stereometria.h"
#include "tempus.h"
#include "terrenum.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_corpora_specimen;

#define LATITUDO          960u
#define ALTITUDO          720u
#define RADIANTIA         0.017453292f    /* gradus unus */
#define CIRCULI           XVI
#define FILUM_RADIUS      0.008f
#define PUNCTUM_RADIUS    0.03f
#define SAGITTA           0.45f
#define PARIA_MENSA       CXXVIII
#define CORPORA_MAXIMA    8192u
#define PICTURAE_SERIEI   VIII

nomen structura {
    constans character* genus_a;
    constans character* genus_b;
    constans character* via;
    constans character* scaena;
    constans character* series;
                   i32  numerus;
                   i32  dormientia;
                   i32  gradus;
                   i32  fila;
                   b32  vigilia;
    StereometriaVector  locus;
    StereometriaVector  anguli;     /* gradus circa x, y, z */
                   f32  margo;
                   f32  gyrus;
                   f32  inclinatio;
                   f32  distantia;
                   i32  semen;
                   b32  mensura;
} Optiones;

interior integer
_usum_imprimere (
    vacuum)
{
    fprintf(stderr,
        "usus: bin/corpora_specimen [optiones]\n"
        "  -a FORMA -b FORMA   sphaera capsula cubus tabula"
        " cuneus saxum\n"
        "  -locus X Y Z        medium B (A in origine)\n"
        "  -anguli X Y Z       rotatio B, gradus circa x, tum y,"
        " tum z\n"
        "  -margo M            etiam formae proximae (ordinarie 0.02)\n"
        "  -semen N            saxa alia\n"
        "  -oculus G I D       gyrus, inclinatio, distantia\n"
        "  -imago VIA.png      picturam scribere\n"
        "  -mensura            tempus per par, omnia genera\n"
        "cum mundo toto:\n"
        "  -scaena NOMEN       strues acervus saxa capsae"
        " clivus articuli regimen catenae\n"
        "  -numerus N          corpora mobilia\n"
        "  -dormientia N       cubi in solo dormientes, praeterea\n"
        "  -gradus N           longitudo cursus (LX per secundam)\n"
        "  -fila N             operarii\n"
        "  -vigilia            nihil dormit\n"
        "  -series VIA         VIA-1.png .. VIA-8.png\n"
        "  -mensura            tempus graduum\n");
    redde II;
}


/* ==================================================
 * FORMAE
 * ================================================== */

/* FALSUM si titulus ignotus */
interior b32
_formam_facere (
    constans character* titulus,
                   i32  semen,
       CorporaConvexum* convexum,
          CorporaForma* forma)
{
    StereometriaVector p[XX];
                  Sors s;
                   i32 i;

    memset(convexum, ZEPHYRUM, magnitudo(*convexum));
    si (strcmp(titulus, "sphaera") == ZEPHYRUM)
    {
        *forma = corpora_forma_sphaera(stereometria_vector(0.0f, 0.0f,
            0.0f), 0.6f);
        redde VERUM;
    }
    si (strcmp(titulus, "capsula") == ZEPHYRUM)
    {
        *forma = corpora_forma_capsula(stereometria_vector(-0.7f, 0.0f,
            0.0f), stereometria_vector(0.7f, 0.0f, 0.0f), 0.3f);
        redde VERUM;
    }
    *forma = corpora_forma_convexum(convexum);
    si (strcmp(titulus, "cubus") == ZEPHYRUM)
    {
        redde corpora_convexum_capsa(stereometria_vector(0.5f, 0.5f,
            0.5f), convexum) == CORPORA_CONVEXUM_BONUM;
    }
    si (strcmp(titulus, "tabula") == ZEPHYRUM)
    {
        redde corpora_convexum_capsa(stereometria_vector(1.4f, 0.15f,
            1.0f), convexum) == CORPORA_CONVEXUM_BONUM;
    }
    si (strcmp(titulus, "cuneus") == ZEPHYRUM)
    {
        per (i = ZEPHYRUM; i < VI; i++)
        {
            p[i] = stereometria_vector(i % III == I ? 0.8f : -0.8f,
                i % III == II ? 0.5f : -0.3f, i < III ? -0.5f : 0.5f);
        }
        redde corpora_convexum_struere(p, VI, convexum)
            == CORPORA_CONVEXUM_BONUM;
    }
    si (strcmp(titulus, "saxum") != ZEPHYRUM)
    {
        redde FALSUM;
    }
    sors_seminare(&s, (i64)semen, ZEPHYRUM);
    per (i = ZEPHYRUM; i < XX; i++)
    {
        p[i].x  = sors_f32(&s) * 2.0f - 1.0f;
        p[i].y  = sors_f32(&s) * 2.0f - 1.0f;
        p[i].z  = sors_f32(&s) * 2.0f - 1.0f;
        p[i]    = stereometria_normalizare(p[i]);
        p[i].x  *= 0.9f;
        p[i].y  *= 0.6f;
        p[i].z  *= 0.7f;
    }
    redde corpora_convexum_struere(p, XX, convexum)
        == CORPORA_CONVEXUM_BONUM;
}

interior CorporaSitus
_situs_ex_optionibus (
    constans Optiones* o)
{
             CorporaSitus situs;
    StereometriaQuaternio x;
    StereometriaQuaternio y;
    StereometriaQuaternio z;

    x = stereometria_quaternio_ex_axe(stereometria_vector(1.0f, 0.0f,
        0.0f), o->anguli.x * RADIANTIA);
    y = stereometria_quaternio_ex_axe(stereometria_vector(0.0f, 1.0f,
        0.0f), o->anguli.y * RADIANTIA);
    z = stereometria_quaternio_ex_axe(stereometria_vector(0.0f, 0.0f,
        1.0f), o->anguli.z * RADIANTIA);
    situs.positio  = o->locus;
    situs.versio   = stereometria_quaternio_normalizare(
        stereometria_quaternio_multiplicare(z,
        stereometria_quaternio_multiplicare(y, x)));
    redde situs;
}


/* ==================================================
 * PICTURA
 * ================================================== */

/* punctum globi: gradus latitudinis i, circuli k; axis = u */
interior StereometriaVector
_globi_punctum (
    StereometriaVector centrum,
    StereometriaVector u,
                   f32 radius,
                   i32 i,
                   i32 k)
{
    StereometriaVector v = stereometria_normalizare(stereometria_crux(u,
        fabs((f64)u.y) < 0.9 ? stereometria_vector(0.0f, 1.0f, 0.0f)
        : stereometria_vector(1.0f, 0.0f, 0.0f)));
    StereometriaVector w = stereometria_crux(u, v);
                   f64 a = 3.14159265 * (f64)i / (f64)(CIRCULI / II);
                   f64 b = 6.28318531 * (f64)k / (f64)CIRCULI;
    StereometriaVector p = stereometria_scalare(u, (f32)cos(a));

    p = stereometria_addere(p, stereometria_scalare(v, (f32)(sin(a)
        * cos(b))));
    p = stereometria_addere(p, stereometria_scalare(w, (f32)(sin(a)
        * sin(b))));
    redde stereometria_addere(centrum, stereometria_scalare(p, radius));
}

interior vacuum
_globum_addere (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  centrum,
    StereometriaVector  axis,
                   f32  radius)
{
    i32 i;
    i32 k;

    per (i = ZEPHYRUM; i < CIRCULI / II; i++)
    {
        per (k = ZEPHYRUM; k < CIRCULI; k++)
        {
            StereometriaVector a = _globi_punctum(centrum, axis, radius,
                i, k);
            StereometriaVector b = _globi_punctum(centrum, axis, radius,
                i, k + I);
            StereometriaVector c = _globi_punctum(centrum, axis, radius,
                i + I, k);
            StereometriaVector d = _globi_punctum(centrum, axis, radius,
                i + I, k + I);

            si (i > ZEPHYRUM)
            {
                statua_structor_triangulum(s, materia, a, b, c, centrum,
                    NIHIL);
            }
            si (i + I < CIRCULI / II)
            {
                statua_structor_triangulum(s, materia, b, d, c, centrum,
                    NIHIL);
            }
        }
    }
}

interior vacuum
_filum_addere (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
                   f32  radius)
{
    statua_structor_tubus(s, materia, a, radius, b, radius, VI, 0.0f,
        1.0f, VERUM);
}

/* forma ut solidum (@solida) aut ut costae eius */
interior vacuum
_formam_pingere (
           StatuaStructor* s,
                      s32  materia,
    constans CorporaForma* forma,
    constans CorporaSitus* situs,
                      b32  solida)
{
    constans CorporaConvexum* c = forma->convexum;
          StereometriaVector  a;
          StereometriaVector  b;
          StereometriaVector  u;
                         i32  i;
                         i32  k;

    si (c)
    {
        per (i = ZEPHYRUM; !solida && i < c->costarum; i++)
        {
            _filum_addere(s, materia, corpora_situs_punctum(situs,
                c->anguli[c->costae[i].a]), corpora_situs_punctum(situs,
                c->anguli[c->costae[i].b]), FILUM_RADIUS);
        }
        per (i = ZEPHYRUM; solida && i < c->facierum; i++)
        {
            constans i8* orae = &c->orae[c->facies[i].initium];

            per (k = I; k + I < (i32)c->facies[i].numerus; k++)
            {
                statua_structor_triangulum(s, materia,
                    corpora_situs_punctum(situs,
                    c->anguli[orae[ZEPHYRUM]]),
                    corpora_situs_punctum(situs, c->anguli[orae[k]]),
                    corpora_situs_punctum(situs,
                    c->anguli[orae[k + I]]),
                    corpora_situs_punctum(situs, c->medium), NIHIL);
            }
        }
        redde;
    }
    a = corpora_situs_punctum(situs, forma->a);
    b = corpora_situs_punctum(situs, forma->b);
    u = forma->genus == CORPORA_CAPSULA ? stereometria_normalizare(
        stereometria_subtrahere(b, a)) : stereometria_vector(0.0f, 1.0f,
        0.0f);
    si (solida)
    {
        _globum_addere(s, materia, a, u, forma->radius);
        si (forma->genus == CORPORA_CAPSULA)
        {
            _globum_addere(s, materia, b, u, forma->radius);
            statua_structor_tubus(s, materia, a, forma->radius, b,
                forma->radius, XXIV, 0.0f, 1.0f, FALSUM);
        }
        redde;
    }
    /* circulus aequatoris in utroque capite, axis inter ea */
    per (i = ZEPHYRUM; i < CIRCULI; i++)
    {
        _filum_addere(s, materia, _globi_punctum(a, u, forma->radius,
            CIRCULI / IV, i), _globi_punctum(a, u, forma->radius,
            CIRCULI / IV, i + I), FILUM_RADIUS);
        si (forma->genus == CORPORA_CAPSULA)
        {
            _filum_addere(s, materia, _globi_punctum(b, u,
                forma->radius, CIRCULI / IV, i), _globi_punctum(b, u,
                forma->radius, CIRCULI / IV, i + I), FILUM_RADIUS);
            si (i % IV == ZEPHYRUM)
            {
                _filum_addere(s, materia, _globi_punctum(a, u,
                    forma->radius, CIRCULI / IV, i), _globi_punctum(b,
                    u, forma->radius, CIRCULI / IV, i), FILUM_RADIUS);
            }
        }
    }
}

interior b32
_statuam_pingere (
              StatuaStructor* s,
       constans StatuaOculus* oculus,
         StatuaScaenaPictura* pictura,
                     Piscina* piscina)
{
          StatuaLocata  locata;
    StereometriaMatrix* matrices;
                Statua* statua;

    statua = statua_structor_finire(s);
    si (!statua)
    {
        redde FALSUM;
    }
    matrices = (StereometriaMatrix*)piscina_allocare(piscina,
        statua->nodorum * magnitudo(StereometriaMatrix));
    si (!matrices)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, matrices);
    memset(&locata, ZEPHYRUM, magnitudo(locata));
    locata.statua    = statua;
    locata.matrices  = matrices;
    locata.locatio   = stereometria_identitas();
    redde statua_scaenam_pingere_oculo(&locata, I, oculus, LATITUDO,
        ALTITUDO, pictura, piscina);
}

/* pictura solidorum pallida, fila et tactus super eam */
interior b32
_picturam_scribere (
         constans Optiones* o,
     constans CorporaForma* fa,
     constans CorporaSitus* sa,
     constans CorporaForma* fb,
     constans CorporaSitus* sb,
    constans CorporaTactus* t,
                   Piscina* piscina)
{
         StatuaStructor* solida;
         StatuaStructor* fila;
    StatuaScaenaPictura  infra;
    StatuaScaenaPictura  supra;
           StatuaOculus  oculus;
     StereometriaVector  meta;
                  Imago  imago;
                    s32  materiae[IV];
                    i32  i;

    solida  = statua_structor_creare(piscina);
    fila    = statua_structor_creare(piscina);
    si (!solida || !fila)
    {
        redde FALSUM;
    }
    _formam_pingere(solida, statua_structor_materia(solida, 90.0f,
        140.0f, 210.0f, VERUM), fa, sa, VERUM);
    _formam_pingere(solida, statua_structor_materia(solida, 230.0f,
        150.0f, 70.0f, VERUM), fb, sb, VERUM);
    materiae[ZEPHYRUM]  = statua_structor_materia(fila, 20.0f, 60.0f,
        150.0f, VERUM);
    materiae[I]         = statua_structor_materia(fila, 170.0f, 80.0f,
        0.0f, VERUM);
    materiae[II]        = statua_structor_materia(fila, 220.0f, 0.0f,
        30.0f, VERUM);
    materiae[III]       = statua_structor_materia(fila, 0.0f, 130.0f,
        40.0f, VERUM);
    _formam_pingere(fila, materiae[ZEPHYRUM], fa, sa, FALSUM);
    _formam_pingere(fila, materiae[I], fb, sb, FALSUM);
    per (i = ZEPHYRUM; i < t->punctorum; i++)
    {
        StereometriaVector p = t->puncta[i].locus;
        StereometriaVector q = stereometria_addere(p,
            stereometria_scalare(t->normalis, SAGITTA));

        _globum_addere(fila, materiae[II], p, stereometria_vector(0.0f,
            1.0f, 0.0f), PUNCTUM_RADIUS);
        _filum_addere(fila, materiae[III], p, q, FILUM_RADIUS * 1.5f);
        statua_structor_tubus(fila, materiae[III], q, 0.04f,
            stereometria_addere(q, stereometria_scalare(t->normalis,
            0.12f)), 0.0f, XII, 0.0f, 1.0f, VERUM);
    }
    meta                = stereometria_scalare(sb->positio, 0.5f);
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    oculus.gyrus        = o->gyrus;
    oculus.inclinatio   = o->inclinatio;
    oculus.campus       = 35.0f;
    oculus.prope        = 0.05f;
    oculus.illuminatum  = VERUM;
    oculus.locus        = stereometria_subtrahere(meta,
        stereometria_scalare(statua_oculi_axis(o->gyrus,
        o->inclinatio), o->distantia));
    si (   !_statuam_pingere(solida, &oculus, &infra, piscina)
        || !_statuam_pingere(fila, &oculus, &supra, piscina))
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < LATITUDO * ALTITUDO; i++)
    {
        i32 k;

        per (k = ZEPHYRUM; k < III; k++)
        {
            i32 pallida = (i32)infra.rgba[i * IV + k] * II / V
                + 255u * III / V;

            infra.rgba[i * IV + k] = supra.tectum[i] != ZEPHYRUM
                ? supra.rgba[i * IV + k] : (i8)pallida;
        }
    }
    imago.pixela    = infra.rgba;
    imago.latitudo  = LATITUDO;
    imago.altitudo  = ALTITUDO;
    redde imago_png_scribere(&imago, o->via, piscina).successus;
}


/* ==================================================
 * MENSURA
 * ================================================== */

/* tempus per par, medium multorum situum; cum memoria et sine ea */
interior vacuum
_tempora_imprimere (
    i32 semen)
{
    hic_manens constans character* TITULI[] = { "sphaera", "capsula",
        "cubus", "saxum" };
      hic_manens CorporaConvexum convexa[IV];
                    CorporaForma formae[IV];
            CorporaTactusMemoria memoriae[PARIA_MENSA];
                    CorporaSitus situs[PARIA_MENSA];
                    CorporaSitus origo = corpora_situs_identitas();
                            Sors s;
                             i32 i;
                             i32 k;
                             i32 m;
                             i32 n;

    sors_seminare(&s, (i64)semen, I);
    per (i = ZEPHYRUM; i < IV; i++)
    {
        _formam_facere(TITULI[i], semen, &convexa[i], &formae[i]);
    }
    imprimere("saxum: anguli %u, facies %u, costae %u\n",
        convexa[III].angulorum, convexa[III].facierum,
        convexa[III].costarum);
    imprimere("%-10s %-10s %10s %14s %14s\n", "A", "B", "tangunt %",
        "ns sine mem.", "ns cum mem.");
    per (i = ZEPHYRUM; i < IV; i++)
    {
        per (k = i; k < IV; k++)
        {
            f64 tempora[II];
            i32 tangunt    = ZEPHYRUM;
            i32 circuitus  = i < II ? 4000u : 400u;

            per (m = ZEPHYRUM; m < PARIA_MENSA; m++)
            {
                situs[m].positio.x = sors_f32(&s) * 2.0f - 1.0f;
                situs[m].positio.y = sors_f32(&s) * 2.0f - 1.0f;
                situs[m].positio.z = sors_f32(&s) * 2.0f - 1.0f;
                situs[m].positio   = stereometria_scalare(
                    stereometria_normalizare(situs[m].positio), 1.05f);
                situs[m].versio.x = sors_f32(&s) * 2.0f - 1.0f;
                situs[m].versio.y = sors_f32(&s) * 2.0f - 1.0f;
                situs[m].versio.z = sors_f32(&s) * 2.0f - 1.0f;
                situs[m].versio.w = 0.5f;
                situs[m].versio    = stereometria_quaternio_normalizare(
                    situs[m].versio);
            }
            memset(memoriae, ZEPHYRUM, magnitudo(memoriae));
            per (n = ZEPHYRUM; n < II; n++)
            {
                f64 initium = tempus_nunc();
                i32 c;

                per (c = ZEPHYRUM; c < circuitus; c++)
                {
                    per (m = ZEPHYRUM; m < PARIA_MENSA; m++)
                    {
                        CorporaTactus t;

                        tangunt += corpora_tactus_quaerere(&formae[i],
                            &origo, &formae[k], &situs[m], 0.02f,
                            n == I ? &memoriae[m] : NIHIL, &t) ? I
                            : ZEPHYRUM;
                    }
                }
                tempora[n] = (tempus_nunc() - initium) * 1.0e9
                    / ((f64)circuitus * (f64)PARIA_MENSA);
            }
            imprimere("%-10s %-10s %10.0f %14.0f %14.0f\n", TITULI[i],
                TITULI[k], 50.0 * (f64)tangunt / ((f64)circuitus
                * (f64)PARIA_MENSA), tempora[ZEPHYRUM], tempora[I]);
        }
    }
}


/* ==================================================
 * SCAENAE
 * ================================================== */

/* mundus una pictura: corpus quodque colore formae, in strue alterno */
interior b32
_mundum_pingere (
                  constans Optiones* o,
             constans CorporaMundus* mundus,
          constans CorporaManubrium* corpora,
              constans CorporaForma* formae,
                       constans i32* genera,
 constans CorporaArticulusManubrium* articuli,
                                i32  articulorum,
                                b32  strues,
                                i32  numerus,
                 constans character* via)
{
     hic_manens constans f32 COLORES[VI][III] = {
        { 210.0f, 120.0f, 70.0f }, { 120.0f, 130.0f, 140.0f },
        { 80.0f, 150.0f, 200.0f }, { 200.0f, 90.0f, 120.0f },
        { 150.0f, 110.0f, 70.0f }, { 110.0f, 170.0f, 90.0f } };
                Piscina* piscina = piscina_generare_dynamicum(
                    "pictura_mundi", M * M);
         StatuaStructor* s;
    StatuaScaenaPictura  pictura;
           StatuaOculus  oculus;
                  Imago  imago;
                    s32  materiae[VII];
                    i32  i;
                    b32  bene;

    s = piscina ? statua_structor_creare(piscina) : NIHIL;
    si (!s)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < VI; i++)
    {
        materiae[i] = statua_structor_materia(s, COLORES[i][ZEPHYRUM],
            COLORES[i][I], COLORES[i][II], VERUM);
    }
    materiae[VI] = statua_structor_materia(s, 190.0f, 190.0f, 180.0f,
        VERUM);
    statua_structor_triangulum(s, materiae[VI],
        stereometria_vector(-9.0f, 0.0f, -9.0f),
        stereometria_vector(-9.0f, 0.0f, 9.0f),
        stereometria_vector(9.0f, 0.0f, 9.0f),
        stereometria_vector(0.0f, -1.0f, 0.0f), NIHIL);
    statua_structor_triangulum(s, materiae[VI],
        stereometria_vector(-9.0f, 0.0f, -9.0f),
        stereometria_vector(9.0f, 0.0f, 9.0f),
        stereometria_vector(9.0f, 0.0f, -9.0f),
        stereometria_vector(0.0f, -1.0f, 0.0f), NIHIL);
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        CorporaSitus situs = corpora_situs(mundus, corpora[i]);

        _formam_pingere(s, materiae[strues ? i % VI : genera[i]],
            &formae[genera[i]], &situs, VERUM);
    }
    per (i = ZEPHYRUM; i < articulorum; i++)
    {
        CorporaArticulusStatus status;
                  CorporaForma signum;
                  CorporaSitus situs = corpora_situs_identitas();

        si (!corpora_articulum_legere(mundus, articuli[i], &status))
        {
            perge;
        }
        /* globus et intervallum: funis; ceteri: nodus */
        signum = status.genus == CORPORA_ARTICULUS_GLOBUS
            ? corpora_forma_capsula(status.locus_a, corpora_situs(
            mundus, status.b).positio, 0.03f)
            : status.genus == CORPORA_ARTICULUS_INTERVALLUM
            ? corpora_forma_capsula(status.locus_a, status.locus_b,
            0.03f)
            : corpora_forma_sphaera(status.locus_b, 0.08f);
        _formam_pingere(s, materiae[V], &signum, &situs, VERUM);
    }
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    oculus.gyrus        = o->gyrus;
    oculus.inclinatio   = o->inclinatio;
    oculus.campus       = 35.0f;
    oculus.prope        = 0.05f;
    oculus.illuminatum  = VERUM;
    oculus.locus        = stereometria_subtrahere(
        stereometria_vector(0.0f, o->distantia * 0.17f, 0.0f),
        stereometria_scalare(statua_oculi_axis(o->gyrus,
        o->inclinatio), o->distantia));
    bene = _statuam_pingere(s, &oculus, &pictura, piscina);
    imago.pixela = pictura.rgba;
    imago.latitudo = LATITUDO;
    imago.altitudo = ALTITUDO;
    bene = bene && imago_png_scribere(&imago, via, piscina).successus;
    piscina_destruere(piscina);
    redde bene;
}

interior integer
_tempora_comparare (
    constans vacuum* a,
    constans vacuum* b)
{
    f64 x = *(constans f64*)a;
    f64 y = *(constans f64*)b;

    redde (x > y) - (x < y);
}

/* Redde: exitus processus */
interior integer
_scaenam_currere (
    constans Optiones* o)
{
    hic_manens CorporaConvexum convexa[VI];
   hic_manens CorporaManubrium corpora[CORPORA_MAXIMA];
                hic_manens i32 genera[CORPORA_MAXIMA];
                CorporaForma  formae[VI];
            CorporaCapacitas  capacitas = corpora_capacitas_ordinaria();
                CorporaMores  mores = corpora_mores_ordinarii();
              CorporaMateria  materia = corpora_materia_ordinaria();
               CorporaNumeri  numeri;
             CorporaConvexum  solum;
                CorporaForma  forma_soli;
                CorporaSitus  situs = corpora_situs_identitas();
            CorporaManubrium  corpus;
               CorporaMundus* mundus;
                     Piscina* piscina;
                    Opifices* opifices = NIHIL;
                         f64* tempora;
                         f64  summa   = 0.0;
                         i32  latus   = I;
                         i32  pictae  = ZEPHYRUM;
                        Sors  s;
                         i32  i;
                         i32  strues = strcmp(o->scaena, "strues")
                             == ZEPHYRUM ? I : ZEPHYRUM;

    si (   (!strues && strcmp(o->scaena, "acervus") != ZEPHYRUM
        && strcmp(o->scaena, "saxa") != ZEPHYRUM
        && strcmp(o->scaena, "capsae") != ZEPHYRUM)
        || o->numerus > CORPORA_MAXIMA / II
        || o->dormientia > CORPORA_MAXIMA || o->gradus == ZEPHYRUM)
    {
        redde _usum_imprimere();
    }
    sors_seminare(&s, (i64)o->semen, II);
    corpora_convexum_capsa(stereometria_vector(0.4f, 0.4f, 0.4f),
        &convexa[ZEPHYRUM]);
    _formam_facere("saxum", o->semen, &convexa[I], &formae[I]);
    formae[II]   = corpora_forma_sphaera(stereometria_vector(0.0f, 0.0f,
        0.0f), 0.4f);
    formae[III]  = corpora_forma_capsula(stereometria_vector(-0.35f,
        0.0f, 0.0f), stereometria_vector(0.35f, 0.0f, 0.0f), 0.25f);
    _formam_facere("cuneus", o->semen, &convexa[IV], &formae[IV]);
    corpora_convexum_capsa(stereometria_vector(0.7f, 0.15f, 0.35f),
        &convexa[V]);
    formae[ZEPHYRUM]  = corpora_forma_convexum(&convexa[ZEPHYRUM]);
    formae[V]         = corpora_forma_convexum(&convexa[V]);

    capacitas.corpora  = CORPORA_MAXIMA * II;
    capacitas.formae   = CORPORA_MAXIMA * II;
    capacitas.tactus   = 65536u;
    si (o->vigilia)
    {
        mores.quies_velocitas = 0.0f;
    }
    piscina  = piscina_generare_dynamicum("corpora_scaena", M * M);
    mundus   = piscina ? corpora_creare(piscina, &capacitas, &mores)
        : NIHIL;
    tempora  = piscina ? (f64*)piscina_allocare(piscina, o->gradus
        * magnitudo(f64)) : NIHIL;
    si (!mundus || !tempora)
    {
        fprintf(stderr, "corpora_specimen: memoria deficit\n");
        redde I;
    }
    si (o->fila > ZEPHYRUM)
    {
        opifices = opifices_creare((s32)o->fila, piscina);
    }
    corpora_convexum_capsa(stereometria_vector(200.0f, 1.0f, 200.0f),
        &solum);
    forma_soli       = corpora_forma_convexum(&solum);
    situs.positio.y  = -1.0f;
    corpus           = corpora_addere(mundus, CORPORA_FIXUM, &situs);
    corpora_formam_addere(mundus, corpus, &forma_soli, NIHIL, NIHIL);

    /* dormientia longe a ceteris, donec quiescant currunt */
    per (i = ZEPHYRUM; i < o->dormientia; i++)
    {
        situs.positio = stereometria_vector(40.0f + (f32)(i % C),
            0.4f, (f32)(i / C) - 25.0f);
        corpus = corpora_addere(mundus, CORPORA_MOBILE, &situs);
        corpora_formam_addere(mundus, corpus, &formae[ZEPHYRUM], NIHIL,
            NIHIL);
    }
    si (o->dormientia > ZEPHYRUM)
    {
        per (i = ZEPHYRUM; i < LX; i++)
        {
            corpora_gradi(mundus, NIHIL);
        }
    }

    /* figura acervi: altior quam latior non fit */
    dum (latus * latus * latus < o->numerus * II)
    {
        latus++;
    }
    materia.volutatio = 0.01f;
    per (i = ZEPHYRUM; i < o->numerus; i++)
    {
        genera[i]  = ZEPHYRUM;
        situs      = corpora_situs_identitas();
        si (strues)
        {
            situs.positio.y = 0.4f + 0.81f * (f32)i;
        }
        alioquin
        {
            genera[i] = strcmp(o->scaena, "saxa") == ZEPHYRUM ? I
                : strcmp(o->scaena, "capsae") == ZEPHYRUM ? ZEPHYRUM
                : sors_intra(&s, VI);
            situs.positio.x = ((f32)(i % latus) - (f32)(latus - I)
                * 0.5f) * 1.3f + sors_f32(&s) * 0.2f;
            situs.positio.y = 1.0f + (f32)(i / (latus * latus)) * 1.3f;
            situs.positio.z = ((f32)(i / latus % latus) - (f32)(latus
                - I) * 0.5f) * 1.3f + sors_f32(&s) * 0.2f;
            situs.versio.x = sors_f32(&s) - 0.5f;
            situs.versio.y = sors_f32(&s) - 0.5f;
            situs.versio.z = sors_f32(&s) - 0.5f;
            situs.versio    = stereometria_quaternio_normalizare(
                situs.versio);
        }
        corpora[i] = corpora_addere(mundus, CORPORA_MOBILE, &situs);
        corpora_formam_addere(mundus, corpora[i], &formae[genera[i]],
            NIHIL, &materia);
    }

    per (i = ZEPHYRUM; i < o->gradus; i++)
    {
        si (   o->series && i * (PICTURAE_SERIEI - I) >= pictae
            * (o->gradus - I))
        {
            character via[1024];

            sprintf(via, "%.1000s-%u.png", o->series, ++pictae);
            si (!_mundum_pingere(o, mundus, corpora, formae, genera,
                NIHIL, ZEPHYRUM, (b32)strues, o->numerus, via))
            {
                fprintf(stderr, "corpora_specimen: imago '%s' scribi "
                    "non potest\n", via);
                redde I;
            }
            imprimere("imago: %s (gradus %u)\n", via, i);
        }
        tempora[i] = tempus_nunc();
        corpora_gradi(mundus, opifices);
        tempora[i] = (tempus_nunc() - tempora[i]) * 1000.0;
    }
    corpora_numeri(mundus, &numeri);
    imprimere("%s: mobilia %u, vigilant %u, paria %u, tangunt %u, "
        "insulae %u (maxima %u), omissa %u, digestum %08x\n",
        o->scaena, o->numerus, numeri.vigilantia, numeri.paria,
        numeri.tangentia, numeri.insulae, numeri.insula_maxima,
        numeri.paria_omissa, corpora_digestum(mundus));
    si (o->mensura)
    {
        /* prima pars cadit: ultima dimidia pars cursus numeratur */
        i32 dimidium  = o->gradus / II;
        i32 numerus   = o->gradus - dimidium;

        per (i = dimidium; i < o->gradus; i++)
        {
            summa += tempora[i];
        }
        qsort(tempora + dimidium, numerus, magnitudo(f64),
            _tempora_comparare);
        imprimere("ms per gradum: medium %.3f, medianum %.3f, 95%% "
            "%.3f, maximum %.3f (fila %u)\n", summa / (f64)numerus,
            tempora[dimidium + numerus / II], tempora[dimidium + numerus
            * XCV / C], tempora[o->gradus - I], o->fila);
    }
    si (opifices)
    {
        opifices_destruere(opifices);
    }
    piscina_destruere(piscina);
    redde ZEPHYRUM;
}


/* ==================================================
 * CLIVUS
 * ================================================== */

#define CLIVI_COLUMNAE   49u       /* nodi: cella I metri */
#define CLIVI_ORDINES    97u
#define CLIVI_GRADUS     256.0f    /* altitudo ad 1/256 metri redacta */
#define CLIVI_CORPORA    CCLVI
#define CLIVI_FORMAE     IV
#define CLIVI_REGIO      800

nomen structura {
    s16 numeri[CLIVI_COLUMNAE * CLIVI_ORDINES];
     i8 genera[(CLIVI_COLUMNAE - I) * (CLIVI_ORDINES - I)];
} Collis;

/* locus terrae: columna trans clivum, ordo deorsum secundum @versus */
interior f32
_altitudo_terrae (
    constans TerrenumRegio* regio,
                       s32  x,
                       s32  z,
                       i32  versus,
                       f32  trans,
                       f32  deorsum)
{
    hic_manens constans f32 AXES[IV][II] = {
        { 1.0f, 0.0f }, { 0.0f, 1.0f }, { -1.0f, 0.0f }, { 0.0f, -1.0f }
    };
    f32 d_x = AXES[versus][ZEPHYRUM];
    f32 d_z = AXES[versus][I];

    redde terrenum_altitudo(regio, (f32)x + d_x * deorsum + d_z * trans,
        (f32)z + d_z * deorsum - d_x * trans);
}

/* quantum latus collis in LXIV metris descendat; sine rupibus et sine
 * locis ubi iterum ascendit, aliter negativum */
interior f32
_lapsus_clivi (
    constans TerrenumRegio* regio,
                       s32  x,
                       s32  z,
                       i32  versus)
{
    f32 summa = 0.0f;
    s32 trans;
    s32 k;

    per (trans = -XII; trans <= XII; trans += VI)
    {
        f32 prior = _altitudo_terrae(regio, x, z, versus, (f32)trans,
            -8.0f);

        per (k = -IV; k <= LXIV; k += IV)
        {
            f32 h = _altitudo_terrae(regio, x, z, versus, (f32)trans,
                (f32)k);

            si (h > prior + 0.2f || h < prior - 3.4f)
            {
                redde -1.0f;
            }
            summa += prior - h;
            prior = h;
        }
    }
    redde summa / 5.0f;
}

/* collem quaerit cuius latus longissime descendit, et ad numeros
 * integros redigit: inde ubique eadem bita */
interior vacuum
_collem_legere (
       i32  semen,
    Collis* collis)
{
    TerrenumRegio regio = terrenum_regio(semen, TERRENUM_PLAGA_PINETUM);
              f32 optima = -1.0e6f;
              s32 b_x = ZEPHYRUM;
              s32 b_z = ZEPHYRUM;
              i32 b = ZEPHYRUM;
              f32 summa;
              s32 x;
              s32 z;
              i32 i;
              i32 k;

    per (z = -(s32)CLIVI_REGIO; z <= (s32)CLIVI_REGIO; z += XVI)
    {
        per (x = -(s32)CLIVI_REGIO; x <= (s32)CLIVI_REGIO; x += XVI)
        {
            per (i = ZEPHYRUM; i < IV; i++)
            {
                f32 lapsus = _lapsus_clivi(&regio, x, z, i);

                si (lapsus > optima)
                {
                    optima  = lapsus;
                    b_x     = x;
                    b_z     = z;
                    b       = i;
                }
            }
        }
    }
    summa = _altitudo_terrae(&regio, b_x, b_z, b, 0.0f, 0.0f);
    imprimere("collis: (%d, %d) versus %u, descendit %.1f m in LXIV\n",
        b_x, b_z, b, (f64)optima);
    per (k = ZEPHYRUM; k < CLIVI_ORDINES; k++)
    {
        per (i = ZEPHYRUM; i < CLIVI_COLUMNAE; i++)
        {
            f64 h = floor((f64)((_altitudo_terrae(&regio, b_x, b_z, b,
                (f32)i - 24.0f, (f32)k - 12.0f) - summa)
                * CLIVI_GRADUS) + 0.5);

            h = h < -32767.0 ? -32767.0 : h > 32767.0 ? 32767.0 : h;
            collis->numeri[k * CLIVI_COLUMNAE + i] = (s16)h;
        }
    }
    /* genus I: petra, ubi cella ardua est */
    per (k = ZEPHYRUM; k < CLIVI_ORDINES - I; k++)
    {
        per (i = ZEPHYRUM; i < CLIVI_COLUMNAE - I; i++)
        {
            constans s16* p = &collis->numeri[k * CLIVI_COLUMNAE + i];
                     s32  d_x = p[I] - p[ZEPHYRUM];
                     s32  d_z = p[CLIVI_COLUMNAE] - p[ZEPHYRUM];

            collis->genera[k * (CLIVI_COLUMNAE - I) + i] = (i8)(
                d_x * d_x + d_z * d_z
                    > (s32)(CLIVI_GRADUS * CLIVI_GRADUS * 0.8f)
                ? I : ZEPHYRUM);
        }
    }
}

interior StereometriaVector
_collis_nodus (
    constans Collis* collis,
                i32  columna,
                i32  ordo)
{
    redde stereometria_vector((f32)columna - 24.0f, (f32)collis->numeri[
        ordo * CLIVI_COLUMNAE + columna] / CLIVI_GRADUS, (f32)ordo);
}

interior b32
_clivum_pingere (
             constans Optiones* o,
               constans Collis* collis,
        constans CorporaMundus* mundus,
     constans CorporaManubrium* corpora,
         constans CorporaForma* formae,
            constans character* via)
{
     hic_manens constans f32 COLORES[CLIVI_FORMAE][III] = {
        { 165.0f, 165.0f, 172.0f }, { 130.0f, 132.0f, 142.0f },
        { 190.0f, 60.0f, 45.0f }, { 215.0f, 165.0f, 60.0f } };
                Piscina* piscina = piscina_generare_dynamicum(
                    "pictura_clivi", M * M);
         StatuaStructor* s;
    StatuaScaenaPictura  pictura;
           StatuaOculus  oculus;
                  Imago  imago;
                    s32  materiae[CLIVI_FORMAE];
                    s32  soli[IV];
                    i32  i;
                    i32  k;
                    b32  bene;

    s = piscina ? statua_structor_creare(piscina) : NIHIL;
    si (!s)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < CLIVI_FORMAE; i++)
    {
        materiae[i] = statua_structor_materia(s, COLORES[i][ZEPHYRUM],
            COLORES[i][I], COLORES[i][II], VERUM);
    }
    soli[ZEPHYRUM]  = statua_structor_materia(s, 215.0f, 228.0f, 170.0f,
        VERUM);
    soli[I]         = statua_structor_materia(s, 200.0f, 215.0f, 155.0f,
        VERUM);
    soli[II]        = statua_structor_materia(s, 222.0f, 210.0f, 195.0f,
        VERUM);
    soli[III]       = statua_structor_materia(s, 210.0f, 198.0f, 182.0f,
        VERUM);
    per (k = ZEPHYRUM; k < CLIVI_ORDINES - I; k++)
    {
        per (i = ZEPHYRUM; i < CLIVI_COLUMNAE - I; i++)
        {
            StereometriaVector a = _collis_nodus(collis, i, k);
            StereometriaVector b = _collis_nodus(collis, i + I, k);
            StereometriaVector c = _collis_nodus(collis, i + I, k + I);
            StereometriaVector d = _collis_nodus(collis, i, k + I);
            StereometriaVector infra = a;
                           s32 m = soli[(i + k) % II + (collis->genera[k
                               * (CLIVI_COLUMNAE - I) + i] ? II
                               : ZEPHYRUM)];

            infra.y -= 50.0f;
            /* diagonalis eadem ac in corpora_clivus */
            si (fabs((f64)(a.y - c.y)) <= fabs((f64)(b.y - d.y)))
            {
                statua_structor_triangulum(s, m, a, b, c, infra, NIHIL);
                statua_structor_triangulum(s, m, a, c, d, infra, NIHIL);
            }
            alioquin
            {
                statua_structor_triangulum(s, m, a, b, d, infra, NIHIL);
                statua_structor_triangulum(s, m, b, c, d, infra, NIHIL);
            }
        }
    }
    per (i = ZEPHYRUM; i < o->numerus; i++)
    {
        CorporaSitus situs = corpora_situs(mundus, corpora[i]);

        _formam_pingere(s, materiae[i % CLIVI_FORMAE],
            &formae[i % CLIVI_FORMAE], &situs, VERUM);
    }
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    oculus.gyrus        = o->gyrus;
    oculus.inclinatio   = o->inclinatio;
    oculus.campus       = 35.0f;
    oculus.prope        = 0.05f;
    oculus.illuminatum  = VERUM;
    oculus.locus        = stereometria_subtrahere(_collis_nodus(collis,
        XXIV, XL), stereometria_scalare(statua_oculi_axis(o->gyrus,
        o->inclinatio), o->distantia));
    bene = _statuam_pingere(s, &oculus, &pictura, piscina);
    imago.pixela = pictura.rgba;
    imago.latitudo = LATITUDO;
    imago.altitudo = ALTITUDO;
    bene = bene && imago_png_scribere(&imago, via, piscina).successus;
    piscina_destruere(piscina);
    redde bene;
}

/* saxa duo genera, dolia, globi: summo colle cadunt. Redde: exitus */
interior integer
_clivum_currere (
    constans Optiones* o)
{
             hic_manens Collis collis;
    hic_manens CorporaConvexum convexa[CLIVI_FORMAE];
              CorporaManubrium corpora[CLIVI_CORPORA];
                  CorporaForma formae[CLIVI_FORMAE];
            StereometriaVector p[XX];
              CorporaCapacitas capacitas =
                  corpora_capacitas_ordinaria();
                CorporaMateria  materia = corpora_materia_ordinaria();
                CorporaMateria  soli[II];
             CorporaCliviMores  mores;
           CorporaClivusTabula  tabula;
                 CorporaNumeri  numeri;
                 CorporaMundus* mundus;
                       Piscina* piscina;
                      Opifices* opifices = NIHIL;
                           f64  initium;
                           f64  tempora    = 0.0;
                           f64  maximum    = 0.0;
                           f32  descensus  = 0.0f;
                           i32  pictae     = ZEPHYRUM;
                           i32  infra      = ZEPHYRUM;
                          Sors  s;
                           i32  i;

    si (   o->numerus == ZEPHYRUM || o->numerus > CLIVI_CORPORA
        || o->gradus  == ZEPHYRUM)
    {
        redde _usum_imprimere();
    }
    _collem_legere(o->semen, &collis);
    _formam_facere("saxum", o->semen, &convexa[ZEPHYRUM],
        &formae[ZEPHYRUM]);
    _formam_facere("saxum", o->semen + I, &convexa[I], &formae[I]);
    /* dolium: prisma decem laterum, axis x */
    per (i = ZEPHYRUM; i < XX; i++)
    {
        f64 a = 6.28318531 * (f64)(i % X) / 10.0;

        p[i] = stereometria_vector(i < X ? -0.55f : 0.55f, (f32)(0.42
            * cos(a)), (f32)(0.42 * sin(a)));
    }
    corpora_convexum_struere(p, XX, &convexa[II]);
    formae[II]   = corpora_forma_convexum(&convexa[II]);
    formae[III]  = corpora_forma_sphaera(stereometria_vector(0.0f, 0.0f,
        0.0f), 0.45f);

    memset(&tabula, ZEPHYRUM, magnitudo(tabula));
    tabula.columnae  = CLIVI_COLUMNAE;
    tabula.ordines   = CLIVI_ORDINES;
    tabula.numeri    = collis.numeri;
    tabula.scala     = 1.0f / CLIVI_GRADUS;
    tabula.genera    = collis.genera;
    soli[ZEPHYRUM]   = corpora_materia_ordinaria();
    soli[I]          = corpora_materia_ordinaria();
    /* herba tenet, petra lubrica */
    soli[ZEPHYRUM].frictio  = 0.7f;
    soli[I].frictio         = 0.4f;

    capacitas.corpora = DXII;
    capacitas.formae = DXII;
    piscina = piscina_generare_dynamicum("corpora_clivus", M * M);
    mundus   = piscina ? corpora_creare(piscina, &capacitas, NIHIL)
        : NIHIL;
    mores.clivus      = piscina ? corpora_clivus_tabulae(piscina,
        -24.0f,
        0.0f, 1.0f, &tabula) : NIHIL;
    mores.materiae    = soli;
    mores.materiarum  = II;
    si (!mundus || !corpora_clivum_ponere(mundus, &mores))
    {
        fprintf(stderr, "corpora_specimen: memoria deficit\n");
        redde I;
    }
    si (o->fila > ZEPHYRUM)
    {
        opifices = opifices_creare((s32)o->fila, piscina);
    }
    sors_seminare(&s, (i64)o->semen, III);
    materia.volutatio = 0.015f;
    per (i = ZEPHYRUM; i < o->numerus; i++)
    {
        CorporaSitus situs = corpora_situs_identitas();

        situs.positio.x = ((f32)(i % XII) - 5.5f) * 2.0f;
        situs.positio.z = 4.0f + (f32)(i / XII % V) * 2.0f;
        situs.positio.y  = corpora_clivus_altitudo(mores.clivus,
            situs.positio.x, situs.positio.z, NIHIL) + 1.5f
            + (f32)(i / LX) * 2.0f;
        situs.versio.y = sors_f32(&s) - 0.5f;
        situs.versio.z = sors_f32(&s) - 0.5f;
        situs.versio    = stereometria_quaternio_normalizare(
            situs.versio);
        descensus   -= situs.positio.y / (f32)o->numerus;
        corpora[i]  = corpora_addere(mundus, CORPORA_MOBILE, &situs);
        corpora_formam_addere(mundus, corpora[i],
            &formae[i % CLIVI_FORMAE], NIHIL, &materia);
    }
    per (i = ZEPHYRUM; i < o->gradus; i++)
    {
        si (   o->series && i * (PICTURAE_SERIEI - I) >= pictae
            * (o->gradus - I))
        {
            character via[1024];

            sprintf(via, "%.1000s-%u.png", o->series, ++pictae);
            si (!_clivum_pingere(o, &collis, mundus, corpora, formae,
                via))
            {
                fprintf(stderr, "corpora_specimen: imago '%s' scribi "
                    "non potest\n", via);
                redde I;
            }
            imprimere("imago: %s (gradus %u)\n", via, i);
        }
        initium = tempus_nunc();
        corpora_gradi(mundus, opifices);
        initium = (tempus_nunc() - initium) * 1000.0;
        tempora += initium / (f64)o->gradus;
        maximum = initium > maximum ? initium : maximum;
    }
    per (i = ZEPHYRUM; i < o->numerus; i++)
    {
        CorporaSitus situs = corpora_situs(mundus, corpora[i]);

        descensus  += situs.positio.y / (f32)o->numerus;
        infra      += situs.positio.y < corpora_clivus_altitudo(
            mores.clivus, situs.positio.x, situs.positio.z, NIHIL) ? I
            : ZEPHYRUM;
    }
    corpora_numeri(mundus, &numeri);
    imprimere("clivus: mobilia %u, vigilant %u, descenderunt %.1f m "
        "(medium), sub solo %u, digestum %08x\n", o->numerus,
        numeri.vigilantia, (f64)-descensus, infra,
        corpora_digestum(mundus));
    si (o->mensura)
    {
        imprimere("ms per gradum: medium %.3f, maximum %.3f "
            "(fila %u)\n", tempora, maximum, o->fila);
    }
    si (opifices)
    {
        opifices_destruere(opifices);
    }
    piscina_destruere(piscina);
    redde ZEPHYRUM;
}


/* ==================================================
 * ARTICULI
 * ================================================== */

#define ARTICULI_CORPORA   XI
#define ARTICULI_NUMERUS   V
#define REGIMEN_NUMERUS    VII
#define CATENAE_ANULI      X
#define CATENAE_CAPSAE     VIII
/* trabs, murus, anuli, onus, pluteus */
#define CATENAE_PARTIS     (III + CATENAE_ANULI + CATENAE_CAPSAE)
#define CATENAE_CORPORA    (II * CATENAE_PARTIS)
#define CATENAE_NUMERUS    (II * (CATENAE_ANULI + I + CATENAE_CAPSAE))
#define ARTICULI_MAXIMI    CATENAE_NUMERUS

/* capsa: medium, dimidiae mensurae, genus corporis */
nomen structura {
                     f32 locus[III];
                     f32 dimidia[III];
    CorporaCorporisGenus genus;
} ArticuliCapsa;

/* scaena articulorum: capsae, quae post eas pila cadit, tituli */
nomen structura {
             constans ArticuliCapsa* capsae;
                                i32  capsarum;
                                b32  cum_pila;
     constans character* constans*  tituli;         /* NIHIL: catenae */
                                i32 articulorum;
                                i32 exactorum;
    vacuum (*iungere) (
                    CorporaMundus* mundus,
        constans CorporaManubrium* corpora,
        CorporaArticulusManubrium* articuli);
} ArticuliScaena;

/* A laeva: lucerna (globus), situla (intervallum), porta (cardo),
 * cataracta (sulcus), tabula ferruminata quam pila rumpit */
hic_manens constans ArticuliCapsa ARTICULI_CAPSAE[ARTICULI_CORPORA
    - I] = {
    { { -4.0f, 3.1f, 0.0f }, { 1.6f, 0.1f, 0.15f }, CORPORA_FIXUM },
    { { -4.9f, 1.8f, 0.0f }, { 0.2f, 0.3f, 0.2f }, CORPORA_MOBILE },
    { { -3.1f, 1.3f, 0.0f }, { 0.3f, 0.3f, 0.3f }, CORPORA_MOBILE },
    { { -1.7f, 1.1f, 0.0f }, { 0.12f, 1.1f, 0.12f },
        CORPORA_FIXUM },
    { { -0.9f, 1.1f, 0.0f }, { 0.65f, 0.9f, 0.05f },
        CORPORA_MOBILE },
    { { 0.9f, 1.8f, 0.0f }, { 0.12f, 1.8f, 0.2f }, CORPORA_FIXUM },
    { { 2.7f, 1.8f, 0.0f }, { 0.12f, 1.8f, 0.2f }, CORPORA_FIXUM },
    { { 1.8f, 2.8f, 0.0f }, { 0.75f, 0.8f, 0.06f },
        CORPORA_MOBILE },
    { { 3.9f, 1.0f, 0.0f }, { 0.12f, 1.0f, 0.12f }, CORPORA_FIXUM },
    { { 4.6f, 1.6f, 0.0f }, { 0.55f, 0.08f, 0.3f }, CORPORA_MOBILE }
};

hic_manens constans character* constans
ARTICULI_TITULI[ARTICULI_NUMERUS] =
    {
    "globus", "intervallum", "cardo", "sulcus", "ferrumen" };

interior vacuum
_articulos_iungere (
                CorporaMundus* mundus,
    constans CorporaManubrium* corpora,
    CorporaArticulusManubrium* articuli)
{
    CorporaArticulusMores m;

    m = corpora_articulus_ordinarius(CORPORA_ARTICULUS_GLOBUS);
    m.a = corpora[ZEPHYRUM];
    m.b = corpora[I];
    m.locus = stereometria_vector(-4.9f, 3.0f, 0.0f);
    articuli[ZEPHYRUM] = corpora_articulum_addere(mundus, &m);

    m          = corpora_articulus_ordinarius(
        CORPORA_ARTICULUS_INTERVALLUM);
    m.a          = corpora[ZEPHYRUM];
    m.b          = corpora[II];
    m.locus      = stereometria_vector(-3.1f, 3.0f, 0.0f);
    m.locus_b    = stereometria_vector(-3.1f, 1.6f, 0.0f);
    articuli[I]  = corpora_articulum_addere(mundus, &m);

    m             = corpora_articulus_ordinarius(
        CORPORA_ARTICULUS_CARDO);
    m.a           = corpora[III];
    m.b           = corpora[IV];
    m.locus       = stereometria_vector(-1.6f, 1.1f, 0.0f);
    articuli[II]  = corpora_articulum_addere(mundus, &m);

    m              = corpora_articulus_ordinarius(
        CORPORA_ARTICULUS_SULCUS);
    m.b            = corpora[VII];
    m.locus        = stereometria_vector(1.8f, 2.8f, 0.0f);
    articuli[III]  = corpora_articulum_addere(mundus, &m);

    m                   = corpora_articulus_ordinarius(
        CORPORA_ARTICULUS_FERRUMEN);
    m.a                 = corpora[VIII];
    m.b                 = corpora[IX];
    m.locus             = stereometria_vector(4.0f, 1.6f, 0.0f);
    m.momentum_maximum  = 3000.0f;
    articuli[IV]        = corpora_articulum_addere(mundus, &m);

    corpora_impellere(mundus, corpora[I], stereometria_vector(100.0f,
        0.0f, 250.0f), stereometria_vector(-4.9f, 1.8f, 0.0f));
    corpora_impellere(mundus, corpora[II], stereometria_vector(0.0f,
        0.0f, 600.0f), stereometria_vector(-3.0f, 1.4f, 0.0f));
    corpora_impellere(mundus, corpora[IV], stereometria_vector(0.0f,
        0.0f, 500.0f), stereometria_vector(-0.3f, 1.1f, 0.0f));
}

/* A laeva: lucerna in cono, situla in fune, porta cum fine, ianua cum
 * elastro, mola contra pondus, tollendum onustum */
hic_manens constans ArticuliCapsa REGIMEN_CAPSAE[ARTICULI_CORPORA] = {
    { { -4.4f, 3.3f, 0.0f }, { 1.3f, 0.1f, 0.15f }, CORPORA_FIXUM },
    { { -5.1f, 1.9f, 0.0f }, { 0.2f, 0.3f, 0.2f }, CORPORA_MOBILE },
    { { -3.6f, 2.8f, 0.0f }, { 0.28f, 0.28f, 0.28f }, CORPORA_MOBILE },
    { { -2.6f, 1.1f, 0.0f }, { 0.12f, 1.1f, 0.12f }, CORPORA_FIXUM },
    { { -1.85f, 1.1f, 0.0f }, { 0.6f, 0.9f, 0.05f }, CORPORA_MOBILE },
    { { -0.6f, 1.1f, 0.0f }, { 0.12f, 1.1f, 0.12f }, CORPORA_FIXUM },
    { { 0.15f, 1.1f, 0.0f }, { 0.6f, 0.9f, 0.05f }, CORPORA_MOBILE },
    { { 2.4f, 1.6f, 0.0f }, { 1.0f, 0.1f, 0.2f }, CORPORA_MOBILE },
    { { 3.2f, 1.9f, 0.0f }, { 0.2f, 0.2f, 0.2f }, CORPORA_MOBILE },
    { { 4.6f, 0.2f, 0.0f }, { 0.7f, 0.1f, 0.6f }, CORPORA_MOBILE },
    { { 4.6f, 0.65f, 0.0f }, { 0.35f, 0.35f, 0.35f }, CORPORA_MOBILE }
};
hic_manens constans character* constans
REGIMEN_TITULI[REGIMEN_NUMERUS] = {
    "lucerna", "situla", "porta", "ianua", "mola", "pondus molae",
    "tollendum" };

interior vacuum
_regimen_iungere (
                CorporaMundus* mundus,
    constans CorporaManubrium* corpora,
    CorporaArticulusManubrium* articuli)
{
      CorporaArticulusMores m;
    CorporaArticulusRegimen r;

    m = corpora_articulus_ordinarius(CORPORA_ARTICULUS_GLOBUS);
    m.a = corpora[ZEPHYRUM];
    m.b = corpora[I];
    m.locus = stereometria_vector(-5.1f, 3.2f, 0.0f);
    m.axis = stereometria_vector(0.0f, -1.0f, 0.0f);
    m.cum_axe = VERUM;
    articuli[ZEPHYRUM] = corpora_articulum_addere(mundus, &m);
    memset(&r, ZEPHYRUM, magnitudo(r));
    r.conus  = 0.5f;
    corpora_articulum_regere(mundus, articuli[ZEPHYRUM], &r);

    m            = corpora_articulus_ordinarius(
        CORPORA_ARTICULUS_INTERVALLUM);
    m.a          = corpora[ZEPHYRUM];
    m.b          = corpora[II];
    m.locus      = stereometria_vector(-3.6f, 3.2f, 0.0f);
    m.locus_b    = stereometria_vector(-3.6f, 3.08f, 0.0f);
    articuli[I]  = corpora_articulum_addere(mundus, &m);
    memset(&r, ZEPHYRUM, magnitudo(r));
    r.cum_finibus  = VERUM;
    r.summum       = 1.8f;
    corpora_articulum_regere(mundus, articuli[I], &r);

    m             = corpora_articulus_ordinarius(
        CORPORA_ARTICULUS_CARDO);
    m.a           = corpora[III];
    m.b           = corpora[IV];
    m.locus       = stereometria_vector(-2.5f, 1.1f, 0.0f);
    articuli[II]  = corpora_articulum_addere(mundus, &m);
    memset(&r, ZEPHYRUM, magnitudo(r));
    r.cum_finibus     = VERUM;
    r.imum            = -1.2f;
    r.vis_impulsoris  = 5.0f;
    corpora_articulum_regere(mundus, articuli[II], &r);

    m.a            = corpora[V];
    m.b            = corpora[VI];
    m.locus        = stereometria_vector(-0.5f, 1.1f, 0.0f);
    articuli[III]  = corpora_articulum_addere(mundus, &m);
    memset(&r, ZEPHYRUM, magnitudo(r));
    r.frequentia  = 0.4f;
    r.tarditas    = 1.0f;
    corpora_articulum_regere(mundus, articuli[III], &r);

    m             = corpora_articulus_ordinarius(
        CORPORA_ARTICULUS_CARDO);
    m.b           = corpora[VII];
    m.locus       = stereometria_vector(2.4f, 1.6f, 0.0f);
    m.axis        = stereometria_vector(0.0f, 0.0f, 1.0f);
    articuli[IV]  = corpora_articulum_addere(mundus, &m);
    memset(&r, ZEPHYRUM, magnitudo(r));
    r.velocitas       = 1.5f;
    r.vis_impulsoris  = 1500.0f;
    corpora_articulum_regere(mundus, articuli[IV], &r);

    m            = corpora_articulus_ordinarius(
        CORPORA_ARTICULUS_FERRUMEN);
    m.a          = corpora[VII];
    m.b          = corpora[VIII];
    m.locus      = stereometria_vector(3.2f, 1.7f, 0.0f);
    articuli[V]  = corpora_articulum_addere(mundus, &m);

    m             = corpora_articulus_ordinarius(
        CORPORA_ARTICULUS_SULCUS);
    m.b           = corpora[IX];
    m.locus       = stereometria_vector(4.6f, 0.2f, 0.0f);
    articuli[VI]  = corpora_articulum_addere(mundus, &m);
    memset(&r, ZEPHYRUM, magnitudo(r));
    r.cum_finibus     = VERUM;
    r.summum          = 2.0f;
    r.velocitas       = 0.6f;
    r.vis_impulsoris  = 20000.0f;
    corpora_articulum_regere(mundus, articuli[VI], &r);

    corpora_impellere(mundus, corpora[I], stereometria_vector(300.0f,
        0.0f, 300.0f), stereometria_vector(-5.1f, 1.9f, 0.0f));
    corpora_impellere(mundus, corpora[IV], stereometria_vector(0.0f,
        0.0f, 500.0f), stereometria_vector(-1.3f, 1.1f, 0.0f));
    corpora_impellere(mundus, corpora[VI], stereometria_vector(0.0f,
        0.0f, 500.0f), stereometria_vector(0.7f, 1.1f, 0.0f));
}

/* partes duae pares: a laeva iterata, a dextra exacta. Onus centies
 * gravius quam anulus */
interior vacuum
_catenas_disponere (
    ArticuliCapsa* capsae)
{
    ArticuliCapsa* c = capsae;
              i32  pars;
              i32  i;

    per (pars = ZEPHYRUM; pars < II; pars++)
    {
        f32 x = pars == ZEPHYRUM ? -8.6f : 0.4f;

        memset(c, ZEPHYRUM, CATENAE_PARTIS * magnitudo(*c));
        c->locus[ZEPHYRUM]    = x + 6.2f;
        c->locus[I]           = 5.0f;
        c->dimidia[ZEPHYRUM]  = 0.8f;
        c->dimidia[I]         = 0.1f;
        c->dimidia[II]        = 0.3f;
        c->genus              = CORPORA_FIXUM;
        c++;
        c->locus[ZEPHYRUM]    = x;
        c->locus[I]           = 1.6f;
        c->dimidia[ZEPHYRUM]  = 0.2f;
        c->dimidia[I]         = 1.6f;
        c->dimidia[II]        = 0.6f;
        c->genus              = CORPORA_FIXUM;
        c++;
        per (i = ZEPHYRUM; i <= CATENAE_ANULI; i++)
        {
            b32 onus = i == CATENAE_ANULI;

            c->locus[ZEPHYRUM]    = x + 6.2f;
            c->locus[I]           = onus ? 1.57f : 4.75f - 0.3f
                * (f32)i;
            c->dimidia[ZEPHYRUM]  = onus ? 0.33f : 0.05f;
            c->dimidia[I]         = onus ? 0.33f : 0.14f;
            c->dimidia[II]        = onus ? 0.33f : 0.05f;
            c->genus              = CORPORA_MOBILE;
            c++;
        }
        per (i = ZEPHYRUM; i < CATENAE_CAPSAE; i++)
        {
            c->locus[ZEPHYRUM]    = x + 0.45f + 0.5f * (f32)i;
            c->locus[I]           = 2.6f;
            c->dimidia[ZEPHYRUM]  = 0.25f;
            c->dimidia[I]         = 0.1f;
            c->dimidia[II]        = 0.4f;
            c->genus              = CORPORA_MOBILE;
            c++;
        }
    }
}

interior vacuum
_catenas_iungere (
                CorporaMundus* mundus,
    constans CorporaManubrium* corpora,
    CorporaArticulusManubrium* articuli)
{
    CorporaArticulusMores m;
                      i32 pars;
                      i32 i;

    per (pars = ZEPHYRUM; pars < II; pars++)
    {
        f32 x = pars == ZEPHYRUM ? -8.6f : 0.4f;

        per (i = ZEPHYRUM; i <= CATENAE_ANULI; i++)
        {
            m = corpora_articulus_ordinarius(CORPORA_ARTICULUS_GLOBUS);
            m.a = corpora[i == ZEPHYRUM ? ZEPHYRUM : I + i];
            m.b = corpora[II + i];
            m.locus    = stereometria_vector(x + 6.2f, 4.9f - 0.3f
                * (f32)i, 0.0f);
            *articuli  = corpora_articulum_addere(mundus, &m);
            corpora_articulum_exacte_solvere(mundus, *articuli++,
                pars == I);
        }
        per (i = ZEPHYRUM; i < CATENAE_CAPSAE; i++)
        {
            m = corpora_articulus_ordinarius(
                CORPORA_ARTICULUS_FERRUMEN);
            m.a        = corpora[i == ZEPHYRUM ? I : II + CATENAE_ANULI
                + i];
            m.b        = corpora[III + CATENAE_ANULI + i];
            m.locus    = stereometria_vector(x + 0.2f + 0.5f * (f32)i,
                2.6f, 0.0f);
            *articuli  = corpora_articulum_addere(mundus, &m);
            corpora_articulum_exacte_solvere(mundus, *articuli++,
                pars == I);
        }
        corpora += CATENAE_PARTIS;
    }
}

interior vacuum
_catenas_metiri (
      constans CorporaMundus* mundus,
    constans CorporaManubrium* corpora)
{
    i32 pars;

    per (pars = ZEPHYRUM; pars < II; pars++)
    {
        imprimere("%-8s catena cedit %7.4f m, pluteus %7.4f m\n",
            pars == ZEPHYRUM ? "iterata" : "exacta", 1.57
            - (f64)corpora_situs(mundus, corpora[II + CATENAE_ANULI])
            .positio.y, 2.6 - (f64)corpora_situs(mundus,
            corpora[CATENAE_PARTIS - I]).positio.y);
        corpora += CATENAE_PARTIS;
    }
}

hic_manens constans ArticuliScaena SCAENA_ARTICULORUM = {
    ARTICULI_CAPSAE, ARTICULI_CORPORA - I, VERUM, ARTICULI_TITULI,
    ARTICULI_NUMERUS, ZEPHYRUM, _articulos_iungere };
hic_manens constans ArticuliScaena SCAENA_REGIMINIS = {
    REGIMEN_CAPSAE, ARTICULI_CORPORA, FALSUM, REGIMEN_TITULI,
    REGIMEN_NUMERUS, ZEPHYRUM, _regimen_iungere };
hic_manens ArticuliCapsa CATENAE_DISPOSITAE[CATENAE_CORPORA];
hic_manens constans ArticuliScaena SCAENA_CATENARUM = {
    CATENAE_DISPOSITAE, CATENAE_CORPORA, FALSUM, NIHIL, CATENAE_NUMERUS,
    CATENAE_NUMERUS / II, _catenas_iungere };

/* Redde: exitus */
interior integer
_articulos_currere (
          constans Optiones* o,
    constans ArticuliScaena* scaena)
{
     hic_manens CorporaConvexum  convexa[CATENAE_CORPORA];
      CorporaArticulusManubrium  articuli[ARTICULI_MAXIMI];
       CorporaArticulorumNumeri  numeri;
        constans CorporaRuptura* rupturae;
               CorporaManubrium  corpora[CATENAE_CORPORA];
                   CorporaForma  formae[CATENAE_CORPORA];
                            i32  genera[CATENAE_CORPORA];
                CorporaConvexum  solum;
                   CorporaForma  forma_soli;
                   CorporaSitus  situs = corpora_situs_identitas();
               CorporaManubrium  corpus;
                  CorporaMundus* mundus;
                        Piscina* piscina;
                       Opifices* opifices  = NIHIL;
                            i32  pictae    = ZEPHYRUM;
                            i32  numerus;
                            i32  i;
                            i32  k;
                            i32  numerus_corporum = scaena->capsarum
                                + (scaena->cum_pila ? I : ZEPHYRUM);

    piscina  = piscina_generare_dynamicum("corpora_articuli", M * M);
    mundus   = piscina ? corpora_creare(piscina, NIHIL, NIHIL) : NIHIL;
    si (   !mundus || o->gradus == ZEPHYRUM
        || !corpora_articulos_parare(mundus, piscina,
        scaena->articulorum)
        || (scaena->exactorum > ZEPHYRUM
        && !corpora_articulos_exactos_parare(mundus, piscina,
        scaena->exactorum)))
    {
        fprintf(stderr, "corpora_specimen: mundus creari non potest\n");
        redde I;
    }
    si (o->fila > ZEPHYRUM)
    {
        opifices = opifices_creare((s32)o->fila, piscina);
    }
    corpora_convexum_capsa(stereometria_vector(50.0f, 1.0f, 50.0f),
        &solum);
    forma_soli       = corpora_forma_convexum(&solum);
    situs.positio.y  = -1.0f;
    corpus           = corpora_addere(mundus, CORPORA_FIXUM, &situs);
    corpora_formam_addere(mundus, corpus, &forma_soli, NIHIL, NIHIL);
    per (i = ZEPHYRUM; i < numerus_corporum; i++)
    {
        genera[i] = i;
        si (i < scaena->capsarum)
        {
            constans ArticuliCapsa* c = &scaena->capsae[i];

            corpora_convexum_capsa(stereometria_vector(
                c->dimidia[ZEPHYRUM], c->dimidia[I], c->dimidia[II]),
                &convexa[i]);
            formae[i]      = corpora_forma_convexum(&convexa[i]);
            situs.positio  = stereometria_vector(c->locus[ZEPHYRUM],
                c->locus[I], c->locus[II]);
            corpora[i]     = corpora_addere(mundus, c->genus, &situs);
        }
        alioquin
        {
            formae[i]      = corpora_forma_sphaera(stereometria_vector(
                0.0f, 0.0f, 0.0f), 0.3f);
            situs.positio  = stereometria_vector(4.8f, 9.0f, 0.0f);
            corpora[i]     = corpora_addere(mundus, CORPORA_MOBILE,
                &situs);
        }
        corpora_formam_addere(mundus, corpora[i], &formae[i], NIHIL,
            NIHIL);
    }

    scaena->iungere(mundus, corpora, articuli);

    per (i = ZEPHYRUM; i < o->gradus; i++)
    {
        si (   o->series && i * (PICTURAE_SERIEI - I) >= pictae
            * (o->gradus - I))
        {
            character via[1024];

            sprintf(via, "%.1000s-%u.png", o->series, ++pictae);
            si (!_mundum_pingere(o, mundus, corpora, formae, genera,
                articuli, scaena->articulorum, VERUM, numerus_corporum,
                via))
            {
                fprintf(stderr, "corpora_specimen: imago '%s' scribi "
                    "non potest\n", via);
                redde I;
            }
            imprimere("imago: %s (gradus %u)\n", via, i);
        }
        corpora_gradi(mundus, opifices);
        rupturae = corpora_rupturae(mundus, &numerus);
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            imprimere("ruptura: gradus %u, %s, vis %.0f N, momentum "
                "%.0f N m\n", rupturae[k].gradus,
                scaena->tituli ? scaena->tituli[rupturae[k].articulus
                .index] : "",
                (f64)rupturae[k].vis, (f64)rupturae[k].momentum);
        }
    }
    per (i = ZEPHYRUM; i < scaena->articulorum; i++)
    {
        CorporaArticulusStatus status;

        si (   scaena->tituli
            && corpora_articulum_legere(mundus, articuli[i], &status))
        {
            imprimere("%-12s vis %.0f N, momentum %.0f N m\n",
                scaena->tituli[i], (f64)status.vis,
                (f64)status.momentum);
            si (!scaena->cum_pila)
            {
                imprimere("%-12s cursus %.3f, velocitas %.3f, conus "
                    "%.3f, impulsor %.0f\n", "", (f64)status.cursus,
                    (f64)status.velocitas, (f64)status.conus,
                    (f64)status.vis_impulsoris);
            }
        }
    }
    si (!scaena->tituli)
    {
        _catenas_metiri(mundus, corpora);
    }
    corpora_articulorum_numeri(mundus, &numeri);
    imprimere("articuli: vivi %u, rupti %u, digestum %08x\n",
        numeri.articuli, numeri.rupti, corpora_digestum(mundus));
    si (opifices)
    {
        opifices_destruere(opifices);
    }
    piscina_destruere(piscina);
    redde ZEPHYRUM;
}


/* ==================================================
 * CURSUS
 * ================================================== */

interior b32
_optiones_legere (
      integer   argc,
    character** argv,
     Optiones*  o)
{
    integer k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->genus_a     = "tabula";
    o->genus_b     = "cubus";
    o->locus       = stereometria_vector(0.0f, 0.64f, 0.0f);
    o->margo       = 0.02f;
    o->gyrus       = 30.0f;
    o->inclinatio  = 20.0f;
    o->distantia   = 5.0f;
    o->semen       = I;
    o->numerus     = LX;
    o->gradus      = CCXL;
    per (k = I; k < argc; k++)
    {
        constans character* titulus = argv[k];
                       f32* metae[III];
                   integer  numerus = ZEPHYRUM;
                   integer  m;

        metae[ZEPHYRUM]  = NIHIL;
        metae[I]         = NIHIL;
        metae[II]        = NIHIL;
        si (strcmp(titulus, "-mensura") == ZEPHYRUM)
        {
            o->mensura = VERUM;
            perge;
        }
        si (strcmp(titulus, "-vigilia") == ZEPHYRUM)
        {
            o->vigilia = VERUM;
            perge;
        }
        si (k + I >= argc)
        {
            redde FALSUM;
        }
        si (strcmp(titulus, "-a") == ZEPHYRUM)
        {
            o->genus_a = argv[++k];
        }
        alioquin si (strcmp(titulus, "-b") == ZEPHYRUM)
        {
            o->genus_b = argv[++k];
        }
        alioquin si (strcmp(titulus, "-imago") == ZEPHYRUM)
        {
            o->via = argv[++k];
        }
        alioquin si (strcmp(titulus, "-semen") == ZEPHYRUM)
        {
            o->semen = (i32)strtoul(argv[++k], NIHIL, X);
        }
        alioquin si (strcmp(titulus, "-scaena") == ZEPHYRUM)
        {
            o->scaena = argv[++k];
        }
        alioquin si (strcmp(titulus, "-series") == ZEPHYRUM)
        {
            o->series = argv[++k];
        }
        alioquin si (strcmp(titulus, "-numerus") == ZEPHYRUM)
        {
            o->numerus = (i32)strtoul(argv[++k], NIHIL, X);
        }
        alioquin si (strcmp(titulus, "-dormientia") == ZEPHYRUM)
        {
            o->dormientia = (i32)strtoul(argv[++k], NIHIL, X);
        }
        alioquin si (strcmp(titulus, "-gradus") == ZEPHYRUM)
        {
            o->gradus = (i32)strtoul(argv[++k], NIHIL, X);
        }
        alioquin si (strcmp(titulus, "-fila") == ZEPHYRUM)
        {
            o->fila = (i32)strtoul(argv[++k], NIHIL, X);
        }
        alioquin si (strcmp(titulus, "-margo") == ZEPHYRUM)
        {
            metae[ZEPHYRUM]  = &o->margo;
            numerus          = I;
        }
        alioquin si (strcmp(titulus, "-locus") == ZEPHYRUM)
        {
            metae[ZEPHYRUM]  = &o->locus.x;
            metae[I]         = &o->locus.y;
            metae[II]        = &o->locus.z;
            numerus          = III;
        }
        alioquin si (strcmp(titulus, "-anguli") == ZEPHYRUM)
        {
            metae[ZEPHYRUM]  = &o->anguli.x;
            metae[I]         = &o->anguli.y;
            metae[II]        = &o->anguli.z;
            numerus          = III;
        }
        alioquin si (strcmp(titulus, "-oculus") == ZEPHYRUM)
        {
            metae[ZEPHYRUM]  = &o->gyrus;
            metae[I]         = &o->inclinatio;
            metae[II]        = &o->distantia;
            numerus          = III;
        }
        alioquin
        {
            redde FALSUM;
        }
        per (m = ZEPHYRUM; m < numerus; m++)
        {
            character* finis;

            si (++k >= argc)
            {
                redde FALSUM;
            }
            *metae[m] = (f32)strtod(argv[k], &finis);
            si (finis == argv[k] || *finis != '\0')
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

integer
principale (
      integer   argc,
    character** argv)
{
     hic_manens CorporaConvexum  convexum_a;
     hic_manens CorporaConvexum  convexum_b;
                       Optiones  o;
                   CorporaForma  fa;
                   CorporaForma  fb;
                   CorporaSitus  sa;
                   CorporaSitus  sb;
                   CorporaMoles  moles;
                  CorporaTactus  t;
                        Piscina* piscina;
                            b32  bene;
                            i32  i;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_corpora_specimen))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(argc, argv, &o))
    {
        redde _usum_imprimere();
    }
    si (o.scaena)
    {
        _catenas_disponere(CATENAE_DISPOSITAE);
        redde strcmp(o.scaena, "clivus") == ZEPHYRUM
            ? _clivum_currere(&o)
            : strcmp(o.scaena, "articuli") == ZEPHYRUM
            ? _articulos_currere(&o, &SCAENA_ARTICULORUM)
            : strcmp(o.scaena, "regimen") == ZEPHYRUM
            ? _articulos_currere(&o, &SCAENA_REGIMINIS)
            : strcmp(o.scaena, "catenae") == ZEPHYRUM
            ? _articulos_currere(&o, &SCAENA_CATENARUM)
            : _scaenam_currere(&o);
    }
    si (o.mensura)
    {
        _tempora_imprimere(o.semen);
        redde ZEPHYRUM;
    }
    si (   !_formam_facere(o.genus_a, o.semen, &convexum_a, &fa)
        || !_formam_facere(o.genus_b, o.semen + I, &convexum_b, &fb))
    {
        redde _usum_imprimere();
    }
    sa = corpora_situs_identitas();
    sb = _situs_ex_optionibus(&o);
    corpora_moles_formae(&fa, 1.0f, &moles);
    imprimere("A %s: moles %.4f\n", o.genus_a, (f64)moles.moles);
    corpora_moles_formae(&fb, 1.0f, &moles);
    imprimere("B %s: moles %.4f\n", o.genus_b, (f64)moles.moles);
    corpora_tactus_quaerere(&fa, &sa, &fb, &sb, o.margo, NIHIL, &t);
    imprimere("puncta %u, normalis %.4f %.4f %.4f\n", t.punctorum,
        (f64)t.normalis.x, (f64)t.normalis.y, (f64)t.normalis.z);
    per (i = ZEPHYRUM; i < t.punctorum; i++)
    {
        imprimere("  %u: locus %.4f %.4f %.4f, profunditas %.4f, "
            "vestigium %08x\n", i, (f64)t.puncta[i].locus.x,
            (f64)t.puncta[i].locus.y, (f64)t.puncta[i].locus.z,
            (f64)t.puncta[i].profunditas, t.puncta[i].vestigium);
    }
    si (!o.via)
    {
        redde ZEPHYRUM;
    }
    piscina = piscina_generare_dynamicum("corpora_specimen", M * M);
    bene = piscina && _picturam_scribere(&o, &fa, &sa, &fb, &sb, &t,
        piscina);
    si (piscina)
    {
        piscina_destruere(piscina);
    }
    si (!bene)
    {
        fprintf(stderr, "corpora_specimen: imago '%s' scribi non "
            "potest\n", o.via);
        redde I;
    }
    imprimere("imago: %s\n", o.via);
    redde ZEPHYRUM;
}
