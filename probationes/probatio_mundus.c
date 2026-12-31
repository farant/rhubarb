/* probatio_mundus.c - corpora in solo (mundus.h)
 *
 * Numeris solis, in loco ficto (mundus_locus_fictus.h). celeritas:
 * eadem quovis gradu; obliquum non celerius. rupes: corpus sistit.
 * lapsus: secundum parietem labitur. clivus et scalae: altitudo
 * sequitur. margo: nec extra locum nec in aquam nec in saxum. mora
 * longa: gradus cogitur. facies: ad intentum, via breviore, etiam
 * obstructa. ponere. vacua. transitus: cum corpus incipit aut
 * sistit, MUNDUS_TRANSITUS secundae restant et tempus cycli prioris
 * servatur. cursus: impetus celerior, secundum faciem, arcu lato;
 * obstaculum eum frangit; dimissus decrescit. saltus: curva, saltus
 * alter in aere, solum altius, margo unde cadit.
 */
#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "mundus_solum.h"
#include "mundus.h"
#include "credo.h"
#include "mundus_locus_fictus.h"
#include <string.h>

nomen structura {
          Mundus mundus;
    MundusCorpus corpus;
} Scaena;

/* mundus cum corpore uno (radius ordinarius) in (x, z) */
interior Scaena*
_scaena (
    CredoContextus* c,
               f32  x,
               f32  z)
{
    Scaena* s = (Scaena*)loci_ficti_memoria(c, magnitudo(Scaena));

    s->mundus.solum     = mundus_solum_struere(loci_ficti_locus(c),
        c->piscina);
    s->mundus.corpora   = &s->corpus;
    s->mundus.corporum  = I;
    s->corpus.radius    = MUNDUS_CORPORIS_RADIUS;
    CREDO_VERUM (s->mundus.solum != NIHIL);
    CREDO_VERUM (mundus_corpus_ponere(&s->mundus, &s->corpus, x, z));
    redde s;
}

interior vacuum
_intendere (
    Scaena* s,
       f32  x,
       f32  z)
{
    s->corpus.intendit    = VERUM;
    s->corpus.intentum_x  = x;
    s->corpus.intentum_z  = z;
}

/* 'gradus' gradus temporis dt */
interior vacuum
_currere (
    Scaena* s,
       i32  gradus,
       f32  dt)
{
    i32 k;

    per (k = ZEPHYRUM; k < gradus; k++)
    {
        mundus_gradi(&s->mundus, dt);
    }
}

interior vacuum
_sectio_celeritas (
    CredoContextus* c)
{
    Scaena* s = _scaena(c, 1.0f, 6.0f);

    /* secunda una in gradibus tricesimae: IV unitates */
    _intendere(s, 1.0f, 0.0f);
    _currere(s, XXX, 1.0f / 30.0f);
    CREDO_F32_PROXIMUS (s->corpus.x, 5.0f, 0.05f);
    CREDO_F32_PROXIMUS (s->corpus.z, 6.0f, 0.001f);
    CREDO_VERUM (s->corpus.movetur);
    CREDO_F32_PROXIMUS (s->corpus.tempus_motus, 1.0f, 0.02f);
    /* gradus maiores quam limes: VII gradus septimae secundae ad 0.1
     * coguntur = 0.7 s = 2.8 unitates */
    s = _scaena(c, 1.0f, 6.0f);
    _intendere(s, 1.0f, 0.0f);
    _currere(s, VII, 1.0f / 7.0f);
    CREDO_F32_PROXIMUS (s->corpus.x, 3.8f, 0.05f);
    /* longitudo intenti neglegitur */
    s = _scaena(c, 1.0f, 6.0f);
    _intendere(s, 250.0f, 0.0f);
    _currere(s, XXX, 1.0f / 30.0f);
    CREDO_F32_PROXIMUS (s->corpus.x, 5.0f, 0.05f);
    /* gradus minutissimi: idem iter */
    s = _scaena(c, 1.0f, 6.0f);
    _intendere(s, 1.0f, 0.0f);
    _currere(s, M, 0.001f);
    CREDO_F32_PROXIMUS (s->corpus.x, 5.0f, 0.05f);
}

interior vacuum
_sectio_diagonalis (
    CredoContextus* c)
{
    Scaena* s = _scaena(c, 1.0f, 4.0f);
       f32  delta_x;
       f32  delta_z;

    _intendere(s, 1.0f, 1.0f);
    _currere(s, XXX, 1.0f / 30.0f);
    delta_x = s->corpus.x - 1.0f;
    delta_z = s->corpus.z - 4.0f;
    CREDO_F32_PROXIMUS (delta_x * delta_x + delta_z * delta_z, 16.0f,
        0.5f);
    CREDO_F32_PROXIMUS (delta_x, delta_z, 0.01f);
}

interior vacuum
_sectio_rupes (
    CredoContextus* c)
{
    Scaena* s = _scaena(c, 5.0f, 5.0f);

    _intendere(s, 1.0f, 0.0f);
    _currere(s, LX, 1.0f / 30.0f);
    /* ante parietem (x 8) sistit, radio distans */
    CREDO_VERUM (s->corpus.x > 7.0f);
    CREDO_VERUM (s->corpus.x < 7.75f);
    CREDO_F32_PROXIMUS (s->corpus.y, 0.0f, 0.001f);
    CREDO_FALSUM (s->corpus.movetur);
    CREDO_F32_PROXIMUS (s->corpus.tempus_motus, 0.0f, 0.001f);
    /* a superiore: de margine CADIT (ante saltum ibi sistebat) et
     * in solo imo pergit */
    s = _scaena(c, 10.0f, 5.0f);
    _intendere(s, -1.0f, 0.0f);
    _currere(s, XV, 1.0f / 30.0f);
    CREDO_VERUM (s->corpus.x > 7.5f);
    CREDO_F32_PROXIMUS (s->corpus.y, 4.0f, 0.001f);
    _currere(s, XLV, 1.0f / 30.0f);
    CREDO_VERUM (s->corpus.x < 7.0f);
    CREDO_F32_PROXIMUS (s->corpus.y, 0.0f, 0.001f);
    CREDO_FALSUM (s->corpus.in_aere);
}

interior vacuum
_sectio_lapsus_parietis (
    CredoContextus* c)
{
    Scaena* s = _scaena(c, 6.0f, 3.5f);

    /* oblique in parietem: x sistit, z pergit */
    _intendere(s, 1.0f, 1.0f);
    _currere(s, XXX, 1.0f / 30.0f);
    CREDO_VERUM (s->corpus.x > 7.0f);
    CREDO_VERUM (s->corpus.x < 7.75f);
    CREDO_VERUM (s->corpus.z > 5.8f);
    CREDO_VERUM (s->corpus.movetur);
}

interior vacuum
_sectio_clivus (
    CredoContextus* c)
{
    Scaena* s       = _scaena(c, 2.0f, 10.0f);
       f32  medium  = -1.0f;
       i32  k;

    _intendere(s, 1.0f, 0.0f);
    per (k = ZEPHYRUM; k < LXXV; k++)
    {
        mundus_gradi(&s->mundus, 1.0f / 30.0f);
        si (k == XXIX)
        {
            medium = s->corpus.y;
        }
    }
    /* post secundam: x 6, clivus medius */
    CREDO_F32_PROXIMUS (medium, 2.0f, 0.4f);
    CREDO_VERUM (s->corpus.x > 10.0f);
    CREDO_F32_PROXIMUS (s->corpus.y, 4.0f, 0.001f);
    /* et deorsum */
    _intendere(s, -1.0f, 0.0f);
    _currere(s, LXXV, 1.0f / 30.0f);
    CREDO_VERUM (s->corpus.x < 3.0f);
    CREDO_F32_PROXIMUS (s->corpus.y, 0.0f, 0.001f);
    /* scalae */
    s = _scaena(c, 2.0f, 14.0f);
    _intendere(s, 1.0f, 0.0f);
    _currere(s, LXXV, 1.0f / 30.0f);
    CREDO_VERUM (s->corpus.x > 10.0f);
    CREDO_F32_PROXIMUS (s->corpus.y, 4.0f, 0.001f);
    _intendere(s, -1.0f, 0.0f);
    _currere(s, LXXV, 1.0f / 30.0f);
    CREDO_VERUM (s->corpus.x < 3.0f);
    CREDO_F32_PROXIMUS (s->corpus.y, 0.0f, 0.001f);
}

interior vacuum
_sectio_margo (
    CredoContextus* c)
{
    Scaena* s = _scaena(c, 2.0f, 4.5f);

    /* extra locum */
    _intendere(s, -1.0f, 0.0f);
    _currere(s, LX, 1.0f / 30.0f);
    CREDO_VERUM (s->corpus.x >= 0.4f);
    CREDO_VERUM (s->corpus.x < 1.0f);
    CREDO_VERUM (mundus_solum_stare(s->mundus.solum, s->corpus.x,
        s->corpus.z, s->corpus.radius));
    /* in aquam (z [1, 3]) */
    s = _scaena(c, 2.0f, 4.5f);
    _intendere(s, 0.0f, -1.0f);
    _currere(s, LX, 1.0f / 30.0f);
    CREDO_VERUM (s->corpus.z > 3.25f);
    CREDO_VERUM (s->corpus.z < 4.0f);
    /* in saxum (x [5, 6], z [1, 2]) */
    s = _scaena(c, 3.8f, 1.5f);
    _intendere(s, 1.0f, 0.0f);
    _currere(s, LX, 1.0f / 30.0f);
    CREDO_VERUM (s->corpus.x < 4.75f);
    CREDO_VERUM (s->corpus.x > 4.0f);
}

interior vacuum
_sectio_mora_longa (
    CredoContextus* c)
{
    Scaena* s = _scaena(c, 6.9f, 5.0f);

    _intendere(s, 1.0f, 0.0f);
    mundus_gradi(&s->mundus, 5.0f);
    CREDO_VERUM (s->corpus.x - 6.9f <= 0.41f);
    CREDO_VERUM (s->corpus.x > 6.95f);
    CREDO_VERUM (s->corpus.x < 7.75f);
    CREDO_F32_PROXIMUS (s->corpus.y, 0.0f, 0.001f);
    /* in aperto: gradus unus maximus = 0.4 unitates */
    s = _scaena(c, 1.0f, 6.0f);
    _intendere(s, 1.0f, 0.0f);
    mundus_gradi(&s->mundus, 5.0f);
    CREDO_F32_PROXIMUS (s->corpus.x, 1.4f, 0.01f);
    /* dt malum: nihil movetur */
    mundus_gradi(&s->mundus, -1.0f);
    CREDO_F32_PROXIMUS (s->corpus.x, 1.4f, 0.01f);
    CREDO_FALSUM (s->corpus.movetur);
    mundus_gradi(&s->mundus, 0.0f);
    CREDO_F32_PROXIMUS (s->corpus.x, 1.4f, 0.01f);
}

interior vacuum
_sectio_facies (
    CredoContextus* c)
{
    Scaena* s = _scaena(c, 1.0f, 6.0f);

    CREDO_F32_PROXIMUS (s->corpus.facies, 0.0f, 0.001f);
    /* gradus unus: versura XXIV gradus, non plus */
    _intendere(s, 1.0f, 0.0f);
    mundus_gradi(&s->mundus, 1.0f / 30.0f);
    CREDO_F32_PROXIMUS (s->corpus.facies, 24.0f, 0.01f);
    _currere(s, XXIX, 1.0f / 30.0f);
    CREDO_F32_PROXIMUS (s->corpus.facies, 90.0f, 0.01f);
    /* intentum sublatum: facies manet, motus desinit */
    s->corpus.intendit = FALSUM;
    mundus_gradi(&s->mundus, 1.0f / 30.0f);
    CREDO_F32_PROXIMUS (s->corpus.facies, 90.0f, 0.01f);
    CREDO_FALSUM (s->corpus.movetur);
    CREDO_F32_PROXIMUS (s->corpus.tempus_motus, 0.0f, 0.001f);
    CREDO_F32_PROXIMUS (s->corpus.x, 5.0f, 0.05f);
    /* via breviore trans 0: a CCCL ad X per XX gradus, non per CCCXL */
    s->corpus.facies = 350.0f;
    _intendere(s, 0.17364818f, 0.98480775f);
    mundus_gradi(&s->mundus, 1.0f / 30.0f);
    CREDO_F32_PROXIMUS (s->corpus.facies, 10.0f, 0.05f);
    /* et retro trans 0: a X ad CCCL (differentia cruda CCCXL) */
    s->corpus.facies = 10.0f;
    _intendere(s, -0.17364818f, 0.98480775f);
    mundus_gradi(&s->mundus, 1.0f / 30.0f);
    CREDO_F32_PROXIMUS (s->corpus.facies, 350.0f, 0.05f);
    /* -z = CLXXX; -x = CCLXX */
    _intendere(s, 0.0f, -1.0f);
    _currere(s, XXX, 1.0f / 30.0f);
    CREDO_F32_PROXIMUS (s->corpus.facies, 180.0f, 0.01f);
    _intendere(s, -1.0f, 0.0f);
    _currere(s, XXX, 1.0f / 30.0f);
    CREDO_F32_PROXIMUS (s->corpus.facies, 270.0f, 0.01f);
    /* obstructum quoque vertitur */
    s = _scaena(c, 7.4f, 5.0f);
    _intendere(s, 1.0f, 0.0f);
    _currere(s, XXX, 1.0f / 30.0f);
    CREDO_FALSUM (s->corpus.movetur);
    CREDO_F32_PROXIMUS (s->corpus.facies, 90.0f, 0.01f);
    /* intentum nullum: nec motus nec facies nec numerus corruptus */
    s = _scaena(c, 1.0f, 6.0f);
    _intendere(s, 0.0f, 0.0f);
    _currere(s, X, 1.0f / 30.0f);
    CREDO_F32_PROXIMUS (s->corpus.x, 1.0f, 0.0001f);
    CREDO_F32_PROXIMUS (s->corpus.facies, 0.0f, 0.0001f);
    CREDO_FALSUM (s->corpus.movetur);
}

/* tempus quietis: crescit dum corpus stat, purgatur dum movetur */
interior vacuum
_sectio_quies (
    CredoContextus* c)
{
    Scaena* s = _scaena(c, 1.0f, 6.0f);

    CREDO_F32_PROXIMUS (s->corpus.tempus_quietis, 0.0f, 0.0001f);
    _currere(s, X, 0.05f);
    CREDO_FALSUM (s->corpus.movetur);
    CREDO_F32_PROXIMUS (s->corpus.tempus_quietis, 0.5f, 0.001f);
    CREDO_F32_PROXIMUS (s->corpus.tempus_motus, 0.0f, 0.0001f);
    /* gradus longus ad 0.1 cogitur; dt malum nihil addit */
    mundus_gradi(&s->mundus, 5.0f);
    CREDO_F32_PROXIMUS (s->corpus.tempus_quietis, 0.6f, 0.001f);
    mundus_gradi(&s->mundus, -1.0f);
    mundus_gradi(&s->mundus, 0.0f);
    CREDO_F32_PROXIMUS (s->corpus.tempus_quietis, 0.6f, 0.001f);
    /* intentum sine directione: stat */
    _intendere(s, 0.0f, 0.0f);
    _currere(s, II, 0.05f);
    CREDO_F32_PROXIMUS (s->corpus.tempus_quietis, 0.7f, 0.001f);
    /* movetur: purgatur */
    _intendere(s, 1.0f, 0.0f);
    _currere(s, II, 0.05f);
    CREDO_VERUM (s->corpus.movetur);
    CREDO_F32_PROXIMUS (s->corpus.tempus_quietis, 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (s->corpus.tempus_motus, 0.1f, 0.001f);
    /* sistit: a nihilo iterum */
    s->corpus.intendit = FALSUM;
    _currere(s, III, 0.05f);
    CREDO_FALSUM (s->corpus.movetur);
    CREDO_F32_PROXIMUS (s->corpus.tempus_quietis, 0.15f, 0.001f);
    CREDO_F32_PROXIMUS (s->corpus.tempus_motus, 0.0f, 0.0001f);
    /* intendit sed impeditur (margo loci): stat, tempus crescit */
    s = _scaena(c, 2.0f, 4.5f);
    _intendere(s, -1.0f, 0.0f);
    _currere(s, LX, 1.0f / 30.0f);
    CREDO_FALSUM (s->corpus.movetur);
    CREDO_VERUM (s->corpus.tempus_quietis > 1.0f);
    CREDO_VERUM (s->corpus.tempus_quietis < 1.9f);
}

interior vacuum
_sectio_transitus (
    CredoContextus* c)
{
    Scaena* s = _scaena(c, 1.0f, 6.0f);

    /* positum et stans: transitus nullus */
    CREDO_F32_PROXIMUS (s->corpus.transitus_restat, 0.0f, 0.0001f);
    _currere(s, X, 0.05f);
    CREDO_F32_PROXIMUS (s->corpus.transitus_restat, 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (s->corpus.tempus_prius, 0.0f, 0.0001f);
    /* incipit: transitus totus restat, tempus quietis servatur */
    _intendere(s, 1.0f, 0.0f);
    mundus_gradi(&s->mundus, 0.05f);
    CREDO_VERUM (s->corpus.movetur);
    CREDO_F32_PROXIMUS (s->corpus.transitus_restat, MUNDUS_TRANSITUS,
        0.0001f);
    CREDO_F32_PROXIMUS (s->corpus.tempus_prius, 0.5f, 0.001f);
    /* decrescit gradu quoque; tempus prius manet */
    mundus_gradi(&s->mundus, 0.05f);
    CREDO_F32_PROXIMUS (s->corpus.transitus_restat,
        MUNDUS_TRANSITUS - 0.05f, 0.0001f);
    CREDO_F32_PROXIMUS (s->corpus.tempus_prius, 0.5f, 0.001f);
    mundus_gradi(&s->mundus, 0.05f);
    CREDO_F32_PROXIMUS (s->corpus.transitus_restat,
        MUNDUS_TRANSITUS - 0.1f, 0.0001f);
    /* numquam infra 0 */
    mundus_gradi(&s->mundus, 0.05f);
    CREDO_VERUM (s->corpus.transitus_restat == 0.0f);
    CREDO_F32_PROXIMUS (s->corpus.tempus_motus, 0.2f, 0.001f);
    /* sistit: iterum totus, tempus motus servatur */
    s->corpus.intendit = FALSUM;
    mundus_gradi(&s->mundus, 0.05f);
    CREDO_FALSUM (s->corpus.movetur);
    CREDO_F32_PROXIMUS (s->corpus.transitus_restat, MUNDUS_TRANSITUS,
        0.0001f);
    CREDO_F32_PROXIMUS (s->corpus.tempus_prius, 0.2f, 0.001f);
    mundus_gradi(&s->mundus, 0.05f);
    CREDO_F32_PROXIMUS (s->corpus.transitus_restat,
        MUNDUS_TRANSITUS - 0.05f, 0.0001f);
    /* in medio transitu iterum incipit: a toto, tempus quietis */
    s->corpus.intendit = VERUM;
    mundus_gradi(&s->mundus, 0.05f);
    CREDO_F32_PROXIMUS (s->corpus.transitus_restat, MUNDUS_TRANSITUS,
        0.0001f);
    CREDO_F32_PROXIMUS (s->corpus.tempus_prius, 0.1f, 0.001f);
    /* gradus longus (ad 0.1 coactus) transitum non infra 0 fert */
    mundus_gradi(&s->mundus, 5.0f);
    mundus_gradi(&s->mundus, 5.0f);
    CREDO_VERUM (s->corpus.transitus_restat == 0.0f);
    /* ad marginem impeditum stat: transitus finitur et non redit */
    s = _scaena(c, 2.0f, 4.5f);
    _intendere(s, -1.0f, 0.0f);
    _currere(s, LX, 1.0f / 30.0f);
    CREDO_FALSUM (s->corpus.movetur);
    CREDO_VERUM (s->corpus.transitus_restat == 0.0f);
    mundus_gradi(&s->mundus, 0.05f);
    CREDO_VERUM (s->corpus.transitus_restat == 0.0f);
}

interior vacuum
_sectio_ponere (
    CredoContextus* c)
{
          Scaena* s = _scaena(c, 10.0f, 5.0f);
    MundusCorpus  prius;

    CREDO_F32_PROXIMUS (s->corpus.y, 4.0f, 0.001f);
    s->corpus.facies            = 123.0f;
    s->corpus.forma             = VII;
    s->corpus.movetur           = VERUM;
    s->corpus.tempus_motus      = 2.0f;
    s->corpus.tempus_quietis    = 3.0f;
    s->corpus.transitus_restat  = 0.1f;
    s->corpus.tempus_prius      = 4.0f;
    CREDO_VERUM (mundus_corpus_ponere(&s->mundus, &s->corpus, 2.0f,
        6.0f));
    CREDO_VERUM (s->corpus.transitus_restat == 0.0f);
    CREDO_VERUM (s->corpus.tempus_prius == 0.0f);
    CREDO_F32_PROXIMUS (s->corpus.tempus_quietis, 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (s->corpus.x, 2.0f, 0.0001f);
    CREDO_F32_PROXIMUS (s->corpus.y, 0.0f, 0.001f);
    CREDO_F32_PROXIMUS (s->corpus.facies, 123.0f, 0.0001f);
    CREDO_AEQUALIS_S32 (s->corpus.forma, VII);
    CREDO_FALSUM (s->corpus.movetur);
    CREDO_F32_PROXIMUS (s->corpus.tempus_motus, 0.0f, 0.0001f);
    /* recusata: corpus non mutatur */
    prius = s->corpus;
    CREDO_FALSUM (mundus_corpus_ponere(&s->mundus, &s->corpus, 2.0f,
        2.0f));
    CREDO_FALSUM (mundus_corpus_ponere(&s->mundus, &s->corpus, 7.8f,
        5.0f));
    CREDO_FALSUM (mundus_corpus_ponere(&s->mundus, &s->corpus, -5.0f,
        5.0f));
    CREDO_VERUM (memcmp(&prius, &s->corpus, magnitudo(prius))
        == ZEPHYRUM);
    CREDO_FALSUM (mundus_corpus_ponere(NIHIL, &s->corpus, 2.0f, 6.0f));
    CREDO_FALSUM (mundus_corpus_ponere(&s->mundus, NIHIL, 2.0f, 6.0f));
}

interior vacuum
_sectio_vacua (
    CredoContextus* c)
{
    Scaena* s = _scaena(c, 1.0f, 6.0f);
    Mundus  vacuus;

    /* corpora plura: quodque suo intento */
    {
        MundusCorpus duo[II];

        memset(duo, ZEPHYRUM, magnitudo(duo));
        duo[ZEPHYRUM].radius  = MUNDUS_CORPORIS_RADIUS;
        duo[I].radius         = MUNDUS_CORPORIS_RADIUS;
        s->mundus.corpora     = duo;
        s->mundus.corporum    = II;
        CREDO_VERUM (mundus_corpus_ponere(&s->mundus, &duo[ZEPHYRUM],
            1.0f, 6.0f));
        CREDO_VERUM (mundus_corpus_ponere(&s->mundus, &duo[I], 1.0f,
            6.0f));
        duo[I].intendit    = VERUM;
        duo[I].intentum_x  = 1.0f;
        _currere(s, XXX, 1.0f / 30.0f);
        CREDO_F32_PROXIMUS (duo[ZEPHYRUM].x, 1.0f, 0.0001f);
        CREDO_F32_PROXIMUS (duo[I].x, 5.0f, 0.05f);
    }
    /* mundus sine solo, sine corporibus, NIHIL: nihil fit */
    memset(&vacuus, ZEPHYRUM, magnitudo(vacuus));
    mundus_gradi(&vacuus, 0.1f);
    mundus_gradi(NIHIL, 0.1f);
    vacuus.solum = s->mundus.solum;
    mundus_gradi(&vacuus, 0.1f);
    CREDO_AEQUALIS_I32 (vacuus.corporum, ZEPHYRUM);
}

/* Cursus (impetus). Corpus in (1, 6) facie XC (+x) incipit. */
interior Scaena*
_scaena_cursus (
    CredoContextus* c,
               f32  x,
               f32  z,
               f32  facies)
{
    Scaena* s = _scaena(c, x, z);

    s->corpus.facies        = facies;
    s->corpus.currere_vult  = VERUM;
    redde s;
}

interior vacuum
_sectio_cursus (
    CredoContextus* c)
{
    Scaena* s = _scaena_cursus(c, 1.0f, 6.0f, 90.0f);
       f32  x_dimissi;
       f32  x_grossi;

    /* celeritas a IV crescit, XVI per secundam: post 0.25 s VIII */
    _intendere(s, 1.0f, 0.0f);
    _currere(s, XXV, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.celeritas, 8.0f, 0.05f);
    CREDO_F32_PROXIMUS (s->corpus.x, 2.5f, 0.1f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_CURRIT);
    /* ad IX sistit; post 0.5 s iter 3.72 */
    _currere(s, XXV, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.celeritas, MUNDUS_CELERITAS_CURSUS,
        0.0001f);
    CREDO_F32_PROXIMUS (s->corpus.x, 4.72f, 0.1f);
    CREDO_F32_PROXIMUS (s->corpus.z, 6.0f, 0.001f);
    CREDO_F32_PROXIMUS (s->corpus.tempus_motus, 0.5f, 0.02f);
    /* gradus grossi: idem fere iter */
    x_dimissi  = s->corpus.x;
    s          = _scaena_cursus(c, 1.0f, 6.0f, 90.0f);
    _intendere(s, 1.0f, 0.0f);
    _currere(s, XV, 1.0f / 30.0f);
    x_grossi = s->corpus.x;
    CREDO_F32_PROXIMUS (x_grossi, x_dimissi, 0.2f);

    /* sine intento: recta secundum faciem pergit */
    s = _scaena_cursus(c, 1.0f, 6.0f, 90.0f);
    _currere(s, XV, 1.0f / 30.0f);
    CREDO_F32_PROXIMUS (s->corpus.x, x_grossi, 0.001f);
    CREDO_F32_PROXIMUS (s->corpus.z, 6.0f, 0.001f);
    CREDO_F32_PROXIMUS (s->corpus.facies, 90.0f, 0.001f);
    CREDO_VERUM (s->corpus.movetur);

    /* regimen: intentum faciem CC gradus per secundam vertit; motus
     * secundum faciem (arcus), non secundum intentum */
    s = _scaena_cursus(c, 1.0f, 4.0f, 90.0f);
    _intendere(s, 0.0f, 1.0f);
    _currere(s, X, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.facies, 70.0f, 0.5f);
    CREDO_VERUM (s->corpus.x - 1.0f > (s->corpus.z - 4.0f) * 2.0f);
    CREDO_VERUM (s->corpus.z > 4.0f);
    /* ambulans eodem tempore LXXII gradus vertit */
    s                 = _scaena(c, 1.0f, 4.0f);
    s->corpus.facies  = 90.0f;
    _intendere(s, 0.0f, 1.0f);
    _currere(s, X, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.facies, 18.0f, 0.5f);

    /* paries impetum frangit: stat, celeritas nulla */
    s = _scaena_cursus(c, 5.0f, 5.0f, 90.0f);
    _currere(s, XXX, 1.0f / 30.0f);
    CREDO_VERUM (s->corpus.x > 7.0f);
    CREDO_VERUM (s->corpus.x < 7.75f);
    CREDO_FALSUM (s->corpus.movetur);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_QUIES);
    CREDO_VERUM (s->corpus.celeritas == 0.0f);
    /* oblique in parietem: labitur, sed non currit */
    s = _scaena_cursus(c, 6.0f, 3.5f, 45.0f);
    _currere(s, XXX, 1.0f / 30.0f);
    CREDO_VERUM (s->corpus.x < 7.75f);
    CREDO_VERUM (s->corpus.z > 4.5f);
    CREDO_VERUM (s->corpus.movetur);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_AMBULAT);
    CREDO_VERUM (s->corpus.celeritas < MUNDUS_CURSUS_LIMEN);

    /* cursus dimissus cum intento: XX per secundam decrescit, deinde
     * ambulat */
    s = _scaena_cursus(c, 1.0f, 6.0f, 90.0f);
    _intendere(s, 1.0f, 0.0f);
    _currere(s, XL, 0.01f);
    s->corpus.currere_vult = FALSUM;
    _currere(s, X, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.celeritas, 7.0f, 0.05f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_CURRIT);
    _currere(s, XX, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.celeritas, MUNDUS_CELERITAS, 0.0001f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_AMBULAT);
    /* mutatio currit -> ambulat transitum incipit; tempus motus
     * non purgatur */
    CREDO_AEQUALIS_S32 (s->corpus.status_prior, MUNDUS_STATUS_CURRIT);
    CREDO_VERUM (s->corpus.transitus_restat > 0.0f);
    CREDO_VERUM (s->corpus.tempus_motus > 0.6f);

    /* dimissus sine intento: impetu consumpto stat */
    s = _scaena_cursus(c, 1.0f, 6.0f, 90.0f);
    _currere(s, XL, 0.01f);
    x_dimissi               = s->corpus.x;
    s->corpus.currere_vult  = FALSUM;
    _currere(s, X, 0.01f);
    CREDO_VERUM (s->corpus.movetur);
    CREDO_VERUM (s->corpus.x > x_dimissi + 0.5f);
    _currere(s, XXX, 0.01f);
    CREDO_FALSUM (s->corpus.movetur);
    CREDO_VERUM (s->corpus.celeritas == 0.0f);
    CREDO_VERUM (s->corpus.x < x_dimissi + 2.2f);
    x_dimissi = s->corpus.x;
    _currere(s, XXX, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.x, x_dimissi, 0.0001f);

    /* ambulatio celeritatem IV habet; ponere eam purgat */
    s = _scaena(c, 1.0f, 6.0f);
    _intendere(s, 1.0f, 0.0f);
    _currere(s, X, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.celeritas, MUNDUS_CELERITAS, 0.0001f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_AMBULAT);
    CREDO_VERUM (mundus_corpus_ponere(&s->mundus, &s->corpus, 2.0f,
        6.0f));
    CREDO_VERUM (s->corpus.celeritas == 0.0f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_QUIES);
}

/* Saltus. Altitudo 1.6, tempus 0.6 s; in aere saltus alter. */
interior vacuum
_sectio_saltus (
    CredoContextus* c)
{
    Scaena* s       = _scaena(c, 6.0f, 4.0f);
       f32  summum  = 0.0f;
       i32  k;
       b32  cecidit = FALSUM;

    /* stans salit: statim surgit; post 0.37 s in summo (2.4) */
    s->corpus.salire_vult = VERUM;
    _currere(s, I, 0.01f);
    CREDO_FALSUM (s->corpus.salire_vult);
    CREDO_VERUM (s->corpus.in_aere);
    CREDO_VERUM (s->corpus.y > 0.05f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_SALIT);
    _currere(s, XXXVI, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.y, 2.4f, 0.02f);
    _currere(s, XV, 0.01f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_CADIT);
    CREDO_VERUM (s->corpus.y < 2.4f && s->corpus.y > 0.5f);
    /* post 0.73 s in solo: status descensus, deinde quies */
    _currere(s, XXV, 0.01f);
    CREDO_FALSUM (s->corpus.in_aere);
    CREDO_F32_PROXIMUS (s->corpus.y, 0.0f, 0.0001f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_DESCENDIT);
    CREDO_VERUM (s->corpus.celeritas_y == 0.0f);
    _currere(s, XL, 0.01f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_QUIES);
    CREDO_F32_PROXIMUS (s->corpus.x, 6.0f, 0.0001f);
    CREDO_F32_PROXIMUS (s->corpus.z, 4.0f, 0.0001f);

    /* gradus grossi: eadem curva (summum 2.4, in solo post 0.8 s) */
    s                      = _scaena(c, 6.0f, 4.0f);
    s->corpus.salire_vult  = VERUM;
    per (k = ZEPHYRUM; k < XXIV; k++)
    {
        mundus_gradi(&s->mundus, 1.0f / 30.0f);
        si (s->corpus.y > summum)
        {
            summum = s->corpus.y;
        }
    }
    CREDO_F32_PROXIMUS (summum, 2.4f, 0.05f);
    CREDO_FALSUM (s->corpus.in_aere);

    /* ambulans salit: in aere pergit (IV per secundam, 0.73 s) */
    s = _scaena(c, 1.0f, 4.0f);
    _intendere(s, 1.0f, 0.0f);
    s->corpus.salire_vult = VERUM;
    _currere(s, LXXVI, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.x, 4.04f, 0.1f);
    CREDO_FALSUM (s->corpus.in_aere);

    /* saltus alter in aere: semel; tertius neglegitur */
    s                      = _scaena(c, 6.0f, 4.0f);
    s->corpus.salire_vult  = VERUM;
    _currere(s, XXX, 0.01f);
    s->corpus.salire_vult = VERUM;
    _currere(s, I, 0.01f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_VOLVIT);
    CREDO_AEQUALIS_S32 (s->corpus.saltus_aeris, I);
    _currere(s, XXIX, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.y, 4.64f, 0.06f);
    /* cadens adhuc volvit (MUNDUS_VOLUTIO), deinde cadit */
    s->corpus.salire_vult = VERUM;
    _currere(s, X, 0.01f);
    CREDO_FALSUM (s->corpus.salire_vult);
    CREDO_VERUM (s->corpus.y < 4.8f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_VOLVIT);
    _currere(s, XV, 0.01f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_CADIT);
    /* solum tactum saltum aeris reddit */
    _currere(s, C, 0.01f);
    CREDO_FALSUM (s->corpus.in_aere);
    CREDO_AEQUALIS_S32 (s->corpus.saltus_aeris, ZEPHYRUM);

    /* in solum altius salit: clivus ad x 5 altus I; ambulans non
     * ascendit, saliens ascendit */
    s = _scaena(c, 5.0f, 7.0f);
    _intendere(s, 0.0f, 1.0f);
    _currere(s, LX, 0.01f);
    CREDO_VERUM (s->corpus.z < 8.0f);
    CREDO_F32_PROXIMUS (s->corpus.y, 0.0f, 0.001f);
    s->corpus.salire_vult = VERUM;
    _currere(s, C, 0.01f);
    CREDO_VERUM (s->corpus.z > 8.3f);
    CREDO_F32_PROXIMUS (s->corpus.y, 1.0f, 0.2f);
    CREDO_FALSUM (s->corpus.in_aere);

    /* paries altus et aqua non transiliuntur */
    s = _scaena(c, 6.5f, 5.0f);
    _intendere(s, 1.0f, 0.0f);
    s->corpus.salire_vult = VERUM;
    _currere(s, C, 0.01f);
    CREDO_VERUM (s->corpus.x < 7.75f);
    CREDO_F32_PROXIMUS (s->corpus.y, 0.0f, 0.001f);
    s = _scaena(c, 2.0f, 4.5f);
    _intendere(s, 0.0f, -1.0f);
    s->corpus.salire_vult = VERUM;
    _currere(s, C, 0.01f);
    CREDO_VERUM (s->corpus.z > 3.25f);

    /* bulla statim dimissa: saltus brevis (0.59); tenta 0.1 s,
     * deinde dimissa: medius; tenta: plenus (supra) */
    s                         = _scaena(c, 6.0f, 4.0f);
    s->corpus.salire_vult     = VERUM;
    s->corpus.saltum_dimisit  = VERUM;
    summum                    = 0.0f;
    per (k = ZEPHYRUM; k < C; k++)
    {
        mundus_gradi(&s->mundus, 0.01f);
        si (s->corpus.y > summum)
        {
            summum = s->corpus.y;
        }
    }
    CREDO_F32_PROXIMUS (summum, 0.59f, 0.03f);
    CREDO_FALSUM (s->corpus.in_aere);
    s->corpus.salire_vult     = VERUM;
    s->corpus.saltum_dimisit  = FALSUM;
    summum                    = 0.0f;
    per (k = ZEPHYRUM; k < C; k++)
    {
        s->corpus.saltum_dimisit = k >= X;
        mundus_gradi(&s->mundus, 0.01f);
        si (s->corpus.y > summum)
        {
            summum = s->corpus.y;
        }
    }
    CREDO_VERUM (summum > 1.2f && summum < 2.0f);
    /* cadentem dimissio non tangit */
    CREDO_FALSUM (s->corpus.in_aere);

    /* saxum (summum I, x [5, 6], z [1, 2]): ambulans sistit */
    s = _scaena(c, 3.5f, 1.5f);
    _intendere(s, 1.0f, 0.0f);
    _currere(s, C, 0.01f);
    CREDO_VERUM (s->corpus.x < 5.0f);
    /* saliens super saxum it: in medio saltu supra id est */
    s->corpus.salire_vult = VERUM;
    _currere(s, XXX, 0.01f);
    CREDO_VERUM (s->corpus.x > 5.2f);
    CREDO_VERUM (s->corpus.y > 1.0f);
    /* intentum dimissum: in summo saxi descendit et stat */
    s->corpus.intendit = FALSUM;
    _currere(s, C, 0.01f);
    CREDO_VERUM (s->corpus.x > 5.0f && s->corpus.x < 6.0f);
    CREDO_F32_PROXIMUS (s->corpus.y, 1.0f, 0.001f);
    CREDO_FALSUM (s->corpus.in_aere);
    /* de saxo salire licet */
    s->corpus.salire_vult = VERUM;
    _currere(s, X, 0.01f);
    CREDO_VERUM (s->corpus.y > 1.5f);
    _currere(s, C, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.y, 1.0f, 0.001f);
    /* et de saxo ambulare: ultra id in solum cadit */
    _intendere(s, 1.0f, 0.0f);
    _currere(s, C, 0.01f);
    CREDO_VERUM (s->corpus.x > 6.5f);
    CREDO_F32_PROXIMUS (s->corpus.y, 0.0f, 0.001f);
    CREDO_FALSUM (s->corpus.in_aere);
    /* in aere infra summum saxi: latus eius obstat */
    s = _scaena(c, 4.4f, 1.5f);
    _intendere(s, 1.0f, 0.0f);
    _currere(s, I, 0.01f);
    s->corpus.in_aere      = VERUM;
    s->corpus.celeritas_y  = 2.0f;
    _currere(s, XXX, 0.01f);
    CREDO_VERUM (s->corpus.x < 5.0f);

    /* de margine clivi (x 7, altus III) cadit, non sistit */
    s = _scaena(c, 7.0f, 9.0f);
    CREDO_F32_PROXIMUS (s->corpus.y, 3.0f, 0.2f);
    _intendere(s, 0.0f, -1.0f);
    per (k = ZEPHYRUM; k < CL; k++)
    {
        mundus_gradi(&s->mundus, 0.01f);
        si (s->corpus.status == MUNDUS_STATUS_CADIT)
        {
            cecidit = VERUM;
        }
    }
    CREDO_VERUM (cecidit);
    CREDO_VERUM (s->corpus.z < 7.5f);
    CREDO_F32_PROXIMUS (s->corpus.y, 0.0f, 0.001f);
    CREDO_FALSUM (s->corpus.in_aere);

    /* scalae descendentes (gradus dimidii): numquam in aere */
    s = _scaena(c, 10.0f, 14.0f);
    _intendere(s, -1.0f, 0.0f);
    cecidit = FALSUM;
    per (k = ZEPHYRUM; k < CC; k++)
    {
        mundus_gradi(&s->mundus, 0.01f);
        si (   s->corpus.status == MUNDUS_STATUS_CADIT
            || s->corpus.status == MUNDUS_STATUS_DESCENDIT)
        {
            cecidit = VERUM;
        }
    }
    CREDO_FALSUM (cecidit);
    CREDO_VERUM (s->corpus.x < 4.0f);

    /* super marginem pendens (centrum adhuc in summo, x > 8.1):
     * gradus in aere breves sunt, status casus numquam */
    s = _scaena(c, 10.0f, 5.0f);
    _intendere(s, -1.0f, 0.0f);
    cecidit  = FALSUM;
    summum   = 10.0f;
    per (k = ZEPHYRUM; k < L; k++)
    {
        mundus_gradi(&s->mundus, 0.01f);
        si (s->corpus.x > 8.1f)
        {
            summum = s->corpus.x;
            si (s->corpus.status != MUNDUS_STATUS_AMBULAT)
            {
                cecidit = VERUM;
            }
        }
    }
    CREDO_FALSUM (cecidit);
    CREDO_VERUM (summum < 8.3f);

    /* currens salit: impetus in aere manet */
    s = _scaena_cursus(c, 2.0f, 7.5f, 0.0f);
    _currere(s, XXX, 0.01f);
    s->corpus.salire_vult = VERUM;
    _currere(s, XXX, 0.01f);
    CREDO_VERUM (s->corpus.in_aere);
    CREDO_VERUM (s->corpus.celeritas > 8.5f);
    CREDO_VERUM (s->corpus.z > 11.0f);

    /* ponere saltum purgat */
    CREDO_VERUM (mundus_corpus_ponere(&s->mundus, &s->corpus, 2.0f,
        6.0f));
    CREDO_FALSUM (s->corpus.in_aere);
    CREDO_VERUM (s->corpus.celeritas_y == 0.0f);
    CREDO_F32_PROXIMUS (s->corpus.y, 0.0f, 0.001f);
}

/* scaena cum AQUA NATABILI: stagnum (x [1, 3], z [1, 3], superficies
 * 0) fundum ad -2 accipit; cellae x [3, 4], z [1, 3] vadum fiunt
 * (gressibiles, fundus -0.5) */
interior Scaena*
_scaena_aquae (
    CredoContextus* c,
               f32  x,
               f32  z)
{
            Scaena* s = (Scaena*)loci_ficti_memoria(c,
                magnitudo(Scaena));
       MundusSolum* t = mundus_solum_struere(loci_ficti_locus(c),
                c->piscina);
    memoriae_index n;
    memoriae_index k;
               s32 i;
               s32 j;

    CREDO_VERUM (t != NIHIL);
    si (!t)
    {
        redde s;
    }
    n         = (memoriae_index)t->latitudo * t->altitudo;
    t->fundi  = (f32*)loci_ficti_memoria(c, n * magnitudo(f32));
    per (k = ZEPHYRUM; k < n; k++)
    {
        t->fundi[k] = t->genera[k] == (i8)MUNDUS_SOLUM_AQUA
            ? -2.0f : t->altitudines[k];
    }
    t->aquae_altitudo = 0.0f;
    per (j = ZEPHYRUM; j < (s32)t->altitudo; j++)
    {
        per (i = ZEPHYRUM; i < (s32)t->latitudo; i++)
        {
            f32 cx   = t->origo_x + ((f32)i + 0.5f) * 0.25f;
            f32 c_z  = t->origo_z + ((f32)j + 0.5f) * 0.25f;

            /* stagni margo (z [2.5, 3]): fundus ad -1, minus
             * profundus quam immersio */
            si (cx > 1.0f && cx < 3.0f && c_z > 2.5f && c_z < 3.0f)
            {
                t->fundi[(memoriae_index)j * t->latitudo
                    + (memoriae_index)i] = -1.0f;
            }
            /* ripa alta (x [0, 1], z [1, 3]): gressibilis ad +2 */
            si (cx < 1.0f && c_z > 1.0f && c_z < 3.0f)
            {
                k                  = (memoriae_index)j * t->latitudo
                    + (memoriae_index)i;
                t->altitudines[k]  = 2.0f;
                t->fundi[k]        = 2.0f;
            }
            si (cx > 3.0f && cx < 4.0f && c_z > 1.0f && c_z < 3.0f)
            {
                k                  = (memoriae_index)j * t->latitudo
                    + (memoriae_index)i;
                t->altitudines[k]  = -0.5f;
                t->fundi[k]        = -0.5f;
            }
        }
    }
    s->mundus.solum     = t;
    s->mundus.corpora   = &s->corpus;
    s->mundus.corporum  = I;
    s->corpus.radius    = MUNDUS_CORPORIS_RADIUS;
    CREDO_VERUM (mundus_corpus_ponere(&s->mundus, &s->corpus, x, z));
    redde s;
}

/* lacus altus: omnia X supra mare. Ex eo exitur ut ex mari (ripa cum
 * libra lacus comparatur, non maris) */
interior vacuum
_sectio_lacus_altus (
    CredoContextus* c)
{
            Scaena* s = _scaena_aquae(c, 2.0f, 4.5f);
       MundusSolum  t = *s->mundus.solum;   /* tabulae communes */
    memoriae_index  n = (memoriae_index)t.latitudo * t.altitudo;
    memoriae_index  k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        t.altitudines[k]  += 10.0f;
        t.fundi[k]        += 10.0f;
    }
    CREDO_VERUM (mundus_corpus_ponere(&s->mundus, &s->corpus, 2.0f,
        4.5f));
    _intendere(s, 0.0f, -1.0f);
    _currere(s, LX, 0.01f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_NATAT);
    CREDO_F32_PROXIMUS (s->corpus.y, 10.0f - MUNDUS_NATANDI_PROFUNDUM,
        0.001f);
    _intendere(s, 0.0f, 1.0f);
    _currere(s, CC, 0.01f);
    CREDO_VERUM (s->corpus.z > 4.0f);
    CREDO_VERUM (s->corpus.y > 9.5f);
}

/* Aqua: vadum, natatio, exitus, saltus ex aqua et in aquam. */
interior vacuum
_sectio_aqua (
    CredoContextus* c)
{
    Scaena* s = _scaena_aquae(c, 2.0f, 4.5f);
       f32  z;

    /* in aquam ambulat et natat: pedes 1.3 sub superficie */
    _intendere(s, 0.0f, -1.0f);
    _currere(s, LX, 0.01f);
    CREDO_VERUM (s->corpus.z < 3.0f);
    CREDO_F32_PROXIMUS (s->corpus.y, -MUNDUS_NATANDI_PROFUNDUM, 0.001f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_NATAT);
    CREDO_FALSUM (s->corpus.in_aere);
    /* celeritas natandi: 0.1 s = 0.35 */
    z = s->corpus.z;
    _currere(s, X, 0.01f);
    CREDO_F32_PROXIMUS (z - s->corpus.z, 0.35f, 0.03f);
    /* cursus in aqua non valet */
    s->corpus.currere_vult = VERUM;
    _currere(s, X, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.celeritas, MUNDUS_CELERITAS_NATANDI,
        0.001f);
    s->corpus.currere_vult = FALSUM;
    /* quiescens fluitat */
    s->corpus.intendit = FALSUM;
    _currere(s, X, 0.01f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_FLUITAT);
    CREDO_F32_PROXIMUS (s->corpus.y, -MUNDUS_NATANDI_PROFUNDUM, 0.001f);
    /* saltus ex superficie: 1.2 supra locum natandi, deinde iterum
     * natat, sine statu descensus */
    s->corpus.salire_vult = VERUM;
    _currere(s, XXVI, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.y, -MUNDUS_NATANDI_PROFUNDUM + 1.2f,
        0.03f);
    _currere(s, L, 0.01f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_FLUITAT);
    CREDO_FALSUM (s->corpus.in_aere);
    /* in litus exit et ambulat */
    _intendere(s, 0.0f, 1.0f);
    _currere(s, CC, 0.01f);
    CREDO_VERUM (s->corpus.z > 4.0f);
    CREDO_F32_PROXIMUS (s->corpus.y, 0.0f, 0.001f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_AMBULAT);

    /* in aquam salit: in ea natat, status descensus numquam */
    s = _scaena_aquae(c, 2.0f, 4.5f);
    _intendere(s, 0.0f, -1.0f);
    _currere(s, XX, 0.01f);
    s->corpus.salire_vult     = VERUM;
    s->corpus.saltum_dimisit  = VERUM;
    _currere(s, XXV, 0.01f);
    /* super aquam in aere */
    CREDO_VERUM (s->corpus.in_aere);
    CREDO_VERUM (s->corpus.z < 3.0f);
    _currere(s, XXX, 0.01f);
    CREDO_FALSUM (s->corpus.in_aere);
    CREDO_VERUM (s->corpus.z > 1.0f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_NATAT);
    CREDO_F32_PROXIMUS (s->corpus.y, -MUNDUS_NATANDI_PROFUNDUM, 0.001f);

    /* vadum: in fundo ambulat, tardius */
    s = _scaena_aquae(c, 3.5f, 4.5f);
    _intendere(s, 0.0f, -1.0f);
    _currere(s, LX, 0.01f);
    CREDO_VERUM (s->corpus.z < 3.0f);
    CREDO_F32_PROXIMUS (s->corpus.y, -0.5f, 0.001f);
    CREDO_F32_PROXIMUS (s->corpus.celeritas, MUNDUS_CELERITAS_VADI,
        0.001f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_AMBULAT);
    /* in vado currere licet, sed summa minor est */
    s->corpus.currere_vult = VERUM;
    _currere(s, X, 0.01f);
    CREDO_VERUM (s->corpus.celeritas > MUNDUS_CELERITAS);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_CURRIT);
    s->corpus.celeritas = MUNDUS_CELERITAS_CURSUS;
    _currere(s, I, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.celeritas,
        MUNDUS_CELERITAS_CURSUS_VADI, 0.001f);
    CREDO_F32_PROXIMUS (s->corpus.y, -0.5f, 0.001f);
    /* ex vado in altum (-x) natat */
    s->corpus.currere_vult = FALSUM;
    _intendere(s, -1.0f, 0.0f);
    _currere(s, XL, 0.01f);
    CREDO_VERUM (s->corpus.x < 3.0f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_NATAT);

    /* ubi fundus altior est quam immersio, pedes in fundo */
    s = _scaena_aquae(c, 2.0f, 4.5f);
    _intendere(s, 0.0f, -1.0f);
    _currere(s, XLV, 0.01f);
    CREDO_VERUM (s->corpus.z < 3.0f && s->corpus.z > 2.5f);
    CREDO_F32_PROXIMUS (s->corpus.y, -1.0f, 0.001f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_NATAT);

    /* ripa alta natantem sistit; saltus ex aqua eam non superat */
    s = _scaena_aquae(c, 2.0f, 4.5f);
    _intendere(s, 0.0f, -1.0f);
    _currere(s, LXXX, 0.01f);
    _intendere(s, -1.0f, 0.0f);
    _currere(s, C, 0.01f);
    CREDO_VERUM (s->corpus.x > 1.2f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_FLUITAT);
    s->corpus.salire_vult = VERUM;
    _currere(s, C, 0.01f);
    CREDO_VERUM (s->corpus.x > 1.2f);

    /* sine fundis aqua murus manet (locus manu factus) */
    s = _scaena(c, 2.0f, 4.5f);
    _intendere(s, 0.0f, -1.0f);
    s->corpus.salire_vult = VERUM;
    _currere(s, C, 0.01f);
    CREDO_VERUM (s->corpus.z > 3.25f);
}

/* Ictus: impetus brevis secundum faciem, copia quinque, refectio. */
interior vacuum
_sectio_ictus (
    CredoContextus* c)
{
    Scaena* s = _scaena(c, 3.55f, 1.5f);
       f32  y;
       f32  z;

    /* copia plena; ictus 0.4 s, 12.5 unitates secundum faciem (+z) */
    s->corpus.facies = 0.0f;
    CREDO_F32_PROXIMUS (s->corpus.ictus_copia, 5.0f, 0.0001f);
    s->corpus.icere_vult = VERUM;
    _currere(s, X, 0.01f);
    CREDO_FALSUM (s->corpus.icere_vult);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_ICIT);
    CREDO_F32_PROXIMUS (s->corpus.z, 4.625f, 0.13f);
    CREDO_F32_PROXIMUS (s->corpus.ictus_copia, 4.0f, 0.0001f);
    CREDO_F32_PROXIMUS (s->corpus.celeritas, MUNDUS_ICTUS_CELERITAS,
        0.0001f);
    /* intentum ictum non flectit */
    _intendere(s, 1.0f, 0.0f);
    _currere(s, X, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.x, 3.55f, 0.0001f);
    CREDO_F32_PROXIMUS (s->corpus.facies, 0.0f, 0.0001f);
    s->corpus.intendit = FALSUM;
    _currere(s, XXV, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.z, 14.0f, 0.13f);
    CREDO_VERUM (s->corpus.status != MUNDUS_STATUS_ICIT);
    CREDO_VERUM (s->corpus.ictus_restat == 0.0f);
    CREDO_F32_PROXIMUS (s->corpus.ictus_copia, 4.0f, 0.0001f);
    /* AB EXTRA LATUM (tormentum): locus ut datus, status CADIT,
     * gradus corpus non movet nec gravitas id trahit; petita
     * purgantur */
    {
        Scaena* q        = _scaena(c, 3.55f, 1.5f);
           f32  solum_y  = q->corpus.y;

        q->corpus.salire_vult  = VERUM;
        q->corpus.icere_vult   = VERUM;
        mundus_corpus_ferre(&q->corpus, 3.55f, solum_y + 6.0f, 3.0f,
            -90.0f, MUNDUS_STATUS_CADIT, 0.02f);
        CREDO_VERUM (q->corpus.fertur);
        CREDO_VERUM (q->corpus.in_aere);
        CREDO_FALSUM (q->corpus.salire_vult);
        CREDO_FALSUM (q->corpus.icere_vult);
        CREDO_AEQUALIS_S32 (q->corpus.status, MUNDUS_STATUS_CADIT);
        CREDO_F32_PROXIMUS (q->corpus.facies, 270.0f, 0.0001f);
        _intendere(q, 1.0f, 0.0f);
        q->corpus.salire_vult = VERUM;
        _currere(q, L, 0.01f);
        CREDO_F32_PROXIMUS (q->corpus.x, 3.55f, 0.0001f);
        CREDO_F32_PROXIMUS (q->corpus.y, solum_y + 6.0f, 0.0001f);
        CREDO_F32_PROXIMUS (q->corpus.z, 3.0f, 0.0001f);
        CREDO_AEQUALIS_S32 (q->corpus.status, MUNDUS_STATUS_CADIT);
        /* tempus status per ferre solum crescit */
        mundus_corpus_ferre(&q->corpus, 3.55f, solum_y + 5.0f, 3.2f,
            0.0f, MUNDUS_STATUS_CADIT, 0.5f);
        CREDO_F32_PROXIMUS (q->corpus.tempus_status, 0.5f, 0.0001f);
        /* status alius datus: scribitur */
        mundus_corpus_ferre(&q->corpus, 3.55f, solum_y + 5.0f, 3.2f,
            0.0f, MUNDUS_STATUS_ICIT, 0.1f);
        CREDO_AEQUALIS_S32 (q->corpus.status, MUNDUS_STATUS_ICIT);
        CREDO_F32_PROXIMUS (q->corpus.tempus_status, 0.0f, 0.0001f);
        CREDO_F32_PROXIMUS (q->corpus.y, solum_y + 5.0f, 0.0001f);
        /* dimissum: more solito cadit et in solo descendit */
        q->corpus.intendit     = FALSUM;
        q->corpus.salire_vult  = FALSUM;
        mundus_corpus_dimittere(&q->corpus);
        CREDO_FALSUM (q->corpus.fertur);
        _currere(q, X, 0.01f);
        CREDO_VERUM (q->corpus.y < solum_y + 5.0f);
        CREDO_VERUM (q->corpus.in_aere);
        _currere(q, CC, 0.01f);
        CREDO_FALSUM (q->corpus.in_aere);
        CREDO_F32_PROXIMUS (q->corpus.y, solum_y, 0.0001f);
        /* ponere ferre finit */
        mundus_corpus_ferre(&q->corpus, 3.55f, solum_y + 6.0f, 3.0f,
            0.0f, MUNDUS_STATUS_CADIT, 0.02f);
        CREDO_VERUM (mundus_corpus_ponere(&q->mundus, &q->corpus,
            3.55f, 1.5f));
        CREDO_FALSUM (q->corpus.fertur);
        mundus_corpus_ferre(NIHIL, 0.0f, 0.0f, 0.0f, 0.0f, ZEPHYRUM,
            0.0f);
        mundus_corpus_dimittere(NIHIL);
    }
    /* post ictum stat */
    z = s->corpus.z;
    _currere(s, X, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.z, z, 0.0001f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_QUIES);
    /* refectio: mora 0.5 ab ictu incepto, deinde unus per secundam
     * (hic 0.55 s transierunt) */
    _currere(s, XLV, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.ictus_copia, 4.5f, 0.02f);
    _currere(s, CLV, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.ictus_copia, 5.0f, 0.0001f);

    /* gradus grossi: idem iter */
    s                     = _scaena(c, 3.55f, 1.5f);
    s->corpus.facies      = 0.0f;
    s->corpus.icere_vult  = VERUM;
    _currere(s, XIII, 1.0f / 30.0f);
    CREDO_F32_PROXIMUS (s->corpus.z, 14.0f, 0.13f);

    /* gradus in quo ictus finitur: reliquum eius solum ambulatur
     * (0.07 s sexies: ictus 0.4, ambulatio 0.02 = 0.08 unitates) */
    s                     = _scaena(c, 3.55f, 1.5f);
    s->corpus.facies      = 0.0f;
    s->corpus.icere_vult  = VERUM;
    _intendere(s, 0.0f, 1.0f);
    _currere(s, VI, 0.07f);
    CREDO_F32_PROXIMUS (s->corpus.z, 14.08f, 0.05f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_AMBULAT);

    /* ictus alter ante finem prioris non incipit; petitio perit */
    s                     = _scaena(c, 1.0f, 9.0f);
    s->corpus.facies      = 0.0f;
    s->corpus.icere_vult  = VERUM;
    _currere(s, X, 0.01f);
    s->corpus.icere_vult = VERUM;
    _currere(s, I, 0.01f);
    CREDO_FALSUM (s->corpus.icere_vult);
    CREDO_F32_PROXIMUS (s->corpus.ictus_copia, 4.0f, 0.0001f);

    /* sine ictu integro: nihil fit, petitio perit */
    s                      = _scaena(c, 1.0f, 9.0f);
    s->corpus.facies       = 0.0f;
    s->corpus.ictus_copia  = 0.9f;
    s->corpus.ictus_quies  = 0.0f;
    s->corpus.icere_vult   = VERUM;
    _currere(s, V, 0.01f);
    CREDO_FALSUM (s->corpus.icere_vult);
    CREDO_F32_PROXIMUS (s->corpus.z, 9.0f, 0.0001f);
    CREDO_F32_PROXIMUS (s->corpus.ictus_copia, 0.9f, 0.0001f);
    /* otium: mora 0.5, deinde unus per secundam usque ad 2 s ab
     * ictu ultimo (1.5), deinde tres per secundam */
    s->corpus.ictus_copia = 0.0f;
    s->corpus.ictus_quies = 0.0f;
    _currere(s, CC, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.ictus_copia, 1.5f, 0.03f);
    _currere(s, L, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.ictus_copia, 3.0f, 0.06f);
    _currere(s, C, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.ictus_copia, 5.0f, 0.0001f);
    /* ictus novus otium tollit */
    s->corpus.ictus_copia  = 1.0f;
    s->corpus.icere_vult   = VERUM;
    _currere(s, I, 0.01f);
    CREDO_VERUM (s->corpus.ictus_quies < 0.02f);
    CREDO_VERUM (mundus_corpus_ponere(&s->mundus, &s->corpus, 1.0f,
        9.0f));
    s->corpus.ictus_copia  = 0.9f;
    /* gradus nullius temporis petitionem non consumit */
    s->corpus.icere_vult = VERUM;
    _currere(s, I, 0.0f);
    CREDO_VERUM (s->corpus.icere_vult);

    /* paries oblique strictus: corpus labitur, ictus pergit */
    s                     = _scaena(c, 6.5f, 1.0f);
    s->corpus.facies      = 30.0f;
    s->corpus.icere_vult  = VERUM;
    _currere(s, XV, 0.01f);
    CREDO_VERUM (s->corpus.x > 7.0f && s->corpus.x < 7.6f);
    CREDO_VERUM (s->corpus.z > 4.0f);
    CREDO_VERUM (s->corpus.ictus_restat > 0.0f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_ICIT);

    /* paries (x 8) ictum finit */
    s                     = _scaena(c, 6.5f, 4.0f);
    s->corpus.facies      = 90.0f;
    s->corpus.icere_vult  = VERUM;
    _currere(s, XII, 0.01f);
    CREDO_VERUM (s->corpus.x > 7.0f && s->corpus.x < 7.6f);
    CREDO_VERUM (s->corpus.ictus_restat == 0.0f);
    CREDO_VERUM (s->corpus.status != MUNDUS_STATUS_ICIT);
    CREDO_F32_PROXIMUS (s->corpus.ictus_copia, 4.0f, 0.0001f);

    /* in aere: planum fertur, celeritas sursum nulla; deinde cadit;
     * saltus aeris integer manet */
    s                      = _scaena(c, 3.55f, 1.5f);
    s->corpus.facies       = 0.0f;
    s->corpus.salire_vult  = VERUM;
    _currere(s, X, 0.01f);
    CREDO_VERUM (s->corpus.celeritas_y > 0.0f);
    y                     = s->corpus.y;
    s->corpus.icere_vult  = VERUM;
    _currere(s, XX, 0.01f);
    CREDO_VERUM (s->corpus.in_aere);
    CREDO_F32_PROXIMUS (s->corpus.y, y, 0.0001f);
    CREDO_VERUM (s->corpus.celeritas_y == 0.0f);
    CREDO_F32_PROXIMUS (s->corpus.z, 7.75f, 0.13f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_ICIT);
    _currere(s, XXXV, 0.01f);
    CREDO_VERUM (s->corpus.y < y - 0.1f);
    CREDO_VERUM (s->corpus.in_aere);
    CREDO_AEQUALIS_S32 (s->corpus.saltus_aeris, ZEPHYRUM);
    s->corpus.salire_vult = VERUM;
    _currere(s, I, 0.01f);
    CREDO_VERUM (s->corpus.celeritas_y > 0.0f);
    CREDO_AEQUALIS_S32 (s->corpus.saltus_aeris, I);

    /* natans icere non potest */
    s = _scaena_aquae(c, 2.0f, 4.5f);
    _intendere(s, 0.0f, -1.0f);
    _currere(s, LX, 0.01f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_NATAT);
    s->corpus.intendit    = FALSUM;
    s->corpus.icere_vult  = VERUM;
    z                     = s->corpus.z;
    _currere(s, V, 0.01f);
    CREDO_FALSUM (s->corpus.icere_vult);
    CREDO_F32_PROXIMUS (s->corpus.z, z, 0.0001f);
    CREDO_F32_PROXIMUS (s->corpus.ictus_copia, 5.0f, 0.0001f);
    /* ictus ex litore in aquam altam: aqua eum finit, corpus natat */
    s                     = _scaena_aquae(c, 2.0f, 4.5f);
    s->corpus.facies      = 180.0f;
    s->corpus.icere_vult  = VERUM;
    _currere(s, XXX, 0.01f);
    CREDO_VERUM (s->corpus.z < 3.0f && s->corpus.z > 2.0f);
    CREDO_VERUM (s->corpus.ictus_restat == 0.0f);
    CREDO_AEQUALIS_S32 (s->corpus.status, MUNDUS_STATUS_FLUITAT);
}

/* SCANSIO: tabula manu facta, X x X unitatum ab origine (cellae XL
 * x XL), humus 0; MURUS: cellae x in [5, 5 + crassitudo / 4), z in
 * [z0, z1), altitudine data, scandibiles si 'scandibilis' */
interior Scaena*
_scaena_muri (
    CredoContextus* c,
               f32  altitudo,
               s32  crassitudo,
               f32  z0,
               f32  z1,
               b32  scandibilis)
{
         Scaena* s = (Scaena*)piscina_allocare(c->piscina,
             magnitudo(Scaena));
    MundusSolum* t = (MundusSolum*)piscina_allocare(c->piscina,
        magnitudo(MundusSolum));
            s32 i;
            s32 k;

    memset(s, ZEPHYRUM, magnitudo(*s));
    memset(t, ZEPHYRUM, magnitudo(*t));
    t->latitudo  = XL;
    t->altitudo  = XL;
    t->genera    = (i8*)piscina_allocare(c->piscina, XL * XL);
    t->altitudines  = (f32*)piscina_allocare(c->piscina,
        XL * XL * magnitudo(f32));
    t->scandibilia  = (i8*)piscina_allocare(c->piscina, XL * XL);
    per (k = ZEPHYRUM; k < XL; k++)
    {
        per (i = ZEPHYRUM; i < XL; i++)
        {
            f32 z = ((f32)k + 0.5f) * 0.25f;
            b32 murus = i >= XX && i < XX + crassitudo && z > z0
                && z < z1;

            t->genera[k * XL + i]       = (i8)MUNDUS_SOLUM_GRESSIBILE;
            t->altitudines[k * XL + i]  = murus ? altitudo : 0.0f;
            t->scandibilia[k * XL + i]  = (i8)(murus && scandibilis);
        }
    }
    s->mundus.solum            = t;
    s->mundus.corpora          = &s->corpus;
    s->mundus.corporum         = I;
    s->corpus.radius           = MUNDUS_CORPORIS_RADIUS;
    s->corpus.scandere_potest  = VERUM;
    CREDO_VERUM (mundus_corpus_ponere(&s->mundus, &s->corpus, 4.0f,
        5.0f));
    redde s;
}

/* murum scaenae INCLINARE: tabula nova in qua facies per 'cellae'
 * cellas ab x = 5 ab 0 ad 'altitudo' ascendit (scandibilis) et ultra
 * eam planities eiusdem altitudinis iacet (non scandibilis). Scaena
 * tabulam novam accipit. Redde: tabula */
interior constans MundusSolum*
_murum_inclinare (
    CredoContextus* c,
            Scaena* s,
               s32  cellae,
               f32  altitudo)
{
    MundusSolum* t = (MundusSolum*)piscina_allocare(c->piscina,
        magnitudo(MundusSolum));
            s32 i;
            s32 k;

    memcpy(t, s->mundus.solum, magnitudo(*t));
    t->altitudines  = (f32*)piscina_allocare(c->piscina,
        XL * XL * magnitudo(f32));
    t->scandibilia  = (i8*)piscina_allocare(c->piscina, XL * XL);
    per (k = ZEPHYRUM; k < XL; k++)
    {
        per (i = ZEPHYRUM; i < XL; i++)
        {
            b32 facies = i >= XX && i < XX + cellae;

            t->altitudines[k * XL + i] = i < XX ? 0.0f
                : facies ? altitudo * ((f32)(i - XX) + 0.5f)
                    / (f32)cellae
                : altitudo;
            t->scandibilia[k * XL + i] = (i8)facies;
        }
    }
    s->mundus.solum = t;
    redde t;
}

/* versus murum salire bulla tenta, donec corpus murum prehendit aut
 * 'gradus' gradus transierunt. Redde: gradus quo prehendit, aut -1 */
interior s32
_ad_murum_salire (
    Scaena* s,
       s32  gradus)
{
    s32 k;

    _intendere(s, 1.0f, 0.0f);
    s->corpus.saltum_dimisit  = FALSUM;
    s->corpus.salire_vult     = VERUM;
    per (k = ZEPHYRUM; k < gradus; k++)
    {
        mundus_gradi(&s->mundus, 1.0f / 60.0f);
        si (s->corpus.scandit)
        {
            redde k;
        }
    }
    redde -I;
}

interior vacuum
_sectio_murus (
    CredoContextus* c)
{
                  Scaena* s = _scaena_muri(c, 6.0f, XX, 0.0f, 10.0f,
                      VERUM);
     constans MundusSolum* t = s->mundus.solum;
              MundusSolum  sine;
              MundusMurus  m;

    memset(&m, ZEPHYRUM, magnitudo(m));
    /* iuxta murum, versus eum: normalis a muro ad corpus */
    CREDO_VERUM (mundus_solum_murus(t, 4.4f, 5.0f, 0.5f, 0.0f, 1.0f,
        0.0f, &m));
    CREDO_F32_PROXIMUS (m.normalis_x, -1.0f, 0.01f);
    CREDO_F32_PROXIMUS (m.normalis_z, 0.0f, 0.01f);
    CREDO_F32_PROXIMUS (m.summum, 6.0f, 0.0001f);
    CREDO_VERUM (m.distantia > 0.5f && m.distantia < 1.0f);
    /* directio: nulla valet, obliqua intra LX gradus valet, ultra
     * non, adversa non */
    CREDO_VERUM (mundus_solum_murus(t, 4.4f, 5.0f, 0.5f, 0.0f, 0.0f,
        0.0f, &m));
    CREDO_VERUM (mundus_solum_murus(t, 4.4f, 5.0f, 0.5f, 0.0f, 1.0f,
        1.0f, &m));
    CREDO_FALSUM (mundus_solum_murus(t, 4.4f, 5.0f, 0.5f, 0.0f, 0.3f,
        1.0f, &m));
    CREDO_FALSUM (mundus_solum_murus(t, 4.4f, 5.0f, 0.5f, 0.0f, -1.0f,
        0.0f, &m));
    /* longius: non attingitur */
    CREDO_FALSUM (mundus_solum_murus(t, 3.5f, 5.0f, 0.5f, 0.0f, 1.0f,
        0.0f, &m));
    /* pedes prope summum: murus non satis superest */
    CREDO_VERUM (mundus_solum_murus(t, 4.4f, 5.0f, 0.5f, 5.0f, 1.0f,
        0.0f, &m));
    CREDO_FALSUM (mundus_solum_murus(t, 4.4f, 5.0f, 0.5f, 5.5f, 1.0f,
        0.0f, &m));
    /* recusationes; tabula sine scandibilibus */
    CREDO_FALSUM (mundus_solum_murus(NIHIL, 4.4f, 5.0f, 0.5f, 0.0f,
        1.0f, 0.0f, &m));
    CREDO_FALSUM (mundus_solum_murus(t, 4.4f, 5.0f, 0.5f, 0.0f, 1.0f,
        0.0f, NIHIL));
    CREDO_FALSUM (mundus_solum_murus(t, 4.4f, 5.0f, 0.0f, 0.0f, 1.0f,
        0.0f, &m));
    sine              = *t;
    sine.scandibilia  = NIHIL;
    CREDO_FALSUM (mundus_solum_murus(&sine, 4.4f, 5.0f, 0.5f, 0.0f,
        1.0f, 0.0f, &m));
    /* murus non scandibilis: nullus */
    s = _scaena_muri(c, 6.0f, XX, 0.0f, 10.0f, FALSUM);
    CREDO_FALSUM (mundus_solum_murus(s->mundus.solum, 4.4f, 5.0f,
        0.5f, 0.0f, 1.0f, 0.0f, &m));
    /* crepido supra murum humilem: summum crepidinis */
    s = _scaena_muri(c, 2.0f, XX, 0.0f, 10.0f, VERUM);
    CREDO_VERUM (mundus_solum_murus(s->mundus.solum, 4.4f, 5.0f,
        0.5f, 0.0f, 1.0f, 0.0f, &m));
    CREDO_F32_PROXIMUS (m.summum, 2.0f, 0.0001f);
    /* ora muri humilior (ordo primus cellarum III altus, cetera
     * VI): summum est crepido ULTRA proximam, non ora */
    s = _scaena_muri(c, 6.0f, XX, 0.0f, 10.0f, VERUM);
    {
        s32 k;

        per (k = ZEPHYRUM; k < XL; k++)
        {
            s->mundus.solum->altitudines[k * XL + XX] = 3.0f;
        }
    }
    CREDO_VERUM (mundus_solum_murus(s->mundus.solum, 4.4f, 5.0f,
        0.5f, 0.0f, 1.0f, 0.0f, &m));
    CREDO_F32_PROXIMUS (m.summum, 6.0f, 0.0001f);
}


interior vacuum
_sectio_scansio (
    CredoContextus* c)
{
          Scaena* s = _scaena_muri(c, 8.0f, XX, 0.0f, 10.0f, VERUM);
    MundusCorpus* p = &s->corpus;
             f32  y;
             f32  z;
             f32  x;
             s32  gradus;
             s32  emersit = ZEPHYRUM;
             s32  k;

    /* PREHENSIO: saltus plenus versus murum altum, bulla tenta - in
     * summo saltus (non ante: surgens non prehendit) */
    gradus = _ad_murum_salire(s, CXX);
    CREDO_VERUM (gradus >= XXI && gradus <= XXVI);
    CREDO_VERUM (p->scandit);
    CREDO_VERUM (p->in_aere);
    CREDO_VERUM (p->y > 2.2f && p->y < 2.45f);
    CREDO_AEQUALIS_S32 (p->status, MUNDUS_STATUS_PREHENDIT);
    CREDO_F32_PROXIMUS (p->facies, 90.0f, 1.0f);
    CREDO_F32_PROXIMUS (p->muri_x, -1.0f, 0.01f);
    CREDO_F32_PROXIMUS (p->muri_summum, 8.0f, 0.0001f);
    CREDO_AEQUALIS_S32 (p->saltus_aeris, ZEPHYRUM);
    CREDO_F32_PROXIMUS (p->celeritas_y, 0.0f, 0.0001f);
    /* dum prehendit non movetur, etiam intendens; deinde PENDET */
    y = p->y;
    _currere(s, X, 1.0f / 60.0f);
    CREDO_AEQUALIS_S32 (p->status, MUNDUS_STATUS_PREHENDIT);
    CREDO_F32_PROXIMUS (p->y, y, 0.0001f);
    p->intendit = FALSUM;
    _currere(s, XXX, 1.0f / 60.0f);
    CREDO_AEQUALIS_S32 (p->status, MUNDUS_STATUS_PENDET);
    CREDO_F32_PROXIMUS (p->y, y, 0.0001f);
    CREDO_VERUM (p->scandit);
    /* SURSUM (versus murum) et DEORSUM (a muro) */
    _intendere(s, 1.0f, 0.0f);
    _currere(s, XXX, 1.0f / 60.0f);
    CREDO_AEQUALIS_S32 (p->status, MUNDUS_STATUS_SCANDIT);
    CREDO_F32_PROXIMUS (p->y, y + 1.0f, 0.01f);
    CREDO_F32_PROXIMUS (p->celeritas_y, MUNDUS_SCANSIO_CELERITAS,
        0.01f);
    _intendere(s, -1.0f, 0.0f);
    _currere(s, XV, 1.0f / 60.0f);
    CREDO_AEQUALIS_S32 (p->status, MUNDUS_STATUS_SCANDIT);
    CREDO_F32_PROXIMUS (p->y, y + 0.5f, 0.01f);
    CREDO_F32_PROXIMUS (p->celeritas_y, -MUNDUS_SCANSIO_CELERITAS,
        0.01f);
    /* REPIT: secundum murum; x et y manent. Corpus +x spectat:
     * dextra eius -z est */
    y = p->y;
    x = p->x;
    z = p->z;
    _intendere(s, 0.0f, 1.0f);
    _currere(s, XXX, 1.0f / 60.0f);
    CREDO_AEQUALIS_S32 (p->status, MUNDUS_STATUS_REPIT_SINISTRA);
    CREDO_F32_PROXIMUS (p->z, z + 0.75f, 0.01f);
    CREDO_F32_PROXIMUS (p->x, x, 0.01f);
    CREDO_F32_PROXIMUS (p->y, y, 0.0001f);
    _intendere(s, 0.0f, -1.0f);
    _currere(s, LX, 1.0f / 60.0f);
    CREDO_AEQUALIS_S32 (p->status, MUNDUS_STATUS_REPIT_DEXTRA);
    CREDO_F32_PROXIMUS (p->z, z - 0.75f, 0.01f);
    /* pars maior vincit: obliquum magis sursum scandit, magis
     * secundum murum repit */
    _intendere(s, 1.0f, 0.5f);
    _currere(s, VI, 1.0f / 60.0f);
    CREDO_AEQUALIS_S32 (p->status, MUNDUS_STATUS_SCANDIT);
    _intendere(s, 0.5f, 1.0f);
    _currere(s, VI, 1.0f / 60.0f);
    CREDO_AEQUALIS_S32 (p->status, MUNDUS_STATUS_REPIT_SINISTRA);
    /* PROSILIT: 1.5 unitates sursum in 0.35 secundis, sine intento */
    p->intendit = FALSUM;
    _currere(s, II, 1.0f / 60.0f);
    y                  = p->y;
    p->prosilire_vult  = VERUM;
    _currere(s, X, 1.0f / 60.0f);
    CREDO_AEQUALIS_S32 (p->status, MUNDUS_STATUS_PROSILIT);
    CREDO_FALSUM (p->prosilire_vult);
    _currere(s, XX, 1.0f / 60.0f);
    CREDO_AEQUALIS_S32 (p->status, MUNDUS_STATUS_PENDET);
    CREDO_F32_PROXIMUS (p->y, y + MUNDUS_PROSILITIO, 0.01f);
    /* ictus dum scandit non incipit; copia reficitur; saltus petitus
     * perit */
    p->ictus_copia  = 1.0f;
    p->ictus_quies  = MUNDUS_ICTUS_OTIUM;
    p->icere_vult   = VERUM;
    p->salire_vult  = VERUM;
    y               = p->y;
    _currere(s, XXX, 1.0f / 60.0f);
    CREDO_AEQUALIS_S32 (p->status, MUNDUS_STATUS_PENDET);
    CREDO_FALSUM (p->icere_vult);
    CREDO_FALSUM (p->salire_vult);
    CREDO_VERUM (p->ictus_copia > 1.5f);
    CREDO_F32_PROXIMUS (p->y, y, 0.0001f);
    /* BULLA DIMISSA: cadit, in solo stat */
    p->saltum_dimisit = VERUM;
    _currere(s, I, 1.0f / 60.0f);
    CREDO_FALSUM (p->scandit);
    CREDO_VERUM (p->in_aere);
    CREDO_AEQUALIS_S32 (p->status, MUNDUS_STATUS_CADIT);
    _currere(s, CXX, 1.0f / 60.0f);
    CREDO_FALSUM (p->in_aere);
    CREDO_F32_PROXIMUS (p->y, 0.0f, 0.0001f);

    /* DEORSUM ad solum: stat */
    CREDO_VERUM (_ad_murum_salire(s, CXX) >= ZEPHYRUM);
    _intendere(s, -1.0f, 0.0f);
    _currere(s, CXX, 1.0f / 60.0f);
    CREDO_FALSUM (p->scandit);
    CREDO_FALSUM (p->in_aere);
    CREDO_F32_PROXIMUS (p->y, 0.0f, 0.0001f);

    /* EMERSIO: sursum ad limitem (summum minus MUNDUS_MANUS), deinde
     * in crepidinem: MUNDUS_EMERSIO secundas, postea in summo stat */
    p->intendit = FALSUM;
    _currere(s, XXX, 1.0f / 60.0f);
    CREDO_VERUM (_ad_murum_salire(s, CXX) >= ZEPHYRUM);
    per (k = ZEPHYRUM; k < CCC && (p->scandit || p->in_aere); k++)
    {
        mundus_gradi(&s->mundus, 1.0f / 60.0f);
        si (p->status == MUNDUS_STATUS_EMERGIT)
        {
            si (emersit == ZEPHYRUM)
            {
                CREDO_F32_PROXIMUS (p->emersio_ab[I],
                    8.0f - MUNDUS_MANUS, 0.05f);
            }
            emersit++;
            CREDO_VERUM (p->y <= 8.0001f);
        }
    }
    CREDO_VERUM (emersit >= LVII && emersit <= LXII);
    CREDO_FALSUM (p->scandit);
    CREDO_FALSUM (p->in_aere);
    CREDO_F32_PROXIMUS (p->y, 8.0f, 0.0001f);
    CREDO_VERUM (p->x > 5.5f && p->x < 7.0f);
    CREDO_AEQUALIS_S32 (p->status, MUNDUS_STATUS_QUIES);
    /* inde ambulat ut in solo */
    _currere(s, XXX, 1.0f / 60.0f);
    CREDO_F32_PROXIMUS (p->y, 8.0f, 0.0001f);
    CREDO_VERUM (p->x > 7.0f);

    /* MURUS INCLINATUS (rupes terrae): facies per quattuor cellas
     * (unitatem unam) ab 0 ad IX ascendit, scandibilis; ultra eam
     * planities IX non scandibilis. Corpus totam faciem scandit,
     * murum recedentem sequitur et in planitie stat */
    s = _scaena_muri(c, 9.0f, XX, 0.0f, 10.0f, VERUM);
    p = &s->corpus;
    {
                 MundusMurus  murus;
        constans MundusSolum* t = _murum_inclinare(c, s, IV, 9.0f);

        /* summum: planities supra faciem, non cella faciei proxima */
        CREDO_VERUM (mundus_solum_murus(t, 4.6f, 5.0f,
            MUNDUS_CORPORIS_RADIUS, 0.0f, 1.0f, 0.0f, &murus));
        CREDO_F32_PROXIMUS (murus.summum, 9.0f, 0.0001f);
    }
    CREDO_VERUM (_ad_murum_salire(s, CXX) >= ZEPHYRUM);
    per (k = ZEPHYRUM; k < DCCC && (p->scandit || p->in_aere); k++)
    {
        mundus_gradi(&s->mundus, 1.0f / 60.0f);
    }
    CREDO_FALSUM (p->scandit);
    CREDO_FALSUM (p->in_aere);
    CREDO_F32_PROXIMUS (p->y, 9.0f, 0.0001f);
    CREDO_VERUM (p->x > 6.0f);
    CREDO_AEQUALIS_S32 (p->status, MUNDUS_STATUS_QUIES);

    /* MURUS LENIUS INCLINATUS: facies per VIII cellas (duas
     * unitates) ab 0 ad IX ascendit. Corpus murum recedentem SEQUI
     * debet: loco manens cellas satis altas mox non attingit */
    s = _scaena_muri(c, 9.0f, XX, 0.0f, 10.0f, VERUM);
    p = &s->corpus;
    (vacuum)_murum_inclinare(c, s, VIII, 9.0f);
    CREDO_VERUM (_ad_murum_salire(s, CXX) >= ZEPHYRUM);
    per (k = ZEPHYRUM; k < DCCC && (p->scandit || p->in_aere); k++)
    {
        mundus_gradi(&s->mundus, 1.0f / 60.0f);
    }
    CREDO_FALSUM (p->scandit);
    CREDO_FALSUM (p->in_aere);
    CREDO_F32_PROXIMUS (p->y, 9.0f, 0.0001f);
    CREDO_VERUM (p->x > 7.0f);

    /* MURUS TENUIS (cella una): in summo stari non potest - corpus
     * in limite pendet */
    s = _scaena_muri(c, 6.0f, I, 0.0f, 10.0f, VERUM);
    p = &s->corpus;
    CREDO_VERUM (_ad_murum_salire(s, CXX) >= ZEPHYRUM);
    _currere(s, CCC, 1.0f / 60.0f);
    CREDO_VERUM (p->scandit);
    CREDO_F32_PROXIMUS (p->y, 6.0f - MUNDUS_MANUS, 0.0001f);
    CREDO_AEQUALIS_S32 (p->status, MUNDUS_STATUS_PENDET);

    /* MURUS HUMILIS (II): saltus plenus eum superat - corpus in
     * summo descendit, numquam prehendit */
    s = _scaena_muri(c, 2.0f, XX, 0.0f, 10.0f, VERUM);
    p = &s->corpus;
    CREDO_AEQUALIS_S32 (_ad_murum_salire(s, CXX), -I);
    CREDO_FALSUM (p->in_aere);
    CREDO_F32_PROXIMUS (p->y, 2.0f, 0.0001f);

    /* NON PREHENDIT: murus non scandibilis; bulla dimissa; sine
     * intento; a muro intendens */
    s = _scaena_muri(c, 6.0f, XX, 0.0f, 10.0f, FALSUM);
    CREDO_AEQUALIS_S32 (_ad_murum_salire(s, CXX), -I);
    /* corpus quod scandere non potest; ponere id non mutat */
    s = _scaena_muri(c, 6.0f, XX, 0.0f, 10.0f, VERUM);
    s->corpus.scandere_potest = FALSUM;
    CREDO_AEQUALIS_S32 (_ad_murum_salire(s, CXX), -I);
    s->corpus.scandere_potest = VERUM;
    CREDO_VERUM (mundus_corpus_ponere(&s->mundus, &s->corpus, 4.0f,
        5.0f));
    CREDO_VERUM (s->corpus.scandere_potest);
    CREDO_VERUM (_ad_murum_salire(s, CXX) >= ZEPHYRUM);
    s = _scaena_muri(c, 6.0f, XX, 0.0f, 10.0f, VERUM);
    p = &s->corpus;
    _intendere(s, 1.0f, 0.0f);
    _currere(s, XXX, 1.0f / 60.0f);
    p->salire_vult     = VERUM;
    p->saltum_dimisit  = VERUM;
    _currere(s, CXX, 1.0f / 60.0f);
    CREDO_FALSUM (p->scandit);
    CREDO_F32_PROXIMUS (p->y, 0.0f, 0.0001f);
    p->saltum_dimisit  = FALSUM;
    p->intendit        = FALSUM;
    p->salire_vult     = VERUM;
    _currere(s, CXX, 1.0f / 60.0f);
    CREDO_FALSUM (p->scandit);
    _intendere(s, -1.0f, 0.0f);
    p->salire_vult = VERUM;
    _currere(s, X, 1.0f / 60.0f);
    CREDO_FALSUM (p->scandit);

    /* FINIS MURI: murus z in [3, 7] - repens ad finem sistit et
     * pendet (ultra murum non repit) */
    s = _scaena_muri(c, 6.0f, XX, 3.0f, 7.0f, VERUM);
    p = &s->corpus;
    CREDO_VERUM (_ad_murum_salire(s, CXX) >= ZEPHYRUM);
    y = p->y;
    _intendere(s, 0.0f, 1.0f);
    _currere(s, CCC, 1.0f / 60.0f);
    CREDO_VERUM (p->scandit);
    CREDO_AEQUALIS_S32 (p->status, MUNDUS_STATUS_PENDET);
    CREDO_VERUM (p->z > 6.0f && p->z < 7.5f);
    CREDO_F32_PROXIMUS (p->y, y, 0.0001f);

    /* PONERE et FERRE scansionem purgant */
    s = _scaena_muri(c, 6.0f, XX, 0.0f, 10.0f, VERUM);
    p = &s->corpus;
    CREDO_VERUM (_ad_murum_salire(s, CXX) >= ZEPHYRUM);
    CREDO_VERUM (mundus_corpus_ponere(&s->mundus, p, 1.0f, 2.0f));
    CREDO_FALSUM (p->scandit);
    CREDO_VERUM (_ad_murum_salire(s, CCC) < ZEPHYRUM);
    CREDO_VERUM (mundus_corpus_ponere(&s->mundus, p, 4.0f, 5.0f));
    CREDO_VERUM (_ad_murum_salire(s, CXX) >= ZEPHYRUM);
    mundus_corpus_ferre(p, 2.0f, 3.0f, 2.0f, 0.0f,
        MUNDUS_STATUS_CADIT, 0.01f);
    CREDO_FALSUM (p->scandit);
}

/* altitudo summa cum saltus quoties descendere incipit iteratur */
interior f32
_altitudo_saltuum (
    Scaena* s,
       i32  petitiones)
{
    f32 summum = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < CD; k++)
    {
        si (   petitiones > ZEPHYRUM && (!s->corpus.in_aere
            || s->corpus.celeritas_y <= 0.0f))
        {
            petitiones--;
            s->corpus.salire_vult = VERUM;
        }
        mundus_gradi(&s->mundus, 0.01f);
        summum = s->corpus.y > summum ? s->corpus.y : summum;
        si (!s->corpus.in_aere)
        {
            frange;
        }
    }
    redde summum;
}

/* res emptae in hypogeo hic quoque valent */
interior vacuum
_sectio_auctus (
    CredoContextus* c)
{
          Scaena* s = _scaena(c, 6.0f, 4.0f);
    MundusAuctus  a;

    memset(&a, ZEPHYRUM, magnitudo(a));
    CREDO_GRADUS("altior saltus; altitudo ut data");
    CREDO_F32_PROXIMUS (_altitudo_saltuum(s, I), 2.4f, 0.05f);
    a.saltus = 0.5f;
    mundus_corpus_augere(&s->corpus, &a);
    CREDO_F32_PROXIMUS (_altitudo_saltuum(s, I), 3.6f, 0.05f);

    CREDO_GRADUS("saltus in aere: solitus unus, deinde additi");
    a.saltus = 0.0f;
    mundus_corpus_augere(&s->corpus, &a);
    CREDO_F32_PROXIMUS (_altitudo_saltuum(s, V), 4.8f, 0.1f);
    a.saltus_aeris = II;
    mundus_corpus_augere(&s->corpus, &a);
    CREDO_F32_PROXIMUS (_altitudo_saltuum(s, V), 9.6f, 0.2f);

    CREDO_GRADUS("cursus celerior, ambulatio eadem");
    s         = _scaena(c, 3.55f, 1.5f);
    a.cursus  = 0.6f;
    mundus_corpus_augere(&s->corpus, &a);
    _intendere(s, 0.0f, 1.0f);
    _currere(s, X, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.celeritas, MUNDUS_CELERITAS, 0.001f);
    s->corpus.currere_vult = VERUM;
    _currere(s, L, 0.01f);
    CREDO_F32_PROXIMUS (s->corpus.celeritas, 14.4f, 0.01f);

    CREDO_GRADUS("ictus additi pleni veniunt, ablati abeunt");
    a.ictus = II;
    mundus_corpus_augere(&s->corpus, &a);
    CREDO_F32_PROXIMUS (s->corpus.ictus_copia, 7.0f, 0.0001f);
    mundus_corpus_augere(&s->corpus, &a);
    CREDO_F32_PROXIMUS (s->corpus.ictus_copia, 7.0f, 0.0001f);
    CREDO_VERUM (mundus_corpus_ponere(&s->mundus, &s->corpus, 3.55f,
        1.5f));
    CREDO_F32_PROXIMUS (s->corpus.ictus_copia, 7.0f, 0.0001f);
    a.ictus = ZEPHYRUM;
    mundus_corpus_augere(&s->corpus, &a);
    CREDO_F32_PROXIMUS (s->corpus.ictus_copia, 5.0f, 0.0001f);
}

hic_manens constans CredoSectio SECTIONES[] = {

    { "celeritas", _sectio_celeritas, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cursus", _sectio_cursus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "saltus", _sectio_saltus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lacus altus", _sectio_lacus_altus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aqua", _sectio_aqua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ictus", _sectio_ictus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "diagonalis", _sectio_diagonalis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rupes", _sectio_rupes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lapsus_parietis", _sectio_lapsus_parietis, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "clivus", _sectio_clivus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "margo", _sectio_margo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mora_longa", _sectio_mora_longa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "facies", _sectio_facies, NIHIL, NIHIL, NIHIL, NIHIL },
    { "quies", _sectio_quies, NIHIL, NIHIL, NIHIL, NIHIL },
    { "transitus", _sectio_transitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ponere", _sectio_ponere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vacua", _sectio_vacua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "murus", _sectio_murus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "scansio", _sectio_scansio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "auctus", _sectio_auctus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("mundus", SECTIONES);
}
