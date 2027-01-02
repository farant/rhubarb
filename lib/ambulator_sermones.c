/* ambulator_sermones.c - vide ambulator_sermones.h */

#include "ambulator_sermones.h"
#include "incola.h"
#include <math.h>
#include <string.h>

#define STATURA      3.65f      /* a pedibus ad verticem, ut in Statua */
#define SUPRA_CAPUT  0.35f      /* petasus */
#define INFRA_BULLAM 0.70f      /* oculi sub puncto bullae */
#define OCULI        2.6f       /* linea conspectus supra pedes */
#define GRADUS_LINEAE  0.25f
#define CONSPICITUR  14.0f      /* ultra: nemo loquitur, nihil quaeritur */
#define LONGISSIME   1.0e6f
#define OCCULTUS_MORA  600      /* ms */
#define MANE         5.0f       /* horae */
#define DIES         10.0f
#define NOX          19.0f

interior b32
_linguam_addere (
    AmbulatorSermones* a,
               Lingua  lingua,
   constans character* sarcina,
   constans character* litterae,
   constans character* programma,
              Piscina* piscina)
{
    constans character* via = sermo_sarcinam_invenire(sarcina,
        programma, piscina);

    redde via && sermo_vicanorum_linguam_addere(&a->sermo, lingua, via,
        litterae, piscina);
}

b32
ambulator_sermones_parare (
      AmbulatorSermones* a,
    constans IncolaVita* vita,
                    i32  semen,
     constans character* programma,
                Pictrix* pictrix,
                Piscina* piscina)
{
    s32 k;

    memset(a, ZEPHYRUM, magnitudo(*a));
    si (!vita)
    {
        redde FALSUM;
    }
    sermo_vicanorum_incipere(&a->sermo, (i64)semen);
    (vacuum)_linguam_addere(a, LINGUA_IAPONICA, "linguae/iaponica",
        "iaponica.otf", programma, piscina);
    (vacuum)_linguam_addere(a, LINGUA_LATINA, "linguae/latina",
        "latina.ttf", programma, piscina);
    (vacuum)_linguam_addere(a, LINGUA_CAMBRICA, "linguae/cambrica",
        "../latina/latina.ttf", programma, piscina);
    si (   a->sermo.linguarum == ZEPHYRUM
        || (pictrix && !sermo_vicanorum_ligare(&a->sermo, pictrix)))
    {
        sermo_vicanorum_claudere(&a->sermo);
        redde FALSUM;
    }
    per (k = 0; k < vita->incolarum && k < (s32)INCOLA_VITA_MAXIMI; k++)
    {
        constans IncolaePraescriptum* p =
            &vita->incolae[k].praescriptum;
                     IncolaeMensurae m;
                                 b32 faber =
            vita->incolae[k].munus == VITA_MUNUS_FABER;

        incola_mensurae(p, &m);
        a->vicani[k].ars     = faber ? "faber"
            : incola_vitae_ars(semen, k);
        /* faber salamandra est, praescriptum mensuras solas dat */
        a->vicani[k].lingua  = faber ? LINGUA_CAMBRICA
            : p->genus == INCOLAE_GENUS_CORVUS ? LINGUA_LATINA
            : LINGUA_IAPONICA;
        a->occultus[k]  = OCCULTUS_MORA;
        a->capita[k]    = STATURA * m.scala + SUPRA_CAPUT;
    }
    a->numerus  = (i32)k;
    a->valet    = VERUM;
    redde VERUM;
}

i32
ambulator_sermonum_tempora (
    f32 hora,
    b32 pluvia,
    b32 serenum,
    b32 hiems)
{
    i32 t = hora < 0.0f ? SERMO_TEMPUS_DIES
        : hora < MANE || hora >= NOX ? SERMO_TEMPUS_NOX
        : hora < DIES ? SERMO_TEMPUS_MANE : SERMO_TEMPUS_DIES;

    t |= pluvia ? SERMO_TEMPUS_PLUVIA : ZEPHYRUM;
    t |= serenum && !pluvia ? SERMO_TEMPUS_SERENUM : ZEPHYRUM;
    t |= hiems ? SERMO_TEMPUS_HIEMS : ZEPHYRUM;
    redde t;
}

/* statio in qua consistit; ambulantem locus nullus tenet */
interior SermoLocus
_locus (
    constans IncolaVita* vita,
    constans VitaIncola* i)
{
    si (   i->status == VITA_AMBULAT || i->statio < 0
        || i->statio >= vita->rete.stationum)
    {
        redde SERMO_LOCUS_NULLUS;
    }
    commutatio (vita->rete.stationes[i->statio].genus)
    {
        casus VITA_STATIO_AREA:
            redde SERMO_LOCUS_AREA;
        casus VITA_STATIO_IANUA:
            redde SERMO_LOCUS_IANUA;
        casus VITA_STATIO_ECCLESIA:
            redde SERMO_LOCUS_ECCLESIA;
        casus VITA_STATIO_SPECULA:
            redde SERMO_LOCUS_SPECULA;
        casus VITA_STATIO_PUTEUS:
            redde SERMO_LOCUS_PUTEUS;
        casus VITA_STATIO_PORTA:
            redde SERMO_LOCUS_PORTA;
        ordinarius:
            redde SERMO_LOCUS_NULLUS;
    }
}

b32
ambulator_sermonum_conspectus (
    constans MundusSolum* solum,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  x_ii,
                     f32  y_ii,
                     f32  z_ii)
{
    f32 d_x     = x_ii - x;
    f32 d_y     = y_ii - y;
    f32 d_z     = z_ii - z;
    f32 longa   = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    f32 summum  = 0.0f;
    f32 d;
    f32 t;

    si (!solum)
    {
        redde VERUM;
    }
    per (d = GRADUS_LINEAE; d < longa; d += GRADUS_LINEAE)
    {
        t = d / longa;
        si (   mundus_solum_summum(solum, x + d_x * t, z + d_z * t,
                &summum)
            && summum > y + d_y * t + OCULI)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* quamdiu vicanus post parietem sit; qui e longinquo venit post
 * parietem habetur donec conspiciatur */
interior i32
_occultum_computare (
                    i32  occultus,
   constans MundusSolum* solum,
                    f32  i_x,
                    f32  i_y,
                    f32  i_z,
                    f32  distantia,
                    f32  x,
                    f32  y,
                    f32  z,
                    i32  ms)
{
    si (distantia > CONSPICITUR)
    {
        redde OCCULTUS_MORA;
    }
    si (ambulator_sermonum_conspectus(solum, x, y, z, i_x, i_y, i_z))
    {
        redde ZEPHYRUM;
    }
    redde occultus + ms < OCCULTUS_MORA ? occultus + ms : OCCULTUS_MORA;
}

vacuum
ambulator_sermones_hospites_dare (
       AmbulatorSermones* a,
    constans SermoHospes* hospites,
                     i32  numerus)
{
    numerus = !hospites ? ZEPHYRUM : numerus > SERMO_HOSPITES_MAXIMI
        ? SERMO_HOSPITES_MAXIMI : numerus;
    memcpy(a->hospites, hospites ? hospites : a->hospites,
        (memoriae_index)numerus * magnitudo(SermoHospes));
    a->hospitum = numerus;
}

/* hospites post vicanos stant; absens longissime est */
interior vacuum
_hospites_ponere (
      AmbulatorSermones* a,
   constans MundusSolum* solum,
                    f32  x,
                    f32  y,
                    f32  z,
                    i32  ms)
{
    i32 k;

    per (k = ZEPHYRUM; k < a->hospitum; k++)
    {
        constans SermoHospes* h    = &a->hospites[k];
                SermoVicanus* v    = &a->vicani[a->numerus + k];
                         i32* o    = &a->occultus[a->numerus + k];
                         f32  d_x  = h->x - x;
                         f32  d_y  = h->y - y;
                         f32  d_z  = h->z - z;

        v->ars         = h->ars;
        v->lingua      = h->lingua;
        v->locus       = SERMO_LOCUS_NULLUS;
        v->peregrinus  = VERUM;
        v->socius      = -I;
        v->dicit       = FALSUM;
        v->tacet       = FALSUM;
        v->distantia   = h->adest ? (f32)sqrt((f64)(d_x * d_x
            + 2.0f * d_y * d_y + d_z * d_z)) : LONGISSIME;
        v->caput  = stereometria_vector(h->x, h->y + STATURA * h->scala
            + SUPRA_CAPUT, h->z);
        *o        = _occultum_computare(*o, solum, h->x, h->y, h->z,
            v->distantia, x, y, z, ms);
        v->latet  = *o >= OCCULTUS_MORA;
    }
}

b32
ambulator_sermones_gradui (
      AmbulatorSermones* a,
    constans IncolaVita* vita,
   constans MundusSolum* solum,
                    f32  x,
                    f32  y,
                    f32  z,
      constans Eruditio* eruditio,
                    i32  tempora,
                    b32  alius,
                    i32  ms)
{
    i32 k;
    i32 j;

    si (!a->valet)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; vita && k < a->numerus; k++)
    {
        constans VitaIncola* i    = &vita->incolae[k];
               SermoVicanus* v    = &a->vicani[k];
                        f32  d_x  = i->x - x;
                        f32  d_y  = i->y - y;
                        f32  d_z  = i->z - z;

        v->locus      = _locus(vita, i);
        v->caput      = stereometria_vector(i->x, i->y + a->capita[k],
            i->z);
        /* gradus supra aut infra: longius est quam videtur */
        v->distantia  = (f32)sqrt((f64)(d_x * d_x + 2.0f * d_y * d_y
            + d_z * d_z));
        a->occultus[k] = _occultum_computare(a->occultus[k], solum,
            i->x, i->y, i->z, v->distantia, x, y, z, ms);
        v->latet   = a->occultus[k] >= OCCULTUS_MORA;
        v->socius  = i->status == VITA_LOQUITUR ? i->socius : -I;
        v->dicit   = i->dicit;
        v->tacet   = i->status == VITA_CANIT;
    }
    si (vita)
    {
        _hospites_ponere(a, solum, x, y, z, ms);
    }
    sermo_vicanorum_eruditionem_ponere(&a->sermo, eruditio);
    sermo_vicanorum_gradui(&a->sermo, a->vicani, vita ? a->numerus
        + a->hospitum : ZEPHYRUM, tempora, alius, ms);
    per (k = ZEPHYRUM; k < a->sermo.linguarum; k++)
    {
        per (j = ZEPHYRUM; j < SERMO_VOCES; j++)
        {
            si (a->sermo.linguae[k].voces[j].bulla.patet)
            {
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

b32
ambulator_sermonum_loquens (
    constans AmbulatorSermones* a,
            StereometriaVector* oculi)
{
    constans SermoVox* vox;

    si (!a->valet)
    {
        redde FALSUM;
    }
    vox = a->sermo.solus.vox ? a->sermo.solus.vox
        : a->sermo.colloquium.vox;
    si (!vox || !vox->bulla.patet)
    {
        redde FALSUM;
    }
    *oculi    = vox->caput;
    oculi->y  -= INFRA_BULLAM;
    redde VERUM;
}

vacuum
ambulator_sermones_pingere (
        AmbulatorSermones* a,
    constans StatuaOculus* oculus,
                      i32  x,
                      i32  y,
                      i32  latitudo,
                      i32  altitudo,
               SermoAreae* areae)
{
    si (a->valet)
    {
        sermo_vicanorum_pingere(&a->sermo, oculus, x, y, latitudo,
            altitudo, areae);
    }
}

b32
ambulator_sermones_restituere (
    AmbulatorSermones* a)
{
    redde !a->valet || sermo_vicanorum_restituere(&a->sermo);
}

vacuum
ambulator_sermones_claudere (
    AmbulatorSermones* a)
{
    si (a->valet)
    {
        sermo_vicanorum_claudere(&a->sermo);
    }
    memset(a, ZEPHYRUM, magnitudo(*a));
}
