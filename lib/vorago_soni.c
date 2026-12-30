/* vorago_soni.c - vide vorago_soni.h */

#include "vorago_soni.h"
#include "corpora.h"
#include "sonitus.h"
#include <math.h>
#include <string.h>

/* ora: ictus solo intra hanc distantiam a margine */
#define ORAE_LATITUDO     0.35f
#define ICTUS_MINIMUS     0.6f      /* m/s: lentius non auditur */
#define ICTUS_PLENUS      6.0f
#define CAVERNAE_MINIMUS  1.5f
#define CAVERNAE_LUCRUM   0.6f
#define RES_MAGNA         0.15f     /* metra cubica */
#define LABENS_Y          -0.15f    /* medium rei infra solum */
#define CRESCENDI_FACTOR  1.12f     /* radius per notam */
#define POSITIONIS_PARS   0.6f      /* distantiae oculi: latus */
#define POSITIO_MAXIMA    0.7f
#define VARIAE_VULGARES   III
#define NOTAE_VICTORIAE   IV
#define NOTAE_SPATIUM     0.13f     /* secundae inter notas */

hic_manens constans structura {
    constans character* titulus;
                   i32  mora;       /* gradus inter duos */
                   f32  lucrum;
      SonitusParametra  p;
} SONI[VORAGO_SONI] = {
    /* forma impetus mora ictus remissio frequentia clivus acceleratio
     * vibratus celeritas saltus tempus officium clivus gravia acuta
     * gradus retentio amplitudo varietas */
    { "ora", V, 0.6f, { 2.0f, 0.001f, 0.012f, 0.5f, 0.06f, 420.0f,
        -6.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2600.0f,
        0.0f, 0.0f, 0.0f, 0.50f, 0.25f } },
    { "ora_magna", VI, 0.8f, { 2.0f, 0.001f, 0.025f, 0.5f, 0.13f,
        165.0f, -5.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
        1400.0f, 0.0f, 0.0f, 0.0f, 0.60f, 0.2f } },
    { "ictus", IV, 0.4f, { 2.0f, 0.001f, 0.012f, 0.3f, 0.07f, 240.0f,
        -6.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 1100.0f,
        0.0f, 0.0f, 0.0f, 0.50f, 0.3f } },
    { "cadit", X, 0.3f, { 3.0f, 0.02f, 0.10f, 0.0f, 0.18f, 620.0f,
        -4.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.35f, 0.15f } },
    { "vorat_parva", III, 0.6f, { 3.0f, 0.003f, 0.03f, 0.3f, 0.08f,
        330.0f, 7.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 0.50f, 0.2f } },
    { "vorat_media", IV, 0.7f, { 3.0f, 0.003f, 0.05f, 0.3f, 0.12f,
        220.0f, 4.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 0.55f, 0.15f } },
    { "vorat_magna", VI, 0.8f, { 2.0f, 0.004f, 0.07f, 0.3f, 0.20f,
        140.0f, 2.8f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
        1500.0f, 0.0f, 0.0f, 0.0f, 0.60f, 0.12f } },
    { "vorat_ingens", XII, 0.9f, { 2.0f, 0.004f, 0.12f, 0.3f, 0.38f,
        92.0f, 1.4f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
        1500.0f, 0.0f, 0.0f, 0.0f, 0.65f, 0.1f } },
    { "crescit", XII, 0.4f, { 2.0f, 0.005f, 0.07f, 0.0f, 0.24f,
        392.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.5f, 0.07f, 0.5f, 0.0f,
        4000.0f, 0.0f, 0.0f, 0.0f, 0.40f, 0.0f } },
    { "iactus", ZEPHYRUM, 0.6f, { 3.0f, 0.005f, 0.08f, 0.0f, 0.17f,
        240.0f, 5.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 0.50f, 0.1f } },
    { "victoria", ZEPHYRUM, 0.8f, { 2.0f, 0.005f, 0.10f, 0.0f, 0.45f,
        392.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
        4500.0f, 0.0f, 0.0f, 0.0f, 0.40f, 0.0f } }
};

/* semitonia: scala quinque notarum, ne ulla cum alia discordet */
hic_manens constans f32 SCALA[VORAGO_SONI_VARIAE] = {
    0.0f, 2.0f, 4.0f, 7.0f, 9.0f, 12.0f, 14.0f, 16.0f
};

hic_manens constans f32 VICTORIAE_NOTAE[NOTAE_VICTORIAE] = {
    0.0f, 4.0f, 7.0f, 12.0f
};

/* volumen infra quod res parva, media, magna est */
hic_manens constans f32 MENSURAE[] = { 0.02f, RES_MAGNA, 1.0f };

vacuum
vorago_aurem_parare (
             VoragoAuris* auris,
    constans VoragoLudus* l)
{
    memset(auris, ZEPHYRUM, magnitudo(*auris));
    auris->ordinis  = l->ordinis;
    auris->radius   = l->fauces.radius;
    auris->vicit    = l->vicit;
}

interior f32
_positio (
    f32 x,
    f32 latus)
{
    f32 p = latus > 0.0f ? x / latus : 0.0f;

    redde p < -POSITIO_MAXIMA ? -POSITIO_MAXIMA
        : p > POSITIO_MAXIMA ? POSITIO_MAXIMA : p;
}

/* iussum addit nisi idem genus modo sonuit */
interior vacuum
_iubere (
          VoragoAuris* auris,
    VoragoSonusIussum* iussa,
                  i32* numerus,
     VoragoSonusGenus  genus,
                  f32  lucrum,
                  f32  positio)
{
    VoragoSonusIussum* i;

    si (   auris->morae[genus] > ZEPHYRUM || *numerus
        >= VORAGO_SONI_GRADUS)
    {
        redde;
    }
    auris->morae[genus]  = SONI[genus].mora;
    i                    = &iussa[(*numerus)++];
    i->genus             = genus;
    i->varia             = genus == VORAGO_SONUS_CRESCIT ? auris->notae
        % VORAGO_SONI_VARIAE : auris->electa
        % vorago_soni_variae(genus);
    i->lucrum   = (lucrum < 1.0f ? lucrum : 1.0f) * SONI[genus].lucrum;
    i->positio  = positio;
    auris->electa++;
}

interior vacuum
_moras_minuere (
    VoragoAuris* auris)
{
    i32 k;

    per (k = ZEPHYRUM; k < VORAGO_SONI; k++)
    {
        auris->morae[k] -= auris->morae[k] > ZEPHYRUM ? I : ZEPHYRUM;
    }
}

/* res cuius corpus est, aut numerus rerum */
interior i32
_rem_quaerere (
    constans VoragoLudus* l,
        CorporaManubrium  corpus)
{
    i32 k;

    per (k = ZEPHYRUM; k < l->campus->numerus; k++)
    {
        si (memcmp(&l->corpora[k], &corpus, magnitudo(corpus))
            == ZEPHYRUM)
        {
            frange;
        }
    }
    redde k;
}

interior vacuum
_ictus_audire (
             VoragoAuris* auris,
    constans VoragoLudus* l,
       VoragoSonusIussum* iussa,
                     i32* numerus)
{
                  i32  ictuum  = ZEPHYRUM;
constans CorporaIctus* ictus   = corpora_ictus(l->mundus, &ictuum);
                  f32  latus   = l->oculus_distantia * POSITIONIS_PARS;
                  i32  k;

    per (k = ZEPHYRUM; k < ictuum; k++)
    {
                     f32 dx      = ictus[k].locus.x - l->fauces.x;
                     f32 d_z     = ictus[k].locus.z - l->fauces.z;
                     f32 lucrum  = ictus[k].velocitas / ICTUS_PLENUS;
                     f32 distantia;
                     i32 res;
        VoragoSonusGenus genus;

        si (ictus[k].velocitas < ICTUS_MINIMUS)
        {
            perge;
        }
        distantia  = (f32)sqrt((f64)(dx * dx + d_z * d_z));
        genus      = VORAGO_SONUS_ICTUS;
        res        = _rem_quaerere(l, ictus[k].b);
        si (   ictus[k].a.generatio == ZEPHYRUM && distantia
            < l->fauces.radius + ORAE_LATITUDO)
        {
            genus = res < l->campus->numerus && l->cibi[res].volumen
                > RES_MAGNA ? VORAGO_SONUS_ORA_MAGNA : VORAGO_SONUS_ORA;
            lucrum = 0.35f + 0.65f * lucrum;
        }
        _iubere(auris, iussa, numerus, genus, lucrum,
            _positio(ictus[k].locus.x - l->oculus_x, latus));
    }
}

/* quae hoc gradu infra solum labi coeperunt */
interior vacuum
_lapsus_audire (
             VoragoAuris* auris,
    constans VoragoLudus* l,
       VoragoSonusIussum* iussa,
                     i32* numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < l->campus->numerus; k++)
    {
        b32 cadit = !l->cibi[k].devoratus
            && vorago_ludus_rei_locus(l, k).y < LABENS_Y;

        si (cadit && !auris->cadunt[k])
        {
            _iubere(auris, iussa, numerus, VORAGO_SONUS_CADIT, 1.0f,
                0.0f);
        }
        auris->cadunt[k] = cadit;
    }
}

interior vacuum
_devorata_audire (
             VoragoAuris* auris,
    constans VoragoLudus* l,
       VoragoSonusIussum* iussa,
                     i32* numerus)
{
    i32 k;

    si (l->ordinis < auris->ordinis)
    {
        _iubere(auris, iussa, numerus, VORAGO_SONUS_IACTUS, 1.0f, 0.0f);
    }
    per (k = auris->ordinis; k < l->ordinis; k++)
    {
        f32 volumen = l->cibi[l->ordo[k]].volumen;
        i32 mensura = ZEPHYRUM;

        dum (mensura < III && volumen > MENSURAE[mensura])
        {
            mensura++;
        }
        _iubere(auris, iussa, numerus, (VoragoSonusGenus)((i32)
            VORAGO_SONUS_VORAT_PARVA + mensura), 1.0f, 0.0f);
    }
    auris->ordinis = l->ordinis;
}

i32
vorago_soni_ludi (
             VoragoAuris* auris,
    constans VoragoLudus* l,
       VoragoSonusIussum  iussa[VORAGO_SONI_GRADUS])
{
    i32 numerus = ZEPHYRUM;

    _moras_minuere(auris);
    si (l->vicit && !auris->vicit)
    {
        _iubere(auris, iussa, &numerus, VORAGO_SONUS_VICTORIA, 1.0f,
            0.0f);
    }
    auris->vicit = l->vicit;
    _devorata_audire(auris, l, iussa, &numerus);
    si (l->fauces.radius > auris->radius * CRESCENDI_FACTOR)
    {
        _iubere(auris, iussa, &numerus, VORAGO_SONUS_CRESCIT, 1.0f,
            0.0f);
        auris->radius = l->fauces.radius;
        auris->notae++;
    }
    _lapsus_audire(auris, l, iussa, &numerus);
    _ictus_audire(auris, l, iussa, &numerus);
    redde numerus;
}

i32
vorago_soni_cavernae (
               VoragoAuris* auris,
    constans VoragoCaverna* c,
         VoragoSonusIussum  iussa[VORAGO_SONI_GRADUS])
{
                      i32  numerus  = ZEPHYRUM;
                      i32  ictuum   = ZEPHYRUM;
    constans CorporaIctus* ictus    = corpora_ictus(c->mundus, &ictuum);
                      i32  k;

    _moras_minuere(auris);
    per (k = ZEPHYRUM; k < ictuum; k++)
    {
        si (ictus[k].velocitas >= CAVERNAE_MINIMUS)
        {
            _iubere(auris, iussa, &numerus, ictus[k].velocitas
                > ICTUS_PLENUS ? VORAGO_SONUS_ORA_MAGNA
                : VORAGO_SONUS_ICTUS, CAVERNAE_LUCRUM
                * ictus[k].velocitas / ICTUS_PLENUS,
                _positio(ictus[k].locus.x, c->radius));
        }
    }
    redde numerus;
}

f32
vorago_soni_lucrum (
    i32 volumen)
{
    hic_manens constans f32 LUCRA[VORAGO_SONI_VOLUMINA] = {
        0.0f, 0.2f, 0.45f, 0.9f
    };

    redde LUCRA[volumen < VORAGO_SONI_VOLUMINA ? volumen
        : VORAGO_SONI_VOLUMINA - I];
}

i32
vorago_soni_variae (
    VoragoSonusGenus genus)
{
    redde genus == VORAGO_SONUS_CRESCIT ? VORAGO_SONI_VARIAE
        : genus == VORAGO_SONUS_VICTORIA ? I : VARIAE_VULGARES;
}

constans character*
vorago_soni_titulus (
    VoragoSonusGenus genus)
{
    redde SONI[genus].titulus;
}

/* notae quattuor deinceps, quaeque super caudam prioris */
interior constans f32*
_victoriam_reddere (
    Piscina* piscina,
        i32* longitudo)
{
    SonitusParametra p        = SONI[VORAGO_SONUS_VICTORIA].p;
                 i32 passus   = (i32)(NOTAE_SPATIUM
                     * (f32)SONUS_FREQUENTIA);
                 i32  unius  = sonitus_longitudo(&p, I);
                 i32  tota   = unius + passus * (NOTAE_VICTORIAE - I);
                 f32* exempla;
                 f32* nota;
                 i32  k;
                 i32  j;

    exempla  = (f32*)piscina_allocare(piscina, tota * magnitudo(f32));
    nota     = (f32*)piscina_allocare(piscina, unius * magnitudo(f32));
    si (!exempla || !nota)
    {
        redde NIHIL;
    }
    memset(exempla, ZEPHYRUM, tota * magnitudo(f32));
    per (k = ZEPHYRUM; k < NOTAE_VICTORIAE; k++)
    {
        p.frequentia = SONI[VORAGO_SONUS_VICTORIA].p.frequentia
            * sonus_ratio_semitoniorum(VICTORIAE_NOTAE[k]);
        (vacuum)sonitus_reddere(&p, I, nota, unius);
        per (j = ZEPHYRUM; j < unius; j++)
        {
            exempla[k * passus + j] += nota[j];
        }
    }
    *longitudo = tota;
    redde exempla;
}

constans f32*
vorago_soni_exempla (
    VoragoSonusGenus  genus,
                 i32  varia,
             Piscina* piscina,
                 i32* longitudo)
{
    SonitusParametra  p = SONI[genus].p;
                 f32* exempla;
                 i64  semen = (i64)((i32)genus * XVI + varia + I);

    si (genus == VORAGO_SONUS_VICTORIA)
    {
        redde _victoriam_reddere(piscina, longitudo);
    }
    si (genus == VORAGO_SONUS_CRESCIT)
    {
        p.frequentia *= sonus_ratio_semitoniorum(SCALA[varia
            % VORAGO_SONI_VARIAE]);
    }
    *longitudo  = sonitus_longitudo(&p, semen);
    exempla     = (f32*)piscina_allocare(piscina, ((memoriae_index)
        *longitudo + I) * magnitudo(f32));
    si (exempla)
    {
        (vacuum)sonitus_reddere(&p, semen, exempla, *longitudo);
    }
    redde exempla;
}
