/* pictor_communio.c - communio intra pictorem (communio-plan-5 T5)
 *
 * communio-applicatio-plan T4: latus commune (cliens, tessera, index
 * apparatuum, inscriptio, pulsus, tactus, fenestra tergi) in
 * lib/communio_applicatio.c habitat. Hic solum quod pictoris est:
 * formae (thema, clavis, textus), unci IV (mutata: montatio renovata;
 * res actorum: spatia picturarum; replicae: picturae alienae; tactus:
 * grex et "Loading"), ligatio ad montationem. */

#include "pictor_communio.h"
#include "communio_applicatio.h"
#include "pictor_documentum.h"
#include "xar.h"
#include "dispensator.h"
#include "claviatura.h"

#include <string.h>

/* pulsus-plan T9 (spec III.4): formae pictoris */
#define PULSUS_THEMA        "earth.golden.pictor"
#define PULSUS_CLAVIS       "pictor.picturae"
#define PULSUS_UNUS         "{persona} shared a picture"
#define PULSUS_PLURES       "{persona} shared {numerus} pictures"
#define PULSUS_MORA         CCC

structura PictorCommunio {
      CommunioApplicatio* ca;
                 Volumen* volumen;
    PictorCommunioMutata  mutata;
                  vacuum* ctx;
    /* plan-5 T7: ligatio ad montationem */
          PictorMontatio* montatio;
             Dispensator* d;
               character  machina[XXXII];
                     s32  gradus_nuntiatus;
};


/* ==================================================
 * unci bibliothecae (ctx = pc)
 * ================================================== */

/* mutatio: montatio ligata renovatur (inscripta, Shared pictures,
 * claviatura cum inscripta celata), deinde recompositio et mutata */
interior vacuum
_mutata_uncus (
    vacuum* ctx)
{
    PictorCommunio* pc = (PictorCommunio*)ctx;
               s32  g;

    si (pc->montatio)
    {
        pc->montatio->compositio.inscripta =
            pictor_communio_inscripta(pc);
        si (pc->montatio->communia.scheda)
        {
            (vacuum)pictor_communia_parare(&pc->montatio->communia);
        }
        g = pictor_communio_inscriptionis_gradus(pc);
        si (   g != pc->gradus_nuntiatus
            && g == (s32)INSCRIPTIO_INSCRIPTA
            && pc->montatio->actiones_ctx.claviaturam_ponere)
        {
            pc->montatio->actiones_ctx.claviaturam_ponere(
                pc->montatio->actiones_ctx.claviatura_ctx,
                (i32)TESTA_CLAVIATURA_NULLA);
        }
        pc->gradus_nuntiatus = g;
    }
    si (pc->d)
    {
        dispensator_recomponere(pc->d);
    }
    si (pc->mutata)
    {
        pc->mutata(pc->ctx);
    }
}

/* acta propria accepta -> spatia picturarum tactarum */
interior Xar*
_res_uncus (
                   vacuum* ctx,
    constans VolumenActum* acta,
                      i32  numerus,
                  Piscina* p)
{
    PictorCommunio* pc = (PictorCommunio*)ctx;

    redde pictor_spatia_actorum(pc->volumen, acta, numerus, p);
}

/* replicae distinctae picturarum alienarum */
interior Xar*
_replicae_uncus (
     vacuum* ctx,
    Piscina* p)
{
    PictorCommunio* pc = (PictorCommunio*)ctx;
               Xar* aliena;
               Xar* l;
            chorda  r;
               i32  i;
               i32  k;

    aliena  = pictor_documenta_aliena_enumerare(pc->volumen, p);
    l       = xar_creare(p, (i32)magnitudo(chorda));
    per (i = ZEPHYRUM; l && aliena && i < xar_numerus(aliena); i++)
    {
        r = ((PictorPicturaAliena*)xar_obtinere(aliena, i))->replica;
        per (k = ZEPHYRUM; k < xar_numerus(l); k++)
        {
            si (chorda_aequalis(*(chorda*)xar_obtinere(l, k), r))
            {
                frange;
            }
        }
        si (k == xar_numerus(l))
        {
            *(chorda*)xar_addere(l) = r;
        }
    }
    redde l;
}

/* communia parantur; omnes: grex solum si quaeque nota (aliter
 * FALSUM, nihil mutatum); aliter pictor_gregem_aperire_in (notae aut
 * rete). VERUM si spectator apertus. */
interior b32
_gregem_temptare (
     PictorCommunio* pc,
       constans Xar* res,
                b32  solum_e_rete,
                b32  omnes)
{
    PictorCommunia* c;

    c = &pc->montatio->communia;
    si (!pictor_communia_parare(c))
    {
        redde FALSUM;
    }
    si (omnes)
    {
        si (   !res || !pictor_communia_gregem_ponere(c, res)
            || pictor_communia_gregis_numerus(c) != xar_numerus(res))
        {
            pictor_communia_gregem_tollere(c);
            redde FALSUM;
        }
    }
    redde pictor_gregem_aperire_in(pc->montatio->ramus.repo,
        &pc->montatio->actiones_ctx, res, solum_e_rete);
}

/* pulsus-plan T10: notificatio pressa - bibliotheca exspectat, pictor
 * aperit (modi: communio_applicatio.h) */
interior b32
_tactus_uncus (
                 vacuum* ctx,
           constans Xar* res,
    CommunioTactusModus  modus)
{
    PictorCommunio* pc = (PictorCommunio*)ctx;

    si (!pc->montatio || !pc->montatio->ramus.repo)
    {
        redde FALSUM;
    }
    commutatio (modus)
    {
        casus COMMUNIO_TACTUS_PRIMUS:
            redde res ? _gregem_temptare(pc, res, FALSUM, VERUM)
                      : _gregem_temptare(pc, NIHIL, FALSUM, FALSUM);
        casus COMMUNIO_TACTUS_EXSPECTANS:
            pc->montatio->communia.onerans = VERUM;
            redde _gregem_temptare(pc, NIHIL, FALSUM, FALSUM);
        casus COMMUNIO_TACTUS_ITERUM:
            redde _gregem_temptare(pc, res, VERUM, VERUM);
        casus COMMUNIO_TACTUS_ULTIMUS:
            pc->montatio->communia.onerans = FALSUM;
            redde _gregem_temptare(pc, res, VERUM, FALSUM);
        casus COMMUNIO_TACTUS_FINIS:
            pc->montatio->communia.onerans = FALSUM;
            redde FALSUM;
        ordinarius:
            frange;
    }
    redde FALSUM;
}


/* ==================================================
 * interfacies: bibliothecae delegatur
 * ================================================== */

PictorCommunio*
pictor_communionem_aperire (
               Piscina* piscina,
               Reactor* reactor,
            Veredarius* veredarius,
               Volumen* volumen,
    constans character* via_tesserae,
    constans character* basis,
  PictorCommunioMutata  mutata,
                vacuum* ctx)
{
              PictorCommunio* pc;
    CommunioApplicatioFormae  formae;

    si (!piscina || !volumen)
    {
        redde NIHIL;
    }
    pc = (PictorCommunio*)piscina_allocare(piscina,
        magnitudo(PictorCommunio));
    si (!pc)
    {
        redde NIHIL;
    }
    memset(pc, ZEPHYRUM, magnitudo(PictorCommunio));
    pc->volumen  = volumen;
    pc->mutata   = mutata;
    pc->ctx      = ctx;
    memset(&formae, ZEPHYRUM, magnitudo(formae));
    formae.thema        = PULSUS_THEMA;
    formae.clavis       = PULSUS_CLAVIS;
    formae.unus         = PULSUS_UNUS;
    formae.plures       = PULSUS_PLURES;
    formae.mora_s       = PULSUS_MORA;
    formae.mutata       = _mutata_uncus;
    formae.res_actorum  = _res_uncus;
    formae.replicae     = _replicae_uncus;
    formae.tactus       = _tactus_uncus;
    formae.ctx          = pc;
    pc->ca = communio_applicationem_aperire(piscina, reactor,
        veredarius, volumen, via_tesserae, basis, &formae);
    redde pc->ca ? pc : NIHIL;
}

b32
pictor_communio_inscripta (
    constans PictorCommunio* pc)
{
    redde pc && communio_applicatio_inscripta(pc->ca);
}

vacuum
pictor_communio_incipere (
    PictorCommunio* pc)
{
    si (pc)
    {
        communio_applicatio_incipere(pc->ca);
    }
}

vacuum
pictor_communio_excitare (
    PictorCommunio* pc)
{
    si (pc)
    {
        communio_applicatio_excitare(pc->ca);
    }
}

chorda
pictor_communio_auctor (
    constans PictorCommunio* pc,
                     chorda  replica,
                    Piscina* piscina)
{
    redde communio_applicatio_auctor(pc ? pc->ca : NIHIL, replica,
        piscina);
}

chorda
pictor_communio_persona (
    constans PictorCommunio* pc,
                    Piscina* piscina)
{
    redde communio_applicatio_persona(pc ? pc->ca : NIHIL, piscina);
}

vacuum
pictor_communio_moram_ponere (
    PictorCommunio* pc,
               i32  secundae)
{
    si (pc)
    {
        communio_applicatio_moram_ponere(pc->ca, secundae);
    }
}

vacuum
pictor_communionem_claudere (
    PictorCommunio* pc)
{
    si (pc)
    {
        communio_applicationem_claudere(pc->ca);
    }
}

b32
pictor_communio_inscriptionem_incipere (
        PictorCommunio* pc,
                chorda  epistula,
    constans character* titulus)
{
    redde pc && communio_applicatio_inscriptionem_incipere(pc->ca,
        epistula, titulus);
}

b32
pictor_communio_codicem_dare (
     PictorCommunio* pc,
             chorda  codex)
{
    redde pc && communio_applicatio_codicem_dare(pc->ca, codex);
}

s32
pictor_communio_inscriptionis_gradus (
    constans PictorCommunio* pc)
{
    redde communio_applicatio_inscriptionis_gradus(pc ? pc->ca : NIHIL);
}

chorda
pictor_communio_epistula_missa (
    constans PictorCommunio* pc,
                    Piscina* piscina)
{
    redde communio_applicatio_epistula_missa(pc ? pc->ca : NIHIL,
        piscina);
}

vacuum
pictor_communio_inscriptionem_abicere (
    PictorCommunio* pc)
{
    si (pc)
    {
        communio_applicatio_inscriptionem_abicere(pc->ca);
    }
}

b32
pictor_communio_inscriptionem_resumere (
    PictorCommunio* pc)
{
    redde pc && communio_applicatio_inscriptionem_resumere(pc->ca);
}

vacuum
pictor_communio_inscriptionis_ponere (
    PictorCommunio* pc,
               i32  mora_ms,
               i32  vita_ms)
{
    si (pc)
    {
        communio_applicatio_inscriptionis_ponere(pc->ca, mora_ms,
            vita_ms);
    }
}

vacuum
pictor_communio_pulsum_parare (
           PictorCommunio* pc,
    constans TestaAmbitus* a)
{
    si (pc)
    {
        communio_applicatio_pulsum_parare(pc->ca, a);
    }
}

b32
pictor_communio_pulsum_statim (
         PictorCommunio* pc,
     constans character* spatium)
{
    redde pc && communio_applicatio_pulsum_statim(pc->ca, spatium);
}

vacuum
pictor_communio_tactus_moram_ponere (
    PictorCommunio* pc,
               i32  ms)
{
    si (pc)
    {
        communio_applicatio_tactus_moram_ponere(pc->ca, ms);
    }
}

vacuum
pictor_communio_excitationis_terminum_ponere (
    PictorCommunio* pc,
               i32  ms)
{
    si (pc)
    {
        communio_applicatio_excitationis_terminum_ponere(pc->ca, ms);
    }
}

CommunioStatus
pictor_communio_status (
    constans PictorCommunio* pc)
{
    redde communio_applicatio_status(pc ? pc->ca : NIHIL);
}


/* ==================================================
 * plan-5 T7: ligatio ad montationem
 * ================================================== */

/* ligatio: functiones pro compositione et actionibus (ctx = pc) */
interior chorda
_auctor_ligatum (
    vacuum* ctx,
    chorda  replica,
   Piscina* piscina)
{
    redde pictor_communio_auctor((PictorCommunio*)ctx, replica,
        piscina);
}

interior chorda
_persona_ligata (
    vacuum* ctx,
   Piscina* piscina)
{
    redde pictor_communio_persona((PictorCommunio*)ctx, piscina);
}

interior s32
_gradus_ligatus (
    vacuum* ctx)
{
    redde pictor_communio_inscriptionis_gradus((PictorCommunio*)ctx);
}

interior b32
_incipere_ligatum (
    vacuum* ctx,
    chorda  epistula)
{
    PictorCommunio* pc = (PictorCommunio*)ctx;

    redde pictor_communio_inscriptionem_incipere(pc, epistula,
        pc->machina[ZEPHYRUM] ? pc->machina : "Mac");
}

interior b32
_codicem_ligatum (
    vacuum* ctx,
    chorda  codex)
{
    redde pictor_communio_codicem_dare((PictorCommunio*)ctx, codex);
}

interior vacuum
_abicere_ligatum (
    vacuum* ctx)
{
    pictor_communio_inscriptionem_abicere((PictorCommunio*)ctx);
}

interior vacuum
_excitare_ligatum (
    vacuum* ctx)
{
    pictor_communio_excitare((PictorCommunio*)ctx);
}

interior chorda
_epistula_ligata (
     vacuum* ctx,
    Piscina* piscina)
{
    redde pictor_communio_epistula_missa((constans PictorCommunio*)ctx,
        piscina);
}

interior b32
_statim_ligatum (
                 vacuum* ctx,
     constans character* spatium)
{
    redde pictor_communio_pulsum_statim((PictorCommunio*)ctx, spatium);
}

vacuum
pictor_communionem_ligare (
         PictorCommunio* pc,
         PictorMontatio* montatio,
            Dispensator* d,
     constans character* machina)
{
    si (!pc || !montatio)
    {
        redde;
    }
    pc->montatio           = montatio;
    pc->d                  = d;
    pc->machina[ZEPHYRUM]  = '\0';
    si (machina && strlen(machina) < magnitudo(pc->machina))
    {
        strcpy(pc->machina, machina);
    }
    montatio->compositio.communio_praesto      = VERUM;
    montatio->compositio.inscripta             =
        pictor_communio_inscripta(pc);
    montatio->compositio.auctor = _auctor_ligatum;
    montatio->compositio.persona = _persona_ligata;
    montatio->compositio.inscriptionis_gradus = _gradus_ligatus;
    montatio->compositio.epistula_missa = _epistula_ligata;
    montatio->compositio.auctor_ctx = pc;
    montatio->actiones_ctx.inscriptionem_incipere = _incipere_ligatum;
    montatio->actiones_ctx.codicem_dare = _codicem_ligatum;
    montatio->actiones_ctx.inscriptionem_abicere = _abicere_ligatum;
    montatio->actiones_ctx.communio_excitare = _excitare_ligatum;
    montatio->actiones_ctx.pulsum_statim = _statim_ligatum;
    montatio->actiones_ctx.inscriptio_ctx = pc;
    pc->gradus_nuntiatus = pictor_communio_inscriptionis_gradus(pc);
}
