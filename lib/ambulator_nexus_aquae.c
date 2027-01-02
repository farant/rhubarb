/* ambulator_nexus_aquae.c - vide ambulator_nexus_aquae.h */
#include "ambulator_nexus_aquae.h"
#include "ambulator_cursus.h"
#include "ambulator_nexus_oppidum.h"
#include "ambulator_nexus_pugna.h"
#include "genitor_scaena.h"
#include "orbis_taenia.h"
#include "pictrix.h"
#include "statua_fluentum.h"
#include <stdio.h>
#include <string.h>

/* libra infra omnem scaenam: planum aquae non videtur */
#define AQUA_NULLA           (-4000.0f)

/* lapsus fluminum aspergini fontes dare; cum processu vivunt ut
 * insula */
interior vacuum
_lapsus_parare (
    Cursus* cursus)
{
            i32 numerus = orbis_lapsus_legere(cursus->orbis->flumina,
                NIHIL, ZEPHYRUM);
    OrbisLapsus* lapsus;
    AspergoFons* fontes;
            i32  k;

    si (!cursus->aspergo.particulae || numerus == ZEPHYRUM)
    {
        redde;
    }
    lapsus = (OrbisLapsus*)piscina_conari_allocare(cursus->piscina,
        (memoriae_index)numerus * magnitudo(OrbisLapsus));
    fontes = (AspergoFons*)piscina_conari_allocare(cursus->piscina,
        (memoriae_index)numerus * magnitudo(AspergoFons));
    si (!lapsus || !fontes)
    {
        redde;
    }
    (vacuum)orbis_lapsus_legere(cursus->orbis->flumina, lapsus,
        numerus);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        fontes[k].x          = lapsus[k].x;
        fontes[k].y          = lapsus[k].y;
        fontes[k].z          = lapsus[k].z;
        fontes[k].fluxus_x   = lapsus[k].fluxus_x;
        fontes[k].fluxus_z   = lapsus[k].fluxus_z;
        fontes[k].latitudo   = lapsus[k].latitudo;
        fontes[k].altitudo   = lapsus[k].altitudo;
        fontes[k].proiectum  = lapsus[k].proiectum;
        fontes[k].raritas    = 0.0f;
    }
    cursus->terrae_fontes   = fontes;
    cursus->terrae_fontium  = numerus;
    aspergo_fontes_ponere(&cursus->aspergo, fontes, numerus);
}

/* taenias fluminum (orbis_taenia.h) semel pictrici dare. Piscina
 * numerorum tantum hic vivit. Deest: flumina sine aqua picta sunt */
interior vacuum
_flumina_parare (
                   Cursus* cursus,
    constans OrbisFlumina* flumina)
{
         Piscina* p = piscina_generare_dynamicum("ambulator_flumina",
             (memoriae_index)IV * MXXIV * MXXIV);
    OrbisTaeniae* t = p ? orbis_taenias_facere(p,
        flumina) : NIHIL;

    si (t && t->indicum > ZEPHYRUM)
    {
        cursus->fluminum_vertices = pictrix_copiam_creare(
            cursus->pro.pictrix, "flumina: vertices",
            PICTRIX_COPIA_VERTICUM, t->vertices,
            t->verticum * STATUA_PICTRIX_FLUMINUM_GRESSUS, FALSUM);
        cursus->fluminum_indices = pictrix_copiam_creare(
            cursus->pro.pictrix, "flumina: indices",
            PICTRIX_COPIA_INDICUM, t->indices,
            t->indicum * (i32)magnitudo(i32), FALSUM);
        cursus->fluminum_indicum = t->indicum;
        si (cursus->orbis)
        {
            _lapsus_parare(cursus);
        }
        printf("orbis: flumina %d, triangula aquae %u\n",
            flumina->cursuum, t->indicum / III);
    }
    si (p)
    {
        piscina_destruere(p);
    }
}

/* rivos ex fontibus loci tofi (terrenum_tofi_loca.h) taeniis pingere;
 * locus sine rivis nihil mutat */
interior vacuum
_rivos_tofi_ponere (
              Cursus* cursus,
    StatuaPictrixLux* lux)
{
        TerrenumTofiFons fontes[TERRENUM_TOFI_RIVI_PUNCTA];
    OrbisFluminisPunctum puncta[TERRENUM_TOFI_RIVI
        * TERRENUM_TOFI_RIVI_PUNCTA];
     OrbisCursus rivi[TERRENUM_TOFI_RIVI];
    OrbisFlumina flumina;
             i32 r;
             i32 k;

    si (!cursus->fluminum_vertices.ansa)
    {
        memset(&flumina, ZEPHYRUM, magnitudo(flumina));
        flumina.puncta = puncta;
        flumina.cursus = rivi;
        per (r = ZEPHYRUM; r < TERRENUM_TOFI_RIVI; r++)
        {
                     i32 numerus = terrenum_tofi_loci_rivus(
                         &cursus->locus_tofi, r, fontes);
             OrbisCursus* c       = &rivi[flumina.cursuum];

            si (numerus < II)
            {
                perge;
            }
            c->primum     = flumina.punctorum;
            c->numerus    = (s32)numerus;
            c->origo      = ORBIS_FINIS_CAPUT;
            c->finis      = ORBIS_FINIS_LACUS;
            c->in_cursum  = -I;
            per (k = ZEPHYRUM; k < numerus; k++)
            {
                OrbisFluminisPunctum* p
                    = &puncta[flumina.punctorum++];

                p->x         = (s32)(fontes[k].x
                    * (f32)ORBIS_FLUMINIS_UNITAS);
                p->z         = (s32)(fontes[k].z
                    * (f32)ORBIS_FLUMINIS_UNITAS);
                p->libra     = (s32)(fontes[k].libra
                    * (f32)FIXUS_UNUM);
                p->latitudo  = (s32)(fontes[k].latitudo
                    * (f32)FIXUS_UNUM);
                p->lapsus    = ZEPHYRUM;
            }
            flumina.cursuum++;
        }
        si (flumina.cursuum < I)
        {
            redde;
        }
        _flumina_parare(cursus, &flumina);
    }
    lux->fluminum_vertices  = cursus->fluminum_vertices;
    lux->fluminum_indices   = cursus->fluminum_indices;
    lux->fluminum_indicum   = cursus->fluminum_indicum;
}

/* aquam scaenae probationis solvere; fontes terrae redeunt */
interior vacuum
_scaenae_aquam_solvere (
    Cursus* cursus)
{
    si (cursus->scaenae_numerus == ZEPHYRUM)
    {
        redde;
    }
    aspergo_fontes_ponere(&cursus->aspergo, cursus->terrae_fontes,
        cursus->terrae_fontium);
    si (cursus->scaenae_vertices.ansa && cursus->pro.pictrix)
    {
        pictrix_copiam_solvere(cursus->pro.pictrix,
            cursus->scaenae_vertices);
        pictrix_copiam_solvere(cursus->pro.pictrix,
            cursus->scaenae_indices);
    }
    si (cursus->scaenae_aqua)
    {
        piscina_destruere(cursus->scaenae_aqua);
    }
    cursus->scaenae_vertices.ansa  = ZEPHYRUM;
    cursus->scaenae_indices.ansa   = ZEPHYRUM;
    cursus->scaenae_indicum        = ZEPHYRUM;
    cursus->scaenae_numerus        = ZEPHYRUM;
    cursus->scaenae_aqua           = NIHIL;
}

/* scaena nova: aqua rerum eius (lapsus genitus) in copias fluminum,
 * lapsus in fontes aspersionis */
interior vacuum
_scaenae_aquam_parare (
    Cursus* cursus)
{
    StatuaLocata* locatae;
             i32  numerus;
  StatuaFluentum* f = NIHIL;

    si (cursus->scaenae_numerus == cursus->officina.scaenarum)
    {
        redde;
    }
    _scaenae_aquam_solvere(cursus);
    cursus->scaenae_numerus  = cursus->officina.scaenarum;
    cursus->scaenae_aqua     = piscina_generare_dynamicum(
        "ambulator_scaenae_aqua", (memoriae_index)MXXIV * MXXIV);
    locatae = cursus->scaenae_aqua ? (StatuaLocata*)piscina_allocare(
        cursus->scaenae_aqua, (GENITOR_SCAENA_RES_MAXIMAE + I)
        * magnitudo(StatuaLocata)) : NIHIL;
    si (!locatae)
    {
        redde;
    }
    numerus = genitor_scaena_locatas(cursus->officina.scaena, locatae,
        GENITOR_SCAENA_RES_MAXIMAE + I);
    f = statua_fluentum_legere(cursus->scaenae_aqua, locatae, numerus);
    si (!f || f->indicum == ZEPHYRUM || !cursus->pro.pictrix)
    {
        redde;
    }
    cursus->scaenae_vertices = pictrix_copiam_creare(
        cursus->pro.pictrix, "scaena: aquae vertices",
        PICTRIX_COPIA_VERTICUM, f->vertices, f->verticum
            * STATUA_PICTRIX_FLUMINUM_GRESSUS, FALSUM);
    cursus->scaenae_indices = pictrix_copiam_creare(
        cursus->pro.pictrix, "scaena: aquae indices",
        PICTRIX_COPIA_INDICUM, f->indices, f->indicum
            * (i32)magnitudo(i32), FALSUM);
    cursus->scaenae_indicum = f->indicum;
    si (cursus->aspergo.particulae)
    {
        aspergo_fontes_ponere(&cursus->aspergo, f->fontes, f->fontium);
    }
    imprimere("ambulator: aqua scaenae: triangula %u, lapsus %u\n",
        (insignatus integer)(f->indicum / III),
        (insignatus integer)f->fontium);
}

/* libram aquae loci personae ponere (gressus, pulvis) et pictori
 * tabulam librarum dare; textura prima vocatione fit. Sine orbe
 * nihil mutat */
interior vacuum
_aquam_loci_ponere (
              Cursus* cursus,
    StatuaPictrixLux* lux)
{
    constans OrbisLibra* l = cursus->orbis_libra;
            MundusSolum* solum;

    si (!l)
    {
        si (   cursus->locus_tofi_valet && cursus->pro.pictrix
            && cursus->locus_tofi.genus == TERRENUM_TOFI_MONS)
        {
            _rivos_tofi_ponere(cursus, lux);
        }
        redde;
    }
    cursus->aquae_altitudo = orbis_terrenum_aqua_in(cursus->orbis,
        cursus->ambulator.latus.lusor.corpus.x,
        cursus->ambulator.latus.lusor.corpus.z);
    solum = terrenum_tesserae_solum(cursus->terra.tesserae);
    si (solum)
    {
        solum->aquae_altitudo = cursus->aquae_altitudo;
    }
    si (!cursus->aquae_librae.ansa && cursus->pro.pictrix)
    {
        Piscina* p = piscina_generare_dynamicum("ambulator_librae",
            (memoriae_index)l->latus * (memoriae_index)l->latus
            * magnitudo(i32) + MXXIV);
            i32* pixela = p ? (i32*)piscina_allocare(p,
                (memoriae_index)l->latus * (memoriae_index)l->latus
                * magnitudo(i32)) : NIHIL;
            s32 k;

        si (pixela)
        {
            per (k = ZEPHYRUM; k < l->latus * l->latus; k++)
            {
                pixela[k] = statua_pictrix_libram_scribere(
                    (f32)l->aqua[k] / (f32)FIXUS_UNUM,
                    l->stagnum[k] != ZEPHYRUM);
            }
            cursus->aquae_librae = pictrix_texturam_creare(
                cursus->pro.pictrix, "librae aquae", (i32)l->latus,
                (i32)l->latus, PICTRIX_TEXTURA_RGBA8, FALSUM, pixela);
        }
        si (p)
        {
            piscina_destruere(p);
        }
    }
    si (!cursus->fluminum_vertices.ansa && cursus->pro.pictrix)
    {
        _flumina_parare(cursus, cursus->orbis->flumina);
    }
    lux->fluminum_vertices  = cursus->fluminum_vertices;
    lux->fluminum_indices   = cursus->fluminum_indices;
    lux->fluminum_indicum   = cursus->fluminum_indicum;
    lux->vapores            = cursus->vapores;
    lux->vaporum            = aspergo_vapores(&cursus->aspergo,
        cursus->vapores, ASPERGO_MAXIMA);
    lux->aquae_altitudo     = cursus->aquae_maris;
    si (cursus->aquae_librae.ansa)
    {
        lux->aquae_librae       = cursus->aquae_librae;
        lux->aquae_tabula[0]    = (f32)l->x0 * (f32)ORBIS_CELLA;
        lux->aquae_tabula[I]    = (f32)l->z0 * (f32)ORBIS_CELLA;
        lux->aquae_tabula[II]   = (f32)ORBIS_CELLA;
        lux->aquae_tabula[III]  = (f32)l->latus;
    }
}

vacuum
ambulator_nexus_aquae_oblivisci (
    Cursus* cursus)
{
    cursus->aquae_librae.ansa       = ZEPHYRUM;
    cursus->fluminum_vertices.ansa  = ZEPHYRUM;
    cursus->fluminum_indices.ansa   = ZEPHYRUM;
    cursus->fluminum_indicum        = ZEPHYRUM;
    cursus->scaenae_vertices.ansa   = ZEPHYRUM;
    cursus->scaenae_indices.ansa    = ZEPHYRUM;
    _scaenae_aquam_solvere(cursus);
}

vacuum
ambulator_nexus_aquae_solvere (
    Cursus* cursus)
{
    _scaenae_aquam_solvere(cursus);
    si (cursus->aquae_librae.ansa && cursus->pro.pictrix)
    {
        pictrix_texturam_solvere(cursus->pro.pictrix,
            cursus->aquae_librae);
    }
    cursus->aquae_librae.ansa  = ZEPHYRUM;
    si (cursus->fluminum_vertices.ansa && cursus->pro.pictrix)
    {
        pictrix_copiam_solvere(cursus->pro.pictrix,
            cursus->fluminum_vertices);
        pictrix_copiam_solvere(cursus->pro.pictrix,
            cursus->fluminum_indices);
    }
    cursus->fluminum_vertices.ansa  = ZEPHYRUM;
    cursus->fluminum_indices.ansa   = ZEPHYRUM;
    cursus->fluminum_indicum        = ZEPHYRUM;
    cursus->orbis                   = NIHIL;
    cursus->orbis_libra             = NIHIL;
    cursus->terrae_fontes           = NIHIL;
    cursus->terrae_fontium          = ZEPHYRUM;
    aspergo_fontes_ponere(&cursus->aspergo, NIHIL, ZEPHYRUM);
}

vacuum
ambulator_nexus_aquae_in_lucem (
              Cursus* cursus,
    StatuaPictrixLux* lux)
{
    si (ambulator_in_terra(cursus))
    {
        lux->aqua            = 1.0f;
        lux->aquae_altitudo  = cursus->aquae_altitudo;
        _aquam_loci_ponere(cursus, lux);
        ambulator_nexus_oppidum_fumaria_addere(cursus, lux);
        ambulator_nexus_pugna_vapores_addere(cursus, lux);
        lux->tempus          = (f32)((f64)(ambulator_nunc(cursus)
            - cursus->tempus.ludi_initium) / 1000.0);
        /* ventus ab occidente et paulum a septentrione, idem
         * ubique (postea: ex tempestate) */
        lux->ventus[0]   = 0.8f * cursus->ventus;
        lux->ventus[1]   = 0.6f * cursus->ventus;
        lux->via_lactea  *= cursus->lactea;
        _scaenae_aquam_solvere(cursus);
    }
    alioquin si (cursus->officina.scaena)
    {
        _scaenae_aquam_parare(cursus);
        si (cursus->scaenae_indicum > ZEPHYRUM)
        {
            /* flumina sola: planum aquae sub omni re iacet */
            lux->aqua               = 1.0f;
            lux->aquae_altitudo     = AQUA_NULLA;
            lux->fluminum_vertices  = cursus->scaenae_vertices;
            lux->fluminum_indices   = cursus->scaenae_indices;
            lux->fluminum_indicum   = cursus->scaenae_indicum;
            lux->vapores            = cursus->vapores;
            lux->vaporum            = aspergo_vapores(
                &cursus->aspergo, cursus->vapores, ASPERGO_MAXIMA);
            lux->tempus             = (f32)((f64)(ambulator_nunc(cursus)
                - cursus->tempus.ludi_initium) / 1000.0);
        }
    }
}
