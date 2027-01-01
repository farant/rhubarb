/* probatio_antra_patent.c - OMNE os antri patet: nulla petra (granitum,
 * schistus, tofus, moles soluta) in porta aut in via ante eam stat.
 * Mundus idem ac in ambulatore (tools/ambulator.c, _terrenum_parare) */
#include "latina.h"
#include "credo.h"
#include "ambulator_sedes.h"
#include "ambulator_silva.h"
#include "ambulator_graniti.h"
#include "ambulator_schisti.h"
#include "antrum.h"
#include "castella_loca.h"
#include "orbis_terrenum.h"
#include "piscina.h"
#include "terrenum_hedera.h"
#include "terrenum_moles.h"
#include "terrenum_petra.h"
#include "terrenum_tofus.h"
#include "terrenum_tofi_solum.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define TESSERA        32.0f
#define GRADUS_SUMMUS  0.75f   /* altius persona non ascendit */
#define PORTAE_FINIS   2.0f    /* a limine foras: porta, ultra via */
/* planum nigrum portae (antrum_statua.c) */
#define TENEBRAE       -0.34f
#define VIAE_DIMIDIUM  1.2f
#define VIAE_FINIS     9.0f
#define SOLUTAE_FINIS  6.0f    /* moles soluta ulterior circumitur; idem
                                * antrum.c ipsum poscit */

nomen enumeratio {
    SAXUM_GRANITUM = 0,
    SAXUM_SCHISTUS,
    SAXUM_TOFUS,
    SAXUM_SOLUTUM,
    SAXUM_FORMA,       /* pinnae, iuga, cataractae, tholi */
    SAXORUM_GENERA
} SaxiGenus;

nomen structura {
    i32 orum;
    i32 petrae[SAXORUM_GENERA];     /* ora apud quae petra illa stat */
    i32 portae[SAXORUM_GENERA];     /* ora clausa in porta */
    i32 viae[SAXORUM_GENERA];       /* clausa in via sola */
    f32 proxima;                    /* via a vestigio formae proximo */
    i32 folia;                      /* ora in quibus folia pendent */
} Census;

/* mundus: insula ex saxis aut vetus */
interior b32
_regionem_parare (
          Piscina*  piscina,
              i32   semen,
              s32   latus,
              b32   ex_saxis,
    TerrenumRegio*  regio,
   TerrenumPetrae*  petrae,
    TerrenumTofus*  tofus,
       OrbisClima*  clima,
   AmbulatorSedes*  sedes,
    OrbisTerrenum** orbis)
{
        AmbulatorSedesMores  mores;
              OrbisTerrenum* o;
                OrbisMundus  mundus = orbis_mundus(semen);
         constans character* vitium = NIHIL;

    mundus.formula.insulae_latus = latus;
    *regio = ambulator_regio(semen, TERRENUM_PLAGA_PINETUM);
    o = ex_saxis ? orbis_terrenum_insulam_parare(piscina, &mundus,
        latus + latus / XVI * II, regio, &vitium)
        : orbis_terrenum_parare(piscina, &mundus, latus, regio,
            &vitium);
    si (!o)
    {
        redde FALSUM;
    }
    regio->sine_plano_aquae  = VERUM;
    *orbis                   = o;
    si (ex_saxis)
    {
        regio->calor = 0.5f;
        orbis_terrenum_clima_dare(o, &mundus, 0.5f, clima, regio);
        *petrae           = terrenum_petrae_ordinariae(semen);
        petrae->schistus  = 1.0f;
        *tofus            = terrenum_tofus_ordinarius(semen);
        (vacuum)orbis_terrenum_saxa_dare(o, petrae, tofus, regio);
        terrenum_petrae_regioni_dare(petrae, regio);
        tofus->pars = 1.0f;
        terrenum_tofi_regioni_dare(tofus, regio);
        mores = ambulator_sedes_mores_ordinarii((s32)semen, latus);
        (vacuum)ambulator_sedes_parare(sedes, piscina, o, &mores,
            regio);
    }
    redde VERUM;
}

interior i32
_genus_petrae (
    constans TerrenumMolesReticulum* r,
                                i32  k)
{
    si (!r->genera || r->genera[k] == TERRENUM_MOLES_GRANITUM)
    {
        redde SAXUM_GRANITUM;
    }
    redde r->genera[k] >= TERRENUM_MOLES_TOFUS ? SAXUM_TOFUS
        : SAXUM_SCHISTUS;
}

/* locus (x, z) in via: 0 extra, I in porta, II in via */
interior i32
_pars_viae (
    constans Antrum* os,
                f32  x,
                f32  z)
{
    f32 d_x    = x - os->x;
    f32 d_z    = z - os->z;
    f32 ante   = d_x * os->foras_x + d_z * os->foras_z;
    f32 latus  = d_x * os->foras_z - d_z * os->foras_x;

    si (   ante < TENEBRAE || ante > VIAE_FINIS || latus > VIAE_DIMIDIUM
        || latus < -VIAE_DIMIDIUM)
    {
        redde ZEPHYRUM;
    }
    redde ante < PORTAE_FINIS ? I : II;
}

interior vacuum
_os_metiri (
        constans TerrenumRegio* regio,
       constans TerrenumPetrae* petrae,
        constans TerrenumTofus* tofus,
               constans Antrum* os,
                       Census* census)
{
    TerrenumMolesForma forma = terrenum_moles_forma_ordinaria();
      TerrenumApertura via;
                   f32 porta[SAXORUM_GENERA];
                   f32 semita[SAXORUM_GENERA];
                   b32 adest[SAXORUM_GENERA];
                   b32 pendent = FALSUM;
                   s32 i;
                   s32 j;
                   i32 k;

    memset(porta, ZEPHYRUM, magnitudo(porta));
    memset(semita, ZEPHYRUM, magnitudo(semita));
    memset(adest, ZEPHYRUM, magnitudo(adest));
    antrum_apertura(os, &via);
    forma.aperturae    = &via;
    forma.aperturarum  = I;
    forma.petrae       = petrae;
    forma.tofus        = tofus;
    per (j = -I; j <= I; j++)
    {
        per (i = -I; i <= I; i++)
        {
            Piscina* piscina = piscina_generare_dynamicum(
                "antra_patent", M * M);
            f32 x0 = ((f32)floor((f64)(os->x / TESSERA)) + (f32)i)
                * TESSERA;
            f32 z0 = ((f32)floor((f64)(os->z / TESSERA)) + (f32)j)
                * TESSERA;
            TerrenumMolesReticulum r;
                      TerrenumUmor umor;
                               i32 n;

            CREDO_NECESSE (piscina != NIHIL);
            si (terrenum_apertura_tangit(&via, x0, z0, TESSERA))
            {
                CREDO_NECESSE (terrenum_molem_struere(regio, x0, z0,
                    TESSERA, &forma, piscina, &r));
                memset(&umor, ZEPHYRUM, magnitudo(umor));
                si (tofus)
                {
                    CREDO_VERUM (terrenum_hederam_struere(regio, &r,
                        &via, I, tofus->semen, piscina, &umor));
                }
                per (k = ZEPHYRUM; k < umor.triangula * III; k++)
                {
                    pendent = pendent || _pars_viae(os,
                        umor.anguli[k].x, umor.anguli[k].z)
                        != ZEPHYRUM;
                }
                per (k = ZEPHYRUM; k < r.triangula; k++)
                {
                    constans StereometriaVector* t = r.anguli + k * III;
                    f32 x = (t[ZEPHYRUM].x + t[I].x + t[II].x) / 3.0f;
                    f32 y = (t[ZEPHYRUM].y + t[I].y + t[II].y) / 3.0f;
                    f32 z = (t[ZEPHYRUM].z + t[I].z + t[II].z) / 3.0f;
                    i32 g = _genus_petrae(&r, k);
                    i32 pars = g == SAXUM_GRANITUM && (x - os->x)
                        * os->foras_x + (z - os->z) * os->foras_z < 0.1f
                        ? ZEPHYRUM : _pars_viae(os, x, z);

                    adest[g] = VERUM;
                    /* tofus, schistus: angulus unus per tenebras portae
                     * satis est. Granitum paulum transire potest: in
                     * insula vetere idem manere debet */
                    per (n = ZEPHYRUM; n < III && g != SAXUM_GRANITUM;
                        n++)
                    {
                        f32 e = t[n].y - terrenum_altitudo(regio,
                            t[n].x, t[n].z);

                        si (   _pars_viae(os, t[n].x, t[n].z) == I
                            && e > porta[g])
                        {
                            porta[g] = e;
                        }
                    }
                    si (pars)
                    {
                        f32* summa = pars == I ? &porta[g] : &semita[g];

                        y       -= terrenum_altitudo(regio, x, z);
                        *summa  = y > *summa ? y : *summa;
                    }
                }
            }
            piscina_destruere(piscina);
        }
    }
    /* moles solutae: medium in via */
    per (j = -VI; j <= VI; j++)
    {
        per (i = -VI; i <= VI; i++)
        {
            TerrenumRes res;

            si (   terrenum_res_cellae(regio, (s32)floor((f64)(os->x
                       / TERRENUM_CELLA)) + i, (s32)floor((f64)(os->z
                       / TERRENUM_CELLA)) + j, &res)
                && res.genus == TERRENUM_RES_SAXUM)
            {
                i32 pars = _pars_viae(os, res.x, res.z);

                pars = (res.x - os->x) * os->foras_x + (res.z - os->z)
                    * os->foras_z < SOLUTAE_FINIS ? pars : ZEPHYRUM;

                adest[SAXUM_SOLUTUM] = VERUM;
                si (pars)
                {
                    *(pars == I ? &porta[SAXUM_SOLUTUM]
                        : &semita[SAXUM_SOLUTUM]) = 1.0f;
                }
            }
        }
    }
    /* vestigia formarum: tota via extra ea */
    per (j = ZEPHYRUM; regio->nudum && j <= XX; j++)
    {
        per (i = -II; i <= II; i++)
        {
            f32 ante  = TENEBRAE + (VIAE_FINIS - TENEBRAE) * (f32)j
                / 20.0f;
            f32 latus = VIAE_DIMIDIUM * (f32)i / 2.0f;
            f32 s     = regio->nudum(regio->nudi_datum,
                os->x + os->foras_x * ante + os->foras_z * latus,
                os->z + os->foras_z * ante - os->foras_x * latus);

            census->proxima = s < census->proxima ? s : census->proxima;
            adest[SAXUM_FORMA] = adest[SAXUM_FORMA] || s < 20.0f;
            si (s < 0.0f)
            {
                *(ante < PORTAE_FINIS ? &porta[SAXUM_FORMA]
                    : &semita[SAXUM_FORMA]) = -s + 1.0f;
            }
        }
    }
    census->orum++;
    census->folia += pendent ? I : ZEPHYRUM;
    per (k = ZEPHYRUM; k < SAXORUM_GENERA; k++)
    {
        census->petrae[k] += adest[k] ? I : ZEPHYRUM;
        si (porta[k] > GRADUS_SUMMUS)
        {
            census->portae[k]++;
        }
        alioquin si (semita[k] > GRADUS_SUMMUS)
        {
            census->viae[k]++;
        }
        si (porta[k] > GRADUS_SUMMUS || semita[k] > GRADUS_SUMMUS)
        {
            imprimere("  clausum: (%.1f, %.1f) foras (%.2f, %.2f)"
                " saxum %u, porta %.2f via %.2f\n", (f64)os->x,
                (f64)os->z, (f64)os->foras_x, (f64)os->foras_z,
                (insignatus integer)k, (f64)porta[k], (f64)semita[k]);
        }
    }
}

interior vacuum
_insulam_metiri (
    CredoContextus* c,
               i32  semen,
               s32  latus,
               b32  ex_saxis,
            Census* census)
{
          TerrenumRegio  regio;
         TerrenumPetrae  petrae;
          TerrenumTofus  tofus;
             OrbisClima  clima;
         AmbulatorSedes  sedes;
       AmbulatorSchisti  schisti;
       AmbulatorGraniti  graniti;
          OrbisTerrenum* orbis;
           CastellaLoca* loca;
                    s32  semis = latus / XVI + II;
                    s32  i;
                    s32  j;

    memset(census, ZEPHYRUM, magnitudo(*census));
    census->proxima = 1.0e9f;
    memset(&schisti, ZEPHYRUM, magnitudo(schisti));
    memset(&graniti, ZEPHYRUM, magnitudo(graniti));
    CREDO_NECESSE (_regionem_parare(c->piscina, semen, latus, ex_saxis,
        &regio, &petrae, &tofus, &clima, &sedes, &orbis));
    si (   ex_saxis && ambulator_schisti_incipere(&schisti, c->piscina,
            orbis->loca, orbis->locorum, orbis->cataractae, &regio,
            petrae.directio, petrae.inclinatio, 100.0f, ZEPHYRUM,
            NIHIL, NIHIL))
    {
        ambulator_schisti_regioni_dare(&schisti, &regio);
    }
    si (   ex_saxis && ambulator_graniti_incipere(&graniti, c->piscina,
            orbis->loca, orbis->locorum, &regio, 100.0f, ZEPHYRUM,
            NIHIL, NIHIL))
    {
        ambulator_graniti_regioni_dare(&graniti,
            schisti.valet ? &schisti : NIHIL, &regio);
    }
    imprimere("formae: schisti %u graniti %u\n",
        (insignatus integer)schisti.locorum,
        (insignatus integer)graniti.formae.locorum);
    loca = castella_loca_creare(c->piscina, &regio);
    CREDO_NECESSE (loca != NIHIL);
    per (j = -semis; j < semis; j++)
    {
        per (i = -semis; i < semis; i++)
        {
            constans TerrenumRegio* r = NIHIL;
                            Antrum  os;
                               i32  n;

            si (!terrenum_sedes_licet(&regio, TERRENUM_SEDES_ANTRUM, i,
                j))
            {
                perge;
            }
            per (n = ZEPHYRUM; n < C && !r; n++)
            {
                r = castella_loca_cellae(loca, &regio, ANTRUM_CELLA, i,
                    j);
            }
            CREDO_NECESSE (r != NIHIL);
            si (antrum_cellae((i64)semen, 1.0f, r, i, j, &os))
            {
                _os_metiri(r, ex_saxis ? &petrae : NIHIL,
                    ex_saxis ? &tofus : NIHIL, &os, census);
            }
        }
    }
    castella_loca_destruere(loca);
    ambulator_schisti_finire(&graniti.formae);
    ambulator_schisti_finire(&schisti);
    imprimere("formae: apud ora %u, porta clausa %u, via"
        " clausa %u, proxima %.1f\n",
        (insignatus integer)census->petrae[SAXUM_FORMA],
        (insignatus integer)census->portae[SAXUM_FORMA],
        (insignatus integer)census->viae[SAXUM_FORMA],
        (f64)census->proxima);
    imprimere("semen %u latus %d: ora %u; apud ea: granitum %u schistus"
        " %u tofus %u solutae %u\n  porta clausa: %u %u %u %u; via"
        " clausa: %u %u %u %u; folia %u\n", (insignatus integer)semen,
        (integer)latus, census->orum, census->petrae[ZEPHYRUM],
        census->petrae[I], census->petrae[II], census->petrae[III],
        census->portae[ZEPHYRUM], census->portae[I], census->portae[II],
        census->portae[III], census->viae[ZEPHYRUM], census->viae[I],
        census->viae[II], census->viae[III], census->folia);
}

interior vacuum
_omnia_patent (
    constans Census* census)
{
    i32 k;

    CREDO_MAIOR_I32 (census->orum, X);
    CREDO_AEQUALIS_I32 (census->folia, ZEPHYRUM);
    per (k = ZEPHYRUM; k < SAXORUM_GENERA; k++)
    {
        CREDO_AEQUALIS_I32 (census->portae[k], ZEPHYRUM);
        CREDO_AEQUALIS_I32 (census->viae[k], ZEPHYRUM);
    }
}

interior vacuum
_sectio_nova (
    CredoContextus* c)
{
    Census census;

    _insulam_metiri(c, I, DXII, VERUM, &census);
    CREDO_MAIOR_I32 (census.petrae[SAXUM_SCHISTUS], X);
    CREDO_MAIOR_I32 (census.petrae[SAXUM_TOFUS], X);
    _omnia_patent(&census);
}

interior vacuum
_sectio_semina (
    CredoContextus* c)
{
    Census census;

    _insulam_metiri(c, II, CCLVI, VERUM, &census);
    _omnia_patent(&census);
    _insulam_metiri(c, XIX, CCLVI, VERUM, &census);
    _omnia_patent(&census);
}

interior vacuum
_sectio_vetus (
    CredoContextus* c)
{
    Census census;

    _insulam_metiri(c, VII, CCLVI, FALSUM, &census);
    _omnia_patent(&census);
}

hic_manens CredoSectio SECTIONES[] = {
    { "nova", _sectio_nova, NIHIL, NIHIL, NIHIL, NIHIL },
    { "semina", _sectio_semina, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vetus", _sectio_vetus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("antra_patent", SECTIONES);
}
