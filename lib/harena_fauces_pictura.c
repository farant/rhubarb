/* harena_fauces_pictura.c - vide harena_fauces_pictura.h */

#include "harena_fauces_pictura.h"
#include "fauces_pictura.h"
#include "harena_lateris_formae.h"
#include <math.h>
#include <string.h>

/* sub finem os tremit: monitum */
#define MONITUM           2.0f
#define MONITI_CELERITAS  22.0f
#define MONITI_VIS        0.07f

nomen structura {
    f32 x;
    f32 z;
    f32 radius;
} Os;

structura HarenaFaucesPictura {
    HarenaForma puteus;
             Os prior;
             Os nunc;
             Os visum;
};

hic_manens constans FaucesStratum LAPIS[] = {
    { 0.0f, 134.0f, 124.0f, 108.0f }, { 0.1f, 104.0f, 92.0f, 78.0f },
    { 0.4f, 78.0f, 66.0f, 58.0f }, { 0.8f, 54.0f, 46.0f, 44.0f },
    { 1.3f, 34.0f, 30.0f, 32.0f }, { 1.9f, 16.0f, 15.0f, 19.0f },
    { 2.5f, 5.0f, 5.0f, 8.0f }, { 3.4f, 0.0f, 0.0f, 0.0f },
    { 8.0f, 0.0f, 0.0f, 0.0f }
};

HarenaFaucesPictura*
harena_fauces_pictura_creare (
    Piscina* piscina)
{
    HarenaFaucesPictura* p = (HarenaFaucesPictura*)
        piscina_allocare_ordinatum(piscina, magnitudo(*p), VIII);

    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->puteus.statua = fauces_puteum_struere(piscina, LAPIS,
        (i32)(magnitudo(LAPIS) / magnitudo(LAPIS[ZEPHYRUM])));
    si (!p->puteus.statua)
    {
        redde NIHIL;
    }
    p->puteus.matrices = (StereometriaMatrix*)
        piscina_allocare_ordinatum(piscina, p->puteus.statua->nodorum
            * magnitudo(StereometriaMatrix), VIII);
    si (!p->puteus.matrices)
    {
        redde NIHIL;
    }
    statua_positura(p->puteus.statua, -I, 0.0f, p->puteus.matrices);
    redde p;
}

vacuum
harena_fauces_picturam_vacare (
    HarenaFaucesPictura* p,
          HarenaPictura* pictura)
{
    i32 k;

    memset(&p->prior, ZEPHYRUM, magnitudo(p->prior));
    memset(&p->nunc, ZEPHYRUM, magnitudo(p->nunc));
    memset(&p->visum, ZEPHYRUM, magnitudo(p->visum));
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        harena_picturam_athletam_celare(pictura, k, FALSUM);
    }
}

vacuum
harena_fauces_picturam_gradui (
      HarenaFaucesPictura* p,
    constans HarenaFauces* fauces,
            HarenaPictura* pictura)
{
    i32 lusor = harena_fauces_lusor(fauces);
    i32 k;

    p->prior        = p->nunc;
    p->nunc.radius  = 0.0f;
    si (lusor != HARENA_FAUCES_NEMO)
    {
        p->nunc.x       = fauces->fauces.x;
        p->nunc.z       = fauces->fauces.z;
        p->nunc.radius  = fauces->fauces.radius;
        si (   fauces->phasis == HARENA_FAUCES_PATENT
            && fauces->tempus < MONITUM)
        {
            p->nunc.radius *= 1.0f - MONITI_VIS
                * (f32)fabs(sin((f64)(fauces->tempus
                    * MONITI_CELERITAS * 0.5f)));
        }
    }
    si (p->prior.radius <= 0.0f)
    {
        p->prior         = p->nunc;
        p->prior.radius  = 0.0f;
    }
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        harena_picturam_athletam_celare(pictura, k, k == lusor);
    }
}

vacuum
harena_fauces_picturam_ponere (
    HarenaFaucesPictura* p,
          HarenaPictura* pictura,
                    f32  pars)
{
    p->visum.x       = p->prior.x + (p->nunc.x - p->prior.x) * pars;
    p->visum.z       = p->prior.z + (p->nunc.z - p->prior.z) * pars;
    p->visum.radius  = p->prior.radius + (p->nunc.radius
        - p->prior.radius) * pars;
    harena_picturam_fauces_ponere(pictura, p->visum.x, p->visum.z,
        p->visum.radius);
}

vacuum
harena_fauces_locare (
    constans HarenaFaucesPictura* p,
                   StatuaLocatae* index)
{
    StatuaLocata l;

    si (p->visum.radius <= 0.0f)
    {
        redde;
    }
    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = p->puteus.statua;
    l.matrices  = p->puteus.matrices;
    l.locatio   = fauces_putei_situs(p->visum.x, 0.0f, p->visum.z,
        p->visum.radius);
    (vacuum)statua_locatae_addere(index, &l);
}
