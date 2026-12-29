/* harena_machinae_pictura.c - vide harena_machinae_pictura.h */

#include "harena_machinae_pictura.h"
#include "harena_lateris_formae.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <string.h>

#define PI            3.14159265f
#define ASSERES       IV         /* tabulae valvae */
#define ANULI_CATENAE V
#define COLUMNAE_FACIES 0.5f     /* a medio columnae */
#define BRACHII_ULTRA   0.06f    /* ultra uncum */

structura HarenaMachinaePictura {
    HarenaForma valva;           /* origo in medio, ut corpus */
    HarenaForma lucerna;         /* item */
    HarenaForma catena;          /* a medio lucernae ad uncum */
    HarenaForma pegma;           /* origo in summo tabulae */
    HarenaForma stipes;          /* origo in solo */
    HarenaForma trabs;           /* origo in medio */
    HarenaForma brachium;        /* origo in media columna, ad +x */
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
_valvam_struere (
        Piscina* piscina,
    HarenaForma* forma)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  a = statua_structor_materia(s, 150.0f, 100.0f,
                   58.0f, FALSUM);
               s32 b = statua_structor_materia(s, 128.0f, 83.0f,
                   47.0f, FALSUM);
               s32 ferrum = statua_structor_materia(s, 70.0f, 74.0f,
                   84.0f, FALSUM);
               f32 latus  = HARENA_VALVAE_LATITUDO / (f32)ASSERES;
               f32 imum   = -HARENA_VALVAE_ALTITUDO * 0.5f;
               i32 k;

    per (k = ZEPHYRUM; k < ASSERES; k++)
    {
        statua_structor_capsa(s, k % II ? b : a,
            _v(((f32)k + 0.5f) * latus - HARENA_VALVAE_LATITUDO * 0.5f,
            imum, 0.0f), _v(latus - 0.015f, HARENA_VALVAE_ALTITUDO
            - (k % II ? 0.03f : 0.0f), HARENA_VALVAE_CRASSITUDO));
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        statua_structor_capsa(s, ferrum, _v(-0.06f, imum
            + (k ? 1.02f : 0.2f), 0.0f), _v(HARENA_VALVAE_LATITUDO
            - 0.12f, 0.1f, HARENA_VALVAE_CRASSITUDO + 0.04f));
    }
    /* ansa utrimque, a cardine remota */
    statua_structor_capsa(s, ferrum, _v(HARENA_VALVAE_LATITUDO * 0.5f
        - 0.16f, -0.12f, 0.0f), _v(0.07f, 0.22f,
        HARENA_VALVAE_CRASSITUDO + 0.12f));
    redde harena_formam_finire(piscina, s, forma, -I);
}

interior b32
_lucernam_struere (
        Piscina* piscina,
    HarenaForma* forma)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  ferrum = statua_structor_materia(s, 66.0f, 62.0f,
                   66.0f, FALSUM);
               s32 lux = statua_structor_materia(s, 255.0f, 196.0f,
                   92.0f, FALSUM);
               f32 r = HARENA_LUCERNAE_DIMIDIUM;
               i32 k;

    statua_structor_capsa(s, ferrum, _v(0.0f, -r, 0.0f),
        _v(2.0f * r, 0.05f, 2.0f * r));
    statua_structor_capsa(s, lux, _v(0.0f, -r + 0.05f, 0.0f),
        _v(1.76f * r, 2.0f * r - 0.1f, 1.76f * r));
    per (k = ZEPHYRUM; k < IV; k++)
    {
        statua_structor_capsa(s, ferrum,
            _v(k % II ? r - 0.025f : 0.025f - r, -r,
            k / II ? r - 0.025f : 0.025f - r),
            _v(0.05f, 2.0f * r, 0.05f));
    }
    statua_structor_tubus(s, ferrum, _v(0.0f, r - 0.05f, 0.0f),
        r * 1.55f, _v(0.0f, r + 0.13f, 0.0f), 0.03f, IV, 0.0f, 1.0f,
        FALSUM);
    redde harena_formam_finire(piscina, s, forma, lux);
}

interior b32
_catenam_struere (
        Piscina* piscina,
    HarenaForma* forma)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  ferrum = statua_structor_materia(s, 92.0f, 90.0f,
                   98.0f, FALSUM);
               f32 imum   = HARENA_LUCERNAE_DIMIDIUM + 0.1f;
               f32 anulus = (HARENA_LUCERNAE_CATENA - imum)
                   / (f32)ANULI_CATENAE;
               i32 k;

    per (k = ZEPHYRUM; k < ANULI_CATENAE; k++)
    {
        statua_structor_capsa(s, ferrum, _v(0.0f, imum + (f32)k
            * anulus, 0.0f), _v(k % II ? 0.03f : 0.075f, anulus * 1.05f,
            k % II ? 0.075f : 0.03f));
    }
    redde harena_formam_finire(piscina, s, forma, -I);
}

interior b32
_brachium_struere (
        Piscina* piscina,
    HarenaForma* forma)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  ferrum = statua_structor_materia(s, 74.0f, 72.0f,
                   80.0f, FALSUM);
               f32 longitudo = HARENA_LUCERNAE_BRACHIUM + BRACHII_ULTRA
                   - COLUMNAE_FACIES;

    statua_structor_capsa(s, ferrum, _v(COLUMNAE_FACIES
        + longitudo * 0.5f, HARENA_LUCERNAE_UNCUS, 0.0f),
        _v(longitudo, 0.09f, 0.09f));
    statua_structor_capsa(s, ferrum, _v(COLUMNAE_FACIES + 0.03f,
        HARENA_LUCERNAE_UNCUS - 0.32f, 0.0f), _v(0.06f, 0.46f, 0.16f));
    statua_structor_tubus(s, ferrum, _v(COLUMNAE_FACIES + 0.03f,
        HARENA_LUCERNAE_UNCUS - 0.26f, 0.0f), 0.035f,
        _v(COLUMNAE_FACIES + longitudo * 0.62f, HARENA_LUCERNAE_UNCUS
        + 0.02f, 0.0f), 0.035f, IV, 0.0f, 1.0f, FALSUM);
    redde harena_formam_finire(piscina, s, forma, -I);
}

/* tabula ferro cincta; infra eam columna, quae e solo surgit */
interior b32
_pegma_struere (
        Piscina* piscina,
    HarenaForma* forma)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  a = statua_structor_materia(s, 168.0f, 118.0f,
                   66.0f, FALSUM);
               s32 b = statua_structor_materia(s, 144.0f, 98.0f,
                   55.0f, FALSUM);
               s32 ferrum = statua_structor_materia(s, 92.0f, 96.0f,
                   108.0f, FALSUM);
               s32 lapis = statua_structor_materia(s, 74.0f, 96.0f,
                   108.0f, FALSUM);
               f32 l      = HARENA_PEGMATIS_LATUS;
               f32 latus  = (l - 0.24f) / (f32)ASSERES;
               i32 k;

    per (k = ZEPHYRUM; k < ASSERES; k++)
    {
        statua_structor_capsa(s, k % II ? b : a, _v(((f32)k + 0.5f)
            * latus - (l - 0.24f) * 0.5f, -0.1f, 0.0f),
            _v(latus - 0.02f, 0.13f, l - 0.24f));
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 d = (l - 0.12f) * (k ? 0.5f : -0.5f);

        statua_structor_capsa(s, ferrum, _v(d, -0.12f, 0.0f),
            _v(0.12f, 0.18f, l));
        statua_structor_capsa(s, ferrum, _v(0.0f, -0.12f, d),
            _v(l - 0.24f, 0.18f, 0.12f));
    }
    statua_structor_capsa(s, lapis, _v(0.0f, -1.7f, 0.0f),
        _v(l - 0.1f, 1.6f, l - 0.1f));
    redde harena_formam_finire(piscina, s, forma, -I);
}

interior b32
_molam_struere (
        Piscina* piscina,
    HarenaForma* stipes,
    HarenaForma* trabs)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  lapis = statua_structor_materia(s, 126.0f, 140.0f,
                   150.0f, FALSUM);
               s32 ferrum = statua_structor_materia(s, 78.0f, 80.0f,
                   90.0f, FALSUM);
               s32 lignum;
               i32 k;
               b32 bene;

    statua_structor_tubus(s, lapis, _v(0.0f, 0.0f, 0.0f), 0.52f,
        _v(0.0f, 0.24f, 0.0f), 0.46f, VIII, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, ferrum, _v(0.0f, 0.2f, 0.0f), 0.17f,
        _v(0.0f, HARENA_MOLAE_ALTITUDO - 0.12f, 0.0f), 0.15f, VIII,
        0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, lapis, _v(0.0f, HARENA_MOLAE_ALTITUDO
        - 0.15f, 0.0f), 0.3f, _v(0.0f, HARENA_MOLAE_ALTITUDO, 0.0f),
        0.22f, VIII, 0.0f, 1.0f, VERUM);
    bene    = harena_formam_finire(piscina, s, stipes, -I);
    s       = statua_structor_creare(piscina);
    lignum  = statua_structor_materia(s, 176.0f, 112.0f, 58.0f, FALSUM);
    ferrum  = statua_structor_materia(s, 78.0f, 80.0f, 90.0f, FALSUM);
    statua_structor_capsa(s, lignum, _v(0.0f, -HARENA_MOLAE_CRASSITUDO
        * 0.5f, 0.0f), _v(HARENA_MOLAE_TRABS * 2.0f,
        HARENA_MOLAE_CRASSITUDO, HARENA_MOLAE_CRASSITUDO));
    statua_structor_capsa(s, ferrum, _v(0.0f, -0.17f, 0.0f),
        _v(0.44f, 0.34f, 0.44f));
    per (k = ZEPHYRUM; k < II; k++)
    {
        statua_structor_capsa(s, ferrum, _v((k ? 1.0f : -1.0f)
            * (HARENA_MOLAE_TRABS - 0.16f), -0.16f, 0.0f),
            _v(0.32f, 0.32f, 0.32f));
    }
    redde bene && harena_formam_finire(piscina, s, trabs, -I);
}

HarenaMachinaePictura*
harena_machinae_pictura_creare (
    Piscina* piscina)
{
    HarenaMachinaePictura* p =
        (HarenaMachinaePictura*)piscina_allocare_ordinatum(piscina,
            magnitudo(HarenaMachinaePictura), VIII);

    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    redde _valvam_struere(piscina, &p->valva)
        && _lucernam_struere(piscina, &p->lucerna)
        && _catenam_struere(piscina, &p->catena)
        && _pegma_struere(piscina, &p->pegma)
        && _molam_struere(piscina, &p->stipes, &p->trabs)
        && _brachium_struere(piscina, &p->brachium) ? p : NIHIL;
}

interior vacuum
_situm_locare (
             StatuaLocatae* index,
      constans HarenaForma* forma,
     constans CorporaSitus* prior,
     constans CorporaSitus* situs,
                       f32  pars)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = forma->statua;
    l.matrices  = forma->matrices;
    l.locatio   = stereometria_ex_trs(_v(
        prior->positio.x + (situs->positio.x - prior->positio.x) * pars,
        prior->positio.y + (situs->positio.y - prior->positio.y) * pars,
        prior->positio.z + (situs->positio.z
            - prior->positio.z) * pars),
        stereometria_quaternio_slerp(prior->versio, situs->versio,
        pars),
        _v(1.0f, 1.0f, 1.0f));
    (vacuum)statua_locatae_addere(index, &l);
}

vacuum
harena_machinae_locare (
    HarenaMachinaePictura* p,
  constans HarenaMachinae* machinae,
  constans HarenaHypogeum* h,
            StatuaLocatae* index,
                      f32  pars)
{
    i32 k;

    si (!harena_machinae_praesentes(machinae, h))
    {
        redde;
    }
    per (k = ZEPHYRUM; k < machinae->valvarum; k++)
    {
        constans HarenaValva* v = &machinae->valvae[k];

        si (   v->status != HARENA_MACHINA_ABEST
            && (harena_hypogeum_patet(h, v->a)
                || harena_hypogeum_patet(h, v->b)))
        {
            _situm_locare(index, &p->valva, &v->prior, &v->situs, pars);
        }
    }
    per (k = ZEPHYRUM; k < machinae->lucernarum; k++)
    {
        constans HarenaLucerna* l = &machinae->lucernae[k];

        si (!harena_hypogeum_patet(h, l->cubiculum))
        {
            perge;
        }
        harena_formam_locare(index, &p->brachium, l->uncus_x - l->ad_x
            * HARENA_LUCERNAE_BRACHIUM, 0.0f, l->uncus_z,
            l->ad_x > 0.0f ? 0.0f : PI);
        si (l->status == HARENA_MACHINA_ABEST)
        {
            perge;
        }
        _situm_locare(index, &p->lucerna, &l->prior, &l->situs, pars);
        si (l->status == HARENA_MACHINA_PENDET)
        {
            _situm_locare(index, &p->catena, &l->prior, &l->situs,
                pars);
        }
    }
    per (k = ZEPHYRUM; k < machinae->pegmatum; k++)
    {
        constans HarenaPegma* g = &machinae->pegmata[k];

        si (harena_hypogeum_patet(h, g->cubiculum))
        {
            harena_formam_locare(index, &p->pegma, g->x, g->prior
                + (g->altitudo - g->prior) * pars, g->z, 0.0f);
        }
    }
    per (k = ZEPHYRUM; k < machinae->molarum; k++)
    {
        constans HarenaMola* r = &machinae->molae[k];

        si (harena_hypogeum_patet(h, r->cubiculum))
        {
            harena_formam_locare(index, &p->stipes, r->x, 0.0f, r->z,
                0.0f);
            _situm_locare(index, &p->trabs, &r->prior, &r->situs, pars);
        }
    }
}

vacuum
harena_machinae_picturam_gradui (
    constans HarenaMachinae* machinae,
              HarenaPictura* pictura)
{
    i32 k;

    per (k = ZEPHYRUM; k < machinae->eventuum; k++)
    {
        constans HarenaMachinaeEventus* e = &machinae->eventus[k];

        commutatio (e->genus)
        {
            casus HARENA_MACHINAE_VALVA_ICITUR:
            casus HARENA_MACHINAE_MOLA_ICITUR:
            casus HARENA_MACHINAE_PEGMA_SISTIT:
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_PULVERIS,
                    e->x, e->y, e->z, III, 1.6f, 0.25f, 0.35f);
                frange;
            casus HARENA_MACHINAE_VALVA_FERIT:
            casus HARENA_MACHINAE_MOLA_FERIT:
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_SCINTILLAE, e->x, e->y, e->z, VIII,
                    5.0f, 0.12f, 0.3f);
                harena_picturam_quatere(pictura, 0.06f);
                frange;
            casus HARENA_MACHINAE_VALVA_AVELLITUR:
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_LAPIDIS,
                    e->x, e->y, e->z, VI, 5.0f, 0.12f, 0.7f);
                frange;
            casus HARENA_MACHINAE_LUCERNA_ICITUR:
            casus HARENA_MACHINAE_LUCERNA_SOLVITUR:
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_SCINTILLAE, e->x, e->y, e->z, VI,
                    3.5f, 0.09f, 0.35f);
                frange;
            casus HARENA_MACHINAE_LUCERNA_FRANGITUR:
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_FLAMMAE,
                    e->x, 0.2f, e->z, XVI, 3.0f, 0.2f, 0.7f);
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_SCINTILLAE, e->x, 0.3f, e->z, XIV,
                    6.5f, 0.12f, 0.45f);
                harena_picturam_quatere(pictura, 0.08f);
                frange;
            casus HARENA_MACHINAE_VALVA_APERITUR:
            casus HARENA_MACHINAE_PEGMA_MOVETUR:
            ordinarius:
                frange;
        }
    }
}

vacuum
harena_machinae_sonare (
    constans HarenaMachinae* machinae,
                HarenaSonus* sonus)
{
    b32 adest[HARENA_SONI_RERUM];
    i32 k;

    /* sonus quisque semel per gradum: valvae binae simul moventur */
    memset(adest, ZEPHYRUM, magnitudo(adest));
    per (k = ZEPHYRUM; k < machinae->eventuum; k++)
    {
        commutatio (machinae->eventus[k].genus)
        {
            casus HARENA_MACHINAE_VALVA_APERITUR:
            casus HARENA_MACHINAE_PEGMA_MOVETUR:
                adest[HARENA_SONUS_STRIDOR] = VERUM;
                frange;
            casus HARENA_MACHINAE_VALVA_ICITUR:
            casus HARENA_MACHINAE_VALVA_FERIT:
            casus HARENA_MACHINAE_VALVA_AVELLITUR:
            casus HARENA_MACHINAE_PEGMA_SISTIT:
            casus HARENA_MACHINAE_MOLA_ICITUR:
            casus HARENA_MACHINAE_MOLA_FERIT:
                adest[HARENA_SONUS_VALVA] = VERUM;
                frange;
            casus HARENA_MACHINAE_LUCERNA_ICITUR:
            casus HARENA_MACHINAE_LUCERNA_SOLVITUR:
                adest[HARENA_SONUS_RESILIT] = VERUM;
                frange;
            casus HARENA_MACHINAE_LUCERNA_FRANGITUR:
                adest[HARENA_SONUS_FRANGITUR] = VERUM;
                frange;
            ordinarius:
                frange;
        }
    }
    per (k = ZEPHYRUM; k < HARENA_SONI_RERUM; k++)
    {
        si (adest[k])
        {
            harena_sonum_rei(sonus, (HarenaSonusRei)k);
        }
    }
}
