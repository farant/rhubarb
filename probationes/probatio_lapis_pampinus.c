/* probatio_lapis_pampinus.c - vites circa litteram caelatae: litteram
 * non tangunt, non lucent, sub musco iam adsunt; sine ornamento facies
 * eadem ac antea */

#include "latina.h"
#include "credo.h"
#include "ductus.h"
#include "lapis_facies.h"
#include "lapis_pampinus.h"
#include "piscina.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define RUNA_PRIMA   0x3042u
#define RUNA_ULTIMA  0x3093u
#define AREA         (LAPIS_LATUS * LAPIS_LATUS)

/* pixela omnia in unum: ordo tegularum */
interior i8*
_pixela (
        Piscina* piscina,
    LapisFacies* f)
{
     i8* p = (i8*)piscina_allocare(piscina, AREA * IV);
    i32  mutatae[II];
    i32  k;
    i32  y;

    (vacuum)lapis_faciem_renovare(f, LAPIS_TEGULARUM, mutatae);
    per (k = ZEPHYRUM; p && k < LAPIS_TEGULARUM; k++)
    {
        constans Imago* t = lapis_faciei_tegula(f, k);

        per (y = ZEPHYRUM; y < LAPIS_TEGULAE_LATUS; y++)
        {
            memcpy(p + (((k / LAPIS_TEGULAE) * LAPIS_TEGULAE_LATUS + y)
                    * LAPIS_LATUS
                    + (k % LAPIS_TEGULAE) * LAPIS_TEGULAE_LATUS) * IV,
                t->pixela + y * LAPIS_TEGULAE_LATUS * IV,
                LAPIS_TEGULAE_LATUS * IV);
        }
    }
    redde p;
}

interior i32
_mutata (
    constans i8* a,
    constans i8* b)
{
    i32 n = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < AREA; k++)
    {
        n += (i32)(memcmp(a + k * IV, b + k * IV, III) != ZEPHYRUM);
    }
    redde n;
}

/* gradus usque ad finem operis */
interior i32
_gradus_omnes (
    LapisPampinus* o)
{
    i32 n = ZEPHYRUM;

    dum (o->gradus != ZEPHYRUM && n < X)
    {
        (vacuum)lapis_pampinum_curare(o);
        n++;
    }
    redde n;
}

interior vacuum
_sectio_facies (
    CredoContextus* c)
{
          Piscina* p = piscina_generare_dynamicum("lapis_pampinus",
              (memoriae_index)XXXII * MXXIV * MXXIV);
           LapisFacies* f = lapis_faciem_creare(p, VII);
constans DuctusLittera* l = ductus_invenire(0x3044u);
         LapisPampinus  o;
                    i8* nuda;
                    i8* eadem;
                    i8* caelata;
                    i8* iterum;
                   i32* lux;
                   i32  k;
                   i32  prope = ZEPHYRUM;

    (vacuum)c;
    CREDO_NECESSE(p && f && l);
    lapis_faciei_perficere(f, l);
    nuda  = _pixela(p, f);
    lux   = (i32*)piscina_allocare(p, LAPIS_LUCIS_LATUS
        * LAPIS_LUCIS_LATUS * magnitudo(i32));
    CREDO_NECESSE(nuda && lux);
    memcpy(lux, lapis_faciei_lux(f, NIHIL), LAPIS_LUCIS_LATUS
        * LAPIS_LUCIS_LATUS * magnitudo(i32));

    CREDO_NECESSE(lapis_pampinum_ligare(&o, f));
    lapis_faciei_perficere(f, l);
    eadem = _pixela(p, f);
    CREDO_AEQUALIS_I32(_mutata(nuda, eadem), ZEPHYRUM);

    o.pars = 1.0f;
    lapis_faciei_perficere(f, l);
    CREDO_AEQUALIS_I32(_gradus_omnes(&o), III);
    caelata = _pixela(p, f);
    CREDO_VERUM(_mutata(nuda, caelata) > AREA / XX);
    CREDO_VERUM(_mutata(nuda, caelata) < AREA / II);
    CREDO_AEQUALIS_I32((i32)abs(memcmp(lux, lapis_faciei_lux(f, NIHIL),
        LAPIS_LUCIS_LATUS * LAPIS_LUCIS_LATUS * magnitudo(i32))),
        ZEPHYRUM);

    /* sulcus litterae cum ora sua intactus */
    per (k = ZEPHYRUM; k < l->numerus; k++)
    {
        constans DuctusTractus* t = &ductus_tractus[l->primus + k];
                           i32  j;

        per (j = ZEPHYRUM; j < t->numerus; j++)
        {
            f32 x;
            f32 y;
            s32 a;
            s32 b;

            ductus_punctum(t, j, &x, &y);
            per (a = -XXX; a <= XXX; a++)
            {
                per (b = -XXX; b <= XXX; b++)
                {
                    s32 q = ((s32)(y * LAPIS_SCALA + LAPIS_ORIGO_Y) + a)
                        * (s32)LAPIS_LATUS
                        + (s32)(x * LAPIS_SCALA + LAPIS_ORIGO_X) + b;

                    prope += a * a + b * b < 900
                        && memcmp(nuda + q * IV,
                        caelata + q * IV, III) != ZEPHYRUM;
                }
            }
        }
    }
    CREDO_AEQUALIS_I32(prope, ZEPHYRUM);

    /* littera alia relicta in medio opere: vestigium nullum; vites
     * iam factae statim adsunt, eaedem semper */
    lapis_faciei_perficere(f, ductus_invenire(0x3042u));
    CREDO_FALSUM(lapis_pampinum_curare(&o));
    lapis_faciei_perficere(f, l);
    CREDO_AEQUALIS_I32(_gradus_omnes(&o), ZEPHYRUM);
    CREDO_VERUM(lapis_pampinum_curare(&o));
    iterum = _pixela(p, f);
    CREDO_AEQUALIS_I32(_mutata(caelata, iterum), ZEPHYRUM);
    lapis_pampinum_solvere(&o);
    lapis_faciei_perficere(f, l);
    iterum = _pixela(p, f);
    CREDO_AEQUALIS_I32(_mutata(nuda, iterum), ZEPHYRUM);
    piscina_destruere(p);
}

/* litterae omnes ornari possunt; pars quarta fere eligitur */
interior vacuum
_sectio_litterae (
    CredoContextus* c)
{
         Piscina* p = piscina_generare_dynamicum("lapis_pampinus_omnes",
             (memoriae_index)XXXII * MXXIV * MXXIV);
         Piscina* q = piscina_generare_dynamicum("lapis_pampinus_una",
             (memoriae_index)MXXIV * MXXIV);
     LapisFacies* f = lapis_faciem_creare(p, VII);
             i32  runa;
             i32  omnes    = ZEPHYRUM;
             i32  electae  = ZEPHYRUM;
             i32  fractae  = ZEPHYRUM;
         clock_t  initium;

    (vacuum)c;
    CREDO_NECESSE(p && q && f);
    initium = clock();
    per (runa = RUNA_PRIMA; runa <= RUNA_ULTIMA; runa++)
    {
        constans DuctusLittera* l = ductus_invenire(runa);

        si (!l)
        {
            perge;
        }
        omnes++;
        electae += (i32)lapis_pampinus_litterae(runa, 0.25f);
        CREDO_FALSUM(lapis_pampinus_litterae(runa, 0.0f));
        CREDO_VERUM(lapis_pampinus_litterae(runa, 1.0f));
        fractae += (i32)!lapis_pampinum_caelare(q, f, l, (i64)runa);
        piscina_vacare(q);
    }
    printf("lapis_pampinus: litterae %u, electae %u, ms per litteram "
        "%.2f\n", (insignatus integer)omnes,
        (insignatus integer)electae, 1000.0 * (duplex)(clock()
            - initium)
        / (duplex)CLOCKS_PER_SEC / (duplex)omnes);
    CREDO_VERUM(omnes > XL);
    CREDO_AEQUALIS_I32(fractae, ZEPHYRUM);
    CREDO_VERUM(electae * X > omnes);
    CREDO_VERUM(electae * II < omnes);
    piscina_destruere(q);
    piscina_destruere(p);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "facies", _sectio_facies, NIHIL, NIHIL, NIHIL, NIHIL },
    { "litterae", _sectio_litterae, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("lapis_pampinus", SECTIONES);
}
