/* ambulator_nexus_oves.c - vide ambulator_nexus_oves.h */

#include "ambulator_nexus_oves.h"
#include "ambulator_cursus.h"
#include "ambulator_optiones.h"
#include "statua_glb.h"
#include "statuae_repositorium.h"
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

/* oves: scala ad formam personae (alta II) relata; radius circa
 * personam intra quem greges vivunt */
#define OVIS_SCALA           0.55f
#define OVIUM_RADIUS         90.0f

hic_manens constans OptioLudi OPTIONES[] = {
    { "-oves", OPTIO_LONGUS,
      offsetof(OptionesOvium, oves),
      "0", "2", "1", "N",
      "flocks of sheep; 2: many" }
};

OptionesPars
ambulator_nexus_oves_optiones (
    OptionesOvium* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    pars.titulus  = "Sheep";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

interior s32
_ovis_cyclus (
                Cursus* cursus,
    constans character* titulus)
{
    chorda t = chorda_ex_literis(titulus, cursus->piscina);
       i32 k;

    per (k = ZEPHYRUM; k < cursus->oves.statua->cyclorum; k++)
    {
        si (chorda_aequalis(cursus->oves.statua->cycli[k].titulus, t))
        {
            redde (s32)k;
        }
    }
    redde -I;
}

/* grex domum habet in campo: non in aqua, non in silva densa, non
 * in clivo arduo aut saxeto, non iuxta formas petrae */
interior b32
_locus_ovibus_aptus (
    vacuum* contextus,
       f32  x,
       f32  z)
{
           constans Cursus* cursus  = (constans Cursus*)contextus;
    constans TerrenumRegio* r       = &cursus->oves.regio;

    redde terrenum_altitudo(r, x, z) > r->aqua + 0.6f
        && terrenum_silva(r, x, z) < 0.35f
        && terrenum_saxetum(r, x, z) < 0.5f
        && terrenum_clivus(r, x, z) < 0.45f
        && (!r->nudum || r->nudum(r->nudi_datum, x, z)
            > cursus->constitutio.oves.radius_gregis);
}

/* mores ex tabula communi; MENSURA (-oves 2): grex plenus in omni
 * cella parva */
interior GrexMores
_mores_ovium (
    constans Cursus* cursus)
{
    GrexMores mores = cursus->constitutio.oves;

    si (cursus->oves.plenae)
    {
        mores.frequentia     = 1.0f;
        mores.spatium_sedis  = 30.0f;
        mores.minima         = XII;
        mores.maxima         = XII;
    }
    redde mores;
}

vacuum
ambulator_nexus_oves_parare (
                   Cursus* cursus,
        constans Optiones* optiones,
    constans TerrenumRegio* regio)
{
       GrexMores mores;
          chorda titulus = chorda_ex_literis("sheep",
              cursus->piscina);
          chorda  octeti;
   StatuaFructus  f;
             Xar* index;
             b32  inventum = FALSUM;
             i32  k;

    si (optiones->oves.oves <= ZEPHYRUM || !cursus->volumen)
    {
        redde;
    }
    index = statuae_enumerare(cursus->volumen, cursus->piscina);
    per (k = ZEPHYRUM; index && k < xar_numerus(index); k++)
    {
        StatuaeInscriptio* x = (StatuaeInscriptio*)xar_obtinere(index,
            k);

        si (!chorda_aequalis(x->titulus, titulus))
        {
            perge;
        }
        octeti = volumen_massam_promere(cursus->volumen,
            x->sigillum_hex, cursus->piscina, &inventum);
        si (!inventum)
        {
            frange;
        }
        f = statua_glb_legere(octeti, cursus->piscina);
        si (f.successus)
        {
            cursus->oves.statua = f.statua;
        }
        frange;
    }
    si (!cursus->oves.statua)
    {
        imprimere("ambulator: oves: statua 'sheep' in volumine"
            " deest\n");
        redde;
    }
    cursus->oves.forma = mundus_forma(cursus->oves.statua,
        cursus->piscina);
    cursus->oves.matrices = (StereometriaMatrix*)piscina_allocare(
        cursus->piscina, (memoriae_index)GREX_ANIMALIA_MAXIMA
            * ((memoriae_index)cursus->oves.statua->nodorum + I)
            * magnitudo(StereometriaMatrix));
    cursus->oves.cycli[GREX_LATET]     = -I;
    cursus->oves.cycli[GREX_STAT]      = _ovis_cyclus(cursus, "idle");
    cursus->oves.cycli[GREX_PASCITUR]  = _ovis_cyclus(cursus, "graze");
    cursus->oves.cycli[GREX_AMBULAT]   = _ovis_cyclus(cursus, "walk");
    cursus->oves.cycli[GREX_BIBIT]     = _ovis_cyclus(cursus, "graze");
    cursus->oves.cycli[GREX_FUGIT]     = _ovis_cyclus(cursus, "run");

    cursus->oves.plenae  = optiones->oves.oves >= II;
    mores                = _mores_ovium(cursus);
    cursus->oves.regio   = *regio;
    cursus->oves.greges         = grex_creare(cursus->piscina,
        (i32)optiones->terrenum.semen, &mores);
}

b32
ambulator_nexus_oves_curare (
    Cursus* cursus,
       s64  ms)
{
    constans MundusLatusMontatio* m        = &cursus->ambulator.latus;
                             i32  numerus  = ZEPHYRUM;

    si (!cursus->oves.greges || !ambulator_in_terra(cursus))
    {
        redde FALSUM;
    }
    cursus->oves.mora -= ms;
    si (cursus->oves.mora <= ZEPHYRUM)
    {
        (vacuum)grex_curare(cursus->oves.greges, m->lusor.corpus.x,
            m->lusor.corpus.z,
            OVIUM_RADIUS, _locus_ovibus_aptus, cursus);
        cursus->oves.mora = M;
    }
    grex_gradus(cursus->oves.greges,
        terrenum_tesserae_solum(cursus->terra.tesserae),
        (f32)ms / 1000.0f, VERUM, m->lusor.corpus.x, m->lusor.corpus.z,
        cursus->horologium ? cursus->hora : -1.0f);
    (vacuum)grex_animalia(cursus->oves.greges, &numerus);
    redde numerus > ZEPHYRUM;
}

i32
ambulator_nexus_oves_locare (
          Cursus* cursus,
    StatuaLocata* locatae,
             i32  capacitas)
{
    constans GrexAnimal* a;
                    i32  numerus  = ZEPHYRUM;
                    i32  n        = ZEPHYRUM;
                    i32  k;
                    f32  scala;

    si (!cursus->oves.greges)
    {
        redde ZEPHYRUM;
    }
    a      = grex_animalia(cursus->oves.greges, &numerus);
    scala  = cursus->oves.forma.scala * OVIS_SCALA;
    per (k = ZEPHYRUM; k < numerus && n < capacitas; k++)
    {
        StereometriaMatrix* matrices;
     StereometriaQuaternio  rotatio;
                       f32  dimidium;

        si (a[k].status == GREX_LATET)
        {
            perge;
        }
        matrices = cursus->oves.matrices + (memoriae_index)n
            * ((memoriae_index)cursus->oves.statua->nodorum + I);
        /* quaeque ovis in cyclo suo alibi est */
        statua_positura(cursus->oves.statua,
            cursus->oves.cycli[a[k].status],
            a[k].tempus + (f32)(a[k].index * VII + a[k].grex * III)
                * 0.37f, matrices);
        dimidium             = a[k].gyrus * STEREOMETRIA_PI / 360.0f;
        rotatio.x            = 0.0f;
        rotatio.y            = (f32)sin((f64)dimidium);
        rotatio.z            = 0.0f;
        rotatio.w            = (f32)cos((f64)dimidium);
        locatae[n].statua    = cursus->oves.statua;
        locatae[n].matrices  = matrices;
        locatae[n].sphaerae  = NIHIL;
        locatae[n].locatio   = stereometria_multiplicare(
            stereometria_ex_trs(
                stereometria_vector(a[k].x, a[k].y, a[k].z), rotatio,
                stereometria_vector(scala, scala, scala)),
            stereometria_translatio(stereometria_vector(
                -cursus->oves.forma.medium_x, -cursus->oves.forma.imum,
                -cursus->oves.forma.medium_z)));
        n++;
    }
    cursus->oves.pictae = n;
    si (n > cursus->oves.maximae)
    {
        cursus->oves.maximae = n;
    }
    redde n;
}

vacuum
ambulator_nexus_oves_mores_ponere (
    Cursus* cursus)
{
    si (cursus->constitutio.oves_mutatae && cursus->oves.greges)
    {
        GrexMores mores = _mores_ovium(cursus);

        grex_mores_ponere(cursus->oves.greges, &mores);
        cursus->oves.mora = ZEPHYRUM;
    }
}

vacuum
ambulator_nexus_oves_notare (
    constans Cursus* cursus)
{
    i32 numerus = ZEPHYRUM;

    si (!cursus->oves.greges)
    {
        redde;
    }
    (vacuum)grex_animalia(cursus->oves.greges, &numerus);
    imprimere("ambulator: oves: greges %u, animalia %u, picta"
        " quadro ultimo %u, maxime %u\n",
        (insignatus integer)grex_greges(cursus->oves.greges),
        (insignatus integer)numerus,
        (insignatus integer)cursus->oves.pictae,
        (insignatus integer)cursus->oves.maximae);
    per (numerus = ZEPHYRUM;
        numerus < grex_greges(cursus->oves.greges); numerus++)
    {
        f32 x = 0.0f;
        f32 z = 0.0f;

        (vacuum)grex_centrum(cursus->oves.greges, numerus, &x, &z,
            NIHIL, NIHIL);
        imprimere("ambulator: oves: grex %u circa %.0f,%.0f\n",
            (insignatus integer)numerus, (f64)x, (f64)z);
    }
}
