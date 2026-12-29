/* mundi_vestigia.c - vide mundi_vestigia.h */

#include "mundi_vestigia.h"
#include "ambulator_silva.h"
#include "castella.h"
#include "castella_situs.h"
#include "castella_terra.h"
#include "genitor_turris.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include "gramen.h"
#include "muri.h"
#include "orbis.h"
#include "orbis_flumen.h"
#include "orbis_terrenum.h"
#include "piscina.h"
#include "statua.h"
#include "terrenum.h"
#include "terrenum_moles.h"
#include "terrenum_statua.h"
#include <stdio.h>
#include <string.h>

#define FENESTRA_ORBIS     XCVI
#define PUNCTA_TERRAE      XCVI
#define RES_LATUS          CXXVIII
#define CAMPUS_SITUUM      IV
#define SEMINA_CASTELLI    XII
#define SEMINA_MURORUM     III
#define SEMINA_REI         IV
#define AETAS_CASTELLI     X
#define VESTIGII_PISCINA   ((memoriae_index)(IV * M * M))

/* friatio dum colligitur */
nomen structura {
     constans MundiVestigiorumAuditor* auditor;
                       MundiVestigium  vestigium;
} Friatio;

hic_manens constans character* PLAGAE[] = { "pinetum", "palus" };

hic_manens constans character* GENERA[] = {
    "anulus", "promunturium", "rupes", "litus", "specula"
};


/* ==================================================
 * Friatio
 * ================================================== */

interior vacuum
_incipere (
                             Friatio* f,
    constans MundiVestigiorumAuditor* auditor,
                  constans character* pars,
                  constans character* titulus,
                                 i32  semen,
                  constans character* quid)
{
    memset(f, ZEPHYRUM, magnitudo(*f));
    f->auditor            = auditor;
    f->vestigium.friatio  = ((i64)0xCBF29CE4UL << XXXII)
        | (i64)0x84222325UL;
    sprintf(f->vestigium.clavis, "%.12s/%.20s/%u/%.16s", pars, titulus,
        (insignatus integer)semen, quid);
}

interior vacuum
_bita (
    Friatio* f,
        i64  bita,
        i32  octeti)
{
    constans i64 PRIMUS = ((i64)0x100UL << XXXII) | (i64)0x1B3UL;
             i32 k;

    si (f->auditor->valor)
    {
        f->auditor->valor(f->auditor->datum, f->vestigium.clavis,
            f->vestigium.numerus, bita);
    }
    per (k = ZEPHYRUM; k < octeti; k++)
    {
        f->vestigium.friatio ^= (bita >> (VIII * k)) & (i64)0xFFUL;
        f->vestigium.friatio *= PRIMUS;
    }
    f->vestigium.numerus++;
}

interior vacuum
_integer (
    Friatio* f,
        s32  valor)
{
    _bita(f, (i64)(i32)valor, IV);
}

interior vacuum
_fluitans (
    Friatio* f,
        f32  valor)
{
    i32 bita;

    memcpy(&bita, &valor, magnitudo(bita));
    _bita(f, (i64)bita, IV);
}

interior vacuum
_duplex (
    Friatio* f,
        f64  valor)
{
    i64 bita;

    memcpy(&bita, &valor, magnitudo(bita));
    _bita(f, bita, VIII);
}

interior vacuum
_finire (
    Friatio* f)
{
    f->auditor->vestigium(f->auditor->datum, &f->vestigium);
}


/* ==================================================
 * Statuae
 * ================================================== */

/* numeri: quot triangula, qui indices; figura: loca verticum;
 * facies: normales, coordinatae, colores; textura: pixela */
interior vacuum
_statuam_friare (
    constans MundiVestigiorumAuditor* auditor,
                  constans character* pars,
                  constans character* titulus,
                                 i32  semen,
                     constans Statua* s)
{
    Friatio f;
        i32 k;
        i32 m;

    _incipere(&f, auditor, pars, titulus, semen, "numeri");
    _integer(&f, (s32)s->verticum);
    _integer(&f, (s32)s->indicum);
    _integer(&f, (s32)s->partium);
    per (k = ZEPHYRUM; k < s->indicum; k++)
    {
        _integer(&f, (s32)s->indices[k]);
    }
    _finire(&f);

    _incipere(&f, auditor, pars, titulus, semen, "figura");
    per (k = ZEPHYRUM; k < s->verticum * III; k++)
    {
        _fluitans(&f, s->positiones[k]);
    }
    _finire(&f);

    _incipere(&f, auditor, pars, titulus, semen, "facies");
    per (k = ZEPHYRUM; s->normales && k < s->verticum * III; k++)
    {
        _fluitans(&f, s->normales[k]);
    }
    per (k = ZEPHYRUM; s->coordinatae && k < s->verticum * II; k++)
    {
        _fluitans(&f, s->coordinatae[k]);
    }
    per (k = ZEPHYRUM; k < s->materiarum; k++)
    {
        per (m = ZEPHYRUM; m < IV; m++)
        {
            _fluitans(&f, s->materiae[k].color[m]);
        }
    }
    _finire(&f);

    _incipere(&f, auditor, pars, titulus, semen, "textura");
    per (k = ZEPHYRUM; k < s->texturarum; k++)
    {
         constans Imago* imago  = &s->texturae[k];
                    i32  n;

        n = imago->latitudo * imago->altitudo * IV;
        per (m = ZEPHYRUM; imago->pixela && m < n; m++)
        {
            _bita(&f, (i64)imago->pixela[m], I);
        }
    }
    _finire(&f);
}


/* ==================================================
 * Sectiones
 * ================================================== */

interior b32
_orbem (
                             Piscina* piscina,
    constans MundiVestigiorumAuditor* auditor)
{
    OrbisMundus  mundus = orbis_mundus(VII);
      OrbisAqua* aqua;
     OrbisSolum* solum;
     OrbisLibra* libra;
   OrbisFlumina* flumina;
        Friatio  f;
            s32  k;
            s32  n = FENESTRA_ORBIS * FENESTRA_ORBIS;

    aqua = orbis_aquam_computare(piscina, &mundus, -FENESTRA_ORBIS / II,
        -FENESTRA_ORBIS / II, FENESTRA_ORBIS);
    si (!aqua)
    {
        redde FALSUM;
    }
    solum    = orbis_solum_computare(piscina, &mundus, aqua);
    libra    = orbis_libram_computare(piscina, aqua, solum);
    flumina  = orbis_flumina_computare(piscina, &mundus, aqua);
    si (!solum || !libra || !flumina)
    {
        redde FALSUM;
    }

    _incipere(&f, auditor, "orbis", "aqua", VII, "integri");
    per (k = ZEPHYRUM; k < n; k++)
    {
        _integer(&f, aqua->altitudo[k]);
        _integer(&f, aqua->aqua[k]);
        _integer(&f, aqua->area[k]);
        _integer(&f, aqua->lacus[k]);
    }
    _finire(&f);

    _incipere(&f, auditor, "orbis", "plagae", VII, "integri");
    per (k = ZEPHYRUM; k < n; k++)
    {
        _integer(&f, (s32)solum->plaga[k]);
        _integer(&f, solum->calor[k]);
        _integer(&f, solum->umor[k]);
        _integer(&f, libra->libra[k]);
    }
    _finire(&f);

    _incipere(&f, auditor, "orbis", "flumina", VII, "integri");
    per (k = ZEPHYRUM; k < flumina->punctorum; k++)
    {
        _integer(&f, flumina->puncta[k].x);
        _integer(&f, flumina->puncta[k].z);
        _integer(&f, flumina->puncta[k].libra);
        _integer(&f, flumina->puncta[k].latitudo);
        _integer(&f, flumina->puncta[k].lapsus);
    }
    _finire(&f);
    redde VERUM;
}

interior vacuum
_regionem_friare (
    constans MundiVestigiorumAuditor* auditor,
                  constans character* titulus,
                                 i32  semen,
              constans TerrenumRegio* regio)
{
        Friatio f;
        Friatio g;
    TerrenumRes res;
            s32 j;
            s32 k;
            i32 m;

    _incipere(&f, auditor, "terra", titulus, semen, "altitudo");
    _incipere(&g, auditor, "terra", titulus, semen, "color");
    per (j = ZEPHYRUM; j < PUNCTA_TERRAE; j++)
    {
        per (k = ZEPHYRUM; k < PUNCTA_TERRAE; k++)
        {
            f32 x = (f32)(k - PUNCTA_TERRAE / II) * 7.25f;
            f32 z = (f32)(j - PUNCTA_TERRAE / II) * 7.25f;
            f32 rgb[III];

            _fluitans(&f, terrenum_altitudo(regio, x, z));
            terrenum_color_soli(regio, x, z, rgb);
            per (m = ZEPHYRUM; m < III; m++)
            {
                _fluitans(&g, rgb[m]);
            }
        }
    }
    _finire(&f);
    _finire(&g);

    /* res sparsae: quid natum sit, deinde ubi et quantum */
    _incipere(&f, auditor, "terra", titulus, semen, "res_genera");
    _incipere(&g, auditor, "terra", titulus, semen, "res_loca");
    per (j = -RES_LATUS / II; j < RES_LATUS / II; j++)
    {
        per (k = -RES_LATUS / II; k < RES_LATUS / II; k++)
        {
            si (!terrenum_res_cellae(regio, k, j, &res))
            {
                _integer(&f, -I);
                perge;
            }
            _integer(&f, (s32)(res.genus * C + (res.genus
                == TERRENUM_RES_ARBOR ? res.arbor : ZEPHYRUM)));
            _fluitans(&g, res.x);
            _fluitans(&g, res.z);
            _fluitans(&g, res.scala);
        }
    }
    _finire(&f);
    _finire(&g);
}

interior b32
_terram (
                             Piscina* piscina,
    constans MundiVestigiorumAuditor* auditor)
{
    TerrenumRegio regio;
      OrbisMundus mundus = orbis_mundus(VII);
              i32 plaga;
              i32 semen;

    per (plaga = ZEPHYRUM; plaga < TERRENUM_PLAGAE_NUMERUS; plaga++)
    {
        per (semen = VII; semen <= IX; semen++)
        {
            regio = ambulator_regio(semen, plaga);
            _regionem_friare(auditor, PLAGAE[plaga], semen, &regio);
        }
    }
    mundus.formula.insulae_latus = LXIV;
    regio = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
    si (!orbis_terrenum_parare(piscina, &mundus, LXIV, &regio, NIHIL))
    {
        redde FALSUM;
    }
    _regionem_friare(auditor, "insula", VII, &regio);
    redde VERUM;
}

/* quod terra ut statua fit: solum cum rebus, gramen, crusta rupis */
interior b32
_faciem_terrae (
                             Piscina* piscina,
    constans MundiVestigiorumAuditor* auditor)
{
    TerrenumMolesReticulum reticulum;
             TerrenumRegio regio;
               GramenMores mores = gramen_mores_ordinarii();
                   Friatio f;
                       i32 plaga;
                       i32 k;

    per (plaga = ZEPHYRUM; plaga < TERRENUM_PLAGAE_NUMERUS; plaga++)
    {
        Statua* solum;
        Statua* gramen;

        regio = ambulator_regio(VII, plaga);
        solum = terrenum_statuam_struere(&regio, 64.0f, -64.0f, 64.0f,
            1.0f, piscina);
        si (!solum)
        {
            redde FALSUM;
        }
        _statuam_friare(auditor, "solum", PLAGAE[plaga], VII, solum);
        gramen = solum->texturarum > ZEPHYRUM
            ? gramen_tesseram_struere(&regio, 64.0f, -64.0f, 32.0f,
                1.0f, &mores, &solum->texturae[ZEPHYRUM], piscina,
                NIHIL)
            : NIHIL;
        si (gramen)
        {
            /* textura eadem est ac soli: iam friata */
            gramen->texturarum = ZEPHYRUM;
            _statuam_friare(auditor, "gramen", PLAGAE[plaga], VII,
                gramen);
        }
        si (!terrenum_molem_struere(&regio, 64.0f, -64.0f, 64.0f, NIHIL,
                piscina, &reticulum))
        {
            redde FALSUM;
        }
        _incipere(&f, auditor, "rupes", PLAGAE[plaga], VII, "numeri");
        _integer(&f, (s32)reticulum.triangula);
        _integer(&f, (s32)reticulum.cellulae);
        _finire(&f);
        _incipere(&f, auditor, "rupes", PLAGAE[plaga], VII, "figura");
        per (k = ZEPHYRUM; k < reticulum.triangula * III; k++)
        {
            _fluitans(&f, reticulum.anguli[k].x);
            _fluitans(&f, reticulum.anguli[k].y);
            _fluitans(&f, reticulum.anguli[k].z);
        }
        _finire(&f);
    }
    redde VERUM;
}

interior b32
_situs (
                             Piscina* piscina,
    constans MundiVestigiorumAuditor* auditor)
{
    TerrenumRegio regio;
    CastellaSitus situs;
          Friatio f;
          Friatio g;
              i32 plaga;
              i32 semen;
              s32 a;
              s32 b;

    (vacuum)piscina;
    per (plaga = ZEPHYRUM; plaga < TERRENUM_PLAGAE_NUMERUS; plaga++)
    {
        per (semen = VII; semen <= VIII; semen++)
        {
            regio = ambulator_regio(semen, plaga);
            _incipere(&f, auditor, "situs", PLAGAE[plaga], semen,
                "genera");
            _incipere(&g, auditor, "situs", PLAGAE[plaga], semen,
                "loca");
            per (b = -CAMPUS_SITUUM; b < CAMPUS_SITUUM; b++)
            {
                per (a = -CAMPUS_SITUUM; a < CAMPUS_SITUUM; a++)
                {
                    b32 adest = castella_situs_quaerere(&regio, NIHIL,
                        a, b, &situs);

                    _integer(&f, (s32)adest);
                    _integer(&f, adest ? situs.genus : -I);
                    _integer(&f, adest ? (s32)situs.semen : -I);
                    _integer(&f, adest ? situs.aetas : -I);
                    _fluitans(&g, adest ? situs.x : 0.0f);
                    _fluitans(&g, adest ? situs.z : 0.0f);
                    _fluitans(&g, adest ? situs.basis : 0.0f);
                    _fluitans(&g, adest ? situs.discrepantia : 0.0f);
                }
            }
            _finire(&f);
            _finire(&g);
        }
    }
    redde VERUM;
}

/* castellum in humo sua (sine terra): consilium, muri, ruina */
interior b32
_castellum_friare (
                             Piscina* piscina,
    constans MundiVestigiorumAuditor* auditor,
                                 s32  genus,
                                 i32  semen)
{
    CastellaPraecepta  praecepta = castella_praecepta_ordinaria();
            Castellum* c;
              Friatio  f;
              Friatio  g;
              Friatio  h;
                  s32  k;
                  s32  m;
                  s32  n;

    praecepta.genus  = genus;
    praecepta.semen  = semen;
    c                = castella_struere(piscina, &praecepta);
    si (!c)
    {
        redde FALSUM;
    }
    _incipere(&f, auditor, "castella", GENERA[genus], semen,
        "consilium");
    _incipere(&g, auditor, "castella", GENERA[genus], semen, "muri");
    _incipere(&h, auditor, "castella", GENERA[genus], semen, "ruina");
    _duplex(&f, c->porta_x);
    _duplex(&f, c->porta_z);
    per (k = ZEPHYRUM; k < c->opera_numerus; k++)
    {
        constans MuriConsilium* consilium  = &c->opera[k].consilium;
                         Murus* murus      = c->opera[k].murus;

        per (m = ZEPHYRUM; m < consilium->vertices_numerus; m++)
        {
            _duplex(&f, consilium->vertices[m].x);
            _duplex(&f, consilium->vertices[m].z);
            _duplex(&f, consilium->vertices[m].radius);
        }
        _integer(&g, consilium->vertices_numerus);
        _integer(&g, murus->loci);
        _integer(&g, murus->ordines);
        n = murus->loci * murus->ordines * MURI_STRATA;
        per (m = ZEPHYRUM; m < n; m++)
        {
            _bita(&g, (i64)murus->genera[m], I);
            _bita(&g, (i64)murus->status[m], I);
        }
        si (!muri_incipere(murus))
        {
            redde FALSUM;
        }
        per (m = ZEPHYRUM; m < AETAS_CASTELLI; m++)
        {
            (vacuum)muri_aetatem_agere(murus);
        }
        _integer(&h, (s32)muri_digestum(murus));
    }
    _finire(&f);
    _finire(&g);
    _finire(&h);
    redde VERUM;
}

interior b32
_castella (
                             Piscina* piscina,
    constans MundiVestigiorumAuditor* auditor)
{
    s32 genus;
    i32 semen;

    per (genus = CASTELLA_ANULUS; genus <= CASTELLA_SPECULA; genus++)
    {
        per (semen = I; semen <= SEMINA_CASTELLI; semen++)
        {
            si (!_castellum_friare(piscina, auditor, genus, semen))
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* castellum in TERRA positum et pictum: triangula murorum */
interior b32
_muros (
                             Piscina* piscina,
    constans MundiVestigiorumAuditor* auditor)
{
    CastellaTerraPraecepta praecepta
        = castella_terra_praecepta_ordinaria();
             TerrenumRegio  regio;
             CastellaTerra* terra;
                 character  titulus[XXXII];
                       s32  genus;
                       i32  semen;
                       s32  k;

    praecepta.aetas = AETAS_CASTELLI;
    per (genus = CASTELLA_ANULUS; genus <= CASTELLA_SPECULA; genus++)
    {
        per (semen = I; semen <= SEMINA_MURORUM; semen++)
        {
            regio = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
            praecepta.praecepta.genus = genus;
            praecepta.praecepta.semen = semen;
            terra = castella_terra_ponere(piscina, &praecepta, &regio,
                200.0f, -140.0f);
            si (!terra)
            {
                redde FALSUM;
            }
            per (k = ZEPHYRUM; k < terra->numerus; k++)
            {
                si (terra->picturae[k])
                {
                    sprintf(titulus, "%s_%d", GENERA[genus],
                        (integer)k);
                    _statuam_friare(auditor, "murus", titulus, semen,
                        terra->picturae[k]);
                }
            }
        }
    }
    redde VERUM;
}

interior b32
_res (
                             Piscina* piscina,
    constans MundiVestigiorumAuditor* auditor)
{
         Genitores index;
    GenitorPetitio petitio;
               i32 k;
               i32 semen;

    (vacuum)piscina;
    genitores_initiare(&index);
    si (   !genitores_ordinarios_addere(&index)
        || !genitores_addere(&index, genitor_turris()))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < genitores_numerus(&index); k++)
    {
        constans Genitor* genitor = genitores_obtinere(&index, k);

        genitor_petitio_ordinaria(genitor, &petitio);
        per (semen = I; semen <= SEMINA_REI; semen++)
        {
            Piscina* propria = piscina_generare_dynamicum(
                "vestigia_rei", VESTIGII_PISCINA);
             Statua* statua;

            petitio.semen  = semen;
            statua         = propria
                ? genitor_gignere(genitor, &petitio, propria) : NIHIL;
            si (statua)
            {
                _statuam_friare(auditor, "res", genitor->titulus, semen,
                    statua);
            }
            si (propria)
            {
                piscina_destruere(propria);
            }
            si (!statua)
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}


/* ==================================================
 * Index sectionum
 * ================================================== */

nomen structura {
    constans character* titulus;
    b32 (*computare)(
                                 Piscina* piscina,
        constans MundiVestigiorumAuditor* auditor);
} Sectio;

hic_manens constans Sectio SECTIONES[] = {
    { "orbis", _orbem },
    { "terra", _terram },
    { "facies", _faciem_terrae },
    { "situs", _situs },
    { "castella", _castella },
    { "muri", _muros },
    { "res", _res }
};

#define SECTIONUM ((i32)(magnitudo(SECTIONES) \
    / magnitudo(SECTIONES[ZEPHYRUM])))

constans character*
mundi_vestigiorum_sectio (
    i32 index)
{
    redde index < SECTIONUM ? SECTIONES[index].titulus : NIHIL;
}

b32
mundi_vestigia_computare (
                  constans character* sectio,
    constans MundiVestigiorumAuditor* auditor)
{
    b32 inventa  = FALSUM;
    b32 bene     = VERUM;
    i32 k;

    si (!auditor || !auditor->vestigium)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < SECTIONUM; k++)
    {
        Piscina* piscina;

        si (sectio && strcmp(sectio, SECTIONES[k].titulus) != ZEPHYRUM)
        {
            perge;
        }
        inventa  = VERUM;
        piscina  = piscina_generare_dynamicum("vestigia_mundi",
            VESTIGII_PISCINA);
        si (!piscina)
        {
            redde FALSUM;
        }
        bene = SECTIONES[k].computare(piscina, auditor) && bene;
        piscina_destruere(piscina);
    }
    redde inventa && bene;
}
