/* ambulator_cursus.c - vide ambulator_cursus.h */

#include "ambulator_cursus.h"
#include "filum.h"
#include "personae_ludi.h"
#include "statua_glb.h"
#include "statuae_repositorium.h"
#include "xar.h"
#include <stdio.h>
#include <string.h>

b32
ambulator_in_terra (
    constans Cursus* cursus)
{
    redde cursus->terra.tesserae != NIHIL && !cursus->officina.scaena;
}

s64
ambulator_nunc (
    vacuum* ctx)
{
    Cursus* cursus = (Cursus*)ctx;

    redde horologium_ludi_nunc(&cursus->tempus);
}

vacuum
ambulator_notare (
                Cursus* cursus,
    constans character* nuntius)
{
    character via[VIA_MAXIMA];
    character linea[CCLVI];

    si (!cursus->acta)
    {
        redde;
    }
    sprintf(via, "%s/ambulator.acta", cursus->acta);
    sprintf(linea, "[%8lu] %.200s\n",
        (insignatus longus)horologium_ludi_transacta(&cursus->tempus),
        nuntius);
    (vacuum)filum_appendere_literis(via, linea);
}

b32
ambulator_maiuscula (
    constans Eventus* e)
{
    redde (e->datum.clavis.modificantes & (MOD_SHIFT
        | MOD_SHIFT_SINISTER | MOD_SHIFT_DEXTER)) != ZEPHYRUM;
}

b32
ambulator_index_patet (
    constans Cursus* cursus)
{
    redde cursus->officina.index.apertus
        || cursus->officina.tabella.aperta;
}

constans character*
ambulator_occupatio (
    constans Cursus* cursus)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;

    si (mundus_latus_intus(m))
    {
        redde "Not indoors";
    }
    si (cursus->saltus_pendet || cursus->veli_status != VELUM_NULLUM)
    {
        redde "Not right now";
    }
    si (m->iactor.tormentum.status != TORMENTUM_QUIES)
    {
        redde "Not while aiming the cannon";
    }
    redde NIHIL;
}

vacuum
ambulator_quietem_numerare (
    Cursus* cursus,
       b32  structum)
{
    si (   structum
        || terrenum_vivum_opera_pendentia(&cursus->terra) > ZEPHYRUM)
    {
        cursus->quadra_quieta = ZEPHYRUM;
    }
    alioquin si (cursus->quadra_quieta < 1000000)
    {
        cursus->quadra_quieta++;
    }
}

vacuum
ambulator_cursorem_ponere (
    Cursus* cursus,
       b32  videtur)
{
    si (!cursus->cursor_occultus || videtur == cursus->cursor_lapidis)
    {
        redde;
    }
    cursus->cursor_lapidis = videtur;
    si (videtur)
    {
        fenestra_ostendere_cursorem(cursus->pro.fenestra);
    }
    alioquin
    {
        fenestra_occultare_cursorem(cursus->pro.fenestra);
    }
}

b32
ambulator_vehitur (
    constans Cursus* cursus)
{
    redde ambulator_unda_tenet(&cursus->unda)
        || ambulator_aliger_tenet(&cursus->aliger)
        || ambulator_scansio_tenet(&cursus->scansio);
}

b32
ambulator_nix_adest (
    constans Cursus* cursus)
{
    redde    cursus->nix_coacta > 0.5f
          || (cursus->nix_coacta < 0.0f && cursus->officina.scaena
              && cursus->officina.plagula_valet
              && cursus->officina.plagula.descriptio.nix > 0.5f)
          || (cursus->nix_coacta < 0.0f && ambulator_in_terra(cursus)
              && cursus->tempus_anni == III);
}

f64
ambulator_secundae_ludi (
    Cursus* cursus)
{
    redde (f64)(ambulator_nunc(cursus) - cursus->tempus.ludi_initium)
        / 1000.0;
}

constans MundusCorpus*
ambulator_corpus_foris (
    constans Cursus* cursus)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;

    redde !m->lusor.positum || mundus_latus_intus(m) ? NIHIL
        : &m->lusor.corpus;
}

i32
ambulator_index_personae (
    constans Cursus* cursus)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;
                       character  propria[C];
                             i32  i;
                             i32  k;

    per (i = ZEPHYRUM; m->personae && i < xar_numerus(m->personae); i++)
    {
        constans StatuaeInscriptio* x = (constans StatuaeInscriptio*)
            xar_obtinere(m->personae, i);

        si (   x->titulus.mensura > LXIV
            || !chorda_aequalis(x->sigillum_hex, m->sigillum_personae))
        {
            perge;
        }
        sprintf(propria, "statuae/%.*s.glb",
            (integer)x->titulus.mensura,
            (constans character*)x->titulus.datum);
        per (k = ZEPHYRUM; k < PERSONAE_LUDI; k++)
        {
            si (strcmp(persona_ludi(k)->via, propria) == ZEPHYRUM)
            {
                redde k;
            }
        }
    }
    redde ZEPHYRUM;
}

StatuaFructus
ambulator_statuam_legere (
                Cursus* cursus,
    constans character* titulus)
{
    StatuaFructus fructus;
        character via[DXII];

    memset(&fructus, ZEPHYRUM, magnitudo(fructus));
    si (bibliotheca_rerum_invenire(&cursus->bibliotheca,
        PERSONAE_COLLECTIO, titulus, NIHIL, via, (i32)magnitudo(via)))
    {
        fructus = statua_glb_legere(filum_legere_totum(via,
            cursus->piscina), cursus->piscina);
    }
    si (!fructus.successus)
    {
        fructus.statua = NIHIL;
    }
    redde fructus;
}

i32
ambulator_radium_tuberis (
    constans Cursus* cursus,
                i32  radius,
                i32  tuberis)
{
    b32 levis = cursus->tuber
        || (cursus->media && cursus->media_levis);

    redde levis && radius > tuberis ? tuberis : radius;
}

vacuum
ambulator_limen_spirare (
    Cursus* cursus)
{
    si (!cursus->limen_fenestra)
    {
        redde;
    }
    fenestra_perscrutari_eventus(cursus->limen_fenestra);
    fenestra_praesentare_pixela(cursus->limen_fenestra,
        &cursus->limen_tabula);
}

vacuum
ambulator_partem_finire (
         Cursus* cursus,
    ParsIndicis  pars)
{
    i32 numerus = ZEPHYRUM;

    (vacuum)statua_locatae_omnes(cursus->pro.index, &numerus);
    cursus->partium_fines[pars] = numerus;
}
