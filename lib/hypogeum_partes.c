/* hypogeum_partes.c - vide hypogeum_partes.h */

#include "hypogeum_partes.h"
#include <string.h>

#define DIMIDIUM   (HYPOGEUM_LATUS * HYPOGEUM_QUARTAE / II)
#define DIRECTIONES IV

nomen structura {
    HypogeumPars* partes;
             s32  numerus;
} Series;

s32
hypogeum_ostia_cubiculi (
    constans Hypogeum* solum,
                  s32  cubiculum,
                  b32* latera)
{
    s32 numerus = ZEPHYRUM;
    s32 medium_x;
    s32 medium_z;
    s32 k;

    memset(latera, ZEPHYRUM, DIRECTIONES * magnitudo(*latera));
    hypogeum_medium(solum, cubiculum, &medium_x, &medium_z);
    per (k = ZEPHYRUM; k < solum->ostiorum; k++)
    {
        constans HypogeumOstium* o = &solum->ostia[k];

        si (o->a != cubiculum && o->b != cubiculum)
        {
            perge;
        }
        si (o->z > medium_z)            latera[ZEPHYRUM] = VERUM;
        alioquin si (o->x > medium_x)   latera[I] = VERUM;
        alioquin si (o->z < medium_z)   latera[II] = VERUM;
        alioquin                        latera[III] = VERUM;
        numerus++;
    }
    redde numerus;
}

/* pars data ostio ad +z; @directio eam circumagit */
interior vacuum
_addere (
               Series* s,
    HypogeumParsGenus  genus,
                  s32  directio,
                  s32  x,
                  s32  z,
                  s32  latitudo,
                  s32  profunditas,
                  s32  summum)
{
    HypogeumPars* p = &s->partes[s->numerus++];

    p->genus        = genus;
    p->x            = x;
    p->z            = z;
    p->latitudo     = directio % II ? profunditas : latitudo;
    p->profunditas  = directio % II ? latitudo : profunditas;
    si (directio == I)
    {
        p->x = z;
        p->z = -x;
    }
    alioquin si (directio == II)
    {
        p->x = -x;
        p->z = -z;
    }
    alioquin si (directio == III)
    {
        p->x = -z;
        p->z = x;
    }
    p->imum = genus == HYPOGEUM_PARS_SOLUM || genus
        == HYPOGEUM_PARS_PONS || genus == HYPOGEUM_PARS_PULPITUM
        ? HYPOGEUM_SOLI_IMUM : ZEPHYRUM;
    p->summum = summum;
    si (genus == HYPOGEUM_PARS_MERCES)
    {
        p->imum = summum;
    }
}

interior vacuum
_pontes_addere (
          Series* s,
    constans b32* latera)
{
    s32 k;

    _addere(s, HYPOGEUM_PARS_SOLUM, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM, XVI,
        XVI, ZEPHYRUM);
    per (k = ZEPHYRUM; k < DIRECTIONES; k++)
    {
        si (latera[k])
        {
            _addere(s, HYPOGEUM_PARS_PONS, k, ZEPHYRUM, XIV, VIII, XII,
                ZEPHYRUM);
            /* limen */
            _addere(s, HYPOGEUM_PARS_SOLUM, k, ZEPHYRUM, XXII, XVI, IV,
                ZEPHYRUM);
        }
    }
}

/* limen, pulpita, merces. Ultimum pulpitum mercedem fert */
interior vacuum
_saltum_addere (
    Series* s,
       s32  directio,
       s32  varietas)
{
    /* x, z, latitudo, profunditas, summum; latitudo 0: finis */
    hic_manens constans s32 ITINERA[HYPOGEUM_SALTUS_FORMAE][IV][V] = {
        { { -10, 0, 10, 8, 3 }, { 10, -6, 10, 8, 6 },
          { -10, -17, 12, 10, 6 }, { 0, 0, 0, 0, 0 } },
        { { -12, 0, 6, 6, 0 }, { 4, -6, 6, 6, 3 },
          { 14, -18, 12, 10, 6 }, { 0, 0, 0, 0, 0 } },
        { { -16, 1, 8, 8, 3 }, { -16, -14, 8, 10, 6 },
          { 0, -16, 8, 8, 9 }, { 16, -16, 10, 10, 9 } }
    };
    constans s32 (*iter)[V] = ITINERA[varietas
        % HYPOGEUM_SALTUS_FORMAE];
             s32 signum = varietas < HYPOGEUM_SALTUS_FORMAE ? I : -I;
             s32 k;

    _addere(s, HYPOGEUM_PARS_SOLUM, directio, ZEPHYRUM, XVII,
        II * DIMIDIUM, XIV, ZEPHYRUM);
    per (k = ZEPHYRUM; k < IV && iter[k][II] > ZEPHYRUM; k++)
    {
        _addere(s, HYPOGEUM_PARS_PULPITUM, directio,
            signum * iter[k][ZEPHYRUM], iter[k][I], iter[k][II],
            iter[k][III], iter[k][IV]);
    }
    k--;
    _addere(s, HYPOGEUM_PARS_MERCES, directio,
        signum * iter[k][ZEPHYRUM], iter[k][I], IV, IV, iter[k][IV]);
}

interior vacuum
_formam_addere (
                      Series* s,
    constans HypogeumCubiculum* c)
{
    s32 k;

    si (c->forma == HYPOGEUM_COLUMNATA)
    {
        per (k = ZEPHYRUM; k < IV; k++)
        {
            _addere(s, HYPOGEUM_PARS_COLUMNA, ZEPHYRUM,
                k % II ? XII : -XII, k / II ? XII : -XII, IV, IV,
                HYPOGEUM_MOLIS_SUMMUM);
        }
    }
    alioquin si (c->forma == HYPOGEUM_ANGUSTA)
    {
        _addere(s, HYPOGEUM_PARS_MOLES, c->varietas, -XVIII, ZEPHYRUM,
            XII, II * DIMIDIUM, HYPOGEUM_MOLIS_SUMMUM);
        _addere(s, HYPOGEUM_PARS_MOLES, c->varietas, XVIII, ZEPHYRUM,
            XII, II * DIMIDIUM, HYPOGEUM_MOLIS_SUMMUM);
    }
    alioquin si (c->forma == HYPOGEUM_PULPITA)
    {
        s32 x = c->varietas ? XVI : -XVI;

        _addere(s, HYPOGEUM_PARS_PULPITUM, ZEPHYRUM, x, -XVI, XII, XII,
            VI);
        _addere(s, HYPOGEUM_PARS_PULPITUM, ZEPHYRUM, -x, XVI, XII, XII,
            III);
    }
}

/* bina prima cuiusque ordinis iuxta stant: alterum alterum accendit.
 * Ab axibus ostiorum remota */
interior vacuum
_dolia_addere (
                        Series* s,
    constans HypogeumCubiculum* c)
{
    hic_manens constans s32 LOCI[IV][IV][II] = {
        { { -13, -11 }, { -9, -14 }, { 12, 12 }, { 11, -12 } },
        { { -7, -13 }, { -13, -7 }, { 13, 7 }, { 7, -13 } },
        { { -9, -7 }, { 9, -11 }, { -9, 9 }, { 9, 11 } },
        { { -14, -15 }, { -10, -12 }, { 14, 15 }, { 10, 12 } }
    };
    s32 k;

    si (c->forma >= HYPOGEUM_PONTES)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < c->dolia; k++)
    {
        constans s32* locus = LOCI[c->forma][(c->dolii_locus + k)
            % IV];
                 s32 signum = c->forma == HYPOGEUM_PULPITA
                     && !c->varietas ? -I : I;

        _addere(s, HYPOGEUM_PARS_DOLIUM, c->forma == HYPOGEUM_ANGUSTA
            ? c->varietas : ZEPHYRUM, signum * locus[ZEPHYRUM],
            locus[I], IV, IV, IV);
    }
}

s32
hypogeum_partes (
    constans Hypogeum* solum,
                  s32  cubiculum,
         HypogeumPars* exitus)
{
    constans HypogeumCubiculum* c = &solum->cubicula[cubiculum];
                        Series  s;
                           b32  latera[DIRECTIONES];
                           s32  directio = ZEPHYRUM;

    s.partes   = exitus;
    s.numerus  = ZEPHYRUM;
    (vacuum)hypogeum_ostia_cubiculi(solum, cubiculum, latera);
    si (c->munus == HYPOGEUM_SALTUS)
    {
        dum (directio < III && !latera[directio])
        {
            directio++;
        }
        _saltum_addere(&s, directio, c->varietas);
        redde s.numerus;
    }
    si (c->forma == HYPOGEUM_PONTES)
    {
        _pontes_addere(&s, latera);
        redde s.numerus;
    }
    _addere(&s, HYPOGEUM_PARS_SOLUM, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM,
        II * DIMIDIUM, II * DIMIDIUM, ZEPHYRUM);
    _formam_addere(&s, c);
    _dolia_addere(&s, c);
    si (c->munus == HYPOGEUM_SACELLUM)
    {
        _addere(&s, HYPOGEUM_PARS_ARA, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM,
            VIII, VI, IV);
    }
    si (c->munus == HYPOGEUM_THESAURUS)
    {
        _addere(&s, HYPOGEUM_PARS_ARCA, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM,
            VI, IV, IV);
    }
    redde s.numerus;
}
