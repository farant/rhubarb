/* tiro_scaena.c - vide tiro_scaena.h */

#include "tiro_scaena.h"
#include "bibliotheca_rerum.h"
#include "filum.h"
#include "lectiones.h"
#include "mundus_forma.h"
#include "mundus_solum.h"
#include "statua_glb.h"
#include "statua_structor.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define TEGULA            4.0f
#define TEGULAE           VI        /* a medio, quoque versus */
#define LUMINIS_ALTITUDO  1.1f
#define FACIES_PRIMA      180.0f    /* tergum ad oculum */

interior b32
_formam_finire (
           Piscina* piscina,
    StatuaStructor* s,
               i32  signa,
         TiroForma* forma)
{
    Statua* statua = statua_structor_finire(s);

    si (!statua)
    {
        redde FALSUM;
    }
    statua->nodi[ZEPHYRUM].signa  = signa;
    forma->statua                 = statua;
    forma->matrices = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina, (memoriae_index)statua->nodorum
        * magnitudo(StereometriaMatrix), VIII);
    si (!forma->matrices)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, forma->matrices);
    redde VERUM;
}

/* planities tessellata et arcae: statua una, tota GRESSIBILIS */
interior b32
_aream_struere (
     Piscina* piscina,
   TiroForma* forma)
{
        StatuaStructor* s = statua_structor_creare(piscina);
    StereometriaVector  infra = stereometria_vector(0.0f, -10.0f, 0.0f);
                   s32  colores[II];
                   s32  lignum;
                   s32  a;
                   s32  b;
                   i32  k;

    colores[ZEPHYRUM]  = statua_structor_materia(s, 126.0f, 140.0f,
        168.0f, FALSUM);
    colores[I]         = statua_structor_materia(s, 112.0f, 126.0f,
        156.0f, FALSUM);
    lignum = statua_structor_materia(s, 190.0f, 134.0f, 84.0f, FALSUM);
    per (a = -(s32)TEGULAE; a < (s32)TEGULAE; a++)
    {
        per (b = -(s32)TEGULAE; b < (s32)TEGULAE; b++)
        {
                           f32 x    = (f32)a * TEGULA;
                           f32 z    = (f32)b * TEGULA;
                           s32 m    = colores[(a + b) & I];
            StereometriaVector p00  = stereometria_vector(x, 0.0f, z);
            StereometriaVector p11  = stereometria_vector(x + TEGULA,
                0.0f, z + TEGULA);

            statua_structor_triangulum(s, m, p00, stereometria_vector(x
                + TEGULA, 0.0f, z), p11, infra, NIHIL);
            statua_structor_triangulum(s, m, p00, p11,
                stereometria_vector(x, 0.0f, z + TEGULA), infra, NIHIL);
        }
    }
    per (k = ZEPHYRUM; k < TIRO_ARCAE; k++)
    {
        constans TiroArca* arca = &TIRO_ARCARUM[k];

        statua_structor_capsa(s, lignum, stereometria_vector(arca->x,
            0.0f, arca->z), stereometria_vector(arca->latus,
            arca->altitudo, arca->latus));
    }
    redde _formam_finire(piscina, s, STATUA_SIGNUM_GRESSIBILE, forma);
}

interior b32
_lumen_struere (
     Piscina* piscina,
   TiroForma* forma)
{
    StatuaStructor* s = statua_structor_creare(piscina);

    statua_structor_gleba(s, statua_structor_materia(s, 255.0f, 224.0f,
        120.0f, FALSUM), stereometria_vector(0.0f, 0.0f, 0.0f),
        stereometria_vector(0.28f, 0.4f, 0.28f), 0.0f, I);
    redde _formam_finire(piscina, s, ZEPHYRUM, forma);
}

/* corpus, caput, nasus (facies +z); sine cyclis, ergo membra non
 * movet */
interior constans Statua*
_personam_struere (
    Piscina* piscina)
{
    StatuaStructor* s = statua_structor_creare(piscina);

    statua_structor_gleba(s, statua_structor_materia(s, 196.0f, 84.0f,
        70.0f, FALSUM), stereometria_vector(0.0f, 0.65f, 0.0f),
        stereometria_vector(0.42f, 0.65f, 0.36f), 0.0f, I);
    statua_structor_gleba(s, statua_structor_materia(s, 236.0f, 214.0f,
        190.0f, FALSUM), stereometria_vector(0.0f, 1.55f, 0.0f),
        stereometria_vector(0.4f, 0.4f, 0.38f), 0.0f, II);
    statua_structor_gleba(s, statua_structor_materia(s, 90.0f, 60.0f,
        50.0f, FALSUM), stereometria_vector(0.0f, 1.5f, 0.42f),
        stereometria_vector(0.1f, 0.1f, 0.14f), 0.0f, III);
    redde statua_structor_finire(s);
}

/* ex bibliotheca rerum; NIHIL si deest aut "none" petitur */
interior constans Statua*
_personam_legere (
    constans character* persona,
    constans character* res,
               Piscina* piscina)
{
    BibliothecaRerum bibliotheca;
       StatuaFructus fructus;
           character titulus[CXXVIII];
           character via[BIBLIOTHECA_RERUM_VIA_MAXIMA];

    si (strcmp(persona, "none") == ZEPHYRUM || strlen(persona) > C)
    {
        redde NIHIL;
    }
    (vacuum)bibliotheca_rerum_aperire(&bibliotheca, res[ZEPHYRUM] ? res
        : NIHIL, lectiones_ambitus(BIBLIOTHECA_RERUM_AMBITUS), NIHIL);
    sprintf(titulus, "statuae/%s.glb", persona);
    si (!bibliotheca_rerum_invenire(&bibliotheca,
        BIBLIOTHECA_RERUM_COMMUNIA, titulus, NIHIL, via,
        BIBLIOTHECA_RERUM_VIA_MAXIMA))
    {
        redde NIHIL;
    }
    fructus = statua_glb_legere(filum_legere_totum(via, piscina),
        piscina);
    redde fructus.successus ? fructus.statua : NIHIL;
}

b32
tiro_scaenam_struere (
              TiroScaena* scaena,
      constans character* persona,
      constans character* res,
                 Piscina* piscina)
{
    memset(scaena, ZEPHYRUM, magnitudo(*scaena));
    scaena->persona = _personam_legere(persona, res, piscina);
    si (!scaena->persona)
    {
        scaena->persona = _personam_struere(piscina);
    }
    redde scaena->persona && _aream_struere(piscina, &scaena->area)
        && _lumen_struere(piscina, &scaena->lumen);
}

b32
tiro_scaenae_lusorem_parare (
    constans TiroScaena* scaena,
            MundusLusor* lusor,
                Piscina* piscina)
{
    MundusSolum* solum = mundus_solum_struere(scaena->area.statua,
        piscina);

    si (!solum)
    {
        redde FALSUM;
    }
    mundus_lusor_initiare(lusor, NIHIL);
    mundus_lusor_solum_ponere(lusor, solum);
    lusor->forma          = mundus_forma(scaena->persona, piscina);
    lusor->oculus_liber   = VERUM;
    lusor->oculi_gyrus    = 0.0f;
    lusor->corpus.facies  = FACIES_PRIMA;
    redde mundus_lusor_ponere(lusor, 0.0f, 0.0f);
}

interior vacuum
_formam_addere (
         StatuaLocatae* index,
    constans TiroForma* forma,
                   f32  x,
                   f32  y,
                   f32  z)
{
    StatuaLocata locata;

    memset(&locata, ZEPHYRUM, magnitudo(locata));
    locata.statua    = forma->statua;
    locata.matrices  = forma->matrices;
    locata.locatio   = stereometria_ex_trs(stereometria_vector(x, y, z),
        stereometria_quaternio_identitas(), stereometria_vector(1.0f,
        1.0f, 1.0f));
    (vacuum)statua_locatae_addere(index, &locata);
}

vacuum
tiro_scaenam_implere (
              TiroScaena* scaena,
    constans MundusLusor* lusor,
   constans MundusCorpus* corpus,
      constans TiroLudus* ludus,
                     f32  secundae,
           StatuaLocatae* index,
        StatuaPictrixLux* lux,
                 Piscina* quadri)
{
    StatuaLocata locata;
             i32 k;

    statua_locatae_vacare(index);
    _formam_addere(index, &scaena->area, 0.0f, 0.0f, 0.0f);
    si (mundus_corpus_locare(corpus, &lusor->forma, &locata, quadri))
    {
        (vacuum)statua_locatae_addere(index, &locata);
    }
    lux->scintillae    = scaena->scintillae;
    lux->scintillarum  = ZEPHYRUM;
    per (k = ZEPHYRUM; k < ludus->luminum; k++)
    {
        constans TiroLumen* lumen = &ludus->lumina[k];
           StatuaScintilla* s     =
               &scaena->scintillae[lux->scintillarum];
                       f32 y     = LUMINIS_ALTITUDO + 0.15f
                           * (f32)sin((f64)(secundae * 2.5f + (f32)k));

        si (lumen->captum)
        {
            perge;
        }
        _formam_addere(index, &scaena->lumen, lumen->x, y, lumen->z);
        s->x              = lumen->x;
        s->y              = y;
        s->z              = lumen->z;
        s->radius         = 0.3f;
        s->lux[ZEPHYRUM]  = 1.0f;
        s->lux[I]         = 0.75f;
        s->lux[II]        = 0.25f;
        s->ambitus        = 5.0f;
        lux->scintillarum++;
    }
}
