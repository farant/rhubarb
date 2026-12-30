/* probatio_aspergo.c - aspergo lapsuum: genera, copia secundum
 * latitudinem et distantiam, terminus copiae, ventus, finis */

#include "latina.h"
#include "credo.h"
#include "aspergo.h"
#include <string.h>

#define FONTES_MULTI  CC

/* lapsus latitudinis VI, altitudinis IV, ad +x fluens */
interior AspergoFons
_fons (vacuum)
{
    AspergoFons f;

    f.x          = 10.0f;
    f.y          = 5.0f;
    f.z          = 20.0f;
    f.fluxus_x   = 1.0f;
    f.fluxus_z   = 0.0f;
    f.latitudo   = 6.0f;
    f.altitudo   = 4.0f;
    f.proiectum  = 1.0f;
    f.raritas    = 0.0f;
    redde f;
}

/* @secundae ludi per quadra XVI millisecundarum */
interior vacuum
_currere (
    Aspergo* a,
        f32  x,
        f32  z,
        f32  ventus,
        i32  secundae)
{
    i32 k;

    per (k = ZEPHYRUM; k < secundae * LXII; k++)
    {
        (vacuum)aspergo_curare(a, x, z, ventus, XVI);
    }
}

/* numerus vivarum post tres secundas unius fontis */
interior i32
_vivae (
           CredoContextus* c,
     constans AspergoFons* f,
                      f32  x,
                      f32  z)
{
    Aspergo a;

    CREDO_NECESSE (aspergo_initiare(&a, c->piscina));
    aspergo_fontes_ponere(&a, f, I);
    _currere(&a, x, z, 0.0f, III);
    redde particulae_numerus(a.particulae);
}

interior vacuum
_sectio_genera (
    CredoContextus* c)
{
        Aspergo  a;
        Aspergo  altera;
    AspergoFons  f         = _fons();
    StatuaVapor* v        = (StatuaVapor*)piscina_allocare(c->piscina,
        (memoriae_index)ASPERGO_MAXIMA * magnitudo(StatuaVapor));
    StatuaVapor* w        = (StatuaVapor*)piscina_allocare(c->piscina,
        (memoriae_index)ASPERGO_MAXIMA * magnitudo(StatuaVapor));
            i32 n;
            i32 k;
            s32 mali      = ZEPHYRUM;
            s32 alti      = ZEPHYRUM;
            s32 margines  = ZEPHYRUM;

    CREDO_GRADUS ("structura vacua valet; sine fontibus nihil");
    memset(&a, ZEPHYRUM, magnitudo(a));
    CREDO_FALSUM (aspergo_curare(&a, 0.0f, 0.0f, 0.0f, XVI));
    CREDO_AEQUALIS_I32 (aspergo_vapores(&a, v, ASPERGO_MAXIMA),
        ZEPHYRUM);
    CREDO_FALSUM (aspergo_initiare(&a, NIHIL));
    CREDO_NECESSE (aspergo_initiare(&a, c->piscina));
    CREDO_FALSUM (aspergo_curare(&a, 0.0f, 0.0f, 0.0f, XVI));

    CREDO_GRADUS ("a labro cadunt, ad pedem surgunt et resiliunt");
    aspergo_fontes_ponere(&a, &f, I);
    _currere(&a, 10.0f, 30.0f, 0.0f, III);
    per (k = ZEPHYRUM; k < ASPERGO_GENERA; k++)
    {
        CREDO_MAIOR_I32 (particulae_numerus_generis(a.particulae,
            (s32)k), V);
    }
    n = aspergo_vapores(&a, v, ASPERGO_MAXIMA);
    CREDO_AEQUALIS_I32 (n, a.picta);
    CREDO_MAIOR_I32 (n, L);
    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 d_z = v[k].z - f.z;

        mali += v[k].x < 7.5f || v[k].x > 18.0f || d_z < -7.0f
            || d_z > 7.0f || v[k].y > 14.0f || v[k].y < -4.0f
            || !(v[k].radius > 0.0f) || v[k].radius > 3.0f
            || v[k].candor < 0.0f || v[k].candor > 1.0f ? I : ZEPHYRUM;
        alti      += v[k].y > 8.0f && v[k].x < 9.6f ? I : ZEPHYRUM;
        margines  += d_z > 2.0f ? I : d_z < -2.0f ? C : ZEPHYRUM;
    }
    CREDO_AEQUALIS_S32 (mali, ZEPHYRUM);
    CREDO_MAIOR_S32 (alti, ZEPHYRUM);
    /* per totam latitudinem, utrimque */
    CREDO_MAIOR_S32 (margines % C, ZEPHYRUM);
    CREDO_MAIOR_S32 (margines / C, ZEPHYRUM);

    CREDO_GRADUS ("eaedem vocationes, vapores iidem; capacitas");
    CREDO_NECESSE (aspergo_initiare(&altera, c->piscina));
    aspergo_fontes_ponere(&altera, &f, I);
    _currere(&altera, 10.0f, 30.0f, 0.0f, III);
    CREDO_AEQUALIS_I32 (aspergo_vapores(&altera, w, ASPERGO_MAXIMA),
        n);
    CREDO_AEQUALIS_S32 (memcmp(v, w,
        (memoriae_index)n * magnitudo(StatuaVapor)), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (aspergo_vapores(&a, w, V), V);

    CREDO_GRADUS ("fontibus sublatis omnes pereunt");
    aspergo_fontes_ponere(&a, NIHIL, III);
    _currere(&a, 10.0f, 30.0f, 0.0f, IV);
    CREDO_AEQUALIS_I32 (particulae_numerus(a.particulae), ZEPHYRUM);
}

interior vacuum
_sectio_copia (
    CredoContextus* c)
{
     AspergoFons  f        = _fons();
     AspergoFons  lata     = f;
     AspergoFons  humilis  = f;
     AspergoFons  alta     = f;
     AspergoFons  rara     = f;
     AspergoFons* multi;
         Aspergo  a;
             i32  prope;
             i32  medium;
             i32  k;

    prope = _vivae(c, &f, 10.0f, 30.0f);

    CREDO_GRADUS ("latior et altior plus spargit, humillimus nihil");
    lata.latitudo     = 12.0f;
    alta.altitudo     = 9.0f;
    humilis.altitudo  = 0.5f;
    CREDO_MAIOR_I32 (_vivae(c, &lata, 10.0f, 30.0f) * II, prope * III);
    CREDO_MAIOR_I32 (_vivae(c, &alta, 10.0f, 30.0f) * V, prope * VI);
    CREDO_AEQUALIS_I32 (_vivae(c, &humilis, 10.0f, 30.0f), ZEPHYRUM);

    CREDO_GRADUS ("nebula rarior: pauciores, guttae manent");
    rara.raritas  = 1.0f;
    k             = _vivae(c, &rara, 10.0f, 30.0f);
    CREDO_MAIOR_I32 (k, ZEPHYRUM);
    CREDO_MINOR_I32 (k, prope);

    CREDO_GRADUS ("procul minus, longissime nihil");
    medium = _vivae(c, &f, 10.0f, 20.0f + 0.8f * ASPERGO_PROCUL);
    CREDO_MAIOR_I32 (medium, ZEPHYRUM);
    CREDO_MINOR_I32 (medium * III, prope * II);
    CREDO_AEQUALIS_I32 (_vivae(c, &f, 10.0f,
        21.0f + ASPERGO_PROCUL), ZEPHYRUM);

    CREDO_GRADUS ("fontes multi: copia impletur, nulla omittitur");
    multi = (AspergoFons*)piscina_allocare(c->piscina,
        (memoriae_index)FONTES_MULTI * magnitudo(AspergoFons));
    per (k = ZEPHYRUM; k < FONTES_MULTI; k++)
    {
        multi[k]    = f;
        multi[k].x  = (f32)k * 0.1f;
    }
    CREDO_NECESSE (aspergo_initiare(&a, c->piscina));
    aspergo_fontes_ponere(&a, multi, FONTES_MULTI);
    _currere(&a, 10.0f, 30.0f, 0.0f, VI);
    CREDO_MAIOR_I32 (particulae_numerus(a.particulae),
        ASPERGO_MAXIMA / II);
    CREDO_AEQUALIS_I32 (particulae_omissae(a.particulae), ZEPHYRUM);
}

/* media x nebulae */
interior f32
_nebula_media (
    CredoContextus* c,
               f32  ventus)
{
          Aspergo a;
      AspergoFons f        = _fons();
              f32 summa    = 0.0f;
              i32 numerus  = ZEPHYRUM;
              i32 k;

    CREDO_NECESSE (aspergo_initiare(&a, c->piscina));
    aspergo_fontes_ponere(&a, &f, I);
    _currere(&a, 10.0f, 30.0f, ventus, III);
    per (k = ZEPHYRUM; k < particulae_numerus(a.particulae); k++)
    {
        ParticulaVisa v;

        si (   particulae_legere(a.particulae, k, &v)
            && v.genus == ASPERGO_NEBULA)
        {
            summa += v.x;
            numerus++;
        }
    }
    CREDO_MAIOR_I32 (numerus, X);
    redde summa / (f32)numerus;
}

interior vacuum
_sectio_ventus (
    CredoContextus* c)
{
    CREDO_GRADUS ("ventus nebulam fert");
    CREDO_VERUM (_nebula_media(c, 0.4f)
        > _nebula_media(c, 0.0f) + 0.5f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "genera", _sectio_genera, NIHIL, NIHIL, NIHIL, NIHIL },
    { "copiam", _sectio_copia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ventum", _sectio_ventus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("aspergo", SECTIONES);
}
