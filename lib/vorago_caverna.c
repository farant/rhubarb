/* vorago_caverna.c - vide vorago_caverna.h */

#include "vorago_caverna.h"
#include "mathematica.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI                3.14159265f
#define SEMEN             XXXI
#define CAPACITAS_MINIMA  CXXVIII
/* acervus: volumen laxum per volumen rerum, altitudo per radium */
#define LAXITAS           2.0f
#define ACERVI_ALTITUDO   0.3f
#define RADIUS_MINIMUS    2.0f
#define PARIETIS_CASUS    0.6f     /* foras per metrum sursum */
#define PARIETIS_CRASSITUDO  1.0f
/* casus */
#define SUPRA_CULMEN      3.0f     /* metra */
#define CELERITAS         10.0f    /* deorsum */
#define ROTATIO           3.0f     /* radiantes per secundam */
#define DISPERSIO         0.55f    /* radii fundi */
#define ANGULUS_AUREUS    2.39996323
#define MORAE             II
#define VICES_LAPIDUM     II
#define SPATIUM           0.05f
/* pondera acervi: palus XII chiliogrammatum sub saxo trium milium
 * premitur donec saxum totum eum transit, nec umquam quiescit. Hic
 * ergo pondus fit PONDUS_MEDIUM (m / PONDUS_MEDIUM)^(1/3) */
#define PONDUS_MEDIUM     100.0f   /* chiliogrammata */
#define PONDERIS_POTENTIA (1.0 / 3.0)

interior i32
_maior (
    i32 a,
    i32 b)
{
    redde a > b ? a : b;
}

interior f32
_maximum (
    f32 a,
    f32 b)
{
    redde a > b ? a : b;
}

interior f32
_extensio (
    constans VoragoCampus* campus,
                      i32  res)
{
    redde campus->formae[campus->res[res].forma].extensio
        * campus->res[res].mensura;
}

StereometriaVector
vorago_cavernae_angulus (
    constans VoragoCaverna* c,
                       i32  k,
                       f32  y)
{
    f64 sinus;
    f64 cosinus;
    f32 r = c->radius + y * PARIETIS_CASUS;

    mathematica_sinus_cosinus((f64)(k % VORAGO_CAVERNAE_LATERA) * 2.0
        * (f64)PI / (f64)VORAGO_CAVERNAE_LATERA, &sinus, &cosinus);
    redde stereometria_vector((f32)cosinus * r, y, (f32)sinus * r);
}

interior b32
_parietem_addere (
       VoragoCaverna* c,
    CorporaManubrium  saxum,
                 i32  k)
{
    StereometriaVector puncta[VIII];
       CorporaConvexum convexum;
          CorporaForma forma;
                   f32 foras = 1.0f + PARIETIS_CRASSITUDO / c->radius;
                   i32 j;

    puncta[ZEPHYRUM]  = vorago_cavernae_angulus(c, k, 0.0f);
    puncta[I]         = vorago_cavernae_angulus(c, k + I, 0.0f);
    puncta[II]        = vorago_cavernae_angulus(c, k, c->altitudo);
    puncta[III]       = vorago_cavernae_angulus(c, k + I, c->altitudo);
    per (j = ZEPHYRUM; j < IV; j++)
    {
        puncta[IV + j]    = puncta[j];
        puncta[IV + j].x  *= foras;
        puncta[IV + j].z  *= foras;
    }
    si (corpora_convexum_struere(puncta, VIII, &convexum)
        != CORPORA_CONVEXUM_BONUM)
    {
        redde FALSUM;
    }
    forma = corpora_forma_convexum(&convexum);
    redde corpora_formam_addere(c->mundus, saxum, &forma, NIHIL, NIHIL);
}

interior b32
_volumen_metiri (
    constans VoragoCampus* campus,
                      i32  res,
                      f32* volumen)
{
    constans VoragoForma* f = &campus->formae[campus->res[res].forma];
         CorporaConvexum  convexum;
            CorporaForma  forma;
            CorporaMoles  moles;
                     i32  j;

    per (j = ZEPHYRUM; j < f->partium; j++)
    {
        si (   vorago_rei_pars(campus, res, j, &convexum, &forma)
               != CORPORA_CONVEXUM_BONUM
            || !corpora_moles_formae(&forma, 1.0f, &moles))
        {
            redde FALSUM;
        }
        *volumen += moles.moles;
    }
    redde VERUM;
}

/* per quantum densitas rei in caverna multiplicatur */
interior b32
_levamen (
    constans VoragoCampus* campus,
                      i32  res,
                      f32* levamen)
{
    constans VoragoForma* f = &campus->formae[campus->res[res].forma];
         CorporaConvexum  convexum;
            CorporaForma  forma;
            CorporaMoles  moles;
                     f32  pondus = 0.0f;
                     i32  j;

    per (j = ZEPHYRUM; j < f->partium; j++)
    {
        si (   vorago_rei_pars(campus, res, j, &convexum, &forma)
               != CORPORA_CONVEXUM_BONUM
            || !corpora_moles_formae(&forma, f->densitas
                * f->partes[j].densitas, &moles))
        {
            redde FALSUM;
        }
        pondus += moles.moles;
    }
    *levamen = (f32)mathematica_potentia((f64)(pondus / PONDUS_MEDIUM),
        PONDERIS_POTENTIA - 1.0);
    redde VERUM;
}

/* res solutae omnes, lapidum pars */
interior vacuum
_ordinem_eligere (
           VoragoCaverna* c,
    constans VoragoLudus* ludus)
{
    i32 lapides  = ZEPHYRUM;
    i32 visi     = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < ludus->ordinis; k++)
    {
        lapides += c->campus->res[ludus->ordo[k]].murus ? I : ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < ludus->ordinis; k++)
    {
        i32 res = ludus->ordo[k];

        si (   c->campus->res[res].murus
            && lapides > VORAGO_CAVERNAE_LAPIDES)
        {
            i32 prior = visi * VORAGO_CAVERNAE_LAPIDES / lapides;

            visi++;
            si (visi * VORAGO_CAVERNAE_LAPIDES / lapides == prior)
            {
                perge;
            }
        }
        c->ordo[c->numerus++] = res;
    }
}

b32
vorago_caverna_creare (
           VoragoCaverna* c,
    constans VoragoLudus* ludus,
                 Piscina* piscina)
{
    CorporaSoliMores solum      = corpora_solum_ordinarium();
    CorporaCapacitas capacitas  = corpora_capacitas_ordinaria();
        CorporaMores leges      = corpora_mores_ordinarii();
        CorporaSitus situs      = corpora_situs_identitas();
    CorporaManubrium saxum;
                 f32 volumen   = 0.0f;
                 f32 extensio  = 0.0f;
                 i32 partes    = VORAGO_CAVERNAE_LATERA;
                 i32 k;

    memset(c, ZEPHYRUM, magnitudo(*c));
    c->campus   = ludus->campus;
    _ordinem_eligere(c, ludus);
    per (k = ZEPHYRUM; k < c->numerus; k++)
    {
        si (!_volumen_metiri(c->campus, c->ordo[k], &volumen))
        {
            redde FALSUM;
        }
        extensio  = _maximum(extensio, _extensio(c->campus,
            c->ordo[k]));
        partes    += c->campus->formae[c->campus->res[c->ordo[k]]
            .forma].partium;
    }
    c->radius = (f32)mathematica_potentia((f64)(volumen * LAXITAS
        / (PI * ACERVI_ALTITUDO)), 1.0 / 3.0);
    c->radius = _maximum(c->radius, _maximum(extensio * 1.3f,
        RADIUS_MINIMUS));
    c->altitudo = c->radius * 2.0f + extensio * 2.0f + SUPRA_CULMEN;

    capacitas.corpora  = _maior(c->numerus + I, CAPACITAS_MINIMA);
    k                  = _maior(partes, CAPACITAS_MINIMA);
    capacitas.formae   = k;
    capacitas.convexa  = k;
    capacitas.tactus   = _maior(k * XXXII, MM);
    leges.gravitas       = stereometria_vector(0.0f,
        -ludus->mores.gravitas, 0.0f);
    sors_seminare(&c->sors, SEMEN, ZEPHYRUM);
    c->mundus = corpora_creare(piscina, &capacitas, &leges);
    si (!c->mundus || !corpora_solum_ponere(c->mundus, &solum))
    {
        redde FALSUM;
    }
    saxum = corpora_addere(c->mundus, CORPORA_FIXUM, &situs);
    per (k = ZEPHYRUM; k < VORAGO_CAVERNAE_LATERA; k++)
    {
        si (!_parietem_addere(c, saxum, k))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* nihilne ibi iam est? culmen quoque renovat */
interior b32
_liber (
         VoragoCaverna* c,
                   i32  res,
    StereometriaVector* locus)
{
    f32 mea = _extensio(c->campus, res);
    i32 k;

    c->culmen = 0.0f;
    per (k = ZEPHYRUM; k < c->missa; k++)
    {
                       i32 j = c->ordo[k];
        StereometriaVector p;

        si (   corpora_quiescit(c->mundus, c->corpora[j])
            || corpora_velocitas(c->mundus, c->corpora[j]).y > -1.0f)
        {
            p          = corpora_situs(c->mundus, c->corpora[j])
                .positio;
            c->culmen  = _maximum(c->culmen, p.y + _extensio(c->campus,
                j) * 0.5f);
        }
    }
    locus->y = c->culmen + SUPRA_CULMEN + mea;
    per (k = ZEPHYRUM; k < c->missa; k++)
    {
                       i32 j       = c->ordo[k];
                       f32 summa   = mea + _extensio(c->campus, j)
                           + SPATIUM;
        StereometriaVector p       = corpora_situs(c->mundus,
            c->corpora[j]).positio;

        p = stereometria_subtrahere(p, *locus);
        si (stereometria_productum(p, p) < summa * summa)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_rem_mittere (
         VoragoCaverna* c,
                   i32  res,
    StereometriaVector  locus)
{
      constans VoragoRes* r = &c->campus->res[res];
    constans VoragoForma* f = &c->campus->formae[r->forma];
         CorporaConvexum  convexum;
            CorporaForma  forma;
          CorporaMateria  materia = corpora_materia_ordinaria();
            CorporaSitus  situs;
      StereometriaVector  gyrus;
                     f32  levamen;
                     i32  j;

    si (!_levamen(c->campus, res, &levamen))
    {
        redde FALSUM;
    }
    situs.positio      = locus;
    situs.versio       = r->versio;
    materia.frictio    = f->frictio;
    materia.volutatio  = c->campus->mores.volutatio;
    c->corpora[res]    = corpora_addere(c->mundus, CORPORA_MOBILE,
        &situs);
    per (j = ZEPHYRUM; j < f->partium; j++)
    {
        materia.densitas = f->densitas * f->partes[j].densitas
            * levamen;
        si (   vorago_rei_pars(c->campus, res, j, &convexum, &forma)
               != CORPORA_CONVEXUM_BONUM
            || !corpora_formam_addere(c->mundus, c->corpora[res],
                &forma, NIHIL, &materia))
        {
            redde FALSUM;
        }
    }
    gyrus.x = (sors_f32(&c->sors) - 0.5f) * 2.0f * ROTATIO;
    gyrus.y = (sors_f32(&c->sors) - 0.5f) * 2.0f * ROTATIO;
    gyrus.z = (sors_f32(&c->sors) - 0.5f) * 2.0f * ROTATIO;
    redde corpora_velocitatem_ponere(c->mundus, c->corpora[res],
        stereometria_vector(0.0f, -CELERITAS, 0.0f), gyrus);
}

vacuum
vorago_caverna_gradi (
    VoragoCaverna* c,
         Opifices* opifices)
{
    StereometriaVector locus;
                   f64 sinus;
                   f64 cosinus;
                   f32 r;

    /* campus cum muris: sine mora, plures simul */
    i32 vices = c->campus->murorum ? VICES_LAPIDUM : I;

    c->morae -= c->morae > ZEPHYRUM ? I : ZEPHYRUM;
    per (; vices > ZEPHYRUM && c->missa < c->numerus
        && c->morae == ZEPHYRUM; vices--)
    {
        mathematica_sinus_cosinus((f64)c->missa * ANGULUS_AUREUS,
            &sinus, &cosinus);
        r = c->radius * DISPERSIO * (f32)sqrt((f64)(c->missa % XVI)
            / 16.0);
        locus.x = (f32)cosinus * r;
        locus.z = (f32)sinus * r;
        si (_liber(c, c->ordo[c->missa], &locus))
        {
            (vacuum)_rem_mittere(c, c->ordo[c->missa], locus);
            c->missa++;
            c->morae = c->campus->murorum ? ZEPHYRUM : MORAE;
        }
    }
    corpora_gradi(c->mundus, opifices);
    c->gradus++;
}

b32
vorago_caverna_quiescit (
    constans VoragoCaverna* c)
{
    CorporaNumeri numeri;

    corpora_numeri(c->mundus, &numeri);
    redde c->missa == c->numerus && numeri.vigilantia == ZEPHYRUM;
}

i32
vorago_caverna_sigillum (
    constans VoragoCaverna* c)
{
    redde corpora_digestum(c->mundus) ^ c->missa ^ (c->gradus << XVI);
}
