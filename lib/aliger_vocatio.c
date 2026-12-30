/* aliger_vocatio.c - vide aliger_vocatio.h */

#include "aliger_vocatio.h"
#include "stereometria.h"

#include <math.h>
#include <string.h>

#define IN_RADIANTES      (STEREOMETRIA_PI / 180.0f)
/* meta */
#define META_RADIUS       2.6f
#define META_LONGIOR      5.0f
#define META_ALTITUDO     1.5f      /* supra aut infra personam */
#define META_CLIVUS       0.6f      /* altitudo per unitatem */
/* si planum prope non est, in clivo arduo stat (infra altitudinem unde
 * persona eam attingit, vide PROPE_ALTITUDO in aliger_lusor.c) */
#define ARDUI_ALTITUDO    2.4f
#define ARDUI_CLIVUS      1.3f
#define META_MORA         3.0f      /* persona tantum mota: meta nova */
/* unde veniat */
#define VIAE_SPATIUM      20.0f
#define LAPSUS_SPATIUM    26.0f
#define LAPSUS_ALTITUDO   12.0f
#define PROPE_SPATIUM     30.0f     /* inde ipsa venit */
/* motus */
#define VOLVENTIS         15.0f     /* unitates per s */
#define LABENTIS          20.0f
#define FRENUM            14.0f
#define IMPETUS           12.0f
#define VERSURA           220.0f    /* gradus per s */
#define ADVENTUS          0.35f
#define VOLVENDI_TEMPUS   7.0f      /* secundae: postea allabitur */
#define GRADUS_VIAE       1.0f
#define CLIVUS_VIAE       0.75f
#define SUPRA_SOLUM       1.4f
#define DESCENSUS         0.45f     /* altitudo per unitatem viae */
#define SURSUM_LENITAS    3.5f

interior b32
_solum (
    constans AligerCampus* c,
                      f32  x,
                      f32  z,
                      f32* y,
                      b32* aqua)
{
    *aqua = FALSUM;
    redde c->terra(c->datum, x, z, y, aqua);
}

interior f32
_abs (
    f32 x)
{
    redde x < 0.0f ? -x : x;
}

interior f32
_differentia (
    f32 meta,
    f32 angulus)
{
    f32 d = meta - angulus;

    d -= 360.0f * (f32)floor((f64)(d / 360.0f));
    redde d > 180.0f ? d - 360.0f : d;
}

/* machina hic stare potest */
interior b32
_locus_aptus (
    constans AligerCampus* c,
                      f32  x,
                      f32  z,
                      f32  y_personae,
                      b32  aquam_licet,
                      b32  arduum_licet,
                      f32* y)
{
    hic_manens constans f32 PUNCTA[IV][II] = {
        { 1.0f, 0.0f }, { -1.0f, 0.0f }, { 0.0f, 1.0f }, { 0.0f, -1.0f }
    };
    f32 altitudo  = arduum_licet ? ARDUI_ALTITUDO : META_ALTITUDO;
    f32 clivus    = arduum_licet ? ARDUI_CLIVUS : META_CLIVUS;
    b32 aqua;
    i32 k;

    si (   !_solum(c, x, z, y, &aqua) || (aqua && !aquam_licet)
        || _abs(*y - y_personae) > altitudo)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 h;

        si (   !_solum(c, x + PUNCTA[k][ZEPHYRUM], z + PUNCTA[k][I], &h,
                   &aqua)
            || (aqua && !aquam_licet) || _abs(h - *y) > clivus)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_metam_eligere (
            AligerVocatio* v,
    constans AligerCampus* c,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  facies)
{
    hic_manens constans f32 ANGULI[VIII] = {
        145.0f, -145.0f, 180.0f, 90.0f, -90.0f, 45.0f, -45.0f, 0.0f
    };
    i32 ordo;       /* planum siccum, arduum siccum, aqua */
    i32 longius;
    i32 k;

    per (ordo = ZEPHYRUM; ordo < III; ordo++)
    {
        per (longius = ZEPHYRUM; longius < II; longius++)
        {
            per (k = ZEPHYRUM; k < VIII; k++)
            {
                f32 r    = longius ? META_LONGIOR : META_RADIUS;
                f64 w    = (f64)((facies + ANGULI[k]) * IN_RADIANTES);
                f32 m_x  = x + r * (f32)sin(w);
                f32 m_z  = z + r * (f32)cos(w);
                f32 m_y;

                si (_locus_aptus(c, m_x, m_z, y, ordo == II, ordo == I,
                    &m_y))
                {
                    v->meta_x       = m_x;
                    v->meta_y       = m_y;
                    v->meta_z       = m_z;
                    v->meta_facies  = facies;
                    v->ancora_x     = x;
                    v->ancora_z     = z;
                    redde VERUM;
                }
            }
        }
    }
    redde FALSUM;
}

/* via recta sine aqua, muro, praecipitio */
interior b32
_via_patet (
    constans AligerCampus* c,
                      f32  ab_x,
                      f32  ab_z,
                      f32  ad_x,
                      f32  ad_z)
{
    f32 d_x  = ad_x - ab_x;
    f32 d_z  = ad_z - ab_z;
    f32 l    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    i32 n    = (i32)(l / GRADUS_VIAE) + I;
    f32 prior;
    b32 aqua;
    i32 k;

    si (!_solum(c, ab_x, ab_z, &prior, &aqua) || aqua)
    {
        redde FALSUM;
    }
    per (k = I; k <= n; k++)
    {
        f32 t = (f32)k / (f32)n;
        f32 h;

        si (   !_solum(c, ab_x + t * d_x, ab_z + t * d_z, &h, &aqua)
            || aqua || _abs(h - prior) > CLIVUS_VIAE * GRADUS_VIAE)
        {
            redde FALSUM;
        }
        prior = h;
    }
    redde VERUM;
}

interior f32
_facies_ad (
    f32 d_x,
    f32 d_z)
{
    redde (f32)atan2((f64)d_x, (f64)d_z) / IN_RADIANTES;
}

interior vacuum
_surgere (
    AligerVocatio* v,
           Aliger* a)
{
    v->modus   = ALIGER_VOCATIO_LABITUR;
    v->tempus  = 0.0f;
    a->volat   = VERUM;
}

b32
aliger_vocationem_incipere (
            AligerVocatio* v,
                   Aliger* a,
                      b32  stat,
    constans AligerCampus* campus,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  facies,
                      f32  unde)
{
    hic_manens constans f32 ANGULI[VII] = {
        0.0f, 25.0f, -25.0f, 50.0f, -50.0f, 75.0f, -75.0f
    };
    AligerVocatio nova;
              f32 w;
              f32 h;
              b32 aqua;
              i32 k;

    memset(&nova, ZEPHYRUM, magnitudo(nova));
    si (!_metam_eligere(&nova, campus, x, y, z, facies))
    {
        redde FALSUM;
    }
    *v        = nova;
    v->modus  = ALIGER_VOCATIO_VOLVITUR;
    si (   stat && !a->volat
        && (a->x - x) * (a->x - x) + (a->z - z) * (a->z - z)
            < PROPE_SPATIUM * PROPE_SPATIUM
        && _via_patet(campus, a->x, a->z, v->meta_x, v->meta_z))
    {
        redde VERUM;
    }
    per (k = ZEPHYRUM; k < VII; k++)
    {
        f32 n_x;
        f32 n_z;

        w    = (unde + ANGULI[k]) * IN_RADIANTES;
        n_x  = x + VIAE_SPATIUM * (f32)sin((f64)w);
        n_z  = z + VIAE_SPATIUM * (f32)cos((f64)w);
        si (_via_patet(campus, n_x, n_z, v->meta_x, v->meta_z))
        {
            (vacuum)_solum(campus, n_x, n_z, &h, &aqua);
            aliger_ponere(a, n_x, h, n_z, _facies_ad(v->meta_x - n_x,
                v->meta_z - n_z));
            a->celeritas = VOLVENTIS * 0.6f;
            redde VERUM;
        }
    }
    /* volvi non potest: ex alto a tergo */
    w = unde * IN_RADIANTES;
    x += LAPSUS_SPATIUM * (f32)sin((f64)w);
    z += LAPSUS_SPATIUM * (f32)cos((f64)w);
    si (!_solum(campus, x, z, &h, &aqua) || h < v->meta_y)
    {
        h = v->meta_y;
    }
    aliger_ponere(a, x, h + LAPSUS_ALTITUDO, z,
        _facies_ad(v->meta_x - x, v->meta_z - z));
    a->celeritas = LABENTIS;
    _surgere(v, a);
    redde VERUM;
}

/* versura et celeritas ad metam. Redde: spatium quod restat */
interior f32
_petere (
    constans AligerVocatio* v,
                    Aliger* a,
                       f32  summa,
                       f32  dt)
{
    f32 d_x     = v->meta_x - a->x;
    f32 d_z     = v->meta_z - a->z;
    f32 d       = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    f32 versio  = _differentia(_facies_ad(d_x, d_z), a->facies);
    f32 gradus  = VERSURA * dt;
    f32 petita  = (f32)sqrt((f64)(2.0f * FRENUM * d));
    f32 recta;
    f32 via;

    si (d < 0.001f)
    {
        a->celeritas = 0.0f;
        redde 0.0f;
    }
    a->latus   = versio > 30.0f ? -1.0f : versio < -30.0f ? 1.0f
        : -versio / 30.0f;
    versio     = versio > gradus ? gradus : versio < -gradus ? -gradus
        : versio;
    a->facies += versio;
    a->facies -= 360.0f * (f32)floor((f64)(a->facies / 360.0f));
    /* aversa tardat: aliter metam circumiret */
    recta   = (f32)cos((f64)(_differentia(_facies_ad(d_x, d_z),
        a->facies) * IN_RADIANTES));
    recta   = recta < 0.15f ? 0.15f : recta;
    petita  = (petita > summa ? summa : petita) * recta;
    petita  = petita < 0.8f ? 0.8f : petita;
    a->celeritas = a->celeritas < petita
        ? a->celeritas + IMPETUS * dt : petita;
    a->celeritas  = a->celeritas > petita ? petita : a->celeritas;
    via           = a->celeritas * dt;
    /* proxime recta it: orbis minimus non restat */
    si (d < 1.5f)
    {
        via   = via > d ? d : via;
        a->x  += d_x / d * via;
        a->z  += d_z / d * via;
    }
    alioquin
    {
        a->x += via * (f32)sin((f64)(a->facies * IN_RADIANTES));
        a->z += via * (f32)cos((f64)(a->facies * IN_RADIANTES));
    }
    a->rotae   += a->volat ? 0.0f : via;
    a->pedale  += (a->volat ? 260.0f : 90.0f * a->celeritas / 3.0f)
        * dt;
    a->pedale  -= 360.0f * (f32)floor((f64)(a->pedale / 360.0f));
    d_x        = v->meta_x - a->x;
    d_z        = v->meta_z - a->z;
    redde (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
}

interior vacuum
_quiescere (
    AligerVocatio* v,
           Aliger* a)
{
    a->volat       = FALSUM;
    a->quatit      = FALSUM;
    a->celeritas   = 0.0f;
    a->alarum_vis  = 0.0f;
    a->ictus       = 0.0f;
    a->latus       = 0.0f;
    a->volutatio   = 0.0f;
    a->clivus      = 0.0f;
    a->prora       = 0.0f;
    v->modus       = ALIGER_VOCATIO_QUIETA;
}

b32
aliger_vocationem_finire (
    AligerVocatio* v,
           Aliger* a)
{
    si (v->modus == ALIGER_VOCATIO_LABITUR)
    {
        redde FALSUM;
    }
    si (v->modus == ALIGER_VOCATIO_VOLVITUR)
    {
        _quiescere(v, a);
    }
    redde VERUM;
}

interior vacuum
_volvere (
            AligerVocatio* v,
                   Aliger* a,
    constans AligerCampus* campus,
                      f32  dt)
{
    f32 prior_x  = a->x;
    f32 prior_z  = a->z;
    f32 restat   = _petere(v, a, VOLVENTIS, dt);
    f32 via;
    f32 h;
    b32 aqua;

    v->tempus += dt;
    si (restat < ADVENTUS)
    {
        f32 d = _differentia(v->meta_facies, a->facies);
        f32 g = VERSURA * dt;

        /* ultimus passus quoque solum sequitur */
        si (_solum(campus, a->x, a->z, &h, &aqua))
        {
            a->y = h;
        }
        si (_abs(d) > g)
        {
            a->facies += d > 0.0f ? g : -g;
            redde;
        }
        a->facies = v->meta_facies;
        _quiescere(v, a);
        v->advenit = VERUM;
        redde;
    }
    via  = _abs(a->x - prior_x) + _abs(a->z - prior_z);
    si (   !_solum(campus, a->x, a->z, &h, &aqua)
        || (aqua && !a->in_aqua)
        || _abs(h - a->y) > 0.25f + 1.6f * via
        || v->tempus > VOLVENDI_TEMPUS)
    {
        a->x = prior_x;
        a->z = prior_z;
        _surgere(v, a);
        redde;
    }
    a->clivus  = via > 0.0001f ? (f32)atan2((f64)(h - a->y), (f64)via)
        / IN_RADIANTES : 0.0f;
    a->prora   += (a->clivus - a->prora) * (1.0f
        - (f32)exp(-(f64)(12.0f * dt)));
    a->y        = h;
    a->in_aqua  = aqua;
}

interior vacuum
_labi (
            AligerVocatio* v,
                   Aliger* a,
    constans AligerCampus* campus,
                      f32  dt)
{
    f32 restat  = _petere(v, a, LABENTIS, dt);
    f32 prior   = a->y;
    f32 petita  = v->meta_y;
    f32 phasis  = a->ictus;
    f32 h;
    b32 aqua;

    v->tempus += dt;
    si (restat > ADVENTUS)
    {
        f32 supra = restat > 4.0f ? SUPRA_SOLUM
            : SUPRA_SOLUM * restat / 4.0f;

        petita += DESCENSUS * restat;
        si (_solum(campus, a->x, a->z, &h, &aqua) && petita < h + supra)
        {
            petita = h + supra;
        }
        /* murus ante: iam nunc surgit */
        si (   restat > 5.0f && _solum(campus,
                   a->x + 4.0f * (f32)sin((f64)(a->facies
                       * IN_RADIANTES)),
                   a->z + 4.0f * (f32)cos((f64)(a->facies
                       * IN_RADIANTES)), &h, &aqua)
            && petita < h + supra)
        {
            petita = h + supra;
        }
    }
    a->y += (petita - a->y) * (1.0f - (f32)exp(-(f64)(SURSUM_LENITAS
        * (restat < 2.0f ? 2.0f : 1.0f) * dt)));
    si (_solum(campus, a->x, a->z, &h, &aqua) && a->y < h)
    {
        a->y = h;
    }
    a->clivus   = (f32)atan2((f64)((a->y - prior) / dt),
        (f64)(a->celeritas > 4.0f ? a->celeritas : 4.0f))
        / IN_RADIANTES;
    a->prora    += (a->clivus * 0.6f - a->prora) * (1.0f
        - (f32)exp(-(f64)(5.0f * dt)));
    a->volutatio += (a->latus * 25.0f - a->volutatio) * (1.0f
        - (f32)exp(-(f64)(5.0f * dt)));
    a->alarum_vis += (1.0f - a->alarum_vis) * (1.0f
        - (f32)exp(-(f64)(5.0f * dt)));
    a->quatit  = VERUM;
    a->ictus   += a->mores.ictus * dt;
    a->ictus   -= (f32)floor((f64)a->ictus);
    a->pulsat  = a->ictus < phasis;
    si (restat < ADVENTUS && _abs(a->y - v->meta_y) < 0.12f)
    {
        a->y  = v->meta_y;
        (vacuum)_solum(campus, a->x, a->z, &h, &a->in_aqua);
        _quiescere(v, a);
        a->descendit      = VERUM;
        a->descensus_vis  = 1.0f;
        /* in solo ad faciem personae vertitur */
        v->modus   = ALIGER_VOCATIO_VOLVITUR;
        v->tempus  = 0.0f;
    }
}

b32
aliger_vocationem_gradi (
            AligerVocatio* v,
                   Aliger* a,
    constans AligerCampus* campus,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  secundae)
{
    v->advenit    = FALSUM;
    a->pulsat     = FALSUM;
    a->descendit  = FALSUM;
    a->emissa     = FALSUM;
    si (v->modus == ALIGER_VOCATIO_QUIETA || !(secundae > 0.0f))
    {
        redde v->modus != ALIGER_VOCATIO_QUIETA;
    }
    si ((x - v->ancora_x) * (x - v->ancora_x)
        + (z - v->ancora_z) * (z - v->ancora_z) > META_MORA * META_MORA)
    {
        /* nullus locus novus: ad priorem pergit */
        (vacuum)_metam_eligere(v, campus, x, y, z, _facies_ad(
            x - v->ancora_x, z - v->ancora_z));
    }
    si (v->modus == ALIGER_VOCATIO_VOLVITUR)
    {
        _volvere(v, a, campus, secundae);
    }
    alioquin
    {
        _labi(v, a, campus, secundae);
    }
    a->prior.valet = FALSUM;
    redde v->modus != ALIGER_VOCATIO_QUIETA;
}
