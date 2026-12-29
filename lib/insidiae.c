/* insidiae.c - vide insidiae.h */

#include "insidiae.h"
#include <math.h>
#include <string.h>

#define DT_LUDENS         (1.0f / 60.0f)
#define PRAEVISIO_GRADUS  MM
#define PONDUS            14.0f      /* acceleratio casus */
#define IMPULSUS          3.6f       /* radiani per secundam */
#define IMPULSUS_NEXUS    0.17f      /* catena quoque nexu celerior */
#define NEXUS_CELERES     XX
#define SOLUM             1.5708f
#define INNIXUM           1.2f       /* in vicino iacet */
#define SAXI_CORPUS       0.35f      /* a medio ad frontem, cum mora */
#define SAXI_LATUS        0.85f      /* medium vicini intra hoc */
#define DOLII_CORPUS      0.5f
#define FUNIS_TACTUS      0.35f
#define DOLII_GRADUS      IX
#define FLAMMAE_CELERITAS 24.0f

vacuum
insidiae_purgare (
    Insidiae* i)
{
    memset(i, ZEPHYRUM, magnitudo(*i));
}

i32
insidiam_ponere (
        Insidiae* i,
    InsidiaGenus  genus,
             f32  x,
             f32  z,
             f32  axis_x,
             f32  axis_z)
{
    f32 l = (f32)sqrt((f64)(axis_x * axis_x + axis_z * axis_z));
    i32 k;

    per (k = ZEPHYRUM; k < INSIDIAE_MAXIMAE; k++)
    {
        Insidia* s = &i->singulae[k];

        si (s->status != INSIDIA_ABEST)
        {
            perge;
        }
        memset(s, ZEPHYRUM, magnitudo(*s));
        s->genus   = genus;
        s->status  = INSIDIA_STAT;
        s->x       = x;
        s->z       = z;
        s->ad_x    = x;
        s->ad_z    = z;
        s->axis_x  = l > 0.0001f ? axis_x / l : 1.0f;
        s->axis_z  = l > 0.0001f ? axis_z / l : 0.0f;
        s->meta    = INSIDIA_NULLA;
        redde k;
    }
    redde INSIDIA_NULLA;
}

i32
insidiam_lineam_ponere (
    Insidiae* i,
         i32  meta,
         f32  x,
         f32  z)
{
             i32  k;
         Insidia* s;
constans Insidia* m;
             b32  alter;

    si (   meta                     >= INSIDIAE_MAXIMAE
        || i->singulae[meta].status != INSIDIA_STAT)
    {
        redde INSIDIA_NULLA;
    }
    k = insidiam_ponere(i, INSIDIA_LINEA, x, z, 0.0f, 0.0f);
    si (k == INSIDIA_NULLA)
    {
        redde k;
    }
    s = &i->singulae[k];
    m = &i->singulae[meta];
    alter    = (m->ad_x - x) * (m->ad_x - x) + (m->ad_z - z) * (m->ad_z
        - z) < (m->x - x) * (m->x - x) + (m->z - z) * (m->z - z);
    s->meta = meta;
    s->ad_x = alter ? m->ad_x : m->x;
    s->ad_z = alter ? m->ad_z : m->z;
    redde k;
}

i32
insidiae_quot (
    constans Insidiae* i,
         InsidiaGenus  genus)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < INSIDIAE_MAXIMAE; k++)
    {
        numerus += i->singulae[k].status != INSIDIA_ABEST
            && i->singulae[k].genus == genus ? I : ZEPHYRUM;
    }
    redde numerus;
}

b32
insidiae_agunt (
    constans Insidiae* i)
{
    i32 k;

    per (k = ZEPHYRUM; k < INSIDIAE_MAXIMAE; k++)
    {
        si (i->singulae[k].status == INSIDIA_AGIT)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* sinus inter 0 et angulum rectum, arithmetica sola: machina quaevis
 * eundem cursum dat */
interior f32
_sinus (
    f32 a)
{
    f32 q = a * a;

    redde a * (1.0f - q / 6.0f * (1.0f - q / 20.0f * (1.0f
        - q / 42.0f)));
}

interior f32
_limitatum (
    f32 a)
{
    redde a < 0.0f ? 0.0f : a > 1.0f ? 1.0f : a;
}

f32
insidiae_ad_funem (
    constans Insidia* funis,
                 f32  x,
                 f32  z,
                 f32* pars)
{
    f32 via_x  = funis->ad_x - funis->x;
    f32 via_z  = funis->ad_z - funis->z;
    f32 q      = via_x * via_x + via_z * via_z;
    f32 t  = q > 0.0001f ? _limitatum(((x - funis->x) * via_x
        + (z - funis->z) * via_z) / q) : 0.0f;

    x -= funis->x + via_x * t;
    z -= funis->z + via_z * t;
    si (pars)
    {
        *pars = t;
    }
    redde (f32)sqrt((f64)(x * x + z * z));
}

/* quantum saxum in (@d_x, @d_z) cadens porrigi debeat ut @s tangat;
 * negativum: numquam tangit */
interior f32
_porrectio (
    constans Insidia* a,
                 f32  d_x,
                 f32  d_z,
    constans Insidia* s)
{
    f32 x      = s->x - a->x;
    f32 z      = s->z - a->z;
    f32 ante   = x * d_x + z * d_z;
    f32 latus  = (f32)fabs((f64)(x * d_z - z * d_x));
    f32 l;

    si (s->genus == INSIDIA_LINEA)
    {
        redde -1.0f;
    }
    si (s->genus == INSIDIA_FUNIS)
    {
        /* funis infimus: saxum prope solum eum tangit */
        per (l = 0.4f; l <= INSIDIAE_SAXUM_ALTUM; l += 0.2f)
        {
            si (insidiae_ad_funem(s, a->x + d_x * l, a->z + d_z * l,
                NIHIL) < FUNIS_TACTUS)
            {
                redde INSIDIAE_SAXUM_ALTUM * 0.95f;
            }
        }
        redde -1.0f;
    }
    l = s->genus == INSIDIA_DOLIUM ? DOLII_CORPUS : SAXI_CORPUS;
    si (   ante <= 0.1f || ante > INSIDIAE_SAXUM_ALTUM + l
        || latus > SAXI_LATUS + l - SAXI_CORPUS)
    {
        redde -1.0f;
    }
    redde ante > l ? (ante - l) * 0.999f : 0.0f;
}

interior b32
_vicinam_habet (
    constans Insidiae* i,
                  i32  index,
                  f32  d_x,
                  f32  d_z)
{
    i32 k;

    per (k = ZEPHYRUM; k < INSIDIAE_MAXIMAE; k++)
    {
        si (   k != index && i->singulae[k].status == INSIDIA_STAT
            && _porrectio(&i->singulae[index], d_x, d_z,
                &i->singulae[k]) >= 0.0f)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_nuntiare (
                Insidiae* i,
    InsidiaeEventusGenus  genus,
                     i32  index)
{
    InsidiaeEventus* e;

    si (i->eventuum >= INSIDIARUM_EVENTUS)
    {
        redde;
    }
    e         = &i->eventus[i->eventuum++];
    e->genus  = genus;
    e->index  = index;
    e->ordo   = i->singulae[index].ordo;
}

b32
insidiam_agere (
    Insidiae* i,
         i32  index,
         f32  ab_x,
         f32  ab_z,
         b32  benigne)
{
    Insidia* s;
        f32  signum;

    si (   index                     >= INSIDIAE_MAXIMAE
        || i->singulae[index].status != INSIDIA_STAT)
    {
        redde FALSUM;
    }
    s          = &i->singulae[index];
    s->status  = INSIDIA_AGIT;
    s->gradus  = ZEPHYRUM;
    s->ordo    = ++i->nexus;
    si (s->genus == INSIDIA_SAXUM)
    {
        signum = (s->x - ab_x) * s->axis_x + (s->z - ab_z) * s->axis_z
            >= 0.0f ? 1.0f : -1.0f;
        si (benigne)
        {
            b32 ante = _vicinam_habet(i, index, s->axis_x, s->axis_z);
            b32 post = _vicinam_habet(i, index, -s->axis_x, -s->axis_z);

            signum = ante == post ? signum : ante ? 1.0f : -1.0f;
        }
        s->casus_x = s->axis_x * signum;
        s->casus_z = s->axis_z * signum;
        s->velocitas  = IMPULSUS + IMPULSUS_NEXUS
            * (f32)(s->ordo < NEXUS_CELERES ? s->ordo : NEXUS_CELERES);
    }
    alioquin si (s->genus == INSIDIA_FUNIS)
    {
        (vacuum)insidiae_ad_funem(s, ab_x, ab_z, &s->rupta);
        s->cursus = 0.0f;
    }
    _nuntiare(i, INSIDIAE_EVENTUS_AGIT, index);
    redde VERUM;
}

interior vacuum
_saxum_gradi (
    Insidiae* i,
         i32  index,
         f32  dt)
{
    Insidia* s = &i->singulae[index];
        f32  iter;
        f32  finis;
        i32  k;

    s->velocitas  += PONDUS * _sinus(s->angulus) * dt;
    s->angulus    += s->velocitas * dt;
    s->angulus    = s->angulus > SOLUM ? SOLUM : s->angulus;
    iter          = INSIDIAE_SAXUM_ALTUM * _sinus(s->angulus);
    per (k = ZEPHYRUM; k < INSIDIAE_MAXIMAE; k++)
    {
        Insidia* v = &i->singulae[k];
            f32  petitum;

        si (k == index || v->status != INSIDIA_STAT)
        {
            perge;
        }
        petitum = _porrectio(s, s->casus_x, s->casus_z, v);
        si (petitum >= 0.0f && iter >= petitum)
        {
            s->innititur = s->innititur || v->genus == INSIDIA_SAXUM;
            (vacuum)insidiam_agere(i, k, s->x, s->z, FALSUM);
        }
    }
    finis = s->innititur ? INNIXUM : SOLUM;
    si (s->angulus >= finis)
    {
        s->angulus  = finis;
        s->status   = INSIDIA_IACET;
        _nuntiare(i, INSIDIAE_EVENTUS_CECIDIT, index);
    }
}

interior b32
_intra (
    constans Insidia* v,
                 f32  x,
                 f32  z,
                 f32  radius)
{
    f32 d_x = v->x - x;
    f32 d_z = v->z - z;

    si (v->genus == INSIDIA_LINEA)
    {
        redde FALSUM;
    }
    redde v->genus == INSIDIA_FUNIS
        ? insidiae_ad_funem(v, x, z, NIHIL) <= radius
        : d_x * d_x + d_z * d_z <= radius * radius;
}

/* omnia stantia intra @radium puncti agere */
interior vacuum
_circum_agere (
    Insidiae* i,
         f32  x,
         f32  z,
         f32  radius)
{
    i32 k;

    per (k = ZEPHYRUM; k < INSIDIAE_MAXIMAE; k++)
    {
        constans Insidia* v    = &i->singulae[k];

        si (v->status != INSIDIA_STAT)
        {
            perge;
        }
        si (_intra(v, x, z, radius))
        {
            (vacuum)insidiam_agere(i, k, x, z, FALSUM);
        }
    }
}

interior vacuum
_funem_gradi (
    Insidiae* i,
         i32  index,
         f32  dt)
{
    Insidia* s       = &i->singulae[index];
        f32  x       = s->ad_x - s->x;
        f32  z       = s->ad_z - s->z;
        f32  l       = (f32)sqrt((f64)(x * x + z * z));
        f32  prior   = s->cursus;
        f32  primus  = s->rupta * l;
        f32  alter   = l - primus;

    s->cursus += FLAMMAE_CELERITAS * dt;
    /* primo gradu prior 0 est: palus in ipso tactu quoque agit */
    si (s->cursus >= primus && (prior < primus || s->gradus == I))
    {
        _circum_agere(i, s->x, s->z, INSIDIAE_PALI_RADIUS);
    }
    si (s->cursus >= alter && (prior < alter || s->gradus == I))
    {
        _circum_agere(i, s->ad_x, s->ad_z, INSIDIAE_PALI_RADIUS);
    }
    si (s->cursus >= primus && s->cursus >= alter)
    {
        s->status = INSIDIA_IACET;
    }
}

interior vacuum
_lineam_gradi (
    Insidiae* i,
         i32  index,
         f32  dt)
{
    Insidia* s = &i->singulae[index];
        f32  x = s->ad_x - s->x;
        f32  z = s->ad_z - s->z;

    s->cursus += FLAMMAE_CELERITAS * dt;
    si (s->cursus * s->cursus >= x * x + z * z)
    {
        s->status = INSIDIA_IACET;
        (vacuum)insidiam_agere(i, s->meta, s->x, s->z, VERUM);
    }
}

vacuum
insidiae_gradi (
    Insidiae* i,
         f32  dt)
{
    b32 agebant[INSIDIAE_MAXIMAE];
    i32 k;

    i->eventuum = ZEPHYRUM;
    per (k = ZEPHYRUM; k < INSIDIAE_MAXIMAE; k++)
    {
        i->singulae[k].angulus_prior  = i->singulae[k].angulus;
        agebant[k]                    = i->singulae[k].status
            == INSIDIA_AGIT;
    }
    /* hoc gradu tactae gradu sequenti incipiunt: index nihil refert */
    per (k = ZEPHYRUM; k < INSIDIAE_MAXIMAE; k++)
    {
        Insidia* s = &i->singulae[k];

        si (!agebant[k])
        {
            perge;
        }
        s->gradus++;
        commutatio (s->genus)
        {
            casus INSIDIA_SAXUM:
                _saxum_gradi(i, k, dt);
                frange;
            casus INSIDIA_DOLIUM:
                si (s->gradus >= DOLII_GRADUS)
                {
                    s->status = INSIDIA_IACET;
                    _nuntiare(i, INSIDIAE_EVENTUS_DISPLODIT, k);
                    _circum_agere(i, s->x, s->z, INSIDIAE_DOLII_RADIUS);
                }
                frange;
            casus INSIDIA_FUNIS:
                _funem_gradi(i, k, dt);
                frange;
            casus INSIDIA_LINEA:
                _lineam_gradi(i, k, dt);
                frange;
            casus INSIDIARUM_GENERA:
            ordinarius:
                frange;
        }
    }
}

i32
insidiae_praevidere (
    constans Insidiae* i,
                  i32  index,
                  b32* tactae)
{
    Insidiae ludens = *i;
         i32 gradus;
         i32 k;

    si (tactae)
    {
        memset(tactae, ZEPHYRUM, INSIDIAE_MAXIMAE * magnitudo(*tactae));
    }
    ludens.nexus     = ZEPHYRUM;
    ludens.eventuum  = ZEPHYRUM;
    si (   index >= INSIDIAE_MAXIMAE
        || !insidiam_agere(&ludens, index, i->singulae[index].x,
            i->singulae[index].z, VERUM))
    {
        redde ZEPHYRUM;
    }
    per (gradus = ZEPHYRUM; gradus < PRAEVISIO_GRADUS
        && insidiae_agunt(&ludens); gradus++)
    {
        insidiae_gradi(&ludens, DT_LUDENS);
    }
    per (k = ZEPHYRUM; tactae && k < INSIDIAE_MAXIMAE; k++)
    {
        tactae[k] = i->singulae[k].status == INSIDIA_STAT
            && ludens.singulae[k].status != INSIDIA_STAT;
    }
    redde ludens.nexus;
}

i32
insidiae_attingere (
    constans Insidiae* i,
                  i32  index,
                  b32* vicinae)
{
    constans Insidia* s;
                 i32  numerus = ZEPHYRUM;
                 i32  k;

    memset(vicinae, ZEPHYRUM, INSIDIAE_MAXIMAE * magnitudo(*vicinae));
    si (index >= INSIDIAE_MAXIMAE)
    {
        redde ZEPHYRUM;
    }
    s = &i->singulae[index];
    per (k = ZEPHYRUM; k < INSIDIAE_MAXIMAE; k++)
    {
        constans Insidia* v = &i->singulae[k];
                     b32  ita;

        si (k == index || v->status != INSIDIA_STAT)
        {
            perge;
        }
        ita = s->genus == INSIDIA_SAXUM
            ? _porrectio(s, s->axis_x, s->axis_z, v) >= 0.0f
                || _porrectio(s, -s->axis_x, -s->axis_z, v) >= 0.0f
            : s->genus == INSIDIA_DOLIUM
            ? _intra(v, s->x, s->z, INSIDIAE_DOLII_RADIUS)
            : s->genus == INSIDIA_FUNIS
            ? _intra(v, s->x, s->z, INSIDIAE_PALI_RADIUS)
                || _intra(v, s->ad_x, s->ad_z, INSIDIAE_PALI_RADIUS)
            : k == s->meta;
        vicinae[k]  = ita;
        numerus      += ita ? I : ZEPHYRUM;
    }
    redde numerus;
}

vacuum
insidiae_colligere (
    Insidiae* i)
{
    i32 k;

    per (k = ZEPHYRUM; k < INSIDIAE_MAXIMAE; k++)
    {
        si (i->singulae[k].status == INSIDIA_IACET)
        {
            i->singulae[k].status = INSIDIA_ABEST;
        }
    }
    per (k = ZEPHYRUM; k < INSIDIAE_MAXIMAE; k++)
    {
        Insidia* s = &i->singulae[k];

        si (   s->status == INSIDIA_STAT && s->genus == INSIDIA_LINEA
            && (s->meta >= INSIDIAE_MAXIMAE
            || i->singulae[s->meta].status != INSIDIA_STAT))
        {
            s->status = INSIDIA_ABEST;
        }
    }
    i->nexus = ZEPHYRUM;
}
