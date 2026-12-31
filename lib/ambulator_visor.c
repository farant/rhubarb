/* ambulator_visor.c - vide ambulator_visor.h */

#include "ambulator_visor.h"
#include "statua_pictura.h"
#include "stereometria.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

#define PI              3.14159265f
#define PROMENDI_MORA   0.28f     /* secundae: oculus ad umerum */
#define ADDUCENDI_MORA  0.16f
#define VULTUS          0.55f     /* post iactum metam spectat */
#define RADII_GRADUS    0.4f      /* unitates */
#define RADII_SUMMUM    70.0f
#define BISECTIONES     VI
#define INGENTIS        2.2f      /* ut in missilia.c */
#define TACTUS_LAXUS    0.15f     /* unitates circa creaturam */
#define NOTITIA         6.0f      /* creatura icta tanto longius videt */
#define PRAEVISIO       CC        /* gradus viae */
#define UMBRAE_SPATIUM  1.2f      /* ante personam nihil petitur */
#define BACULUS_CURRIT  8192.0f   /* pars quarta; ultra zonam mortuam */
#define VIAE_FINIS      1.5f      /* ante metam iter iam non quaeritur */
#define VIAE_LAXUM      0.1f

#define MOS(c)  offsetof(AmbulatorVisorMores, c)

hic_manens constans ConstitutioMos MORES[] = {
    { "visor.portata", CONSTITUTIO_FRACTUS, MOS(portata), "1", "6",
      "0.25", "Aiming outdoors: how many times farther than in dungeons"
    },
    { "visor.celeritas", CONSTITUTIO_FRACTUS, MOS(celeritas), "1", "4",
      "0.1", "Aiming outdoors: how many times faster shots fly" },
    { "visor.distantia", CONSTITUTIO_FRACTUS, MOS(distantia), "0.3",
      "1.5", "0.05", "Aiming: camera distance, weapon out" },
    { "visor.umerus", CONSTITUTIO_FRACTUS, MOS(umerus), "-2", "2",
      "0.1", "Aiming: camera to the right of the shoulder" },
    { "visor.adducta", CONSTITUTIO_FRACTUS, MOS(adducta), "0.2", "1",
      "0.05", "Aiming closer: camera distance" },
    { "visor.campus", CONSTITUTIO_FRACTUS, MOS(campus), "0.3", "1",
      "0.05", "Aiming closer: how much of the view remains" },
    { "visor.versio", CONSTITUTIO_FRACTUS, MOS(versio), "0.1", "1",
      "0.05", "Aiming closer: turning speed" },
    { "visor.adiutorium", CONSTITUTIO_FRACTUS, MOS(adiutorium), "0",
      "12", "0.5",
      "Aim help: degrees beside an enemy that still count; 0 for none"
    },
    { "visor.haesio", CONSTITUTIO_FRACTUS, MOS(haesio), "0.2", "1",
      "0.05", "Aim help: turning speed while on an enemy" }
};

AmbulatorVisorMores
ambulator_visor_mores_ordinarii (vacuum)
{
    AmbulatorVisorMores m;

    m.portata     = 3.5f;
    m.celeritas   = 2.0f;
    m.distantia   = 0.7f;
    m.umerus      = 1.15f;
    m.adducta     = 0.55f;
    m.campus      = 0.7f;
    m.versio      = 0.5f;
    m.adiutorium  = 3.5f;
    m.haesio      = 0.6f;
    redde m;
}

b32
ambulator_visor_constitutio_instituere (
            Constitutio* tabula,
    AmbulatorVisorMores* mores,
       ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "visor", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}

vacuum
ambulator_visor_incipere (
              AmbulatorVisor* v,
  constans HarenaIactusMores* iactuum)
{
    memset(v, ZEPHYRUM, magnitudo(*v));
    v->meta.creatura  = PUGNA_NEMO;
    v->manus.telum    = TELUM_GLANS;
    telum_manum_implere(&v->manus, &iactuum->manus);
    v->forma = iactuum->forma;
    ambulator_visor_purgare(v);
}

vacuum
ambulator_visor_purgare (
    AmbulatorVisor* v)
{
    harena_iactus_incipere(&v->iactus);
    harena_elementa_incipere(&v->elementa);
    v->tenet   = FALSUM;
    v->vultus  = 0.0f;
    telum_manum_laxare(&v->manus);
}

vacuum
ambulator_visor_commutare (
    AmbulatorVisor* v)
{
    v->promptum = !v->promptum;
    si (!v->promptum)
    {
        telum_manum_laxare(&v->manus);
    }
}

interior f32
_lenis (
    f32 p)
{
    redde p * p * (3.0f - 2.0f * p);
}

interior f32
_inter (
    f32 a,
    f32 b,
    f32 pars)
{
    redde a + (b - a) * pars;
}

vacuum
ambulator_visor_mores_oculi (
         constans AmbulatorVisor* v,
    constans AmbulatorVisorMores* mores,
                MundusLusorMores* lusoris)
{
    f32 via       = _lenis(v->via);
    f32 adductus  = _lenis(v->adductus) * via;
    f32 versio    = _inter(1.0f, mores->versio, adductus);

    si (!(via > 0.0f))
    {
        redde;
    }
    si (v->agitur && v->meta.creatura != PUGNA_NEMO)
    {
        versio *= mores->haesio;
    }
    lusoris->oculi_distantia *= _inter(_inter(1.0f, mores->distantia,
        via), mores->adducta, adductus);
    lusoris->oculi_umerus = mores->umerus * via;
    lusoris->oculi_campus *= _inter(1.0f, mores->campus, adductus);
    lusoris->oculi_celeritas *= versio;
    lusoris->oculi_celeritas_inclinationis *= versio;
}

interior b32
_petenda (
    constans PugnaCreatura* c)
{
    redde c->adest && c->motus != PUGNA_MORITUR
        && c->motus != PUGNA_PARTITUR && c->motus != PUGNA_NASCITUR;
}

i32
ambulator_visor_creatura (
        constans Pugna* pugna,
    StereometriaVector  o,
    StereometriaVector  axis,
                   f32  gradus,
                   f32* longitudo)
{
    f32 tangens  = (f32)tan((f64)(gradus * PI / 180.0f));
    i32 optima   = PUGNA_NEMO;
    f32 minima   = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &pugna->creaturae[k];
            StereometriaVector  d;
                           f32  altum;
                           f32  planum;
                           f32  longe;
                           f32  iuxta;
                           f32  pretium;

        si (!_petenda(c))
        {
            perge;
        }
        /* punctum axis corporis radio proximum, ad altitudinem coactum:
         * ingens per totum corpus petitur */
        altum  = c->scala * (c->aliena ? INGENTIS : 1.0f);
        d      = stereometria_vector(c->x - o.x, c->y - o.y,
            c->z - o.z);
        planum  = axis.x * axis.x + axis.z * axis.z;
        longe   = (d.x * axis.x + d.z * axis.z)
            / (planum > 0.1f ? planum : 0.1f);
        d.y     += altum * 0.5f;
        si (axis.y * longe > d.y + altum * 0.3f)
        {
            d.y += altum * 0.3f;
        }
        alioquin si (axis.y * longe < d.y - altum * 0.3f)
        {
            d.y -= altum * 0.3f;
        }
        alioquin
        {
            d.y = axis.y * longe;
        }
        longe = stereometria_productum(d, axis);
        si (longe <= UMBRAE_SPATIUM)
        {
            perge;
        }
        iuxta = (f32)sqrt((f64)(d.x * d.x + d.y * d.y + d.z * d.z
            - longe * longe + 0.0001f)) - 0.5f * c->scala
            - TACTUS_LAXUS;
        si (iuxta > longe * tangens)
        {
            perge;
        }
        /* tacta ipsa ante vicinas; inter eas propior */
        pretium = longe + (iuxta > 0.0f ? 1000.0f * iuxta / longe
            + 100.0f : 0.0f);
        si (optima == PUGNA_NEMO || pretium < minima)
        {
            optima      = k;
            minima      = pretium;
            *longitudo  = longe;
        }
    }
    redde optima;
}

/* quo radius superficiem primum tangit; @longitudo si nusquam */
interior f32
_solum_petere (
    constans MundusSolum* solum,
      StereometriaVector  o,
      StereometriaVector  axis,
                     f32  ab,
                     f32  longitudo)
{
    f32 liber  = ab;
    f32 t      = ab;
    i32 k;

    dum (t < longitudo)
    {
        f32 y = 0.0f;

        t += RADII_GRADUS;
        si (   mundus_solum_summum(solum, o.x + axis.x * t,
                   o.z + axis.z * t, &y)
            && o.y + axis.y * t < y)
        {
            per (k = ZEPHYRUM; k < BISECTIONES; k++)
            {
                f32 media = (liber + t) * 0.5f;

                si (   mundus_solum_summum(solum, o.x + axis.x * media,
                           o.z + axis.z * media, &y)
                    && o.y + axis.y * media < y)
                {
                    t = media;
                }
                alioquin
                {
                    liber = media;
                }
            }
            redde t;
        }
        liber = t;
    }
    redde longitudo;
}

/* VIA A MANU, non ab oculo: saxum ante personam, super quod oculus
 * videt, iactum tegit. Sagitta recta it, glans arcum quem
 * missilia_iacere dat */
interior b32
_via_libera (
    constans AmbulatorVisor* v,
       constans MundusSolum* solum,
      constans MundusCorpus* c,
                        f32  l)
{
    f32 manus   = c->y + MISSILIA_MANUS;
    f32 tempus  = l / v->forma.campi[IACTUS_CELERITAS];
    f32 arcus  = v->manus.telum == TELUM_ARCUS ? 0.0f
        : 0.5f * v->forma.campi[IACTUS_GRAVITAS] * tempus * tempus;
    f32 s;

    per (s = RADII_GRADUS; s < l - VIAE_FINIS; s += RADII_GRADUS)
    {
        f32 pars  = s / l;
        f32 y     = 0.0f;

        si (   mundus_solum_summum(solum, c->x + (v->meta.x - c->x)
                   * pars, c->z + (v->meta.z - c->z) * pars, &y)
            && y > manus + (v->meta.y - manus) * pars
                + arcus * pars * (1.0f - pars) + VIAE_LAXUM)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_metam_quaerere (
                  AmbulatorVisor* v,
    constans AmbulatorVisorMores* mores,
            constans MundusLusor* lusor,
                  constans Pugna* pugna)
{
    constans MundusCorpus* c = &lusor->corpus;
             StatuaOculus  oculus;
       StereometriaVector  axis;
       StereometriaVector  p;
                      f32  portata = v->forma.campi[IACTUS_PORTATA];
                      f32  ad_creaturam = 0.0f;
                      f32  ad_personam;
                      f32  ad_solum;
                      f32  l;
                      i32  index;

    v->meta.valet     = FALSUM;
    v->meta.creatura  = PUGNA_NEMO;
    si (!mundus_lusor_oculum_ponere(lusor, &oculus))
    {
        redde;
    }
    axis         = statua_oculi_axis(oculus.gyrus, oculus.inclinatio);
    p            = stereometria_vector(c->x - oculus.locus.x, c->y
        + MISSILIA_MANUS - oculus.locus.y, c->z - oculus.locus.z);
    ad_personam = stereometria_productum(p, axis);
    ad_personam = ad_personam > 0.0f ? ad_personam : 0.0f;
    ad_solum     = _solum_petere(lusor->mundus.solum, oculus.locus,
        axis, ad_personam, ad_personam + (portata > RADII_SUMMUM
        ? portata : RADII_SUMMUM));
    /* radius a persona, non ab oculo: post tergum nihil petitur */
    index = ambulator_visor_creatura(pugna, stereometria_addere(
        oculus.locus, stereometria_scalare(axis, ad_personam)), axis,
        mores->adiutorium, &ad_creaturam);
    si (   index != PUGNA_NEMO && ad_personam + ad_creaturam > ad_solum
        + 0.5f * pugna->creaturae[index].scala + 1.0f)
    {
        index = PUGNA_NEMO;      /* colle tegitur */
    }
    si (index != PUGNA_NEMO)
    {
        constans PugnaCreatura* m = &pugna->creaturae[index];
                           f32  altum = m->scala * (m->aliena ? INGENTIS
                               : 1.0f);

        p    = stereometria_addere(oculus.locus, stereometria_scalare(
            axis, ad_personam + ad_creaturam));
        /* in medio corpore, altitudine qua signum est */
        v->meta.x = m->x;
        v->meta.z = m->z;
        v->meta.y  = p.y < m->y + altum * 0.2f ? m->y + altum * 0.2f
            : (p.y > m->y + altum * 0.8f ? m->y + altum * 0.8f : p.y);
    }
    alioquin
    {
        p          = stereometria_addere(oculus.locus,
            stereometria_scalare(axis, ad_solum));
        v->meta.x = p.x;
        v->meta.y = p.y;
        v->meta.z = p.z;
    }
    l = (f32)sqrt((f64)((v->meta.x - c->x) * (v->meta.x - c->x)
        + (v->meta.z - c->z) * (v->meta.z - c->z)));
    v->meta.creatura    = index;
    v->meta.attingitur  = l <= portata
        && _via_libera(v, lusor->mundus.solum, c, l);
    v->meta.valet       = VERUM;
}

interior b32
_movere (
    f32* valor,
    b32  petitur,
    f32  gradus)
{
    f32 prior = *valor;

    *valor += petitur ? gradus : -gradus;
    *valor = *valor < 0.0f ? 0.0f : (*valor > 1.0f ? 1.0f : *valor);
    redde *valor != prior;
}

b32
ambulator_visor_curare (
                  AmbulatorVisor* v,
    constans AmbulatorVisorMores* mores,
                     MundusLusor* lusor,
                  constans Pugna* pugna,
                             b32  licet,
                             f32  secundae)
{
    MundusCorpus* c = &lusor->corpus;
             b32  movetur;
             f32  via_x = 0.0f;
             f32  via_z = 0.0f;

    v->agitur = v->promptum && licet && lusor->positum
        && lusor->mundus.solum != NIHIL
        && pugna->athletae[ZEPHYRUM].actus != PUGNA_IACET;
    movetur = _movere(&v->via, v->promptum && !v->vehitur,
        secundae / PROMENDI_MORA);
    movetur = _movere(&v->adductus, v->agitur && v->adducit,
        secundae / ADDUCENDI_MORA) || movetur;
    v->vultus   = v->vultus > secundae ? v->vultus - secundae : 0.0f;
    c->spectat  = FALSUM;
    si (!v->agitur)
    {
        v->vultus         = 0.0f;
        v->meta.valet     = FALSUM;
        v->meta.creatura  = PUGNA_NEMO;
        telum_manum_laxare(&v->manus);
        redde movetur || ambulator_visor_vivit(v);
    }
    _metam_quaerere(v, mores, lusor, pugna);
    /* telo prompto semper: corpus quo baculus iubet statim it, retro
     * quoque, et sine intento stat, etiam currere iussum */
    c->spectat     = VERUM;
    c->spectandum  = !lusor->statur
        && mundus_lusor_intentum(lusor, &via_x, &via_z)
        ? (f32)atan2((f64)via_x, (f64)via_z) * 180.0f / PI : c->facies;
    si (v->meta.valet && (v->adducit || v->tenet || v->vultus > 0.0f))
    {
        c->spectandum  = (f32)atan2((f64)(v->meta.x - c->x),
            (f64)(v->meta.z - c->z)) * 180.0f / PI;
    }
    redde VERUM;
}

/* via ultra portatam: locus in via cui solum subest */
interior vacuum
_iacere (
      AmbulatorVisor* v,
      constans Pugna* pugna,
constans IactusForma* emissa)
{
    constans PugnaAthleta* a      = &pugna->athletae[ZEPHYRUM];
                      f32  manus  = a->y + MISSILIA_MANUS;
                      f32  ad_x   = v->meta.x - a->x;
                      f32  ad_y   = v->meta.y - manus;
                      f32  ad_z   = v->meta.z - a->z;
                      f32  l     = (f32)sqrt((f64)(ad_x * ad_x
                          + ad_z * ad_z));
                      f32 portata = emissa->campi[IACTUS_PORTATA];

    si (v->manus.telum == TELUM_ARCUS)
    {
        f32 t = (f32)sqrt((f64)(l * l + ad_y * ad_y));

        si (t > 0.01f)
        {
            (vacuum)missilia_dirigere(&v->iactus.missilia, emissa,
                ZEPHYRUM, a->x, manus, a->z, ad_x / t, ad_y / t,
                ad_z / t);
        }
        redde;
    }
    si (l > portata)
    {
        f32 y = v->meta.y;

        ad_x *= portata / l;
        ad_z *= portata / l;
        si (pugna->terra)
        {
            (vacuum)pugna->terra->solum(pugna->terra->contextus,
                a->x + ad_x, a->z + ad_z, &y);
        }
        ad_y = y - manus;
    }
    (vacuum)missilia_iacere(&v->iactus.missilia, emissa, ZEPHYRUM,
        a->x, manus, a->z, manus + ad_y, ad_x, ad_z);
}

/* quae procul icta est percussorem videt, ne immota pereat */
interior vacuum
_tactas_monere (
    constans AmbulatorVisor* v,
                      Pugna* pugna)
{
    constans PugnaAthleta* a = &pugna->athletae[ZEPHYRUM];
                      i32  k;

    per (k = ZEPHYRUM; k < v->iactus.missilia.tactorum; k++)
    {
        PugnaCreatura* c = &pugna->creaturae[
            v->iactus.missilia.tacti[k].index];
                  f32 x = c->x - a->x;
                  f32 z = c->z - a->z;
                  f32 l = (f32)sqrt((f64)(x * x + z * z)) + NOTITIA;

        si (!c->aliena && c->visus > 0.0f)
        {
            c->visus        = c->visus > l ? c->visus : l;
            c->visus_finis  = c->visus_finis > l ? c->visus_finis : l;
        }
    }
}

/* quod pictor de lusore legit: arcus in manu */
interior vacuum
_manum_ostendere (
     AmbulatorVisor* v,
     constans Pugna* pugna)
{
    constans PugnaAthleta* a = &pugna->athletae[ZEPHYRUM];
        HarenaIactusLusor* l = &v->iactus.lusores[ZEPHYRUM];

    memcpy(l->locus[ZEPHYRUM], l->locus[I], magnitudo(l->locus[I]));
    l->locus[I][ZEPHYRUM]  = a->x;
    l->locus[I][I]         = a->y;
    l->locus[I][II]        = a->z;
    si (!l->gerit)
    {
        memcpy(l->locus[ZEPHYRUM], l->locus[I], magnitudo(l->locus[I]));
    }
    l->manus      = v->manus;
    l->vultus     = v->vultus;         /* arcus post iactum in manu manet */
    l->gerit      = v->agitur;
    l->stat       = FALSUM;            /* copia in schirmo est */
    l->spectat_x  = a->ante_x;
    l->spectat_z  = a->ante_z;
}

/* anulus ubi glans in solo cadet; in creatura signum satis est */
interior vacuum
_praevidere (
     AmbulatorVisor* v,
     constans Pugna* pugna)
{
    constans PugnaAthleta* a     = &pugna->athletae[ZEPHYRUM];
        HarenaIactusLusor* l     = &v->iactus.lusores[ZEPHYRUM];
          HarenaIactusVia* via   = &l->viae[ZEPHYRUM];
                      f32  ad_x  = v->meta.x - a->x;
                      f32  ad_z  = v->meta.z - a->z;
                      f32  y     = v->meta.y;
                      f32  longe = (f32)sqrt((f64)(ad_x * ad_x
                          + ad_z * ad_z));
                      f32 portata = v->forma.campi[IACTUS_PORTATA];
          MissiliaPunctum omnia[PRAEVISIO];
                      i32 n;

    l->viarum = ZEPHYRUM;
    si (   !v->agitur || !v->meta.valet || v->manus.telum != TELUM_GLANS
        || v->meta.creatura != PUGNA_NEMO)
    {
        redde;
    }
    si (longe > portata)
    {
        ad_x *= portata / longe;
        ad_z *= portata / longe;
        si (pugna->terra)
        {
            (vacuum)pugna->terra->solum(pugna->terra->contextus,
                a->x + ad_x, a->z + ad_z, &y);
        }
    }
    n = missilia_praevidere(pugna, &v->forma, ZEPHYRUM, a->x, a->y
        + MISSILIA_MANUS, a->z, y, ad_x, ad_z, omnia, PRAEVISIO,
        &via->cadit);
    si (n == ZEPHYRUM || !via->cadit)
    {
        redde;
    }
    via->meta       = omnia[n - I];
    via->punctorum  = ZEPHYRUM;
    l->viarum       = I;
}

vacuum
ambulator_visor_gradui (
                    AmbulatorVisor* v,
    constans AmbulatorVisorQuadrum* q,
                             Pugna* pugna,
                               f32  dt)
{
    HarenaElementaMores elementorum;
            IactusForma emissa;
                    i32 k;

    si (v->manus.telum == TELUM_ARCUS)
    {
        arcus_componere(&q->iactuum->sagitta, q->modi[TELUM_ARCUS],
            &v->forma);
    }
    alioquin
    {
        iactus_componere(&q->iactuum->forma, q->modi[TELUM_GLANS],
            &v->forma);
    }
    v->forma.campi[IACTUS_PORTATA]    *= q->mores->portata;
    v->forma.campi[IACTUS_CELERITAS]  *= q->mores->celeritas;
    v->iactus.formae[ZEPHYRUM]        = v->forma;
    v->iactus.copia                   = q->iactuum->manus.copia;
    missilia_eventus_vacare(&v->iactus.missilia);
    v->iactus.lusores[ZEPHYRUM].otium += dt;
    si (   telum_manum_gradi(&v->manus, &q->iactuum->manus, &v->forma,
               v->agitur && v->meta.valet && v->tenet, dt, &emissa)
        && v->agitur && v->meta.valet)
    {
        _iacere(v, pugna, &emissa);
        v->vultus                          = VULTUS;
        v->iactus.lusores[ZEPHYRUM].otium  = 0.0f;
    }
    missilia_gradi(&v->iactus.missilia, pugna, q->pugnae, dt);
    _tactas_monere(v, pugna);
    _manum_ostendere(v, pugna);
    _praevidere(v, pugna);
    per (k = ZEPHYRUM; k < v->iactus.missilia.eventuum; k++)
    {
        si (   v->iactus.missilia.eventus[k].genus
                == MISSILIA_EVENTUS_RECIPITUR
            && v->manus.glandes < q->iactuum->manus.copia)
        {
            v->manus.glandes++;
        }
    }
    memset(&elementorum, ZEPHYRUM, magnitudo(elementorum));
    harena_elementa_gradi(&v->elementa, &elementorum, NIHIL,
        &v->iactus.missilia, pugna, q->pugnae, dt);
    v->iactus.passus = pugna->passus;
    v->iactus.agitur = VERUM;
}

b32
ambulator_visor_currit (
    s32 dextrorsum,
    s32 sursum)
{
    f32 x = (f32)dextrorsum;
    f32 y = (f32)sursum;

    redde x * x + y * y > BACULUS_CURRIT * BACULUS_CURRIT;
}

b32
ambulator_visor_vivit (
    constans AmbulatorVisor* v)
{
    i32 k;

    per (k = ZEPHYRUM; k < MISSILIA_MAXIMA; k++)
    {
        si (v->iactus.missilia.volantia[k].adest)
        {
            redde VERUM;
        }
    }
    per (k = ZEPHYRUM; k < MISSILIA_TURRES; k++)
    {
        si (v->iactus.missilia.turres[k].adest)
        {
            redde VERUM;
        }
    }
    per (k = ZEPHYRUM; k < PUGNA_ELEMENTA_MACULAE; k++)
    {
        si (v->elementa.leges.maculae[k].adest)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}
