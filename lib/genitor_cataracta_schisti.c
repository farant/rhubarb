/* genitor_cataracta_schisti.c - vide genitor_cataracta_schisti.h */
#include "genitor_cataracta_schisti.h"
#include "fixus.h"
#include "mathematica.h"
#include "schistus.h"
#include "schistus_moles.h"
#include "schistus_petra.h"
#include "statua_structor.h"
#include <string.h>

#define PAR_GRADUS      (SCHISTUS_PARAMETRA)
#define PAR_ALTITUDO    (SCHISTUS_PARAMETRA + I)
#define PAR_LATITUDO    (SCHISTUS_PARAMETRA + II)
#define PAR_PLANITIES   (SCHISTUS_PARAMETRA + III)
#define PAR_RIPA        (SCHISTUS_PARAMETRA + IV)
#define PAR_FRACTURA    (SCHISTUS_PARAMETRA + V)
#define PAR_FOLIA       (SCHISTUS_PARAMETRA + VI)
#define PAR_COMMISSURAE (SCHISTUS_PARAMETRA + VII)
#define PAR_AQUA        (SCHISTUS_PARAMETRA + VIII)
#define PAR_VESTIS      (SCHISTUS_PARAMETRA + IX)
#define PAR_CELLA       (SCHISTUS_PARAMETRA + X)
#define PROPRIA         XI

#define RIVUS_GRADUUM   641u

#define DUO_PI            6.283185307179586

#define INCLINATIO_MINIMA 2.0f
#define INCLINATIO_MAXIMA 25.0f
#define GRADUS_MAXIMI     VIII
#define TRANSVERSA_PARS   0.7f
#define RECESSUS_FRONTIS  0.18f
#define RIPAE_LATITUDO    5.0f
#define PISCINA_LABORIS   ((memoriae_index)XVI * MXXIV * MXXIV)

/* craticula aquae */
#define AQUAE_CELLA       0.25f
#define AQUAE_ALTA        0.14f     /* pellicula super petram */
#define FUNDI_ALTA        0.02f     /* petra sub stagno pedis */
#define AQUAE_ULTRA       3.0f      /* ultra pedem in humo */
#define AQUAE_CASUS       XII       /* cellae: aqua desuper venit */
#define AQUAE_CURSUS      400
#define NULLA             (-1000.0f)
#define PLENA             1000.0f
#define STAGNI_LATERA     XXXII
#define SPUMAE_CLIVUS     1.0f      /* ruptura per cellam */

hic_manens constans GenitorParametrum PARAMETRA_CATARACTAE[PROPRIA] = {
    { "gradus", "how many steps", 1.0f, 6.0f, 3.0f, 1.0f },
    { "altitudo", "total drop (ft)", 6.0f, 60.0f, 24.0f, 2.0f },
    { "latitudo", "width of the stream (ft)",
        4.0f, 40.0f, 20.0f, 1.0f },
    { "planities", "length of each step (ft)",
        6.0f, 40.0f, 14.0f, 1.0f },
    { "ripa", "banks above the stream (ft)",
        0.0f, 20.0f, 4.0f, 1.0f },
    { "fractura", "ragged: blocks fallen out",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "folia", "thin leaves split at the edges",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "commissurae", "share of seams standing open",
        0.0f, 1.0f, 0.4f, 0.05f },
    { "aqua", "water: 0 = dry", 0.0f, 1.0f, 1.0f, 1.0f },
    { "vestis", "surface: 0 = plain gray", 0.0f, 1.0f, 1.0f, 1.0f },
    { "cella", "mesh cell: 0 = 0.5 .. 3 = 0.18 units",
        0.0f, 3.0f, 2.0f, 1.0f }
};

/* in flumine */
#define MERSA             0.25f     /* petra sub aqua */
#define LACUNAE_ALTA      0.45f     /* fundus lacunae sub labro */
#define FUNDI_CRASSITUDO  0.9f      /* petra sub alveo sine cavo */
#define RIPAE_TUMOR       0.9f      /* petra supra solum ripae */
#define ALVEI_ORA         0.4f      /* limatur ultra marginem aquae */
#define AGGER_ALTUS       0.6f      /* petra supra aquam ubi ripa deest */
#define AGGER_LATUS       2.0f      /* ab aqua; ultra ad solum descendit */
#define AGGERIS_CLIVUS    1.6f
#define AGGERIS_MEDULLA   0.9f      /* lata: hic nulla tabula deest */
#define FINIS_LENIS       3.0f
#define SUTURA_LATENS     0.6f      /* sub forma priore */
#define ALTITUDO_NULLA    (-1000.0f)

/* sectio: 'foras' cum cursu spectat, contra descensum laminarum */
nomen structura {
              f32 familia[SCHISTUS_PARAMETRA];
    SchistusMoles moles;
              s32 gradus;
              f32 labra[GRADUS_MAXIMI];  /* locus labri, summo primo */
              f32 altae[GRADUS_MAXIMI + I]; /* altitudo labri; ultima
                                             * humus */
                          f32  dimidia;     /* alvei */
                          f32  ripa;
                          f32  tangens;     /* laminarum */
                          f64  phasis[III];
    constans CataractaeFlumen* flumen;   /* aut NIHIL */
} Cataracta;

nomen structura {
     s32  latae;       /* secundum rivum transversum */
     s32  longae;      /* secundum cursum */
     f32  origo_w;
     f32  origo_l;
     f32* petra;       /* altitudo petrae */
     f32* aqua;        /* altitudo aquae, NULLA ubi sicca */
     f32* labor;
} Craticula;

interior f32
_minor (
    f32 a,
    f32 b)
{
    redde a < b ? a : b;
}

interior f32
_maior (
    f32 a,
    f32 b)
{
    redde a > b ? a : b;
}

interior f32
_gradatio (
    f32 a,
    f32 b,
    f32 v)
{
    f32 t = _maior(0.0f, _minor(1.0f, (v - a) / (b - a)));

    redde t * t * (3.0f - 2.0f * t);
}

/* valor inter puncta fluminis; ultra ea valor extremus */
interior f32
_in_via (
    constans CataractaeFlumen* r,
                 constans f32* valores,
                          f32  w)
{
    s32 k = I;
    f32 t;

    dum (k < r->puncta - I && r->via[k] < w)
    {
        k++;
    }
    t = r->via[k] - r->via[k - I];
    t = t > 0.0001f ? (w - r->via[k - I]) / t : 0.0f;
    t = _maior(0.0f, _minor(1.0f, t));
    redde valores[k - I] + (valores[k] - valores[k - I]) * t;
}

/* solum vocantis in (l, w) */
interior f32
_solum (
    constans CataractaeFlumen* r,
                          f32  l,
                          f32  w)
{
    f32 a = _maior(0.0f, _minor((f32)(r->sectiones - I) - 0.001f,
        w - r->initium));
    f32 b = _maior(0.0f, _minor((f32)(CATARACTAE_LATERA - I) - 0.001f,
        l + (f32)CATARACTAE_SEMILATA));
             s32  i = (s32)a;
             s32  j = (s32)b;
    constans f32* s = r->solum + i * CATARACTAE_LATERA + j;

    a -= (f32)i;
    b -= (f32)j;
    redde (s[ZEPHYRUM] * (1.0f - b) + s[I] * b) * (1.0f - a)
        + (s[CATARACTAE_LATERA] * (1.0f - b)
            + s[CATARACTAE_LATERA + I] * b) * a;
}

/* labrum inaequale, sed numquam ultra aquam cadentem */
interior f32
_labrum (
    constans Cataracta* q,
                   s32  k,
                   f32  l)
{
    redde q->labra[k] + 0.3f * ((f32)mathematica_sinus((f64)l * 0.9
        + q->phasis[I]) - 1.0f);
}

/* summum petrae ante labrum k (post ultimum: k = gradus), @retro
 * unitates ab eo: post labrum lacuna */
interior f32
_summum_gradus (
    constans Cataracta* q,
                   s32  k,
                   f32  retro)
{
    redde q->altae[k] - MERSA - _minor(retro * 0.12f, LACUNAE_ALTA);
}

/* summum petrae in alveo fluminis; ALTITUDO_NULLA ubi nulla est */
interior f32
_alveus (
    constans Cataracta* q,
                   f32  l,
                   f32  w)
{
    constans CataractaeFlumen* r    = q->flumen;
                          f32  aqua  = _in_via(r,
                              r->aqua, w) - MERSA;
                          s32 k;

    per (k = ZEPHYRUM; k < q->gradus; k++)
    {
        f32 retro = _labrum(q, k, l) - w;

        si (retro > 0.0f)
        {
            redde _minor(aqua, _summum_gradus(q, k, retro));
        }
    }
    redde r->pergit ? _minor(aqua, _summum_gradus(q, k, 0.0f))
        : ALTITUDO_NULLA;
}

/* AGGER: ubi solum trans ripam infra aquam iacet petra ipsa aquam
 * tenet, ne margo eius pateat. Ubi solum satis altum est nihil mutat */
interior f32
_agger (
    constans CataractaeFlumen* r,
                          f32  w,
                          f32  ultra,
                          f32  finis)
{
    redde _in_via(r, r->aqua, w) + AGGER_ALTUS
        - AGGERIS_CLIVUS * _maior(0.0f, ultra - AGGER_LATUS)
        - 3.0f * (1.0f - finis);
}

/* petra in flumine: alveus, et ripae quae ex solo exstant et in id
 * iterum intrant */
interior f32
_superficies_fluminis (
    constans Cataracta* q,
                   f32  l,
                   f32  w)
{
    constans CataractaeFlumen* r  = q->flumen;
    f32 a                         = l - _in_via(r, r->medium, w);
    f32 dimidium                  = _in_via(r, r->dimidium, w);
    f32 ultra                     = (a < 0.0f ? -a : a) - dimidium;
    f32 alveus                    = _alveus(q, l, w);
    f32 finis;
    f32 tumor;
    f32 ripa;

    si (alveus <= ALTITUDO_NULLA)
    {
        redde alveus;
    }
    ripa   = _gradatio(0.0f, 1.2f, ultra);
    /* petra in ripa: extat prope aquam, ultra sub solum abit */
    tumor = RIPAE_TUMOR * (1.0f + 0.5f * (f32)mathematica_sinus(
        (f64)w * 0.7 + (a < 0.0f ? 2.1 : 0.0) + q->phasis[II]));
    finis = _minor(r->sutura > r->initium ? 1.0f
        : _gradatio(0.0f, FINIS_LENIS, w - r->initium),
        r->pergit ? _gradatio(0.0f, FINIS_LENIS, r->finis - w) : 1.0f);
    tumor = tumor * finis - (RIPAE_TUMOR + 1.6f)
        * _gradatio(2.0f, CATARACTAE_RIPA - 0.5f, ultra)
        - 0.6f * (1.0f - finis);
    alveus += (_maior(_solum(r, l, w) + tumor, _agger(r, w, ultra,
        finis)) - alveus) * ripa;
    redde w < r->sutura ? alveus - SUTURA_LATENS : alveus;
}

/* medulla aggeris: iuxta aquam petra sine cavo, ne ubi tabula excidit
 * margo aquae pateat. @a: ultra oram limatam; negativum intus */
interior f32
_medulla (
    constans Cataracta* q,
                   f32  a,
                   f32  w,
                   f32  y)
{
    constans CataractaeFlumen* r  = q->flumen;
    f32 aqua                      = _in_via(r, r->aqua, w);
    f32 e     = y - aqua - 0.32f - 0.16f * (f32)mathematica_sinus(
        (f64)w * 1.9 + q->phasis[II]);

    e = _maior(e, _maior(-a, a - AGGERIS_MEDULLA));
    e = _maior(e, aqua - 2.0f - y);
    redde _maior(e, _maior(r->initium + 1.0f - w,
        w - r->finis + (r->pergit ? 1.0f : 0.0f)));
}

/* SchistusLima: in aqua sola. Gradus ut unio formarum: quaeque ante
 * labrum suum et infra aquam suam. Facies ergo planae fiunt */
interior b32
_lima (
       constans vacuum* contextus,
    StereometriaVector  p,
                   f32* extra,
                   f32* intus)
{
    constans Cataracta* q = (constans Cataracta*)contextus;
    constans CataractaeFlumen* r = q->flumen;
    f32 l = stereometria_productum(p, q->moles.secundum);
    f32 w = stereometria_productum(p, q->moles.foras);
    f32 a = l - _in_via(r, r->medium, w);
    f32 e = 1000.0f;
    s32 k;

    a = (a < 0.0f ? -a : a) - _in_via(r, r->dimidium, w)
        - ALVEI_ORA;
    si (a > 1.0f)
    {
        redde FALSUM;
    }
    /* ante suturam pars superior regnat: haec sub ea latet */
    si (w < r->sutura)
    {
        p.y += SUTURA_LATENS;
    }
    per (k = ZEPHYRUM; k < q->gradus; k++)
    {
        f32 ante = w - _labrum(q, k, l);

        e = _minor(e, _maior(ante, p.y - _summum_gradus(q, k,
            _maior(0.0f, -ante))));
    }
    si (r->pergit)
    {
        e = _minor(e, p.y - _summum_gradus(q, k, 0.0f));
    }
    e = _maior(e, p.y - (_in_via(r, r->aqua, w) - MERSA));
    /* extra fines suos forma nusquam procedit */
    e = _maior(e, w - r->finis);
    si (!(r->sutura > r->initium))
    {
        e = _maior(e, r->initium - w);
    }
    *extra = _minor(e, -a);
    *intus = _minor(_maior(e + FUNDI_CRASSITUDO, a),
        _medulla(q, a, w, p.y));
    redde VERUM;
}

/* medium alvei in loco w: rivus leniter flectitur */
interior f32
_medium (
    constans Cataracta* q,
                   f32  w)
{
    redde q->dimidia * 0.35f * (f32)mathematica_sinus((f64)w * 0.16
        + q->phasis[ZEPHYRUM]);
}

/* superficies petrae super (l, w) */
interior f32
_superficies (
    constans Cataracta* q,
                   f32  l,
                   f32  w,
                   f32  y)
{
    f32 a      = l - _medium(q, w);
    f32 latus  = a < 0.0f ? -a : a;
    f32 ripa    = _gradatio(q->dimidia, q->dimidia + 1.6f,
        latus);
    f32 finis   = _gradatio(q->moles.longa * 0.72f, q->moles.longa,
        l < 0.0f ? -l : l);
    /* labrum non rectum: medium aqua retro edit */
    f32 fluctus = 0.9f * (f32)mathematica_sinus((f64)l * 0.55
        + q->phasis[I]);
    f32 alta    = 0.0f;
    s32 k;

    per (k = ZEPHYRUM; k < q->gradus; k++)
    {
        f32 locus = q->labra[k] + fluctus + 1.2f * ripa
            - RECESSUS_FRONTIS * (y - q->altae[k + I]);

        si (w < locus)
        {
            f32 ruptura = q->altae[k] - q->altae[k + I];

            /* post labrum lamina retro descendit: lacuna */
            alta = q->altae[k] - _minor((locus - w) * q->tangens
                * (1.0f - ripa), ruptura * 0.45f);
            frange;
        }
    }
    si (k == q->gradus)
    {
        redde -4.0f;
    }
    redde (alta + ripa * q->ripa * (1.0f + 0.25f
        * (f32)mathematica_sinus((f64)w * 0.41 + q->phasis[II])))
        * (1.0f - 0.55f * finis);
}

interior f32
_extra (
       constans vacuum* contextus,
    StereometriaVector  p,
                   s32  fasciculus)
{
    constans Cataracta* q = (constans Cataracta*)contextus;
                   f32  l = stereometria_productum(p,
                       q->moles.secundum);
                   f32 w = stereometria_productum(p, q->moles.foras);
                   f32 extra;

    (vacuum)fasciculus;
    extra = (p.y - (q->flumen ? _superficies_fluminis(q, l, w)
        : _superficies(q, l, w, p.y))) * 1.4f;
    si (q->flumen)
    {
        f32 a = l - _in_via(q->flumen, q->flumen->medium, w);

        extra = _maior(extra, w - q->moles.fines[I]);
        extra = _maior(extra, (a < 0.0f ? -a : a) - CATARACTAE_RIPA
            - _in_via(q->flumen, q->flumen->dimidium, w));
    }
    extra = _maior(extra, (l < 0.0f ? -l : l) - q->moles.longa);
    redde _maior(extra, q->moles.fines[ZEPHYRUM] - w);
}

/* flumen datum: gradus, labra, fines ex eo; laminae ut petitio eas
 * cadere iubet */
interior vacuum
_flumen_sequi (
                    Cataracta* q,
    constans CataractaeFlumen* r)
{
    f32 altissima = 0.0f;
    f32 latissima = 0.0f;
    s32 k;

    q->flumen           = r;
    q->moles.foras      = stereometria_vector(r->cursus_x, 0.0f,
        r->cursus_z);
    q->moles.secundum   = stereometria_vector(-r->cursus_z, 0.0f,
        r->cursus_x);
    q->gradus           = r->gradus;
    per (k = ZEPHYRUM; k < r->gradus; k++)
    {
        q->labra[k] = r->labra[k];
        q->altae[k] = r->altae[k];
    }
    q->altae[k] = r->altae[k];
    per (k = ZEPHYRUM; k < r->sectiones * CATARACTAE_LATERA; k++)
    {
        f32 w = r->initium + (f32)(k / CATARACTAE_LATERA);
        f32 l = (f32)(k % CATARACTAE_LATERA - CATARACTAE_SEMILATA);
        f32 medium = _in_via(r, r->medium, w);
        f32 dimidium = _in_via(r, r->dimidium, w);

        latissima = _maior(latissima, (medium < 0.0f ? -medium
            : medium) + dimidium);
        l = l < medium ? medium - l : l - medium;
        si (l < dimidium + CATARACTAE_RIPA - 1.0f)
        {
            altissima = _maior(altissima, _maior(r->solum[k],
                _in_via(r, r->aqua, w) + AGGER_ALTUS - RIPAE_TUMOR));
        }
    }
    q->moles.longa = _minor(latissima + CATARACTAE_RIPA,
        (f32)CATARACTAE_SEMILATA);
    q->moles.fundus           = r->fundus;
    q->moles.alta             = altissima + RIPAE_TUMOR;
    q->moles.fines[ZEPHYRUM]  = r->initium;
    q->moles.fines[I]         = r->finis;
    q->moles.lima             = _lima;
}

interior b32
_cataractam_parare (
                     Cataracta* q,
      constans GenitorPetitio*  petitio,
    constans CataractaeFlumen*  flumen)
{

               constans f32* v = petitio->valores;
    constans SchistusCampus* campus;
                        f32  planities;
                        f32  locus;
                        f32  summa = 0.0f;
                        f32  ruptura[GRADUS_MAXIMI];
                        s32  k;

    memset(q, ZEPHYRUM, magnitudo(*q));
    memcpy(q->familia, v, magnitudo(q->familia));
    si (!flumen)
    {
        q->familia[SCHISTUS_INCLINATIO] = _minor(INCLINATIO_MAXIMA,
            _maior(INCLINATIO_MINIMA, v[SCHISTUS_INCLINATIO]));
    }
    si (!schistus_petram_parare(q->familia, petitio->semen,
            &q->moles.petra))
    {
        redde FALSUM;
    }
    campus = &q->moles.petra.campus;
    per (k = ZEPHYRUM; k < III; k++)
    {
        q->phasis[k] = DUO_PI * (f64)schistus_petrae_fortuna(
            &q->moles.petra, k, ZEPHYRUM, RIVUS_GRADUUM);
    }
    q->moles.secundum  = campus->directio;
    q->moles.foras     = stereometria_normalizare(stereometria_vector(
        -campus->normalis.x, 0.0f, -campus->normalis.z));
    q->gradus       = fixus_coge((s32)(v[PAR_GRADUS] + 0.5f), I,
        GRADUS_MAXIMI);
    q->moles.alta  = schistus_unitates(v[PAR_ALTITUDO]);
    q->dimidia     = schistus_unitates(v[PAR_LATITUDO]) * 0.5f;
    q->ripa        = schistus_unitates(v[PAR_RIPA]);
    q->tangens     = campus->sinus / campus->cosinus;
    q->moles.longa  = q->dimidia * 1.35f + RIPAE_LATITUDO
        + q->ripa * 0.5f;
    /* gradus inaequales: alti et humiles, longi et breves */
    per (k = ZEPHYRUM; k < q->gradus; k++)
    {
        ruptura[k] = 0.6f + 0.8f * schistus_petrae_fortuna(
            &q->moles.petra, k, I, RIVUS_GRADUUM);
        summa += ruptura[k];
    }
    planities           = schistus_unitates(v[PAR_PLANITIES]);
    locus               = 0.0f;
    q->altae[ZEPHYRUM]  = q->moles.alta;
    per (k = ZEPHYRUM; k < q->gradus; k++)
    {
        locus += planities * (0.75f + 0.5f * schistus_petrae_fortuna(
            &q->moles.petra, k, II, RIVUS_GRADUUM));
        q->labra[k]      = locus;
        q->altae[k + I]  = k + I == q->gradus ? 0.0f : q->altae[k]
            - q->moles.alta * ruptura[k] / summa;
    }
    /* origo in medio vestigii */
    per (k = ZEPHYRUM; k < q->gradus; k++)
    {
        q->labra[k] -= locus * 0.5f;
    }
    q->moles.fines[ZEPHYRUM]  = -locus * 0.5f;
    q->moles.fines[I]         = locus * 0.5f + 2.5f;
    q->moles.alta             += q->ripa * 1.25f;
    si (flumen)
    {
        _flumen_sequi(q, flumen);
    }
    q->moles.fractura         = _maior(0.0f, _minor(1.0f,
        v[PAR_FRACTURA])) * 0.6f;
    q->moles.transversa   = campus->spatium * TRANSVERSA_PARS;
    q->moles.folia        = v[PAR_FOLIA];
    q->moles.commissurae  = v[PAR_COMMISSURAE];
    q->moles.cella        = v[PAR_CELLA];
    q->moles.extra        = _extra;
    q->moles.contextus    = q;
    q->moles.petra.longa  = q->moles.longa + q->moles.alta;
    redde VERUM;
}

/* triangulum petrae (w, y, l) in craticulam: altitudo maxima */
interior vacuum
_triangulum_metiri (
                      Craticula* c,
    constans StereometriaVector  p[III])
{
    f32 area = (p[I].x - p[ZEPHYRUM].x) * (p[II].z - p[ZEPHYRUM].z)
        - (p[II].x - p[ZEPHYRUM].x) * (p[I].z - p[ZEPHYRUM].z);
    f32 imum_w    = _minor(p[ZEPHYRUM].x, _minor(p[I].x, p[II].x));
    f32 imum_l    = _minor(p[ZEPHYRUM].z, _minor(p[I].z, p[II].z));
    f32 summum_w  = _maior(p[ZEPHYRUM].x, _maior(p[I].x, p[II].x));
    f32 summum_l  = _maior(p[ZEPHYRUM].z, _maior(p[I].z, p[II].z));
    s32 i;
    s32 j;
    s32 i0 = (s32)_maior(0.0f, imum_w);
    s32 j0 = (s32)_maior(0.0f, imum_l);
    s32 i1 = (s32)_minor((f32)(c->longae - I), summum_w);
    s32 j1 = (s32)_minor((f32)(c->latae - I), summum_l);

    si (   (area < 0.00001f && area > -0.00001f) || summum_w < 0.0f
        || summum_l < 0.0f)
    {
        redde;
    }
    per (i = i0; i <= i1; i++)
    {
        per (j = j0; j <= j1; j++)
        {
             f32 w = (f32)i;
             f32 l = (f32)j;
             f32 a = ((p[I].x - w) * (p[II].z - l) - (p[II].x - w)
                 * (p[I].z - l)) / area;
             f32 b = ((p[II].x - w) * (p[ZEPHYRUM].z - l)
                 - (p[ZEPHYRUM].x - w) * (p[II].z - l)) / area;
             f32  d      = 1.0f - a - b;
             f32* locus  = &c->petra[i * c->latae + j];

            si (a >= -0.001f && b >= -0.001f && d >= -0.001f)
            {
                *locus = _maior(*locus, a * p[ZEPHYRUM].y + b * p[I].y
                    + d * p[II].y);
            }
        }
    }
}

interior b32
_petram_metiri (
             constans Cataracta* q,
    constans StereometriaVector* anguli,
                            i32  triangula,
                        Piscina* labor,
                      Craticula* c)
{
    memoriae_index numerus;
    memoriae_index n;
               i32 t;
               s32 i;
               s32 j;
               f32 latus = q->dimidia * 1.35f + 2.5f;

    c->origo_w = q->moles.fines[ZEPHYRUM];
    c->origo_l = -latus;
    c->longae   = (s32)((q->labra[q->gradus - I] + AQUAE_ULTRA
        + 2.5f - c->origo_w) / AQUAE_CELLA) + I;
    c->latae    = (s32)(2.0f * latus / AQUAE_CELLA) + I;
    numerus     = (memoriae_index)c->longae
        * (memoriae_index)c->latae;
    c->petra  = (f32*)piscina_allocare(labor, numerus
        * magnitudo(f32));
    c->aqua   = (f32*)piscina_allocare(labor, numerus
        * magnitudo(f32));
    c->labor  = (f32*)piscina_allocare(labor, numerus
        * magnitudo(f32));
    si (!c->petra || !c->aqua || !c->labor)
    {
        redde FALSUM;
    }
    per (n = ZEPHYRUM; n < numerus; n++)
    {
        c->petra[n] = 0.0f;
    }
    per (t = ZEPHYRUM; t < triangula; t++)
    {
        StereometriaVector p[III];
                       s32 k;

        per (k = ZEPHYRUM; k < III; k++)
        {
            StereometriaVector m = schistus_petrae_in_mundum(
                &q->moles.petra, anguli[t * III + (i32)k]);

            p[k] = stereometria_vector((stereometria_productum(m,
                q->moles.foras) - c->origo_w) / AQUAE_CELLA, m.y,
                (stereometria_productum(m, q->moles.secundum)
                - c->origo_l) / AQUAE_CELLA);
        }
        _triangulum_metiri(c, p);
    }
    /* cella una dilatatur: aqua ante petram cadit, non in ea */
    memcpy(c->labor, c->petra, numerus * magnitudo(f32));
    per (i = ZEPHYRUM; i < c->longae; i++)
    {
        per (j = ZEPHYRUM; j < c->latae; j++)
        {
            s32 di;
            s32 dj;

            per (di = -I; di <= I; di++)
            {
                per (dj = -I; dj <= I; dj++)
                {
                    s32 a = fixus_coge(i + di, ZEPHYRUM,
                        c->longae - I);
                    s32 b = fixus_coge(j + dj, ZEPHYRUM,
                        c->latae - I);

                    c->petra[i * c->latae + j] = _maior(
                        c->petra[i * c->latae + j],
                        c->labor[a * c->latae + b]);
                }
            }
        }
    }
    redde VERUM;
}

/* cellam unam implere: aqua ad humillimum vicinum descendit, sed
 * numquam infra petram. Redde: an mutata sit */
interior b32
_implere (
    Craticula* c,
          s32  i,
          s32  j)
{
     f32  vicina  = PLENA;
     f32* locus   = &c->labor[i * c->latae + j];
     f32  nova;

    si (i > ZEPHYRUM)
    {
        vicina = _minor(vicina, c->labor[(i - I) * c->latae + j]);
    }
    si (i < c->longae - I)
    {
        vicina = _minor(vicina, c->labor[(i + I) * c->latae + j]);
    }
    si (j > ZEPHYRUM)
    {
        vicina = _minor(vicina, c->labor[i * c->latae + j - I]);
    }
    si (j < c->latae - I)
    {
        vicina = _minor(vicina, c->labor[i * c->latae + j + I]);
    }
    nova = _maior(c->petra[i * c->latae + j], vicina);
    si (nova < *locus)
    {
        *locus = nova;
        redde VERUM;
    }
    redde FALSUM;
}

/* aquam in alveum fundere: lacunae ad labrum plenae ('labor'), deinde
 * quae cellae madeant */
interior vacuum
_aquam_fundere (
    constans Cataracta* q,
             Craticula* c)
{
    s32 cursus;
    s32 i;
    s32 j;
    b32 mutata = VERUM;

    /* exitus solus: ordo ultimus, in humo */
    per (i = ZEPHYRUM; i < c->longae; i++)
    {
        per (j = ZEPHYRUM; j < c->latae; j++)
        {
            c->labor[i * c->latae + j] = i == c->longae - I
                ? c->petra[i * c->latae + j] : PLENA;
        }
    }
    per (cursus = ZEPHYRUM; mutata && cursus < AQUAE_CURSUS; cursus++)
    {
        mutata = FALSUM;
        per (i = c->longae - II; i >= ZEPHYRUM; i--)
        {
            per (j = ZEPHYRUM; j < c->latae; j++)
            {
                mutata = _implere(c, i, j) || mutata;
            }
            per (j = c->latae - I; j >= ZEPHYRUM; j--)
            {
                mutata = _implere(c, i, j) || mutata;
            }
        }
        per (i = ZEPHYRUM; i < c->longae - I; i++)
        {
            per (j = ZEPHYRUM; j < c->latae; j++)
            {
                mutata = _implere(c, i, j) || mutata;
            }
        }
    }
    per (i = ZEPHYRUM; i < c->longae; i++)
    {
        f32 w        = c->origo_w + (f32)i * AQUAE_CELLA;
        f32 desuper  = NULLA;
        s32 k;

        /* aqua non altior est quam alveus unde venit */
        per (k = fixus_coge(i - AQUAE_CASUS, ZEPHYRUM, i); k <= i;
            k++)
        {
            f32 imum = PLENA;

            per (j = ZEPHYRUM; j < c->latae; j++)
            {
                imum = _minor(imum, c->labor[k * c->latae + j]);
            }
            desuper = _maior(desuper, imum);
        }
        per (j = ZEPHYRUM; j < c->latae; j++)
        {
            f32 l = c->origo_l + (f32)j * AQUAE_CELLA - _medium(q, w);
            f32 altitudo = c->labor[i * c->latae + j];
            /* in humo aqua in rotundum desinit */
            f32 ultra = _maior(0.0f, (w - q->labra[q->gradus - I]
                - 2.5f) / AQUAE_ULTRA);
            f32 lata = (q->dimidia + 0.4f) * (1.0f - ultra * ultra);

            c->aqua[i * c->latae + j] = (l < 0.0f ? -l : l) < lata
                && altitudo < desuper + 0.35f ? altitudo + AQUAE_ALTA
                : NULLA;
        }
    }
}

/* margo aquae sub petram ripae intrat: vicini sicci altitudinem
 * humillimam accipiunt */
interior f32
_altitudo_aquae (
    constans Craticula* c,
                   s32  i,
                   s32  j)
{
    f32 altitudo = c->aqua[i * c->latae + j];
    s32 di;
    s32 dj;

    si (altitudo > NULLA)
    {
        redde altitudo;
    }
    altitudo = PLENA;
    per (di = -I; di <= I; di++)
    {
        per (dj = -I; dj <= I; dj++)
        {
            s32 a = fixus_coge(i + di, ZEPHYRUM, c->longae - I);
            s32 b = fixus_coge(j + dj, ZEPHYRUM, c->latae - I);

            si (c->aqua[a * c->latae + b] > NULLA)
            {
                altitudo = _minor(altitudo, c->aqua[a * c->latae
                    + b]);
            }
        }
    }
    redde altitudo - AQUAE_ALTA * 0.5f;
}

/* stagnum ad pedem: ellipsis plana, retro sub petram pergit */
interior vacuum
_stagnum_pingere (
    constans Cataracta* q,
        StatuaStructor* structor,
                   s32  materia,
                   f32  altitudo,
                   f32  margo)
{
                   f32 w = q->labra[q->gradus - I];
    StereometriaVector medium = stereometria_addere(
        stereometria_scalare(q->moles.foras, w), stereometria_scalare(
        q->moles.secundum, _medium(q, w)));
    StereometriaVector prior = medium;
                   s32 k;

    medium.y = altitudo;
    per (k = ZEPHYRUM; k <= STAGNI_LATERA; k++)
    {
        StereometriaVector p;
                       f64 sinus;
                       f64 cosinus;

        mathematica_sinus_cosinus(DUO_PI * (f64)k
            / (f64)STAGNI_LATERA, &sinus, &cosinus);
        p = stereometria_addere(medium, stereometria_addere(
            stereometria_scalare(q->moles.foras, (2.5f + AQUAE_ULTRA
                + margo)
                * (f32)cosinus), stereometria_scalare(
                q->moles.secundum, (q->dimidia + 1.0f + margo)
                * (f32)sinus)));
        si (k > ZEPHYRUM)
        {
            statua_structor_triangulum(structor, materia, medium,
                prior, p, stereometria_subtrahere(medium,
                stereometria_vector(0.0f, 1.0f, 0.0f)), NIHIL);
        }
        prior = p;
    }
}

interior vacuum
_aquam_pingere (
    constans Cataracta* q,
    constans Craticula* c,
        StatuaStructor* structor)
{
    s32 lacus  = statua_structor_materia(structor, 74.0f, 122.0f,
        142.0f, FALSUM);
    s32 spuma  = statua_structor_materia(structor, 206.0f, 222.0f,
        228.0f, VERUM);
    s32 fundus;
    f32 color[III];
    s32 i;
    s32 j;

    (vacuum)statua_structor_materiam_polire(structor, lacus, 0.85f,
        0.0f);
    (vacuum)statua_structor_materia_fluens(structor, lacus, VERUM);
    (vacuum)statua_structor_materia_fluens(structor, spuma, VERUM);
    schistus_color(q->familia, color);
    fundus = statua_structor_materia(structor, color[ZEPHYRUM] * 0.62f,
        color[I] * 0.62f, color[II] * 0.62f, FALSUM);
    _stagnum_pingere(q, structor, fundus, FUNDI_ALTA, 0.35f);
    _stagnum_pingere(q, structor, lacus, AQUAE_ALTA, 0.0f);
    per (i = ZEPHYRUM; i < c->longae - I; i++)
    {
        per (j = ZEPHYRUM; j < c->latae - I; j++)
        {
            StereometriaVector p[IV];
                           f32 summa    = NULLA;
                           f32 infima   = PLENA;
                           s32 madidae  = ZEPHYRUM;
                           s32 k;
                           s32 materia;
                           f32 fluxus[IV][II];

            per (k = ZEPHYRUM; k < IV; k++)
            {
                s32 a = i + (k == I || k == II ? I : ZEPHYRUM);
                s32 b = j + (k >> I);
                f32 y = _altitudo_aquae(c, a, b);

                madidae += c->aqua[a * c->latae + b] > NULLA
                    ? I : ZEPHYRUM;
                p[k] = stereometria_addere(stereometria_scalare(
                    q->moles.foras, c->origo_w + (f32)a
                    * AQUAE_CELLA), stereometria_scalare(
                    q->moles.secundum, c->origo_l + (f32)b
                    * AQUAE_CELLA));
                p[k].y = y;
                fluxus[k][ZEPHYRUM] = c->origo_l
                    + (f32)b * AQUAE_CELLA;
                /* via per casum quoque crescit */
                fluxus[k][I] = c->origo_w + (f32)a * AQUAE_CELLA
                    - y;
                summa   = _maior(summa, y);
                infima  = _minor(infima, y);
            }
            /* aqua in humo: stagnum eam iam habet */
            si (   madidae == ZEPHYRUM || summa > PLENA * 0.5f
                || summa < AQUAE_ALTA * 1.5f)
            {
                perge;
            }
            materia = summa - infima > SPUMAE_CLIVUS * AQUAE_CELLA
                ? spuma : lacus;
            per (k = I; k < III; k++)
            {
                /* infra et retro: facies sursum et cum cursu spectat */
                StereometriaVector intus = stereometria_subtrahere(
                    p[ZEPHYRUM], stereometria_vector(
                    q->moles.foras.x * 0.01f, 1.0f,
                    q->moles.foras.z * 0.01f));
                f32 coordinatae[VI];
                i32 a;

                per (a = ZEPHYRUM; a < II; a++)
                {
                    coordinatae[a]       = fluxus[ZEPHYRUM][a];
                    coordinatae[II + a]  = fluxus[k][a];
                    coordinatae[IV + a]  = fluxus[k + I][a];
                }
                statua_structor_triangulum(structor, materia,
                    p[ZEPHYRUM], p[k], p[k + I], intus, coordinatae);
            }
        }
    }
}

interior Statua*
_struere (
      constans GenitorPetitio* petitio,
    constans CataractaeFlumen* flumen,
                      Piscina* piscina)
{
        StatuaStructor* structor = statua_structor_creare(piscina);
               Piscina* labor;
    StereometriaVector* anguli;
        SchistusVestis  vestis;
             Cataracta  q;
             Craticula  c;
                   i32  triangula;
                   b32  bene;

    si (!structor || !_cataractam_parare(&q, petitio, flumen))
    {
        redde NIHIL;
    }
    labor = piscina_generare_dynamicum("genitor_cataracta_schisti",
        PISCINA_LABORIS);
    si (!labor)
    {
        redde NIHIL;
    }
    bene = schistus_molem_sculpere(&q.moles, labor, &anguli,
            &triangula)
        && schistus_vestem_parare(&q.moles.petra,
            !(petitio->valores[PAR_VESTIS] >= 0.5f), structor, labor,
            &vestis);
    si (bene)
    {
        schistus_petram_pingere(&q.moles.petra, &vestis, structor,
            anguli, triangula, q.moles.primus, q.moles.ultimus);
        si (!flumen && petitio->valores[PAR_AQUA] >= 0.5f)
        {
            bene = _petram_metiri(&q, anguli, triangula, labor, &c);
            si (bene)
            {
                _aquam_fundere(&q, &c);
                _aquam_pingere(&q, &c, structor);
            }
        }
    }
    piscina_destruere(labor);
    redde bene && statua_structor_triangula(structor) > ZEPHYRUM
        ? statua_structor_finire(structor) : NIHIL;
}

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    redde _struere(petitio, NIHIL, piscina);
}

Statua*
genitor_cataracta_schisti_in_flumine (
      constans GenitorPetitio* petitio,
    constans CataractaeFlumen* flumen,
                      Piscina* piscina)
{
    si (   !petitio || !flumen || !piscina || !flumen->solum
        || flumen->gradus < I
        || flumen->gradus > CATARACTAE_GRADUS_MAXIMI
        || flumen->puncta < II
        || flumen->puncta > CATARACTAE_PUNCTA_MAXIMA
        || flumen->sectiones < II
        || !(flumen->finis > flumen->initium))
    {
        redde NIHIL;
    }
    redde _struere(petitio, flumen, piscina);
}

constans Genitor*
genitor_cataracta_schisti (vacuum)
{
    hic_manens constans Genitor CATARACTA = {
        "cataracta_schisti", "stepped waterfall over schist ledges",
        PARAMETRA_CATARACTAE, PROPRIA, _gignere, &SCHISTUS_FAMILIA,
        "5.1.7 stepped falls", VERUM
    };

    redde &CATARACTA;
}
