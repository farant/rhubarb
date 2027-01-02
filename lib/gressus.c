/* gressus.c - vide gressus.h */

#include "gressus.h"
#include "artus.h"
#include <math.h>

#define GRADUS          (STEREOMETRIA_PI / 180.0f)
#define GRAVITAS        9.81f
#define IMPETUS_CURSUS  0.5f     /* hic animalia currere incipiunt */
#define CRUS_TENSUM     0.985f   /* genu numquam omnino rectum */
#define CALX_GRADUS     -20.0f   /* planta cum calx tangit */
#define DIGITI_GRADUS   42.0f    /* planta cum digiti solum linquunt */
#define VIA_ONERIS      0.95f    /* crura: iter plantae stantis */
#define SPECIMINA       XLVIII

nomen structura {
    StereometriaVector talus;
                   f32 gradus;    /* planta: + digiti deorsum */
                   b32 stat;
} Pes;

interior f32
_miscere (
    f32 a,
    f32 b,
    f32 t)
{
    redde a + (b - a) * t;
}

interior f32
_finire (
    f32 v,
    f32 minimum,
    f32 maximum)
{
    redde v < minimum ? minimum : v > maximum ? maximum : v;
}

/* 0..1 leniter */
interior f32
_lenis (
    f32 t)
{
    t = _finire(t, 0.0f, 1.0f);
    redde t * t * (3.0f - 2.0f * t);
}

interior f32
_fractum (
    f32 v)
{
    redde v - (f32)floor((f64)v);
}

interior StereometriaVector
_locus (
    constans StereometriaMatrix* m)
{
    redde stereometria_vector(m->e[XII], m->e[XIII], m->e[XIV]);
}

interior StereometriaQuaternio
_circa_x (
    f32 gradus)
{
    redde stereometria_quaternio_ex_axe(stereometria_vector(1.0f, 0.0f,
        0.0f), gradus * GRADUS);
}

/* planta @gradus circa cardinem versa, cardo suo loco: talus */
interior StereometriaVector
_talus_circa (
    StereometriaVector talus,
    StereometriaVector cardo,
                   f32 gradus)
{
    redde stereometria_addere(cardo, stereometria_quaternio_vertere(
        _circa_x(gradus), stereometria_subtrahere(talus, cardo)));
}

/* pes stans: @u 0..1 ab ictu calcis ad digitos relictos */
interior Pes
_stans (
    constans Gressus* g,
                 i32  l,
                 f32  u)
{
    Pes p;
    f32 via = g->celeritas * g->onus * g->duratio;
    /* cursor totam plantam ponit */
    f32 ictus   = CALX_GRADUS * (1.0f - 0.7f * g->cursus);
    f32 calx    = ictus * (1.0f - _lenis(u / 0.2f));
    f32 digiti  = DIGITI_GRADUS * _lenis((u - 0.55f) / 0.45f);

    p.gradus  = u < 0.4f ? calx : digiti;
    p.talus   = _talus_circa(g->tali[l], p.gradus < 0.0f
        ? g->calces[l] : g->digiti[l], p.gradus);
    p.talus.z  += via * (0.5f - u);
    p.stat     = VERUM;
    redde p;
}

/* Hermite: loci et velocitates finium servantur */
interior f32
_hermite (
    f32 a,
    f32 va,
    f32 b,
    f32 vb,
    f32 t)
{
    f32 q = t * t;
    f32 c = q * t;

    redde a * (2.0f * c - 3.0f * q + 1.0f) + va * (c - 2.0f * q + t) + b
        * (3.0f * q - 2.0f * c) + vb * (c - q);
}

interior Pes
_pes (
    constans Gressus* g,
                 i32  l,
                 f32  phasis)
{
    Pes a;
    Pes b;
    Pes p;
    f32 u;
    f32 v;
    f32 altum;

    phasis = _fractum(phasis);
    si (phasis < g->onus)
    {
        redde _stans(g, l, phasis / g->onus);
    }
    u       = (phasis - g->onus) / (1.0f - g->onus);
    a       = _stans(g, l, 1.0f);
    b       = _stans(g, l, 0.0f);
    v       = -g->celeritas * g->duratio * (1.0f - g->onus);
    p.stat  = FALSUM;
    p.gradus   = u < 0.5f ? _miscere(a.gradus, _miscere(8.0f, 35.0f,
        g->cursus), _lenis(u * 2.0f)) : _miscere(_miscere(8.0f, 35.0f,
            g->cursus), b.gradus, _lenis(u * 2.0f - 1.0f));
    p.talus.x  = g->tali[l].x;
    /* initium celerius quam solum: pes a tergo trahitur */
    p.talus.z  = _hermite(a.talus.z, v * _miscere(0.6f, 1.0f,
        g->cursus),
        b.talus.z, v * _miscere(0.6f, 1.0f, g->cursus), u);
    /* altitudo ex imo plantae: solum numquam secatur */
    altum = g->mos.altitudo * g->crus * _miscere(0.045f, 0.22f,
        g->cursus);
    /* currens pedem statim tollit, ambulans leniter */
    {
        f32 sinus = (f32)sin((f64)(STEREOMETRIA_PI * u));

        altum *= _miscere(sinus * sinus, sinus, g->cursus);
    }
    {
        f32 calx = _talus_circa(g->tali[l], g->calces[l], p.gradus).y;
        f32 digitus = _talus_circa(g->tali[l], g->digiti[l],
            p.gradus).y;

        p.talus.y = altum + (calx > digitus ? calx : digitus);
    }
    redde p;
}

/* corpus: + sursum, contra medium suum; bis per circulum */
interior f32
_undulatio (
    constans Gressus* g,
                 f32  phasis)
{
    /* ambulans super crus rectum ascendit, currens in medio onere
     * descendit */
    f32 medium = g->onus * 0.5f;

    redde g->mos.saltus * g->crus * _miscere(0.022f, -0.05f, g->cursus)
        * (f32)cos((f64)(4.0f * STEREOMETRIA_PI * (phasis - medium)));
}

interior f32
_latus_onerum (
    constans Gressus* g,
                 f32  phasis)
{
    redde (f32)cos((f64)(2.0f * STEREOMETRIA_PI * (phasis - g->onus
        * 0.5f)));
}

b32
gressum_parare (
                Gressus* g,
      constans Sceletus* s,
                    f32  celeritas,
    constans GressusMos* mos)
{
    f32 impetus;
    i32 l;
    i32 k;

    g->sceletus        = s;
    g->mos.passus      = 1.0f;
    g->mos.altitudo    = 1.0f;
    g->mos.saltus      = 1.0f;
    g->mos.inclinatio  = 1.0f;
    g->mos.bracchia    = 1.0f;
    g->mos.nutatio     = 1.0f;
    g->crus            = 0.0f;
    g->demissio        = 0.0f;
    si (mos)
    {
        g->mos = *mos;
    }
    si (celeritas <= 0.0f)
    {
        redde FALSUM;
    }
    per (l = ZEPHYRUM; l < SCELETUS_LATERA; l++)
    {
        si (   s->nodi[SCELETUS_CRUS + l] < ZEPHYRUM
            || s->nodi[SCELETUS_TIBIA + l] < ZEPHYRUM
            || s->nodi[SCELETUS_PES + l] < ZEPHYRUM
            || s->solearum[l] == ZEPHYRUM)
        {
            redde FALSUM;
        }
        g->tali[l]    = _locus(&s->quies[s->nodi[SCELETUS_PES + l]]);
        g->calces[l]  = sceletus_soleam_locare(s, s->quies, l,
            ZEPHYRUM);
        g->digiti[l]  = g->calces[l];
        per (k = I; k < s->solearum[l]; k++)
        {
            StereometriaVector p = sceletus_soleam_locare(s, s->quies,
                l,
                k);

            g->calces[l] = p.z < g->calces[l].z ? p : g->calces[l];
            g->digiti[l] = p.z > g->digiti[l].z ? p : g->digiti[l];
        }
        /* planta plana putatur, in solo */
        g->tali[l].y    -= g->calces[l].y < g->digiti[l].y
            ? g->calces[l].y : g->digiti[l].y;
        g->calces[l].y = 0.0f;
        g->digiti[l].y = 0.0f;
        /* ultimi digiti molliter flectuntur: cardo paulo retro */
        g->digiti[l].z  -= 0.15f * (g->digiti[l].z - g->calces[l].z);
        g->crus += 0.5f * (stereometria_longitudo(
            stereometria_subtrahere(_locus(&s->quies[s->nodi[
                SCELETUS_CRUS + l]]), _locus(&s->quies[s->nodi[
                    SCELETUS_TIBIA + l]]))) + stereometria_longitudo(
                        stereometria_subtrahere(_locus(&s->quies[
                            s->nodi[SCELETUS_TIBIA + l]]), _locus(
                                &s->quies[s->nodi[SCELETUS_PES
                                    + l]]))));
    }
    impetus       = celeritas * celeritas / (GRAVITAS * g->crus);
    g->celeritas  = celeritas;
    g->cursus     = _lenis((impetus - 0.6f * IMPETUS_CURSUS) / (1.4f
        * IMPETUS_CURSUS));
    /* Alexander: passus duo / crus = 2.3 Fr^0.3 */
    g->duratio = g->mos.passus * 2.3f * g->crus * (f32)exp(0.3 * log(
        (f64)impetus)) / celeritas;
    g->onus = _miscere(0.62f, 0.36f, g->cursus);
    /* crus stans non ultra vires extenditur: velox diutius volat */
    si (celeritas * g->duratio * g->onus > VIA_ONERIS * g->crus)
    {
        g->onus = VIA_ONERIS * g->crus / (celeritas * g->duratio);
    }
    /* pelvis tam alta quam crura per circulum totum sinunt */
    per (k = ZEPHYRUM; k < SPECIMINA; k++)
    {
        f32 phasis = (f32)k / (f32)SPECIMINA;

        per (l = ZEPHYRUM; l < SCELETUS_LATERA; l++)
        {
            StereometriaVector coxa = _locus(&s->quies[s->nodi[
                SCELETUS_CRUS + l]]);
                           Pes p = _pes(g, l, phasis + (l ? 0.5f
                               : 0.0f));
                           f32 z = p.talus.z - coxa.z;
                           f32 x = p.talus.x - coxa.x;
                           f32 q = g->crus * CRUS_TENSUM;
                           f32 y = q * q - z * z - x * x;

            y = p.talus.y + (y > 0.0f ? (f32)sqrt((f64)y) : 0.0f)
                - _undulatio(g, phasis);
            g->demissio = coxa.y - y > g->demissio ? coxa.y - y
                : g->demissio;
        }
    }
    redde VERUM;
}

vacuum
gressum_ponere (
          constans Gressus* g,
        StereometriaMatrix* matrices,
                       f32  phasis)
{
    constans Sceletus* s = g->sceletus;
                  f32  sinus = (f32)sin((f64)(2.0f * STEREOMETRIA_PI
                      * (phasis - g->onus * 0.5f)));
                  f32 onus = _latus_onerum(g, phasis);
                  f32 inclinatio = g->mos.inclinatio * _miscere(3.0f,
                      13.0f, g->cursus);
                  f32 gyrus = g->mos.bracchia * _miscere(6.0f, 10.0f,
                      g->cursus) * -sinus;
                  f32 bracchium = g->mos.bracchia * _miscere(20.0f,
                      42.0f, g->cursus);
                  f32 y = _undulatio(g, phasis) - g->demissio;
                  f32 x = g->mos.nutatio * g->crus * _miscere(0.03f,
                      0.01f, g->cursus) * onus;
                  i32 l;
                  i32 k;

    per (k = ZEPHYRUM; k < s->statua->nodorum; k++)
    {
        matrices[k].e[XII]   += x;
        matrices[k].e[XIII]  += y;
    }
    /* corpus: ante inclinatur, umeri contra crura vertuntur */
    artus_os_vertere(s, matrices, SCELETUS_CORPUS,
        stereometria_quaternio_multiplicare(
            stereometria_quaternio_ex_axe(stereometria_vector(0.0f,
            1.0f,
                0.0f), gyrus * GRADUS), _circa_x(inclinatio)));
    si (s->nodi[SCELETUS_CAPUT] >= ZEPHYRUM)
    {
        artus_os_vertere(s, matrices, SCELETUS_CAPUT,
            stereometria_quaternio_multiplicare(
                stereometria_quaternio_ex_axe(stereometria_vector(0.0f,
                    1.0f, 0.0f), -gyrus * GRADUS), _circa_x(-0.8f
                        * inclinatio)));
    }
    per (l = ZEPHYRUM; l < SCELETUS_LATERA; l++)
    {
        i32 os  = (i32)SCELETUS_BRACCHIUM + l;
        f32 q   = l ? -sinus : sinus;
        Pes p;

        si (s->nodi[os] >= ZEPHYRUM)
        {
            /* negativum: bracchium ante */
            artus_os_vertere(s, matrices, os, _circa_x(-bracchium
                * q + 0.6f * inclinatio));
        }
        os = (i32)SCELETUS_ANTEBRACCHIUM + l;
        si (s->nodi[os] >= ZEPHYRUM)
        {
            artus_os_vertere(s, matrices, os, _circa_x(-_miscere(12.0f,
                75.0f, g->cursus) - 0.3f * bracchium * (q > 0.0f ? q
                    : 0.0f)));
        }
        /* crura postremo: quidquid corpus fecit, pedes suo loco */
        p   = _pes(g, l, phasis + (l ? 0.5f : 0.0f));
        os  = (i32)SCELETUS_PES + l;
        (vacuum)artus_crus_ponere(s, matrices, l, p.talus, 1.0f);
        artus_os_vertere(s, matrices, os, _circa_x(p.gradus));
    }
}
