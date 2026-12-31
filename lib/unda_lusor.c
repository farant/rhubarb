/* unda_lusor.c - vide unda_lusor.h */

#include "unda_lusor.h"
#include "mundus_oculi_situs.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PASSUS            0.125f    /* unitates viae per particulam */
#define PARTICULAE        LXIV      /* summa per gradum */
#define CELERITAS_PRIMA   7.0f
#define CLIVUS_MURI       8.0f      /* ultra: murus, recta sursum */
#define LIBRA_CELLAE      0.2f      /* cella propior sine clivo valet */
#define PROSPECTUS        2.5f      /* unitates ante crepidinem */
#define PROSPECTUS_TEMPUS 0.15f
#define HIATUS            1.4f      /* tantum sub arcu: unda volat */
#define HIATUS_SAXI       2.4f      /* post ascensum brevem: ex saxo
                                     * mediocri non volat */
#define ASCENSUS_BREVIS   2.0f
#define IMPETUS_TEMPUS    0.1f      /* celeritas sursum lenitur: saxum
                                     * parvum undam non iacit */
#define SURSUM_MINIMUM    4.0f
#define SURSUM_FINITUM    6.0f      /* mundus pergit */
#define PLANUM_MINIMUM    0.5f      /* pars celeritatis emissae */
#define CASUS_MAXIMUS     45.0f
#define ALTUS_MURUS       1.5f      /* in aere: murus prehenditur */
#define MURI_RADIUS       1.75f
#define MURI_PONDUS       0.15f
#define TRUNCI_PROCUL     4.0f
#define TRUNCI_LATUS      0.9f
#define TRUNCI_VIS        9.0f      /* unitates per s in latus */
#define LENITAS_CLIVI     12.0f
#define OCULI_MORA        0.6f
#define FRONDIUM_ORTUS    3.0f      /* recessus tertia parte plenae */
/* oculus supra saxum tollitur */
#define ELATIO_GRADUS     10.0f     /* passus quaerendi */
#define ELATIO_PASSUS     V
#define ELATIO_SATIS      0.65f     /* pars distantiae libera quae satis est */
#define ELATIO_ANTE       0.4f      /* secundae: locus proximus quoque */
#define ELATIO_CELERITAS  9.0f
#define ELATIO_REDITUS    1.5f
#define OCULI_CLIVUS      0.3f
#define RECESSUS_LENITAS  3.0f
#define LIBRAE_LENITAS    16.0f     /* corpus superficiem sequitur */
#define LIBRAE_MORA       0.6f      /* unitates: numquam plus abest */
/* apertio: minima vicinitatis, deinde maxima minimorum */
#define APERTIONIS_RADIUS II        /* exempla in quamque partem */
#define APERTIONIS_LATUS  V
#define STANDI_PLENUS     25.0f     /* gradus: eousque ut terra */
#define STANDI_PARS       0.2f      /* ultra */
/* onus et impetus */
#define TACTUS_TEMPUS     0.15f     /* brevior: saltus parvus */
#define SALTUS_PARVUS     11.0f
#define SALTUS_CLIVUS     50.0f     /* gradus: in muro non salitur */
#define LABRI_ONUS        0.4f      /* minus onus crepidine non iuvatur */
#define LABRI_ANTE        0.3f      /* secundae ante crepidinem */
#define LABRI_POST        0.15f
#define LABRI_VIS         1.25f
/* agger: onus emissum rupem in altum vertit, non super eam */
#define AGGERIS_TEMPUS    1.5f      /* secundae post onus; in muro stant */
#define AGGERIS_OCCASUS   0.7f      /* ultimis his paulatim cedit */
#define AGGERIS_POST      0.4f      /* secundae post crepidinem: totus */
#define AGGERIS_SERO      0.8f      /* eo usque paulatim minus */
#define AGGERIS_MEMORIA    2.5f      /* unitates post murum */
#define AGGERIS_PRAERUPTUM 1.2f      /* ascensus per unitatem: murus */
#define AGGERIS_MINIMA     0.7f      /* murus humilior nihil iacit */
#define AGGERIS_PLENA      1.7f      /* altior totum iacit */
#define AGGERIS_SURSUM     1.05f     /* pars celeritatis */
#define AGGERIS_PLANUM     0.15f
#define AGGERIS_PROSPECTUS V         /* unitates ante: arcus liber */
#define IMPETUS_OCCASUS   0.6f      /* per s: quod ultra ordinariam est */
#define PROCLIVITAS       14.0f     /* unitates per s per s, recta deorsum */
#define FESTINATIONIS_LENITAS 4.0f
#define FESTINATIONIS_RECESSUS 0.3f

/* gyri in aere */
#define GYRI_CELERITAS    540.0f    /* gradus per s */
#define GYRI_LENITAS      12.0f
#define GYRI_MORA         0.2f      /* secundae */
#define GYRI_SPATIUM      0.75f     /* secundae: gyrus integer capit */
#define GYRI_INTENTUM     0.5f      /* quantum in latus spectet */
#define GYRI_VENIA        60.0f     /* gradus: adhuc mundus */
#define GYRI_PRAEMIUM     0.35f     /* onus per gyrum */
#define GYRI_VERSURA      0.4f      /* pars versurae dum vertitur */
#define GYRI_REDITUS      10.0f

/* sectio: versura acris in solo */
#define SECTIO_ACRIS      0.6f      /* versio ex qua secat */
#define SECTIO_TEMPUS     0.6f      /* secundae ad plenam */
#define SECTIO_MINIMA     0.5f      /* minor nihil dat */
#define SECTIO_PRAEMIUM   0.3f      /* onus sectionis plenae */

#define EXITUS_CELERITAS  9.0f      /* sine saltu */

UndaLusorMores
unda_lusor_mores_ordinarii (
    vacuum)
{
    UndaLusorMores m;

    m.activa           = VERUM;
    m.celeritas        = II * MUNDUS_CELERITAS_CURSUS;
    m.acceleratio      = 30.0f;
    m.versura          = 150.0f;
    m.altitudo         = 1.5f;
    m.tegit            = 1.3f;
    m.saltus           = 17.0f;
    m.volatus          = 13.0f;
    m.agger            = 1.0f;
    m.onerandi_tempus  = 0.8f;
    m.impetus          = 16.0f;
    m.summa            = 40.0f;
    m.oculi_recessus   = 1.7f;
    m.oculi_sequela    = 2.0f;
    redde m;
}

vacuum
unda_lusor_initiare (
                  UndaLusor* u,
    constans UndaLusorMores* mores)
{
    si (!u)
    {
        redde;
    }
    memset(u, ZEPHYRUM, magnitudo(*u));
    u->mores = mores ? *mores : unda_lusor_mores_ordinarii();
}

b32
unda_lusor_vehitur (
    constans UndaLusor* u)
{
    redde u && u->vehitur;
}

f32
unda_lusor_clivus_standi (
    f32 inclinatio)
{
    f32 a = inclinatio < 0.0f ? -inclinatio : inclinatio;

    si (a > STANDI_PLENUS)
    {
        a = STANDI_PLENUS + (a - STANDI_PLENUS) * STANDI_PARS;
    }
    redde inclinatio < 0.0f ? -a : a;
}

f32
unda_lusor_recessus (
    constans UndaLusor* u)
{
    redde 1.0f + (u->mores.oculi_recessus - 1.0f
        + FESTINATIONIS_RECESSUS * u->festinatio) * u->recessus;
}

f32
unda_lusor_frondes (
    constans UndaLusor* u)
{
    f32 vis = u->recessus * FRONDIUM_ORTUS;

    redde vis < 0.01f ? 0.0f : vis < 1.0f ? vis : 1.0f;
}


/* ==================================================
 * Superficies
 * ================================================== */

/* cella tabulae; FALSUM extra tabulam aut vacua. Truncus: fundus sub
 * eo, et *truncus */
interior b32
_cellam_legere (
    constans MundusSolum* s,
                     s32  i,
                     s32  j,
                     f32* y,
                     b32* aqua,
                     b32* truncus)
{
    memoriae_index c;

    si (   i < ZEPHYRUM || j < ZEPHYRUM || i >= (s32)s->latitudo
        || j >= (s32)s->altitudo)
    {
        redde FALSUM;
    }
    c = (memoriae_index)j * s->latitudo + (memoriae_index)i;
    si (s->genera[c] == (i8)MUNDUS_SOLUM_NIHIL)
    {
        redde FALSUM;
    }
    *aqua     = s->genera[c] == (i8)MUNDUS_SOLUM_AQUA;
    *truncus  = s->fundi
        && s->genera[c] == (i8)MUNDUS_SOLUM_SOLIDUM;
    *y        = *truncus ? s->fundi[c] : s->altitudines[c];
    redde VERUM;
}

interior s32
_index (
    f32 v,
    f32 origo)
{
    redde (s32)floor((f64)((v - origo)
        * (f32)MUNDUS_CELLAE_PER_UNITATEM));
}

/* inter centra quattuor cellarum */
interior b32
_altitudo_media (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32* y)
{
    f32 u = (x - s->origo_x) * (f32)MUNDUS_CELLAE_PER_UNITATEM - 0.5f;
    f32 v = (z - s->origo_z) * (f32)MUNDUS_CELLAE_PER_UNITATEM - 0.5f;
    s32 i = (s32)floor((f64)u);
    s32 j = (s32)floor((f64)v);
    f32 h[IV];
    i32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        b32 aqua;
        b32 truncus;

        si (!_cellam_legere(s, i + (s32)(k & I), j + (s32)(k >> I),
                &h[k], &aqua, &truncus))
        {
            redde FALSUM;
        }
    }
    u -= (f32)i;
    v -= (f32)j;
    *y  = (h[ZEPHYRUM] * (1.0f - u) + h[I] * u) * (1.0f - v)
        + (h[II] * (1.0f - u) + h[III] * u) * v;
    redde VERUM;
}

/* altitudo terrae sine rebus angustis (saxis): APERTIO morphologica
 * super reticulum exemplorum unitatis unius. Planum et clivus aequus
 * integra manent, crepido rupis quoque */
interior f32
_fundamentum (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32  y)
{
    f32 h[IX][IX];
    f32 summa  = -1.0e9f;
    s32 lata   = IV * APERTIONIS_RADIUS + I;
    s32 i;
    s32 j;
    s32 a;
    s32 b;

    per (j = ZEPHYRUM; j < lata; j++)
    {
        per (i = ZEPHYRUM; i < lata; i++)
        {
            si (!_altitudo_media(s, x + (f32)(i - II
                    * APERTIONIS_RADIUS), z + (f32)(j - II
                    * APERTIONIS_RADIUS), &h[j][i]))
            {
                h[j][i] = y;
            }
        }
    }
    per (j = ZEPHYRUM; j < APERTIONIS_LATUS; j++)
    {
        per (i = ZEPHYRUM; i < APERTIONIS_LATUS; i++)
        {
            f32 minima = 1.0e9f;

            per (b = ZEPHYRUM; b < APERTIONIS_LATUS; b++)
            {
                per (a = ZEPHYRUM; a < APERTIONIS_LATUS; a++)
                {
                    si (h[j + b][i + a] < minima)
                    {
                        minima = h[j + b][i + a];
                    }
                }
            }
            summa = minima > summa ? minima : summa;
        }
    }
    redde summa < y ? summa : y;
}

b32
unda_lusor_superficies (
      constans UndaLusor* u,
    constans MundusSolum* solum,
                     f32  x,
                     f32  z,
                     f32* y,
                     b32* aqua)
{
    f32 cella = 1.0f / (f32)MUNDUS_CELLAE_PER_UNITATEM;
    s32 r = (s32)(UNDA_CLIVI_SPATIUM * (f32)MUNDUS_CELLAE_PER_UNITATEM)
        + I;
    f32 h;
    b32 truncus;
    s32 i;
    s32 j;
    s32 ci;
    s32 cj;

    si (!solum || !_altitudo_media(solum, x, z, y))
    {
        redde u->procul && u->procul(u->procul_ctx, x, z, y, aqua);
    }
    ci = _index(x, solum->origo_x);
    cj = _index(z, solum->origo_z);
    (vacuum)_cellam_legere(solum, ci, cj, &h, aqua, &truncus);
    si (u->mores.tegit > 0.0f)
    {
        h   = _fundamentum(solum, x, z, *y);
        *y  = *y - u->mores.tegit > h ? *y - u->mores.tegit : h;
    }
    per (j = -r; j <= r; j++)
    {
        per (i = -r; i <= r; i++)
        {
            f32 dx  = solum->origo_x + ((f32)(ci + i) + 0.5f) * cella
                - x;
            f32 d_z = solum->origo_z + ((f32)(cj + j) + 0.5f) * cella
                - z;
            f32 d;
            b32 alia;

            si (   !_cellam_legere(solum, ci + i, cj + j, &h, &alia,
                       &truncus)
                || (h -= u->mores.tegit) <= *y)
            {
                perge;
            }
            d = (f32)sqrt((f64)(dx * dx + d_z * d_z)) - LIBRA_CELLAE;
            si (d > UNDA_CLIVI_SPATIUM)
            {
                perge;
            }
            h -= UNDA_CLIVUS * (d > 0.0f ? d : 0.0f);
            si (h > *y)
            {
                *y = h;
            }
        }
    }
    redde VERUM;
}

/* directio (unitas) ad murum qui @y superat. FALSUM: nullus */
interior b32
_murum_quaerere (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32  y,
                     f32* ad_x,
                     f32* ad_z)
{
    f32 cella  = 1.0f / (f32)MUNDUS_CELLAE_PER_UNITATEM;
    s32 r      = (s32)(MURI_RADIUS * (f32)MUNDUS_CELLAE_PER_UNITATEM);
    f32 s_x    = 0.0f;
    f32 s_z    = 0.0f;
    f32 d;
    s32 ci;
    s32 cj;
    s32 i;
    s32 j;

    si (!s)
    {
        redde FALSUM;
    }
    ci = _index(x, s->origo_x);
    cj = _index(z, s->origo_z);
    per (j = -r; j <= r; j++)
    {
        per (i = -r; i <= r; i++)
        {
            f32 h;
            b32 aqua;
            b32 truncus;

            si (   _cellam_legere(s, ci + i, cj + j, &h, &aqua,
                       &truncus)
                && h > y + MUNDUS_ASCENSUS_MAXIMUS)
            {
                f32 dx = s->origo_x + ((f32)(ci + i) + 0.5f)
                    * cella - x;
                f32 d_z = s->origo_z + ((f32)(cj + j) + 0.5f)
                    * cella - z;

                d = dx * dx + d_z * d_z;
                si (d <= MURI_RADIUS * MURI_RADIUS)
                {
                    s_x += dx / (d + 0.1f);
                    s_z += d_z / (d + 0.1f);
                }
            }
        }
    }
    d = (f32)sqrt((f64)(s_x * s_x + s_z * s_z));
    si (d < 0.001f)
    {
        redde FALSUM;
    }
    *ad_x = s_x / d;
    *ad_z = s_z / d;
    redde VERUM;
}


/* ==================================================
 * Regimen
 * ================================================== */

interior f32
_differentia (
    f32 meta,
    f32 facies)
{
    f32 d = meta - facies;

    d -= 360.0f * (f32)floor((f64)(d / 360.0f));
    redde d > 180.0f ? d - 360.0f : d;
}

interior f32
_in_gyro (
    f32 angulus)
{
    angulus -= 360.0f * (f32)floor((f64)(angulus / 360.0f));
    redde angulus >= 360.0f ? 0.0f : angulus;
}

interior vacuum
_directio (
    constans UndaLusor* u,
                   f32* x,
                   f32* z)
{
    f64 r = (f64)(u->facies * STEREOMETRIA_PI / 180.0f);

    *x = (f32)sin(r);
    *z = (f32)cos(r);
}

interior vacuum
_vertere (
               UndaLusor* u,
    constans MundusLusor* l,
                     f32  dt)
{
    f32 x;
    f32 z;
    f32 vis;
    f32 d;
    f32 finis;

    u->versio = 0.0f;
    si (!mundus_lusor_intentum(l, &x, &z))
    {
        redde;
    }
    vis    = (f32)sqrt((f64)(x * x + z * z));
    finis  = u->mores.versura * dt * (vis < 1.0f ? vis : 1.0f)
        * (u->gyri_vis != 0.0f ? GYRI_VERSURA : 1.0f);
    d      = _differentia((f32)atan2((f64)x, (f64)z) * 180.0f
        / STEREOMETRIA_PI, u->facies);
    d          = d > finis ? finis : d < -finis ? -finis : d;
    u->facies  = _in_gyro(u->facies + d);
    si (u->mores.versura > 0.0f)
    {
        u->versio = d / (u->mores.versura * dt);
    }
}

/* gyrus integer ante terram finiri potest. Saltus parvus personam non
 * vertit: intentum ibi viam solam flectit */
interior b32
_gyrus_capitur (
               UndaLusor* u,
    constans MundusSolum* s,
                     f32  dx,
                     f32  d_z)
{
    f32 t = GYRI_SPATIUM;
    f32 y;
    b32 aqua;

    redde !unda_lusor_superficies(u, s, u->x + dx * u->planum * t,
            u->z + d_z * u->planum * t, &y, &aqua)
        || u->y + u->vy * t - 0.5f * MUNDUS_GRAVITAS * t * t > y;
}

interior vacuum
_gyrum_curare (
               UndaLusor* u,
    constans MundusLusor* l,
    constans MundusSolum* s,
                     f32  dt)
{
    f32 latus = 0.0f;
    f32 x;
    f32 z;
    f32 dx   = 0.0f;
    f32 d_z  = 0.0f;
    f32 meta;

    si (!u->volat)
    {
        u->gyri_vis  = 0.0f;
        u->gyrus     *= (f32)exp(-(f64)(dt * GYRI_REDITUS));
        redde;
    }
    si (u->aeris_tempus < GYRI_MORA)
    {
        redde;
    }
    si (mundus_lusor_intentum(l, &x, &z))
    {
        _directio(u, &dx, &d_z);
        latus = x * d_z - z * dx;
    }
    si (   (latus > GYRI_INTENTUM || latus < -GYRI_INTENTUM)
        && (u->gyri_vis != 0.0f || _gyrus_capitur(u, s, dx, d_z)))
    {
        meta         = latus > 0.0f ? GYRI_CELERITAS : -GYRI_CELERITAS;
        u->gyri_vis  += (meta - u->gyri_vis)
            * (1.0f - (f32)exp(-(f64)(dt * GYRI_LENITAS)));
        u->gyrus     += u->gyri_vis * dt;
        redde;
    }
    si (u->gyri_vis == 0.0f)
    {
        redde;
    }
    /* dimissus: ad gyrum integrum pergit et ibi sistit */
    meta = 360.0f * (u->gyri_vis > 0.0f
        ? (f32)ceil((f64)(u->gyrus / 360.0f))
        : (f32)floor((f64)(u->gyrus / 360.0f)));
    dx = (u->gyri_vis > 0.0f ? GYRI_CELERITAS : -GYRI_CELERITAS) * dt;
    si (dx * dx >= (meta - u->gyrus) * (meta - u->gyrus))
    {
        u->gyrus     = meta;
        u->gyri_vis  = 0.0f;
        redde;
    }
    u->gyrus += dx;
}

/* trunci prope viam undam in latus trudunt; sine effectu: transit */
interior vacuum
_truncos_vitare (
               UndaLusor* u,
    constans MundusSolum* s,
                     f32  dx,
                     f32  d_z,
                     f32  dt)
{
    f32 vis = 0.0f;
    f32 ante;
    f32 latus;

    si (!s || u->volat)
    {
        redde;
    }
    per (ante = 0.25f; ante <= TRUNCI_PROCUL; ante += 0.25f)
    {
        per (latus = -TRUNCI_LATUS; latus <= TRUNCI_LATUS;
            latus += 0.225f)
        {
            f32 h;
            b32 aqua;
            b32 truncus;

            si (   _cellam_legere(s,
                       _index(u->x + dx * ante + d_z * latus,
                           s->origo_x),
                       _index(u->z + d_z * ante - dx * latus,
                           s->origo_z), &h, &aqua, &truncus)
                && truncus)
            {
                vis += (latus >= 0.0f ? -1.0f : 1.0f)
                    * (1.0f - ante / (TRUNCI_PROCUL + 1.0f));
            }
        }
    }
    vis   = vis > 1.0f ? 1.0f : vis < -1.0f ? -1.0f : vis;
    vis   *= 1.0f + u->festinatio;
    u->x  += d_z * vis * TRUNCI_VIS * dt;
    u->z  -= dx * vis * TRUNCI_VIS * dt;
}


/* ==================================================
 * Via
 * ================================================== */

/* celeritas sursum summa: cum celeritate undae crescit */
interior f32
_volatus_summus (
    constans UndaLusor* u)
{
    f32 pars = u->celeritas
        / (u->mores.celeritas > 1.0f ? u->mores.celeritas : 1.0f);

    redde u->mores.volatus * (pars > 1.0f ? pars : 1.0f);
}

/* superficies ante undam tam longe sub arcu eius est ut volet? */
interior b32
_deseritur (
      constans UndaLusor* u,
    constans MundusSolum* s,
                     f32  dx,
                     f32  d_z)
{
    f32 planum   = u->celeritas * u->celeritas - u->vy * u->vy;
    f32 volatus  = _volatus_summus(u);
    f32 vy       = u->vy > volatus ? volatus : u->vy;
    f32 t;
    f32 y;
    b32 aqua;

    planum = planum > 0.0f ? (f32)sqrt((f64)planum) : 0.0f;
    si (planum < PLANUM_MINIMUM * u->celeritas)
    {
        planum = PLANUM_MINIMUM * u->celeritas;
    }
    t = PROSPECTUS / planum;
    t = t > PROSPECTUS_TEMPUS ? PROSPECTUS_TEMPUS : t;
    si (!unda_lusor_superficies(u, s, u->x + dx * planum * t,
        u->z + d_z * planum * t, &y, &aqua))
    {
        redde FALSUM;
    }
    redde u->y + vy * t - 0.5f * MUNDUS_GRAVITAS * t * t - y
        > (u->ascensus < ASCENSUS_BREVIS ? HIATUS_SAXI : HIATUS);
}

/* quanta pars celeritatis sursum verti debeat (0..1): onus emissum et
 * murus modo superatus */
interior f32
_aggeris_pars (
    constans UndaLusor* u,
                   f32  onus)
{
    f32 pars = (u->murus - AGGERIS_MINIMA)
        / (AGGERIS_PLENA - AGGERIS_MINIMA);

    pars = pars < 0.0f ? 0.0f : pars > 1.0f ? 1.0f : pars;
    pars *= onus * u->mores.agger;
    redde pars > 1.0f ? 1.0f : pars;
}

/* onus aggeris quod nunc valet: vetus paulatim cedit */
interior f32
_agger_praesens (
    constans UndaLusor* u)
{
    f32 pars = u->aggeris_tempus / AGGERIS_OCCASUS;

    redde u->agger * (pars < 0.0f ? 0.0f : pars > 1.0f ? 1.0f : pars);
}

/* @vy et @planum emissionis ordinariae ad rectum flectit */
interior vacuum
_aggerem_flectere (
    constans UndaLusor* u,
                   f32  pars,
                   f32* vy,
                   f32* planum)
{
    f32 sursum = AGGERIS_SURSUM * u->celeritas;
    f32 tardum = AGGERIS_PLANUM * u->celeritas;

    si (sursum > *vy)
    {
        *vy += (sursum - *vy) * pars;
    }
    si (tardum < *planum)
    {
        *planum += (tardum - *planum) * pars;
    }
}

/* in summo muro cum onere emisso: arcus aggeris ante undam liber est?
 * In gradu rupis, ubi murus pergit, nondum emittitur */
interior b32
_agger_patet (
      constans UndaLusor* u,
    constans MundusSolum* s,
                     f32  dx,
                     f32  d_z)
{
    f32 pars    = _aggeris_pars(u, _agger_praesens(u));
    f32 vy      = u->vy > 0.0f ? u->vy : 0.0f;
    f32 planum  = u->celeritas;
    i32 k;

    si (!(pars > 0.0f))
    {
        redde FALSUM;
    }
    _aggerem_flectere(u, pars, &vy, &planum);
    per (k = I; k <= AGGERIS_PROSPECTUS; k++)
    {
        f32 t = (f32)k / planum;
        f32 y;
        b32 aqua;

        si (   unda_lusor_superficies(u, s, u->x + dx * (f32)k,
                   u->z + d_z * (f32)k, &y, &aqua)
            && u->y + vy * t - 0.5f * MUNDUS_GRAVITAS * t * t < y)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_emittere (
    UndaLusor* u)
{
    f32 agger    = _aggeris_pars(u, _agger_praesens(u));
    f32 planum   = u->celeritas * u->celeritas - u->vy * u->vy;
    f32 volatus  = _volatus_summus(u);

    planum     = planum > 0.0f ? (f32)sqrt((f64)planum) : 0.0f;
    u->planum  = planum < PLANUM_MINIMUM * u->celeritas
        ? PLANUM_MINIMUM * u->celeritas : planum;
    u->vy      = u->vy > volatus ? volatus : u->vy;
    si (u->labrum > 0.0f && u->vy > SURSUM_MINIMUM)
    {
        u->vy     *= LABRI_VIS;
        u->labro  = VERUM;
    }
    si (agger > 0.0f)
    {
        _aggerem_flectere(u, agger, &u->vy, &u->planum);
        u->labro = VERUM;
    }
    u->agger         = 0.0f;
    u->labrum        = 0.0f;
    u->aeris_tempus  = 0.0f;
    u->volat         = VERUM;
    u->emissa        = VERUM;
}

/* celeritas sursum lenita: per @via unitates ad metam @vy tendit */
interior vacuum
_impetum_lenire (
    UndaLusor* u,
          f32  vy,
          f32  via)
{
    f32 pars = via / (u->celeritas * IMPETUS_TEMPUS);

    u->vy += (vy - u->vy) * (pars < 1.0f ? pars : 1.0f);
}

/* particula in superficie. Redde: unitates viae consumptae */
interior f32
_repere (
               UndaLusor* u,
    constans MundusSolum* s,
                     f32  dx,
                     f32  d_z,
                     f32  restat)
{
    f32 h = restat < PASSUS ? restat : PASSUS;
    f32 y = u->y;
    f32 dy;
    f32 via;
    f32 ad_x;
    f32 ad_z;
    b32 aqua = u->in_aqua;

    (vacuum)unda_lusor_superficies(u, s, u->x + dx * h, u->z + d_z * h,
        &y, &aqua);
    dy = y - u->y;
    si (dy > CLIVUS_MURI * h)
    {
        /* murus: pars viae ad murum sursum it, altera secundum eum */
        f32 pondus  = 1.0f;
        f32 latus   = 0.0f;

        si (_murum_quaerere(s, u->x, u->z, u->y, &ad_x, &ad_z))
        {
            pondus  = dx * ad_x + d_z * ad_z;
            latus   = dx * ad_z - d_z * ad_x;
        }
        si (pondus < MURI_PONDUS)
        {
            pondus = MURI_PONDUS;
        }
        si (latus != 0.0f && pondus < 1.0f)
        {
            u->x += ad_z * latus * h;
            u->z -= ad_x * latus * h;
        }
        dy           = pondus * h < dy ? pondus * h : dy;
        u->y         += dy;
        u->ascensus  += dy;
        u->murus     += dy;
        u->a_muro    = 0.0f;
        _impetum_lenire(u, u->celeritas * pondus, h);
        redde h;
    }
    via = (f32)sqrt((f64)(h * h + dy * dy));
    si (   ((dy < 0.0f || u->vy > SURSUM_MINIMUM)
            && _deseritur(u, s, dx, d_z))
        || (dy < AGGERIS_PRAERUPTUM * h
            && _agger_patet(u, s, dx, d_z)))
    {
        _emittere(u);
        redde 0.0f;
    }
    si (via > restat)
    {
        /* particula ultima brevior */
        h    *= restat / via;
        dy   *= restat / via;
        via  = restat;
    }
    u->x += dx * h;
    u->z += d_z * h;
    u->y += dy;
    /* descensus eum cito delet, planum lente */
    u->ascensus += dy > 0.0f ? dy : II * dy;
    u->ascensus = u->ascensus * (1.0f - 0.1f * h);
    u->ascensus = u->ascensus < 0.0f ? 0.0f : u->ascensus;
    si (dy >= AGGERIS_PRAERUPTUM * h)
    {
        u->murus   += dy;
        u->a_muro  = 0.0f;
    }
    alioquin
    {
        u->a_muro  += h;
        u->murus   = u->a_muro > AGGERIS_MEMORIA ? 0.0f : u->murus;
    }
    _impetum_lenire(u, u->celeritas * dy / via, via);
    u->in_aqua  = aqua;
    redde via;
}

/* casus in celeritatem vertitur quantum clivus sub unda patitur */
interior vacuum
_descensum_vertere (
               UndaLusor* u,
    constans MundusSolum* s,
                     f32  dx,
                     f32  d_z)
{
    f32 ordinaria  = u->celeritas < u->mores.celeritas ? u->celeritas
        : u->mores.celeritas;
    f32 clivus     = 0.0f;
    f32 nova;
    f32 y;
    b32 aqua;

    si (unda_lusor_superficies(u, s, u->x + dx, u->z + d_z, &y, &aqua))
    {
        clivus = y - u->y;
        clivus = clivus > 0.0f ? 0.0f : clivus < -2.0f ? -2.0f : clivus;
    }
    nova = (u->planum + u->vy * clivus)
        / (f32)sqrt((f64)(1.0f + clivus * clivus));
    u->celeritas = nova < ordinaria ? ordinaria
        : nova > u->mores.summa ? u->mores.summa : nova;
}

/* arcus in aere per @dt */
interior vacuum
_volare (
               UndaLusor* u,
    constans MundusSolum* s,
                     f32  dx,
                     f32  d_z,
                     f32  dt)
{
    f32 restat = dt;

    dum (restat > 0.0f)
    {
        f32 t     = PASSUS / (u->planum > 1.0f ? u->planum : 1.0f);
        f32 y;
        b32 aqua;

        t       = t > restat ? restat : t;
        restat  -= t;
        u->x    += dx * u->planum * t;
        u->z    += d_z * u->planum * t;
        u->y    += u->vy * t - 0.5f * MUNDUS_GRAVITAS * t * t;
        u->vy   -= MUNDUS_GRAVITAS * t;
        si (u->vy < -CASUS_MAXIMUS)
        {
            u->vy = -CASUS_MAXIMUS;
        }
        si (   !unda_lusor_superficies(u, s, u->x, u->z, &y, &aqua)
            || u->y > y)
        {
            perge;
        }
        si (u->vy > 0.0f && y - u->y <= ALTUS_MURUS)
        {
            /* surgens crepidinem radit: volare pergit */
            u->y = y;
            perge;
        }
        /* paulum infra: terra; alte infra: murus, qui scanditur */
        si (y - u->y > ALTUS_MURUS)
        {
            u->x -= dx * u->planum * t;
            u->z -= d_z * u->planum * t;
        }
        alioquin
        {
            u->y = y;
            _descensum_vertere(u, s, dx, d_z);
        }
        u->vy         = 0.0f;
        u->volat      = FALSUM;
        u->in_aqua    = aqua;
        u->descendit  = VERUM;
        u->ascensus   = 0.0f;
        u->murus      = 0.0f;
        redde;
    }
}

/* corpus in terra stare aut cadere potest: tabula adest, non in
 * trunco */
interior b32
_finiri_licet (
      constans UndaLusor* u,
    constans MundusSolum* s)
{
    s32 i;
    s32 j;

    si (!s)
    {
        redde FALSUM;
    }
    per (j = -I; j <= I; j++)
    {
        per (i = -I; i <= I; i++)
        {
            f32 h;
            b32 aqua;
            b32 truncus;

            si (   !_cellam_legere(s, _index(u->x, s->origo_x) + i,
                       _index(u->z, s->origo_z) + j, &h, &aqua,
                       &truncus)
                || truncus)
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* corpus superficiem leniter sequitur: saxa parva non quatiunt */
interior vacuum
_librare (
    UndaLusor* u,
          f32  dt)
{
    f32 d;

    u->libra += u->vy * dt;
    d = (u->y - u->libra) * (f32)exp(-(f64)(dt * LIBRAE_LENITAS));
    d = d > LIBRAE_MORA ? LIBRAE_MORA : d < -LIBRAE_MORA ? -LIBRAE_MORA
        : d;
    u->libra = u->volat ? u->y : u->y - d;
}

interior vacuum
_corpus_ferre (
    constans UndaLusor* u,
           MundusLusor* l,
                   f32  dt)
{
    f64 r      = (f64)(u->inclinatio * STEREOMETRIA_PI / 180.0f);
    f32 retro  = -(f32)sin(r) * u->mores.altitudo;
    f32 dx;
    f32 d_z;

    _directio(u, &dx, &d_z);
    mundus_corpus_ferre(&l->corpus, u->x + dx * retro,
        u->libra + (f32)cos(r) * u->mores.altitudo, u->z + d_z * retro,
        u->facies, u->desilit ? MUNDUS_STATUS_SALIT
            : MUNDUS_STATUS_QUIES, dt);
}

interior vacuum
_onus_purgare (
    UndaLusor* u)
{
    u->onerat          = FALSUM;
    u->onus            = 0.0f;
    u->oneris_tempus   = 0.0f;
    u->onus_servatum   = 0.0f;
    u->labrum          = 0.0f;
    u->agger           = 0.0f;
    u->aggeris_tempus  = 0.0f;
    u->murus           = 0.0f;
    u->a_muro          = 0.0f;
}

/* onus manu dimissum in solo: rupes proxima agger fit */
interior vacuum
_aggerem_parare (
    UndaLusor* u,
          f32  onus)
{
    u->agger           = onus;
    u->aggeris_tempus  = AGGERIS_TEMPUS;
}

interior vacuum
_erumpere (
    UndaLusor* u,
          f32  onus)
{
    u->celeritas += u->mores.impetus * onus;
    si (u->celeritas > u->mores.summa)
    {
        u->celeritas = u->mores.summa;
    }
    u->labrum   = onus >= LABRI_ONUS ? LABRI_ANTE : 0.0f;
    u->erumpit  = VERUM;
}

/* bulla dimissa */
interior vacuum
_onus_dimittere (
    UndaLusor* u)
{
    f32 onus    = u->onus;
    b32 tactus  = u->oneris_tempus < TACTUS_TEMPUS;
    f32 pars;

    u->onerat         = FALSUM;
    u->onus           = 0.0f;
    u->oneris_tempus  = 0.0f;
    si (tactus)
    {
        si (!u->volat && u->inclinatio < SALTUS_CLIVUS)
        {
            u->planum        = u->celeritas;
            u->vy            = SALTUS_PARVUS
                + (u->vy > 0.0f ? u->vy : 0.0f);
            u->aeris_tempus  = 0.0f;
            u->volat         = VERUM;
            u->emissa        = VERUM;
        }
        redde;
    }
    si (!u->volat)
    {
        _erumpere(u, onus);
        _aggerem_parare(u, onus);
        redde;
    }
    pars = _aggeris_pars(u, onus);
    si (u->aeris_tempus > AGGERIS_POST)
    {
        pars *= (AGGERIS_SERO - u->aeris_tempus)
            / (AGGERIS_SERO - AGGERIS_POST);
    }
    si (pars > 0.0f)
    {
        /* manus sero dimisit: crepido adhuc iacit */
        _erumpere(u, onus);
        _aggerem_flectere(u, pars, &u->vy, &u->planum);
        u->labrum  = 0.0f;
        u->murus   = 0.0f;
        u->labro   = VERUM;
        redde;
    }
    si (   u->aeris_tempus < LABRI_POST && onus >= LABRI_ONUS
        && u->vy > SURSUM_MINIMUM)
    {
        /* paulo post crepidinem: adhuc valet */
        f32 prior = _volatus_summus(u);

        _erumpere(u, onus);
        u->vy      *= LABRI_VIS * _volatus_summus(u) / prior;
        u->planum  *= _volatus_summus(u) / prior;
        u->labrum  = 0.0f;
        u->labro   = VERUM;
        redde;
    }
    u->onus_servatum = onus;
}

interior vacuum
_sectionem_curare (
    UndaLusor* u,
          f32  dt)
{
    f32 latus  = u->versio > SECTIO_ACRIS ? 1.0f
        : u->versio < -SECTIO_ACRIS ? -1.0f : 0.0f;
    f32 quanta = u->sectio < 0.0f ? -u->sectio : u->sectio;

    si (u->volat)
    {
        u->sectio = 0.0f;
        redde;
    }
    si (latus != 0.0f && latus * u->sectio >= 0.0f)
    {
        quanta     += dt / SECTIO_TEMPUS;
        u->sectio  = latus * (quanta < 1.0f ? quanta : 1.0f);
        redde;
    }
    /* recta iterum aut in alteram partem */
    si (quanta >= SECTIO_MINIMA)
    {
        _erumpere(u, SECTIO_PRAEMIUM * quanta);
    }
    u->sectio = 0.0f;
}

/* terra tacta: gyri numerantur; quod restat leniter redit */
interior vacuum
_gyros_finire (
    UndaLusor* u)
{
    f32 integri = (f32)floor((f64)(u->gyrus / 360.0f + 0.5f));
    f32 numerus = integri < 0.0f ? -integri : integri;
    f32 ultra;

    u->gyrus     -= integri * 360.0f;
    u->gyri_vis  = 0.0f;
    si (u->gyrus > GYRI_VENIA || u->gyrus < -GYRI_VENIA)
    {
        ultra = u->celeritas - u->mores.celeritas;
        si (ultra > 0.0f)
        {
            u->celeritas -= 0.5f * ultra;
        }
        u->titubat = VERUM;
        redde;
    }
    si (numerus > 0.0f)
    {
        u->gyri = (i32)numerus;
        numerus *= GYRI_PRAEMIUM;
        _erumpere(u, numerus < 1.0f ? numerus : 1.0f);
    }
}

interior vacuum
_onus_curare (
      UndaLusor* u,
    MundusLusor* l,
            f32  dt)
{
    b32 tenta = l->saltus_manus || l->saltus_clavis;

    u->labrum -= dt;
    si (u->a_muro > 0.0f || !(u->murus > 0.0f))
    {
        /* in muro tempus stat */
        u->aggeris_tempus -= dt;
    }
    si (u->aggeris_tempus <= 0.0f)
    {
        u->agger = 0.0f;
    }
    si (l->corpus.salire_vult)
    {
        /* bulla undae est: mundus non salit */
        l->corpus.salire_vult  = FALSUM;
        /* vocans bullam tentam fortasse post hunc gradum nuntiat */
        u->onerat         = VERUM;
        u->onus           = 0.0f;
        u->oneris_tempus  = dt;
        redde;
    }
    si (!u->onerat)
    {
        redde;
    }
    si (!tenta)
    {
        _onus_dimittere(u);
        redde;
    }
    u->oneris_tempus += dt;
    u->onus = u->mores.onerandi_tempus > 0.0f
        ? u->oneris_tempus / u->mores.onerandi_tempus : 1.0f;
    u->onus = u->onus > 1.0f ? 1.0f : u->onus;
}

/* ad celeritatem ordinariam: infra crescit, ultra paulatim cedit;
 * proclivis clivus addit */
interior vacuum
_celeritatem_curare (
    UndaLusor* u,
          f32  dt)
{
    f32 ordinaria = u->mores.celeritas;

    si (u->celeritas < ordinaria)
    {
        u->celeritas += u->mores.acceleratio * dt;
        si (u->celeritas > ordinaria)
        {
            u->celeritas = ordinaria;
        }
    }
    alioquin si (!u->volat)
    {
        u->celeritas = ordinaria + (u->celeritas - ordinaria)
            * (f32)exp(-(f64)(dt * IMPETUS_OCCASUS));
        si (u->vy < 0.0f)
        {
            u->celeritas -= PROCLIVITAS * u->vy / u->celeritas * dt;
        }
    }
    si (u->celeritas > u->mores.summa && u->mores.summa > ordinaria)
    {
        u->celeritas = u->mores.summa;
    }
}

interior vacuum
_finire (
      UndaLusor* u,
    MundusLusor* l)
{
    MundusCorpus* c          = &l->corpus;
             f32  celeritas  = u->celeritas;

    mundus_corpus_dimittere(c);
    c->tempus_aeris  = 0.0f;
    c->saltus_aeris  = ZEPHYRUM;
    c->celeritas_y   = u->volat ? u->vy : 0.0f;
    si (!u->desilit && celeritas > EXITUS_CELERITAS)
    {
        celeritas = EXITUS_CELERITAS;
    }
    c->celeritas  = celeritas;
    u->finita     = u->vehitur;
    u->vehitur    = FALSUM;
    u->desilit    = FALSUM;
    u->volat      = FALSUM;
    u->finienda   = FALSUM;
    u->salienda   = FALSUM;
    _onus_purgare(u);
}

/* unda relinquitur, persona salit: hic fertur dum valide surgit (bulla
 * dimissa saltum mundi praecideret) */
interior vacuum
_desilire (
    UndaLusor* u)
{
    u->vy        = u->mores.saltus;
    u->planum    = u->celeritas;
    u->vehitur   = FALSUM;
    u->desilit   = VERUM;
    u->volat     = VERUM;
    u->finienda  = FALSUM;
    u->salienda  = FALSUM;
    u->finita    = VERUM;
    u->desiluit  = VERUM;
    _onus_purgare(u);
}

/* pars distantiae libera post corpus quod in (@x, @y, @z) stat */
interior f32
_pars_libera (
    constans MundusLusor* l,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  inclinatio)
{
    MundusOculiSitus situs   = mundus_oculi_situs(l->oculi_gyrus);
              Mundus mundus  = l->mundus;
        MundusCorpus corpus  = l->corpus;

    situs.distantia   = l->mores.oculi_distantia;
    situs.inclinatio  = inclinatio;
    corpus.x          = x;
    corpus.y          = y;
    corpus.z          = z;
    mundus.corpora    = &corpus;
    mundus.corporum   = I;
    redde mundus_oculi_distantia_libera(&mundus, ZEPHYRUM,
        l->forma.altitudo, &situs) / situs.distantia;
}

/* quantum supra @inclinatio oculus tolli debeat ut lineam liberam
 * habeat, et nunc et paulo post */
interior f32
_elationem_quaerere (
      constans UndaLusor* u,
    constans MundusLusor* l,
                     f32  inclinatio)
{
    f32 optima = 0.0f;
    f32 maxima = -1.0f;
    f32 dx;
    f32 d_z;
    f32 x;
    f32 y;
    f32 z;
    b32 aqua;
    b32 ante;
    i32 k;

    si (!(l->mores.oculi_distantia > 0.0f))
    {
        redde 0.0f;
    }
    _directio(u, &dx, &d_z);
    x     = u->x + dx * u->planum * ELATIO_ANTE;
    z     = u->z + d_z * u->planum * ELATIO_ANTE;
    ante  = unda_lusor_superficies(u, l->mundus.solum, x, z, &y, &aqua);
    y     += u->mores.altitudo;
    si (u->volat && l->corpus.y + u->vy * ELATIO_ANTE > y)
    {
        y = l->corpus.y + u->vy * ELATIO_ANTE;
    }
    per (k = ZEPHYRUM; k <= ELATIO_PASSUS; k++)
    {
        f32 elatio = (f32)k * ELATIO_GRADUS;
        f32 pars   = _pars_libera(l, l->corpus.x, l->corpus.y,
            l->corpus.z, inclinatio + elatio);

        si (ante && pars > maxima)
        {
            f32 proxima = _pars_libera(l, x, y, z, inclinatio + elatio);

            pars = proxima < pars ? proxima : pars;
        }
        si (pars > maxima)
        {
            maxima = pars;
            optima = elatio;
        }
        si (pars >= ELATIO_SATIS)
        {
            frange;
        }
    }
    redde optima;
}

/* oculus post undam leniter venit, nisi manus eum regit; ante rupem
 * sursum spectat */
interior vacuum
_oculum_ducere (
      UndaLusor* u,
    MundusLusor* l,
            f32  dt)
{
    f32 d;
    f32 meta;
    f32 pars;
    f32 sua;
    f32 elatio;

    u->oculi_quies = mundus_lusor_vertit(l) ? 0.0f
        : u->oculi_quies + dt;
    si (!l->oculus_liber || u->oculi_quies < OCULI_MORA)
    {
        /* manus regit: quod sublatum est eius est */
        u->oculi_elatio = 0.0f;
        redde;
    }
    pars  = 1.0f - (f32)exp(-(f64)(dt * u->mores.oculi_sequela));
    d     = _differentia(mundus_oculi_gyrus_post(u->facies),
        l->oculi_gyrus);
    /* retro versa: oculus lente circumit */
    si (d > 90.0f || d < -90.0f)
    {
        d *= 0.5f;
    }
    l->oculi_gyrus       = _in_gyro(l->oculi_gyrus + d * pars);
    meta                 = MUNDUS_OCULI_INCLINATIO
        - OCULI_CLIVUS * u->inclinatio;
    sua     = l->oculi_inclinatio - u->oculi_elatio;
    sua     += (meta - sua) * pars;
    elatio  = _elationem_quaerere(u, l, sua);
    u->oculi_elatio      += (elatio - u->oculi_elatio) * (1.0f
        - (f32)exp(-(f64)(dt * (elatio > u->oculi_elatio
            ? ELATIO_CELERITAS : ELATIO_REDITUS))));
    l->oculi_inclinatio  = sua + u->oculi_elatio;
}


/* ==================================================
 * Vocantis
 * ================================================== */

b32
unda_lusor_incipere (
      UndaLusor* u,
    MundusLusor* l)
{
    constans MundusCorpus* c = &l->corpus;
                      f32  y;
                      b32  aqua;

    si (   u->vehitur || u->desilit || !u->mores.activa || !l->positum
        || c->fertur
        || c->emersio_restat > 0.0f || l->statur)
    {
        redde FALSUM;
    }
    u->x = c->x;
    u->y = c->y;
    u->z = c->z;
    si (!unda_lusor_superficies(u, l->mundus.solum, c->x, c->z, &y,
        &aqua))
    {
        redde FALSUM;
    }
    u->facies     = c->facies;
    u->celeritas  = c->celeritas > CELERITAS_PRIMA ? c->celeritas
        : CELERITAS_PRIMA;
    u->vy      = 0.0f;
    u->planum  = u->celeritas;
    /* ex aere: cadit et terram tangens incipit; ex aqua aut solo:
     * statim surgit */
    u->volat = c->in_aere && c->y > y + 0.5f;
    si (u->volat)
    {
        u->vy = c->celeritas_y;
    }
    alioquin si (!c->scandit || c->y > y)
    {
        u->y = y;
    }
    u->libra         = u->y;
    u->versio        = 0.0f;
    u->ascensus      = 0.0f;
    u->in_aqua       = aqua;
    u->inclinatio    = 0.0f;
    u->via           = 0.0f;
    u->tempus        = 0.0f;
    u->oculi_quies   = 0.0f;
    u->oculi_elatio  = 0.0f;
    u->aeris_tempus  = 1.0f;
    u->festinatio    = 0.0f;
    u->gyrus         = 0.0f;
    u->gyri_vis      = 0.0f;
    u->sectio        = 0.0f;
    _onus_purgare(u);
    u->finienda  = FALSUM;
    u->salienda  = FALSUM;
    u->incepit   = VERUM;
    u->vehitur   = VERUM;
    redde VERUM;
}

vacuum
unda_lusor_desinere (
    UndaLusor* u)
{
    u->finienda = u->vehitur;
}

vacuum
unda_lusor_salire (
    UndaLusor* u)
{
    u->salienda = u->vehitur;
    u->finienda = u->vehitur;
}

vacuum
unda_lusor_purgare (
      UndaLusor* u,
    MundusLusor* l)
{
    si (u->vehitur || u->desilit)
    {
        mundus_corpus_dimittere(&l->corpus);
    }
    u->desilit   = FALSUM;
    u->vehitur   = FALSUM;
    u->volat     = FALSUM;
    u->finienda  = FALSUM;
    u->salienda  = FALSUM;
    _onus_purgare(u);
}

b32
unda_lusor_curare (
      UndaLusor* u,
    MundusLusor* l,
            f32  secundae)
{
    constans MundusSolum* s = l->mundus.solum;
                     f32  dx;
                     f32  d_z;
                     f32  restat;
                     f32  meta;
                     f32  planum;
                     f32  ultra;
                     i32  k;

    si (!(secundae > 0.0f))
    {
        redde u->vehitur;
    }
    si (secundae > MUNDUS_LUSOR_GRADUS_OCULI)
    {
        secundae = MUNDUS_LUSOR_GRADUS_OCULI;
    }
    /* initium inter gradus petitur: signum eius hoc gradu legitur */
    u->incepit    = u->vehitur && u->tempus == 0.0f;
    u->emissa     = FALSUM;
    u->descendit  = FALSUM;
    u->finita     = FALSUM;
    u->desiluit   = FALSUM;
    u->erumpit    = FALSUM;
    u->labro      = FALSUM;
    u->gyri       = ZEPHYRUM;
    u->titubat    = FALSUM;
    u->recessus   += ((u->vehitur ? 1.0f : 0.0f) - u->recessus)
        * (1.0f - (f32)exp(-(f64)(secundae * RECESSUS_LENITAS)));
    si (!u->vehitur && !u->desilit)
    {
        redde u->recessus > 0.01f;
    }
    si (u->salienda)
    {
        _desilire(u);
    }
    si (   (u->finienda || (u->desilit
               && (!u->volat || u->vy < SURSUM_FINITUM)))
        && _finiri_licet(u, s))
    {
        _finire(u, l);
        redde VERUM;
    }
    u->tempus += secundae;
    _gyrum_curare(u, l, s, secundae);
    _vertere(u, l, secundae);
    _directio(u, &dx, &d_z);
    si (u->vehitur)
    {
        _onus_curare(u, l, secundae);
        _sectionem_curare(u, secundae);
    }
    _celeritatem_curare(u, secundae);
    ultra = (u->celeritas - u->mores.celeritas) / (u->mores.summa
        - u->mores.celeritas > 1.0f ? u->mores.summa
        - u->mores.celeritas : 1.0f);
    ultra          = ultra < 0.0f ? 0.0f : ultra > 1.0f ? 1.0f : ultra;
    u->festinatio  += (ultra - u->festinatio) * (1.0f
        - (f32)exp(-(f64)(secundae * FESTINATIONIS_LENITAS)));
    u->aeris_tempus += secundae;
    _truncos_vitare(u, s, dx, d_z, secundae);
    restat = u->celeritas * secundae;
    per (k = ZEPHYRUM; k < PARTICULAE && restat > 0.001f && !u->volat;
        k++)
    {
        f32 via  = _repere(u, s, dx, d_z, restat);

        restat -= via;
        u->via += via;
    }
    si (u->volat)
    {
        _volare(u, s, dx, d_z, restat / u->celeritas);
    }
    si (u->descendit)
    {
        _gyros_finire(u);
    }
    si (u->descendit && u->onus_servatum > 0.0f)
    {
        _erumpere(u, u->onus_servatum);
        _aggerem_parare(u, u->onus_servatum);
        u->onus_servatum = 0.0f;
    }
    planum = u->volat ? u->planum
        : (f32)sqrt((f64)(u->celeritas * u->celeritas > u->vy * u->vy
            ? u->celeritas * u->celeritas - u->vy * u->vy : 0.0f));
    meta = (f32)atan2((f64)u->vy, (f64)(planum + 0.01f)) * 180.0f
        / STEREOMETRIA_PI;
    u->inclinatio += (meta - u->inclinatio)
        * (1.0f - (f32)exp(-(f64)(secundae * LENITAS_CLIVI)));
    _librare(u, secundae);
    _corpus_ferre(u, l, secundae);
    _oculum_ducere(u, l, secundae);
    redde VERUM;
}
