/* vorago_pictura.c - vide vorago_pictura.h */

#include "vorago_pictura.h"
#include "fauces_pictura.h"
#include "stereometria.h"
#include "vorago_oculus.h"
#include "vorago_regio.h"
#include <math.h>
#include <string.h>

#define PASSUS    9.0f     /* radiantes per metrum */
#define SUBSILIT  0.07f


nomen structura {
        constans Statua* statua;
     StereometriaMatrix* matrices;
} Figura;

structura VoragoPictura {
    constans VoragoCampus* campus;
                   Figura  formae[VORAGO_FORMAE_MAXIMAE];
                   Figura  alterae[VORAGO_FORMAE_MAXIMAE];
                   Figura  solum;
                   Figura  herbae;
                   Figura  cinctura;
                   Figura  puteus;
};

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior b32
_figuram_ponere (
             Piscina* piscina,
     constans Statua* statua,
              Figura* figura)
{
    si (!statua)
    {
        redde FALSUM;
    }
    figura->statua    = statua;
    figura->matrices  = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina, statua->nodorum * magnitudo(StereometriaMatrix), VIII);
    si (!figura->matrices)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, figura->matrices);
    redde VERUM;
}

VoragoPictura*
vorago_pictura_creare (
                  Piscina* piscina,
    constans VoragoCampus* campus)
{
    VoragoPictura* p;
      VoragoRegio  regio;
              b32  bene = VERUM;
              i32  k;

    p = (VoragoPictura*)piscina_allocare_ordinatum(piscina,
        magnitudo(*p), VIII);
    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->campus = campus;
    per (k = ZEPHYRUM; k < campus->formarum && bene; k++)
    {
        constans VoragoForma* f = &campus->formae[k];

        bene = _figuram_ponere(piscina, f->statua, &p->formae[k])
            && (!f->altera || _figuram_ponere(piscina, f->altera,
                &p->alterae[k]));
    }
    bene = bene && vorago_regionem_struere(campus, &regio, piscina)
        && _figuram_ponere(piscina, regio.solum, &p->solum)
        && (!regio.herbae || _figuram_ponere(piscina, regio.herbae,
            &p->herbae))
        && _figuram_ponere(piscina, regio.cinctura, &p->cinctura)
        && _figuram_ponere(piscina, regio.puteus, &p->puteus);
    redde bene ? p : NIHIL;
}


/* ==================================================
 * Quadrum
 * ================================================== */

vacuum
vorago_visus_capere (
    constans VoragoLudus* ludus,
             VoragoVisus* visus)
{
    i32 k;

    per (k = ZEPHYRUM; k < ludus->campus->numerus; k++)
    {
        visus->situs[k] = corpora_situs(ludus->mundus,
            ludus->corpora[k]);
        visus->corpora[k] = ludus->corpora[k];
    }
    visus->x                 = ludus->fauces.x;
    visus->z                 = ludus->fauces.z;
    visus->radius            = ludus->fauces.radius;
    visus->oculus_x          = ludus->oculus_x;
    visus->oculus_z          = ludus->oculus_z;
    visus->oculus_distantia  = ludus->oculus_distantia;
}

interior f32
_inter (
    f32 prior,
    f32 nunc,
    f32 pars)
{
    redde prior + (nunc - prior) * pars;
}

interior vacuum
_figuram_locare (
         StatuaLocatae* index,
       constans Figura* figura,
    StereometriaMatrix  locatio)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = figura->statua;
    l.matrices  = figura->matrices;
    l.locatio   = locatio;
    (vacuum)statua_locatae_addere(index, &l);
}

interior vacuum
_rem_locare (
      constans VoragoPictura* p,
               StatuaLocatae* index,
                         i32  k,
       constans CorporaSitus* prior,
       constans CorporaSitus* nunc,
         constans VoragoOvis* ovis,
                         f32  pars)
{
      constans VoragoRes* r      = &p->campus->res[k];
    constans VoragoForma* f      = &p->campus->formae[r->forma];
                     f32  scala  = f->scala * r->mensura;
      StereometriaMatrix  m;
      StereometriaVector  p_nunc;

    p_nunc = stereometria_miscere(prior->positio, nunc->positio, pars);
    si (ovis && ovis->modus != VORAGO_OVIS_VOLVITUR)
    {
        /* gradus: passibus subsilit */
        f32 s = (f32)sin((f64)(ovis->via * PASSUS));

        p_nunc.y += (s < 0.0f ? -s : s) * SUBSILIT * r->mensura;
    }
    m = stereometria_ex_trs(
        p_nunc,
        stereometria_quaternio_slerp(prior->versio, nunc->versio,
            pars),
        _v(scala, scala, scala));
    m = stereometria_multiplicare(m, stereometria_translatio(
        stereometria_scalare(f->origo, -1.0f)));
    _figuram_locare(index, ovis && ovis->modus == VORAGO_OVIS_PASCITUR
        ? &p->alterae[r->forma] : &p->formae[r->forma], m);
}

StatuaOculus
vorago_pictura_oculus (
    constans VoragoLudus* ludus,
    constans VoragoVisus* prior,
                     f32  pars)
{
    redde vorago_oculus(&ludus->mores,
        _inter(prior->oculus_x, ludus->oculus_x, pars),
        _inter(prior->oculus_z, ludus->oculus_z, pars),
        _inter(prior->oculus_distantia, ludus->oculus_distantia, pars));
}

interior StatuaPictrixLux
_lux (
    f32 distantia,
    f32 x,
    f32 z,
    f32 radius)
{
    StatuaPictrixLux lux = statua_pictrix_lux_ordinaria();

    lux.sol[ZEPHYRUM]       = 2.5f;
    lux.sol[I]              = 2.25f;
    lux.sol[II]             = 1.85f;
    lux.umbrarum_distantia  = distantia * 1.05f;
    lux.nebulae_densitas    = 0.0015f;
    lux.marginum_umbra      = 0.18f;
    fauces_lucem_ponere(&lux, x, z, radius);
    redde lux;
}

b32
vorago_pictura_pingere (
           VoragoPictura* p,
           StatuaLocatae* index,
           StatuaPictrix* sp,
    constans VoragoLudus* ludus,
    constans VoragoVisus* prior,
                     f32  pars,
                     i32  latitudo,
                     i32  altitudo,
     StatuaPictrixNumeri* numeri)
{
        StatuaOculus oculus;
         VoragoVisus nunc;
    StatuaPictrixLux lux;
                 f32 x;
                 f32 z;
                 f32 radius;
                 f32 distantia;
                 i32 k;

    vorago_visus_capere(ludus, &nunc);
    x       = _inter(prior->x, nunc.x, pars);
    z       = _inter(prior->z, nunc.z, pars);
    radius  = _inter(prior->radius, nunc.radius, pars);
    distantia  = _inter(prior->oculus_distantia, nunc.oculus_distantia,
        pars);
    statua_locatae_vacare(index);
    _figuram_locare(index, &p->solum, stereometria_identitas());
    si (p->herbae.statua)
    {
        _figuram_locare(index, &p->herbae, stereometria_identitas());
    }
    _figuram_locare(index, &p->cinctura, stereometria_identitas());
    _figuram_locare(index, &p->puteus, fauces_putei_situs(x, 0.0f, z,
        radius));
    per (k = ZEPHYRUM; k < p->campus->numerus; k++)
    {
        si (   nunc.situs[k].positio.y > -8.0f * radius
            && corpora_vivit(ludus->mundus, ludus->corpora[k]))
        {
            _rem_locare(p, index, k, memcmp(&prior->corpora[k],
                &nunc.corpora[k],
                magnitudo(nunc.corpora[k])) ? &nunc.situs[k]
                : &prior->situs[k], &nunc.situs[k],
                vorago_grex_ovis(&ludus->grex, k), pars);
        }
    }

    oculus  = vorago_pictura_oculus(ludus, prior, pars);
    lux     = _lux(distantia, x, z, radius);
    redde statua_locatae_parare(index, sp) == ZEPHYRUM
        && statua_locatae_scaenam_pingere(index, sp, &oculus, ZEPHYRUM,
            ZEPHYRUM, latitudo, altitudo, &lux, numeri);
}
