/* probatio_turres.c - instrumenta belli: trames, propositum, caterva,
 * turres; quodque sine ludo */

#include "latina.h"
#include "caterva.h"
#include "credo.h"
#include "piscina.h"
#include "propositum.h"
#include "pugna.h"
#include "trames.h"
#include "turres.h"
#include <string.h>

nomen structura {
         Pugna pugna;
    PugnaMores mores;
       Caterva caterva;
        Turres turres;
        Trames tramites[II];
} Res;

/* conclave amplum, athleta in angulo longe a viis */
interior Res*
_parare (
    CredoContextus* c)
{
    Res* r = (Res*)piscina_allocare_ordinatum(c->piscina, magnitudo(*r),
        VIII);
    i32 k;

    memset(r, ZEPHYRUM, magnitudo(*r));
    r->mores = pugna_mores_ordinarii();
    pugna_incipere(&r->pugna, &r->mores, 60.0f, 40.0f, I, XI);
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        r->pugna.creaturae[k].adest = FALSUM;
    }
    r->pugna.athletae[ZEPHYRUM].x  = -25.0f;
    r->pugna.athletae[ZEPHYRUM].z  = 18.0f;
    per (k = ZEPHYRUM; k < II; k++)
    {
        trames_incipere(&r->tramites[k], 1.5f);
        (vacuum)trames_addere(&r->tramites[k], 12.0f, k ? 5.0f : -5.0f);
        (vacuum)trames_addere(&r->tramites[k], -12.0f, k ? 5.0f
            : -5.0f);
    }
    caterva_incipere(&r->caterva, VII);
    turres_incipere(&r->turres);
    redde r;
}

interior i32
_vivae (
    constans Pugna* p)
{
    i32 n = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        n += p->creaturae[k].adest ? I : ZEPHYRUM;
    }
    redde n;
}

interior b32
_fere (
    f32 a,
    f32 b)
{
    redde a - b < 0.001f && b - a < 0.001f;
}

interior vacuum
_sectio_trames (
    CredoContextus* c)
{
    Trames t;
       f32 x;
       f32 z;
       f32 d;
       i32 k;

    (vacuum)c;
    trames_incipere(&t, 2.0f);
    CREDO_VERUM(trames_addere(&t, 0.0f, 0.0f));
    CREDO_FALSUM(trames_addere(&t, 0.0f, 0.0f));
    CREDO_VERUM(trames_addere(&t, 10.0f, 0.0f));
    CREDO_VERUM(trames_addere(&t, 10.0f, 5.0f));
    CREDO_VERUM(_fere(trames_longitudo(&t), 15.0f));
    trames_locus(&t, 12.0f, 0.0f, &x, &z);
    CREDO_VERUM(_fere(x, 10.0f) && _fere(z, 2.0f));
    trames_locus(&t, 4.0f, 1.0f, &x, &z);
    CREDO_VERUM(_fere(x, 4.0f) && _fere(z, 2.0f));
    trames_locus(&t, 99.0f, 0.0f, &x, &z);
    CREDO_VERUM(_fere(x, 10.0f) && _fere(z, 5.0f));
    CREDO_VERUM(_fere(trames_proximum(&t, 6.0f, -3.0f, &d), 6.0f));
    CREDO_VERUM(_fere(d, 3.0f));
    CREDO_VERUM(_fere(trames_proximum(&t, -4.0f, 0.0f, NIHIL), 0.0f));
    per (k = III; k < TRAMES_PUNCTA; k++)
    {
        CREDO_VERUM(trames_addere(&t, 10.0f, 5.0f + (f32)k));
    }
    CREDO_FALSUM(trames_addere(&t, 0.0f, 50.0f));
}

interior vacuum
_sectio_propositum (
    CredoContextus* c)
{
    Propositum p;
           i32 k;

    (vacuum)c;
    propositum_incipere(&p, 0.0f, 0.0f, 5.0f, 2.0f, III);
    propositum_ferire(&p, I);
    CREDO_AEQUALIS_S32(p.vita, III);
    propositum_gradi(&p, FALSUM, 0.1f);
    CREDO_VERUM(p.phasis == PROPOSITUM_EXSPECTAT);
    propositum_gradi(&p, propositum_intra(&p, 3.0f, 3.0f), 0.1f);
    CREDO_VERUM(p.eventus == PROPOSITUM_EVENTUS_INCIPIT);
    /* desertum: tempus haeret */
    per (k = ZEPHYRUM; k < C; k++)
    {
        propositum_gradi(&p, FALSUM, 0.1f);
    }
    CREDO_VERUM(p.desertum && _fere(propositum_restat(&p), 2.0f));
    propositum_ferire(&p, V);
    propositum_gradi(&p, VERUM, 0.1f);
    CREDO_VERUM(p.eventus == PROPOSITUM_EVENTUS_CADIT);
    per (k = ZEPHYRUM; k < C && p.phasis != PROPOSITUM_EXSPECTAT; k++)
    {
        propositum_gradi(&p, VERUM, 0.1f);
    }
    CREDO_AEQUALIS_S32(p.vita, III);
    per (k = ZEPHYRUM; k < C && p.phasis != PROPOSITUM_PERACTUM; k++)
    {
        propositum_gradi(&p, VERUM, 0.1f);
    }
    CREDO_VERUM(p.phasis == PROPOSITUM_PERACTUM && k > XIX
        && k < XXV);
    propositum_ferire(&p, C);
    propositum_gradi(&p, FALSUM, 0.1f);
    CREDO_VERUM(p.phasis == PROPOSITUM_PERACTUM);
}

interior vacuum
_catervam_agere (
           Res* r,
           i32  gradus,
    constans CatervaMores* m)
{
    PugnaVoluntas v[PUGNA_ATHLETAE];
              i32 k;

    memset(v, ZEPHYRUM, magnitudo(v));
    per (k = ZEPHYRUM; k < gradus; k++)
    {
        caterva_gradi(&r->caterva, m, r->tramites, II, &r->pugna,
            &r->mores, PUGNA_DT);
        pugna_gradi(&r->pugna, &r->mores, v, PUGNA_DT);
    }
}

/* flumen: summa servatur, finis attingitur, athleta longinquus manet
 * integer */
interior vacuum
_sectio_flumen (
    CredoContextus* c)
{
            Res* r     = _parare(c);
    CatervaMores m     = caterva_mores_ordinarii();
             s32 vita  = r->pugna.athletae[ZEPHYRUM].vita;
             i32 k;

    m.summa  = XX;
    m.mora   = 0.5f;
    per (k = ZEPHYRUM; k < XL; k++)
    {
        _catervam_agere(r, LX, &m);
        CREDO_VERUM(_vivae(&r->pugna) <= XX);
    }
    CREDO_VERUM(r->caterva.emissae > XXX);
    CREDO_VERUM(r->caterva.transierunt > X);
    CREDO_AEQUALIS_S32(r->pugna.athletae[ZEPHYRUM].vita, vita);
}

/* athleta in via: turba eum petit */
interior vacuum
_sectio_petunt (
    CredoContextus* c)
{
            Res* r     = _parare(c);
    CatervaMores m     = caterva_mores_ordinarii();
             s32 vita  = r->pugna.athletae[ZEPHYRUM].vita;

    r->pugna.athletae[ZEPHYRUM].x  = 0.0f;
    r->pugna.athletae[ZEPHYRUM].z  = -5.0f;
    _catervam_agere(r, 2400u, &m);
    CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].vita < vita);
}

interior vacuum
_sectio_esca (
    CredoContextus* c)
{
            Res* r = _parare(c);
    CatervaMores m = caterva_mores_ordinarii();

    r->caterva.esca          = VERUM;
    r->caterva.escae_radius  = 1.0f;
    r->caterva.escae_visus   = 9.0f;
    _catervam_agere(r, 2400u, &m);
    CREDO_VERUM(r->caterva.impegerunt > V);
}

interior i32
_turribus_necare (
    CredoContextus* c,
       TurrisGenus  genus,
               b32  vigil,
               i32* signatura)
{
              Res* r  = _parare(c);
      TurresMores  m  = turres_mores_ordinarii();
    PugnaVoluntas  v[PUGNA_ATHLETAE];
              i32  k;

    memset(v, ZEPHYRUM, magnitudo(v));
    per (k = ZEPHYRUM; k < VI; k++)
    {
        i32 j = pugna_creaturam_addere(&r->pugna, &r->mores,
            PUGNA_SPORA, PUGNA_SPORAE_SCALA, 4.0f + 0.5f * (f32)k,
            0.0f);

        r->pugna.creaturae[j].irata    = VERUM;
        r->pugna.creaturae[j].ducitur  = VERUM;
        r->pugna.creaturae[j].dux_x    = 4.0f;
    }
    CREDO_VERUM(turrim_addere(&r->turres, genus, vigil, 0.0f, 0.0f,
        0.0f));
    per (k = ZEPHYRUM; k < 1200u; k++)
    {
        pugna_gradi(&r->pugna, &r->mores, v, PUGNA_DT);
        turres_gradi(&r->turres, &m, &r->pugna, &r->mores, PUGNA_DT);
    }
    *signatura = turres_signatura(&r->turres);
    redde VI - _vivae(&r->pugna);
}

interior vacuum
_sectio_turres (
    CredoContextus* c)
{
    i32 a;
    i32 b;
    Turres t;
    i32 k;

    CREDO_AEQUALIS_I32(_turribus_necare(c, TURRIS_SIMPLEX, FALSUM, &a),
        ZEPHYRUM);
    CREDO_VERUM(_turribus_necare(c, TURRIS_SIMPLEX, VERUM, &a) > II);
    (vacuum)_turribus_necare(c, TURRIS_SIMPLEX, VERUM, &b);
    CREDO_AEQUALIS_I32(a, b);
    CREDO_VERUM(_turribus_necare(c, TURRIS_DISPLODENS, VERUM, &a)
        > III);
    turres_incipere(&t);
    per (k = ZEPHYRUM; k < TURRES_MAXIMAE; k++)
    {
        CREDO_VERUM(turrim_addere(&t, TURRIS_SIMPLEX, FALSUM, (f32)k,
            0.0f, 0.0f));
    }
    CREDO_FALSUM(turrim_addere(&t, TURRIS_SIMPLEX, FALSUM, 0.0f, 0.0f,
        0.0f));
    CREDO_AEQUALIS_I32(turrim_excitare(&t, 3.2f, 0.0f, 2.0f), III);
    CREDO_VERUM(t.singulae[III].vigil);
    CREDO_VERUM(turrim_excitare(&t, 50.0f, 0.0f, 2.0f) == PUGNA_NEMO);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "trames", _sectio_trames, NIHIL, NIHIL, NIHIL, NIHIL },
    { "propositum", _sectio_propositum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "flumen", _sectio_flumen, NIHIL, NIHIL, NIHIL, NIHIL },
    { "petunt", _sectio_petunt, NIHIL, NIHIL, NIHIL, NIHIL },
    { "esca", _sectio_esca, NIHIL, NIHIL, NIHIL, NIHIL },
    { "turres", _sectio_turres, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("turres", SECTIONES);
}
