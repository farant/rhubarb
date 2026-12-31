/* campana_horae.c - vide campana_horae.h */

#include "campana_horae.h"
#include <string.h>

#define PARS_HORAE      0.60f    /* ictus horae intra hanc partem */
#define PASSUS_MINIMUS  0.75f
#define SALTUS          0.25f    /* horae: plus uno gradu saltus est */
#define PRECUM_ICTUS    XVIII
#define PRECUM_PASSUS   1.6f
#define PAUSA           3.0f     /* inter horam et preces, in passibus */
#define PAUSA_ARTA      1.5f     /* si hora proxima mox pulsat */
#define PRECUM_SILENTIA 6.0f     /* inter partes, in passibus */
#define PRECUM_FINIS    0.95f    /* partis spatii ante horam proximam */

CampanaHoraeMores
campana_horae_mores_ordinarii (vacuum)
{
    CampanaHoraeMores m;

    m.pulsat       = VERUM;
    m.prima        = VI;
    m.ultima       = XXI;
    m.passus       = 2.4f;
    m.intervallum  = III;
    m.angelus      = VERUM;
    redde m;
}

vacuum
campana_horae_parare (
    CampanaHorae* h)
{
    memset(h, ZEPHYRUM, magnitudo(*h));
    h->hora_prior = -1.0f;
}

i32
campana_horae_numerus (
    s32 hora)
{
    redde (i32)((hora + XI) % XII) + I;
}

f32
campana_horae_passus (
    constans CampanaHoraeMores* mores,
                           i32  numerus,
                           f32  secundae_horae)
{
    f32 passus = mores->passus;
    f32 capit;

    si (numerus < II)
    {
        redde passus;
    }
    capit   = secundae_horae * PARS_HORAE / (f32)(numerus - I);
    passus  = passus > capit ? capit : passus;
    redde passus < PASSUS_MINIMUS ? 0.0f : passus;
}

interior b32
_hora_pulsatur (
    constans CampanaHoraeMores* mores,
                           s32  hora)
{
    si (mores->intervallum > I && hora % mores->intervallum)
    {
        redde FALSUM;
    }
    si (mores->prima <= mores->ultima)
    {
        redde hora >= mores->prima && hora <= mores->ultima;
    }
    redde hora >= mores->prima || hora <= mores->ultima;
}

/* silentium post ictum tertium, sextum, nonum Angeli */
interior b32
_silentium_precum (
    i32 ordo)
{
    redde ordo == III || ordo == VI || ordo == IX;
}

interior b32
_hora_precum (
    constans CampanaHoraeMores* mores,
                           s32  hora)
{
    redde mores->angelus
        && (hora == VI || hora == XII || hora == XVIII);
}

/* horae post @hora usque ad proximam in qua aliquid pulsatur */
interior s32
_horae_vacuae (
    constans CampanaHoraeMores* mores,
                           s32  hora)
{
    s32 k;

    per (k = I; k < XXIV; k++)
    {
        s32 h = (hora + k) % XXIV;

        si (_hora_pulsatur(mores, h) || _hora_precum(mores, h))
        {
            frange;
        }
    }
    redde k;
}

/* passus precum post @initium; preces horam tacentem intrare possunt */
interior f32
_passus_precum (
    f32 spatium,
    f32 initium)
{
    f32 capit = (spatium * PRECUM_FINIS - initium)
        / ((f32)(PRECUM_ICTUS - I) + PRECUM_SILENTIA);

    redde capit > PRECUM_PASSUS ? PRECUM_PASSUS : capit;
}

interior vacuum
_seriem_incipere (
                  CampanaHorae* h,
    constans CampanaHoraeMores* mores,
                           s32  hora,
                           f32  secundae_horae)
{
    i32 numerus  = _hora_pulsatur(mores, hora)
        ? campana_horae_numerus(hora) : ZEPHYRUM;
    f32 passus   = campana_horae_passus(mores, numerus, secundae_horae);

    si (!numerus && !_hora_precum(mores, hora))
    {
        redde;    /* hora tacens: preces adhuc sonare possunt */
    }
    memset(&h->preces, ZEPHYRUM, magnitudo(h->preces));
    si (!(passus > 0.0f))
    {
        numerus  = I;
        passus   = mores->passus;
    }
    h->horae.numerus  = numerus;
    h->horae.ordo     = ZEPHYRUM;
    h->horae.mora     = 0.0f;
    h->horae.passus   = passus;
    si (_hora_precum(mores, hora))
    {
        f32 spatium  = secundae_horae * (f32)_horae_vacuae(mores, hora);
        f32 ultimus  = numerus ? passus * (f32)(numerus - I) : 0.0f;
        f32 initium  = numerus ? ultimus + passus * PAUSA : 0.0f;
        f32 capit    = _passus_precum(spatium, initium);

        si (capit < 1.0f && numerus)
        {
            initium  = ultimus + passus * PAUSA_ARTA;
            capit    = _passus_precum(spatium, initium);
        }
        /* spatium nimis breve: preces omittuntur, non truncantur */
        si (capit >= PASSUS_MINIMUS)
        {
            h->preces.numerus  = PRECUM_ICTUS;
            h->preces.mora     = initium;
            h->preces.passus   = capit;
        }
    }
}

/* VERUM: ictus proximus seriei nunc cadit */
interior b32
_seriem_promovere (
    CampanaSeries* s,
              f32  secundae,
              i32* ordo)
{
    si (s->ordo >= s->numerus)
    {
        redde FALSUM;
    }
    s->mora -= secundae;
    si (s->mora > 0.0f)
    {
        redde FALSUM;
    }
    *ordo = s->ordo;
    s->ordo++;
    /* gradus longus ictus non cumulat: proximus passum integrum fere
     * exspectat */
    s->mora = s->mora < -s->passus * 0.5f ? s->passus * 0.5f
        : s->mora + s->passus;
    redde VERUM;
}

/* nullus ictus alteri par: tractus funis parum variat */
interior f32
_vis_ictus (
    i32 ordo)
{
    hic_manens constans f32 VIRES[V] = { 1.0f, 0.93f, 0.97f, 0.9f,
        0.95f };

    redde VIRES[ordo % V];
}

i32
campana_horae_gradui (
                  CampanaHorae* h,
    constans CampanaHoraeMores* mores,
                           f32  hora,
                           f32  secundae_diei,
                           f32  secundae,
             CampanaHoraeIctus* ictus)
{
    f32 prior  = h->hora_prior;
    f32 motus  = hora - prior;
    i32 n      = ZEPHYRUM;
    i32 ordo;

    h->hora_prior  = hora;
    motus          = motus < -12.0f ? motus + 24.0f : motus;
    si (   !mores->pulsat
        || (prior >= 0.0f && (motus < 0.0f || motus > SALTUS)))
    {
        /* saltus: quod pulsabatur ad aliam horam pertinebat */
        memset(&h->horae, ZEPHYRUM, magnitudo(h->horae));
        memset(&h->preces, ZEPHYRUM, magnitudo(h->preces));
        redde ZEPHYRUM;
    }
    si (   prior     >= 0.0f && secundae_diei > 0.0f
        && (s32)hora != (s32)prior)
    {
        _seriem_incipere(h, mores, (s32)hora, secundae_diei / 24.0f);
        secundae = 0.0f;
    }
    si (_seriem_promovere(&h->horae, secundae, &ordo))
    {
        ictus[n].campana  = CAMPANA_HORARUM;
        ictus[n].ordo     = ordo;
        ictus[n].vis      = _vis_ictus(ordo);
        n++;
    }
    si (_seriem_promovere(&h->preces, secundae, &ordo))
    {
        si (_silentium_precum(ordo + I))
        {
            h->preces.mora += h->preces.passus * (PRECUM_SILENTIA
                / 3.0f);
        }
        ictus[n].campana  = CAMPANA_PRECUM;
        ictus[n].ordo     = ordo;
        ictus[n].vis      = _vis_ictus(ordo + II) * 0.9f;
        n++;
    }
    redde n;
}
