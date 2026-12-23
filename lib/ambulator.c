/* ambulator.c - vide ambulator.h */

#include "ambulator.h"
#include "motus.h"
#include <string.h>

#define SIGNUM_MODERAMINIS   "[A]"
#define MONITUM_MODERAMINIS  "A: go back"
/* mora scripturae differtae dispensatoris (ms); hic nihil differtur */
#define QUIES_MS             CCC
/* baculus rem eligit ultra ELIGENS, iterum solum post QUIESCENS: manus
 * circa limen tremens semel eligit */
#define ELIGENS              0.6f
#define QUIESCENS            0.3f

b32
ambulator_aedificare (
                    Ambulator* a,
                      Piscina* piscina,
          InternamentumChorda* intern,
                      Volumen* volumen,
    constans MundusLatusPorta* porta,
                          i32  latitudo,
                          i32  altitudo)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    /* radix = elementum manifesti: canon aliud recusat */
    a->repo = insula_repositorium_creare(piscina, intern,
        "<mundus/>");
    si (   !a->repo
        || !mundus_latus_montare(&a->latus, piscina, intern, volumen,
               a->repo, NIHIL, porta, latitudo, altitudo, NIHIL))
    {
        redde FALSUM;
    }
    a->d = dispensator_creare(piscina, intern, a->repo,
        a->latus.actiones, mundus_latus_componere, &a->latus, QUIES_MS);
    si (!a->d)
    {
        mundus_latus_dimittere(&a->latus);
        redde FALSUM;
    }
    dispensator_motus(a->d)->ramus = a->latus.ramus;
    dispensator_recomponere(a->d);
    redde VERUM;
}

vacuum
ambulator_dimittere (
    Ambulator* a)
{
    mundus_latus_dimittere(&a->latus);
}

/* clavem lateris premere, quasi in claviatura: scriptor, actio et
 * recompositio sic eaedem sunt */
interior vacuum
_premere (
    Ambulator* a,
     clavis_t  clavis)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus                  = EVENTUS_CLAVIS_DEPRESSUS;
    e.datum.clavis.producta  = (s32)clavis;
    e.datum.clavis.clavis    = clavis;
    e.datum.clavis.runa      = (s32)clavis;
    dispensator_tractare(a->d, &e);
    a->mutatum = VERUM;
}

interior vacuum
_manum_ponere (
    Ambulator* a,
          b32  per_moderamen)
{
    si (a->per_moderamen == per_moderamen)
    {
        redde;
    }
    a->per_moderamen  = per_moderamen;
    a->mutatum        = VERUM;
    si (per_moderamen)
    {
        mundus_latus_signum_ponere(&a->latus, SIGNUM_MODERAMINIS,
            MONITUM_MODERAMINIS);
    }
    alioquin
    {
        mundus_latus_signum_ponere(&a->latus, MUNDUS_LATUS_SIGNUM,
            MUNDUS_LATUS_MONITUM);
    }
}

interior vacuum
_agere (
    Ambulator* a)
{
    /* in scaena quae ostenditur E nihil agit, Enter tangit; alibi E
     * intrat aut exit */
    si (   mundus_latus_intus(&a->latus)
        && scaena_latus_valet(&a->latus.scaena))
    {
        _premere(a, CLAVIS_REDITUS);
        redde;
    }
    /* foris: bulla eadem salit, nisi ostium propinquum est */
    si (mundus_latus_salire(&a->latus))
    {
        redde;
    }
    _premere(a, 'e');
}

vacuum
ambulator_notitiam_accipere (
                    Ambulator* a,
    constans ModeramenNotitia* notitia)
{
    i32 actiones = moderamen_lusor_accipere(&a->lusor, notitia);

    si (actiones != ZEPHYRUM)
    {
        _manum_ponere(a, VERUM);
    }
    si (actiones & MODERAMEN_ACTIO_INDEX)
    {
        a->exeundum = VERUM;
    }
    si (actiones & MODERAMEN_ACTIO_AGERE)
    {
        _agere(a);
    }
    si (actiones & MODERAMEN_ACTIO_REDIRE)
    {
        /* B: in muro prosilit; alibi foris ictus (intus latus eum
         * negat) */
        si (!mundus_latus_prosilire(&a->latus))
        {
            (vacuum)mundus_latus_icere(&a->latus);
        }
    }
    si (actiones & MODERAMEN_ACTIO_PRIOR)
    {
        _premere(a, '[');
    }
    si (actiones & MODERAMEN_ACTIO_PROXIMA)
    {
        _premere(a, ']');
    }
    si (actiones & MODERAMEN_ACTIO_MODUS)
    {
        /* Y: tormentum (modus humi in claviario manet: g) */
        si (!mundus_latus_tormentum_desinere(&a->latus))
        {
            (vacuum)mundus_latus_tormentum_incipere(&a->latus);
        }
    }
    si (actiones & MODERAMEN_ACTIO_VISUS)
    {
        /* X: visum mutat (hospes bullam ante capere potest:
         * ambulator instrumentum ea tempus anni mutat) */
        _premere(a, 'v');
    }
}

b32
ambulator_eventum_accipere (
           Ambulator* a,
    constans Eventus* eventus)
{
    si (eventus->genus == EVENTUS_DEFOCUS)
    {
        mundus_latus_focus_amissus(&a->latus);
        redde FALSUM;
    }
    si (eventus->genus != EVENTUS_CLAVIS_DEPRESSUS)
    {
        redde FALSUM;
    }
    _manum_ponere(a, FALSUM);
    si (eventus->datum.clavis.codex == EVENTUS_CODEX_EFFUGIUM)
    {
        a->exeundum = VERUM;
        redde VERUM;
    }
    redde FALSUM;
}

/* intentum baculi -> res scaenae proxima aut prior, semel per
 * inclinationem */
interior vacuum
_eligere (
            Ambulator* a,
    ModeramenIntentum  intentum)
{
    /* deorsum et dextrorsum: proxima */
    f32 vis = intentum.dextrorsum * intentum.dextrorsum
            > intentum.sursum * intentum.sursum
            ? intentum.dextrorsum : -intentum.sursum;
    s32 gradus = vis > ELIGENS ? I : vis < -ELIGENS ? -I : ZEPHYRUM;

    si (vis < QUIESCENS && vis > -QUIESCENS)
    {
        a->eligendum = ZEPHYRUM;
        redde;
    }
    si (gradus == ZEPHYRUM || gradus == a->eligendum)
    {
        redde;
    }
    a->eligendum = gradus;
    si (mundus_latus_intus(&a->latus))
    {
        _premere(a, gradus > ZEPHYRUM ? 'j' : 'k');
    }
}

vacuum
ambulator_pingendum_ponere (
    Ambulator* a)
{
    si (a)
    {
        a->mutatum = VERUM;
    }
}

b32
ambulator_pulsare (
    vacuum* ctx)
{
            Ambulator* a = (Ambulator*)ctx;
    ModeramenIntentum  intentum;
    ModeramenIntentum  versio;
                  b32  mutatum;

    intentum  = moderamen_lusor_intentum(&a->lusor);
    versio    = moderamen_lusor_intentum_dexter(&a->lusor);
    si (   moderamen_intentum_vis(intentum) > 0.0f
        || moderamen_intentum_vis(versio) > 0.0f)
    {
        _manum_ponere(a, VERUM);
    }
    /* gradus etiam in mundo sequitur: baculus ad ostium iam inclinatus
     * in scaena nihil eligit antequam solvitur */
    _eligere(a, intentum);
    mundus_latus_intentum_ponere(&a->latus, intentum.dextrorsum,
        intentum.sursum);
    /* trahens dexter tentus: cursus */
    mundus_latus_cursum_ponere(&a->latus, moderamen_lusor_tenet(
        &a->lusor, MODERAMEN_BULLA_TRAHENS_DEXTER));
    mundus_latus_saltum_tenere(&a->latus,
        moderamen_lusor_tenet(&a->lusor, MODERAMEN_BULLA_INFERA));
    mundus_latus_oculum_vertere(&a->latus, versio.dextrorsum,
        versio.sursum);
    mutatum     = mundus_latus_pulsare(&a->latus) || a->mutatum;
    a->mutatum  = FALSUM;
    si (mutatum)
    {
        /* area signi ostii cum pictura moveatur (ictus muris) */
        dispensator_recomponere(a->d);
    }
    redde mutatum;
}
