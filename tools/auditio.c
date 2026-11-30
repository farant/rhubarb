/* auditio.c - praeparata sonitus, cantilenas et carmina audire (sonus
 * S1, S4, S6)
 *
 * Sonitum praeparatum reddit in plagulam WAV et per afplay sonat;
 * cantilenam (cantus.h) per exitum vivum (auditus) sonat -
 * instrumentum aurium, non probatio: probationes numeros iudicant,
 * hoc Franus et Claudius auribus iudicant.
 *
 *   auditio                        praeparata cum longitudinibus
 *   auditio radius [semen]         /tmp/auditio_radius.wav, deinde afplay
 *   auditio radius 7 -via x.wav    plagulam solam scribit (non sonat)
 *   auditio -omnes                 omnia ordine sonat
 *
 *   auditio -cantus "t180 o6 l16 e g# b >e8"     vivum, colore 'tonus'
 *   auditio -cantus "..." -praeparatum radius   notae sine '@' hoc colore
 *   auditio -cantus "..." -intactus             color intactus (tenere
 *                                               FALSUM: campana, ictus)
 *   auditio -cantus "..." -via x.wav            per mixturam offline in
 *                                               WAV stereo (non sonat)
 *   auditio -cantus "..." 7                     semen
 *
 *   auditio -cantuale                  cantilenae libri ordinarii
 *   auditio -genus finis [semen]       cantilena generis sorte (semen
 *                                      absens = horologium)
 *   auditio -cantilena arpeggium       cantilena per titulum
 *
 *   auditio -carmina                   carmina libri ordinarii:
 *                                      titulus, clavis, metrum, tempus,
 *                                      mensurae; partes (instrumentum,
 *                                      notae, ambitus)
 *   auditio -instrumenta               instrumenta omnia: praeparata
 *                                      (tibia.h) et instrumentarium
 *                                      (instrumentarium.stml) - genus,
 *                                      ambitus
 *   auditio -carmen korobeiniki        vivum, semel; mensura currens
 *                                      monstratur
 *   auditio -carmen T -iterare         vivum, iterans (Ctrl-C finit)
 *   auditio -carmen T -pars bassus     pars sola (solus)
 *   auditio -carmen T -via x.wav       in WAV stereo, semel (non sonat)
 *   auditio -carmen T -partitura       partitura ut textus
 *       [-mensurae 9-12] [-pars P]     (partitura.h), sine sono; -pars
 *       [-harmonia] [-explicatio]      hic = sola pars; -harmonia:
 *       [-functio] [-acorda]           linea acordorum (harmonia.h);
 *                                      -acorda: acorda declarata
 *                                      (<acorda>) ut scripta;
 *                                      -explicatio: acorda per
 *                                      fenestras bassi, notae alienae
 *                                      (explicatio.h); -functio: gradus
 *                                      Romani et cadentiae (functio.h)
 *   auditio -carmen T -tonus           tonus partium monodicarum in
 *                                      clave modali (tonus.h): linea
 *                                      per partem
 *   auditio -carmen T -censura         regulae musicae (censura.h):
 *       [-regulae +dissonantia,-ambitus]  ordinariae mutatae, aut
 *       [-regulae parallelae,lineae]      hae solae; exitus 3 si
 *                                      inventa (0 si nulla)
 *   auditio -liber x.stml -carmina     liber externus (filum),
 *   auditio -liber x.stml -carmen T    iudicatus ut ordinarius; vitium
 *                                      cum carmine, parte, frusto,
 *                                      offset
 *
 *   auditio -musicxml x.mxl            partitura MusicXML (.xml/.mxl)
 *       [-strictus] [-titulus T]       in carmen (musicxml_carmen.h):
 *                                      liber '<carmina>' in stdout,
 *                                      monita et relatio in stderr;
 *                                      exitus 3 si approximationes, 1
 *                                      si VITIUM aut strictus recusat;
 *                                      sine titulo operis aut motus
 *                                      titulus = nomen plagulae
 *   auditio -musicxml x.mxl -sonare    convertit et sonat ut -carmen
 *                                      (titulum scire non oportet)
 *   auditio -musicxml x.mxl -censura   cum -carmen, -censura,
 *       (-partitura, -recensio, ...)   -partitura, -recensio, -via ...:
 *                                      liber conversus pro -liber;
 *                                      -carmen ordinarie titulus eius
 *   auditio -gabc x.gabc               cantus gabc (gabc_carmen.h)
 *       [-strictus] [-titulus T]       ut -musicxml in omnibus (G12):
 *       [-do P]                        solum liber in stdout, cum
 *                                      -sonare, -carmen, -partitura ...
 *                                      fons libri; -do altitudo do
 *                                      ("F4", "Bb3"; ordinarie nota
 *                                      altissima = F4); sine name
 *                                      titulus = nomen plagulae.
 *                                      -gabc et -musicxml simul: usus
 *   auditio -psalmus x.txt             psalmus punctatus in tono
 *       -signum "8 G" [-titulus T]     (psalmodia.h, tabula infixa
 *       [-sine-gloria] [-antiqua]      toni_psalmorum_infixum.h): gabc
 *                                      in stdout; admonitiones
 *                                      'via:linea:columna: causa' in
 *                                      stderr et exitus 1 (gabc tamen
 *                                      scriptum); -signum ignotum:
 *                                      exitus 1; -sine-gloria sine
 *                                      Gloria Patri; -antiqua mediatio
 *                                      ad libitum (VI). Cum -sonare,
 *                                      -carmen, -partitura ...: gabc
 *                                      ut -gabc convertitur (titulus
 *                                      ordinarie nomen plagulae);
 *                                      admonitiones non sonantur
 *
 *   auditio -carmen T -auscultare      numeri soni (auscultatio.h):
 *                                      apex, tonsura, rms totius,
 *                                      partis solae, mensurae; exitus
 *                                      3 si tonsura aut mensura TACITA
 *   auditio -carmen T -recensio        omnia uno transitu
 *       [-regulae ...] [-json]         (recensio_carminis.h):
 *       [-partitura [-harmonia]]       summarium, censura, sonus,
 *                                      tacitae; -json pro MCP; exitus
 *                                      3 si monita
 *
 *   auditio radius 7 -inspicere        auris (auris.h, spec auris):
 *       [-imago x.png] [-json]         relatio textus in stdout -
 *       [-conferre B] [-circulus]      buffer idem quod -via scriberet
 *   auditio -cantus ... -inspicere     (f32, D11), pro omni modo
 *   auditio -carmen T -inspicere       (praeparatum, -cantus, -genus,
 *   auditio -gabc x.gabc -inspicere    -cantilena, -carmen, -gabc,
 *   auditio -wav x.wav -inspicere      -musicxml, -psalmus) aut WAV;
 *                                      -imago pictura MCC x DC (PNG);
 *                                      -json omnia per tabulam;
 *                                      -conferre B = x.wav aut
 *                                      praeparatum[:semen]: verba B ad
 *                                      A; -circulus (praeparatum aut
 *                                      -wav): sine sutura reddit et
 *                                      suturam metitur (linea
 *                                      'sutura').
 *                                      Exitus 0 metitum (vitia in
 *                                      relatione), 1 lectio/memoria, 2
 *                                      usus
 *
 *   auditio -carmen T -mensura P M     emendatio.h: textus mensurae
 *                                      M partis P, status initii (o l
 *                                      v @) - textus novus in eo
 *                                      legitur
 *   auditio -carmen T -ponere          nota ad locum altitudinem N
 *       P M:T N                        ("G2", "Bb3") accipit
 *   auditio -carmen T -substituere     mensura M textu MML novo;
 *       P M "mml"                      status finis restitutus
 *       [-scribere]                    SICCUM nisi -scribere (cum
 *                                      -liber solo: liber scriptus;
 *                                      carmina.stml deinde per
 *                                      tools/carmina_infigere.sh)
 *   auditio -carmen T -copiare P M[-N] mensurae M..N partis P in [Q:]K,
 *       [Q:]K [+g|-g] [-semitonia]     gradibus g diatonicis (aut
 *       [-repetere R] [-scribere]      semitoniis); R: sequentia
 *
 * Carmen per concentum et cantorem - via eadem ac vicus: pulsus X ms
 * (concentus_agere, cantor_agere). Vivum: exitus = concentus_auditus;
 * WAV et -auscultare: auscultatio_reddere (exitus scripturae, quadrum
 * 0 = pulsus 0) - eadem logica prospectus sine horologio. Finis:
 * cantor non sonat et nulla vox vivit (caudae inclusae).
 *
 * Cantus: voces = notae (potentia II, >= XVI), quia cantus_iussa_parare
 * sedes OMNES statim capit - voces pauciores notas futuras surriperent.
 * Vivum: momentum = nunc + mora + margo; exit cum vox ultima finita
 * (cauda remissionis inclusa). Eadem iussa offline et vivum.
 *
 * Usus: ./tools/auditio_struere.sh && bin/auditio radius (instrumentum
 *   domus: ~/.bin/auditio per 'bin/fabrica sanare installata' in main)
 *
 * Exitus: 0 bene, 1 praeparatum ignotum, cantus vitiosus, sine sono,
 * scriptio fracta, emendatio aut conversio recusata, 2 usus, 3
 * censura invenit aut conversio approximavit.
 */
/* plagula provenientiae (fabrica T7): '-provenientia' respondetur -
 * sine ea installatio (sanare installata) auditionem recusat */
/* <aedilis obiectum="build/fabrica/provenientia/auditio.c"/> */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "processus.h"
#include "sonus.h"
#include "sonitus.h"
#include "sonus_wav.h"
#include "mixtura.h"
#include "auditus.h"
#include "cantus.h"
#include "cantuale.h"
#include "carmen.h"
#include "cantor.h"
#include "concentus.h"
#include "concentus_auditus.h"
#include "partitura.h"
#include "censura.h"
#include "tonus.h"
#include "auscultatio.h"
#include "harmonia.h"
#include "explicatio.h"
#include "functio.h"
#include "recensio_carminis.h"
#include "emendatio.h"
#include "carmina_infixum.h"
#include "musicxml.h"
#include "musicxml_carmen.h"
#include "gabc.h"
#include "gabc_carmen.h"
#include "psalmodia.h"
#include "toni_psalmorum_infixum.h"
#include "json.h"
#include "auris.h"
#include "auris_relatio.h"
#include "auris_pictura.h"
#include "chorda_aedificator.h"
#include "filum.h"
#include "provenientia.h"
#include <math.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* afplay plus longitudine soni numquam eget; terminus durus contra
 * pendentiam */
#define AUDITIO_MORA_MS (XXX * M)
/* cantus vivus: L ms ultra moram exitus, ne nota prima tarda sit */
#define AUDITIO_MARGO   (II * M + CD)
#define AUDITIO_PRAEFIXUM "auditio: cantus: "
/* -circulus: transitus sonitus_reddere_sine_sutura (C ms) */
#define AUDITIO_TRANSITUS_CIRCULI (IV * M + DCCC)
/* -imago: mensura picturae auris */
#define AUDITIO_IMAGO_LATITUDO    MCC
#define AUDITIO_IMAGO_ALTITUDO    DC

interior vacuum
_praeparata_monstrare (
    vacuum)
{
    i32 k;

    per (k = ZEPHYRUM; k < sonitus_praeparatorum_numerus(); k++)
    {
        constans character* titulus   = sonitus_praeparati_titulus(k);
        constans SonitusParametra* p  = sonitus_praeparatum(titulus);

        imprimere("  %-10s %6.3f s   varietas %.2f\n", titulus,
                  (duplex)sonitus_longitudo(p, I)
                      / (duplex)SONUS_FREQUENTIA,
                  (duplex)p->varietas);
    }
}

/* praeparatum in exempla mono (buffer quod -via scribit et -inspicere
 * metitur); circulus: sine sutura (D13, transitus C ms). FALSUM cum
 * vitio monstrato */
interior b32
_praeparatum_reddere (
    constans character* titulus,
                   i64  semen,
                   b32  circulus,
               Piscina* piscina,
                  f32** exempla,
                   i32* quadra)
{
     constans SonitusParametra* p = sonitus_praeparatum(titulus);
                           i32  n;

    si (p == NIHIL)
    {
        fprintf(stderr, "auditio: praeparatum ignotum '%s'\n", titulus);
        redde FALSUM;
    }
    n = sonitus_longitudo(p, semen);
    *exempla = (f32*)piscina_allocare(piscina, (memoriae_index)n
                                               * magnitudo(f32));
    si (*exempla == NIHIL)
    {
        fprintf(stderr, "auditio: memoria deest\n");
        redde FALSUM;
    }
    *quadra = circulus
        ? sonitus_reddere_sine_sutura(p, semen, *exempla, n,
                                      AUDITIO_TRANSITUS_CIRCULI)
        : sonitus_reddere(p, semen, *exempla, n);
    redde VERUM;
}

/* reddit, scribit, et (si sonare) per afplay sonat; FALSUM si deficit */
interior b32
_audire (
    constans character* titulus,
                   i64  semen,
    constans character* via,
                   b32  sonare,
               Piscina* piscina)
{
    f32* exempla;
    i32  scripta;

    si (via == NIHIL)
    {
        redde FALSUM;
    }
    si (!_praeparatum_reddere(titulus, semen, FALSUM, piscina, &exempla,
                              &scripta))
    {
        redde FALSUM;
    }
    si (!sonus_wav_scribere(via, exempla, scripta, I, SONUS_FREQUENTIA,
                            piscina))
    {
        fprintf(stderr, "auditio: scribi non potuit '%s'\n", via);
        redde FALSUM;
    }
    imprimere("%s (semen %lu): %.3f s -> %s\n", titulus,
              (longus insignatus)semen,
              (duplex)scripta / (duplex)SONUS_FREQUENTIA, via);
    si (sonare)
    {
        constans character* argumenta[III];
         ProcessusResultus  r;

        argumenta[ZEPHYRUM] = "afplay";
        argumenta[I] = via;
        argumenta[II] = NIHIL;
        r = processus_exsequi(argumenta, AUDITIO_MORA_MS, piscina);
        si (!r.successus || r.codex_exitus != ZEPHYRUM)
        {
            fprintf(stderr, "auditio: afplay fractum (exitus %u)\n",
                    r.codex_exitus);
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* /tmp/auditio_<titulus>.wav in piscina */
interior constans character*
_via_temporaria (
    constans character* titulus,
               Piscina* piscina)
{
    memoriae_index  n    = strlen(titulus) + XXXII;
         character* via  = (character*)piscina_allocare(piscina, n);

    si (via == NIHIL)
    {
        redde NIHIL;
    }
    sprintf(via, "/tmp/auditio_%s.wav", titulus);
    redde via;
}


/* ==================================================
 * -inspicere (auris, spec auris IV; D4: analysis in lib/auris*, hic
 * testa sola)
 * ================================================== */

/* sonus inspiciendus: buffer f32 modi cuiusque (aut WAV) et fons */
nomen structura {
                   f32* exempla;
                   i32  quadra;
                   i32  canales;
                   i32  frequentia;
    constans character* fons;
} AuditioSonus;

/* "radius (semen 7)" aut "radius (semen 7, circulus)" */
interior constans character*
_fons_praeparati (
    constans character* titulus,
                   i64  semen,
                   b32  circulus,
               Piscina* piscina)
{
    character* s = (character*)piscina_allocare(piscina,
                       (memoriae_index)strlen(titulus) + LXIV);

    si (s != NIHIL)
    {
        sprintf(s, "%s (semen %lu%s)", titulus,
            (longus insignatus)semen,
                circulus ? ", circulus" : "");
    }
    redde s;
}

/* WAV in sonum; FALSUM cum causa lectoris monstrata */
interior b32
_wav_legere (
    constans character* via,
               Piscina* piscina,
          AuditioSonus* s)
{
    ChordaAedificator* causa = chorda_aedificator_creare(piscina,
        CCLVI);
              SonusWav wav;
                chorda c;

    si (causa == NIHIL)
    {
        fprintf(stderr, "auditio: memoria deest\n");
        redde FALSUM;
    }
    si (!sonus_wav_legere(via, piscina, &wav, causa))
    {
        c = chorda_aedificator_spectare(causa);
        fprintf(stderr, "auditio: %s: %.*s\n", via, (integer)c.mensura,
                (constans character*)c.datum);
        redde FALSUM;
    }
    s->exempla     = wav.exempla;
    s->quadra      = wav.quadra;
    s->canales     = wav.canales;
    s->frequentia  = wav.frequentia;
    s->fons        = via;
    redde VERUM;
}

/* praeparatum in sonum mono */
interior b32
_praeparatum_sonus (
    constans character* titulus,
                   i64  semen,
                   b32  circulus,
               Piscina* piscina,
          AuditioSonus* s)
{
    si (!_praeparatum_reddere(titulus, semen, circulus, piscina,
                              &s->exempla, &s->quadra))
    {
        redde FALSUM;
    }
    s->canales     = I;
    s->frequentia  = SONUS_FREQUENTIA;
    s->fons = _fons_praeparati(titulus, semen, circulus,
        piscina);
    redde s->fons != NIHIL;
}

/* sonus B collationis: WAV (via cum '/' aut ".wav") aut
 * praeparatum[:semen] (semen absens = I); circulus ut A */
interior b32
_sonum_alterum (
    constans character* b,
                   b32  circulus,
               Piscina* piscina,
          AuditioSonus* s)
{
    memoriae_index  n = strlen(b);
         character* titulus;
         character* duo;
               i64  semen = I;

    si (   strchr(b, '/') != NIHIL
        || (n >= IV && strcmp(b + n - IV, ".wav") == ZEPHYRUM))
    {
        redde _wav_legere(b, piscina, s);
    }
    titulus = (character*)piscina_allocare(piscina, n + I);
    si (titulus == NIHIL)
    {
        fprintf(stderr, "auditio: memoria deest\n");
        redde FALSUM;
    }
    memcpy(titulus, b, n + I);
    duo = strchr(titulus, ':');
    si (duo != NIHIL)
    {
        character* finis;

        *duo   = '\0';
        semen  = (i64)strtoul(duo + I, &finis, X);
        si (*finis != '\0' || finis == duo + I)
        {
            fprintf(stderr, "auditio: -conferre B: via.wav aut "
                    "praeparatum[:semen] (non '%s')\n", b);
            redde FALSUM;
        }
    }
    redde _praeparatum_sonus(titulus, semen, circulus, piscina, s);
}

/* sonum A metitur; relatio, -json aut collatio cum B in stdout;
 * -imago pictura A. Exitus 0, 1 (memoria, B, scriptio) */
interior integer
_inspicere (
    constans AuditioSonus* s,
                      b32  circulus,
       constans character* imago,
                      b32  json,
       constans character* conferre,
                  Piscina* piscina)
{
         AurisOptiones  optiones;
         AurisAnalysis* a;
         AurisAnalysis* b;
          AuditioSonus  alter;
     ChordaAedificator* t;
                chorda  textus;

    optiones.circulus  = circulus;
    optiones.ordines   = ZEPHYRUM;
    a = auris_metiri(s->exempla, s->quadra, s->canales, s->frequentia,
                     &optiones, piscina);
    t = chorda_aedificator_creare(piscina, M * IV);
    si (a == NIHIL || t == NIHIL)
    {
        fprintf(stderr, "auditio: memoria deest\n");
        redde I;
    }
    si (conferre != NIHIL)
    {
        si (!_sonum_alterum(conferre, circulus, piscina, &alter))
        {
            redde I;
        }
        b = auris_metiri(alter.exempla, alter.quadra, alter.canales,
                         alter.frequentia, &optiones, piscina);
        si (b == NIHIL)
        {
            fprintf(stderr, "auditio: memoria deest\n");
            redde I;
        }
        auris_conferre(a, chorda_ex_literis(s->fons, piscina), b,
                       chorda_ex_literis(alter.fons, piscina), t);
    }
    alioquin si (json)
    {
        si (!auris_json_scribere(a, chorda_ex_literis(s->fons, piscina),
                                 t, piscina))
        {
            fprintf(stderr, "auditio: memoria deest\n");
            redde I;
        }
        chorda_aedificator_appendere_literis(t, "\n");
    }
    alioquin
    {
        auris_relationem_scribere(a, chorda_ex_literis(s->fons,
            piscina),
                                  t);
    }
    textus = chorda_aedificator_spectare(t);
    (vacuum)fwrite(textus.datum, (size_t)I, (size_t)textus.mensura,
                   stdout);
    si (   imago != NIHIL
        && !auris_picturam_scribere(a, AUDITIO_IMAGO_LATITUDO,
                                    AUDITIO_IMAGO_ALTITUDO, imago,
                                    piscina))
    {
        fprintf(stderr, "auditio: imago scribi non potuit '%s'\n",
                imago);
        redde I;
    }
    redde ZEPHYRUM;
}

interior vacuum
_dormire_ms (
    i32 ms)
{
    struct timespec t;

    t.tv_sec   = (time_t)(ms / M);
    t.tv_nsec  = (long)(ms % M) * 1000000L;
    (vacuum)nanosleep(&t, NIHIL);
}

/* textus, deinde '^' sub octeto vitii */
interior vacuum
_vitium_monstrare (
       constans character* textus,
    constans CantusVitium* vitium)
{
    i32 k;

    fprintf(stderr, "%s%s\n", AUDITIO_PRAEFIXUM, textus);
    per (k = ZEPHYRUM;
         k < (i32)strlen(AUDITIO_PRAEFIXUM) + vitium->offset; k++)
    {
        fputc(' ', stderr);
    }
    fprintf(stderr, "^ %s\n", vitium->causa);
}


/* ==================================================
 * Carmen: cantor super concentum (S6d)
 * ================================================== */

/* pulsus hospitis, ms - via eadem ac vicus */
#define AUDITIO_PULSUS_MS X

/* Ctrl-C in vivo: cantor sistitur, voces evanescunt, exitus
 * clauditur */
hic_manens volatilis sig_atomic_t interruptum = ZEPHYRUM;

interior vacuum
_interrumpere (
    integer signum)
{
    (vacuum)signum;
    interruptum = I;
}

/* mensurae carminis (ultima quae ante finem incipit) */
interior i32
_mensurae (
    constans Carmen* k)
{
    i32 m = I;

    dum (carmen_pulsus_mensurae(k, m + I) < k->pulsus)
    {
        m++;
    }
    redde m;
}

/* mensura (1 = prima) in qua pulsus jacet */
interior i32
_mensura_pulsus (
    constans Carmen* k,
                s64  pulsus)
{
    i32 m = I;

    dum (carmen_pulsus_mensurae(k, m + I) <= pulsus)
    {
        m++;
    }
    redde m;
}

/* summarium: carmen una linea, pars quaeque una linea - lectori et
 * agenti (sine sono) */
interior vacuum
_carmen_monstrare (
    constans Carmen* k,
           Piscina* piscina)
{
      constans character* clavis       = "c";
      constans character* modus        = "maior";
                     i32  numerator    = IV;
                     i32  denominator  = IV;
               character  metrum[XVI];
                     i32  i;

    si (k->numerus_clavium > ZEPHYRUM)
    {
        clavis  = partitura_clavis_littera(&k->claves[ZEPHYRUM]);
        modus   = partitura_clavis_modus(&k->claves[ZEPHYRUM]);
    }
    si (k->numerus_metrorum > ZEPHYRUM)
    {
        numerator    = k->metra[ZEPHYRUM].numerator;
        denominator  = k->metra[ZEPHYRUM].denominator;
    }
    si (k->numerus_metrorum > ZEPHYRUM && k->metra[ZEPHYRUM].liberum)
    {
        strcpy(metrum, "liberum");
    }
    alioquin
    {
        sprintf(metrum, "%u/%u", numerator, denominator);
    }
    imprimere("%.*s: %s %s, %s, %u quartae/min, %u mensurae, "
              "%.3f s\n", (integer)k->titulus.mensura,
              (constans character*)k->titulus.datum, clavis,
              modus, metrum,
              k->tempora_scripta[ZEPHYRUM].tempus, _mensurae(k),
              (duplex)cantus_quadrum_pulsus(k->tempora,
                  k->numerus_temporum, k->pulsus)
                  / (duplex)SONUS_FREQUENTIA);
    per (i = ZEPHYRUM; i < k->numerus_partium; i++)
    {
        constans CarmenPars* p    = &k->partes[i];
           PartituraAmbitus  amb  = partitura_ambitus(p);
          ChordaAedificator* a    = chorda_aedificator_creare(piscina,
                                        XVI);
                     chorda ambitus;

        ambitus = chorda_ex_literis("-", piscina);
        si (   a != NIHIL && amb.numerus > ZEPHYRUM
            && partitura_notam_scribere(k, amb.infima,
                   amb.pulsus_infimae, a)
            && chorda_aedificator_appendere_literis(a, "..")
            && partitura_notam_scribere(k, amb.summa, amb.pulsus_summae,
                   a))
        {
            ambitus = chorda_aedificator_finire(a);
        }
        imprimere("  %-10.*s %-12.*s lucrum %.2f  notae %3u  "
                  "%.*s%s%s",
            (integer)p->titulus.mensura,
            (constans character*)p->titulus.datum,
            (integer)p->instrumentum.mensura,
            (constans character*)p->instrumentum.datum,
            (duplex)p->lucrum, amb.numerus, (integer)ambitus.mensura,
            (constans character*)ambitus.datum,
            p->mutus ? "  mutus" : "",
            p->solus ? "  solus" : "");
        si (p->positio != 0.0f)
        {
            imprimere("  positio %+.2f", (duplex)p->positio);
        }
        si (p->reverberatio != 0.0f)
        {
            imprimere("  reverberatio %.2f", (duplex)p->reverberatio);
        }
        imprimere("\n");
    }
    si (k->lucrum_reverberationis > 0.0f)
    {
        imprimere("  aula: magnitudo %.2f  mollities %.2f  latitudo "
                  "%.2f  reditus %.2f\n", (duplex)k->reverberatio.aula,
                  (duplex)k->reverberatio.mollities,
                  (duplex)k->reverberatio.latitudo,
                  (duplex)k->lucrum_reverberationis);
    }
    /* instrumenta carminis et libri (genus); instrumentarii non hic
     * (-instrumenta) */
    per (i = ZEPHYRUM;
         i < k->numerus_instrumentorum - k->numerus_instrumentarii; i++)
    {
         constans CarmenInstrumentum* x = &k->instrumenta[i];
                                 s32  g = (s32)(x->parametra.genus
                                     + 0.5f);

        imprimere("%s%.*s (%s)%s", i
            == ZEPHYRUM ? "  instrumenta: " : ", ",
                  (integer)x->titulus.mensura,
                  (constans character*)x->titulus.datum,
                  tibia_generis_titulus((TibiaGenus)g) != NIHIL
                      ? tibia_generis_titulus((TibiaGenus)g) : "?",
                  i + I == k->numerus_instrumentorum
                      - k->numerus_instrumentarii ? "\n" : "");
    }
}

/* -instrumenta: praeparata (tibia.h; ambitus ex tabula censurae) et
 * instrumentarium ordinarium (instrumentarium.stml; ambitus suus):
 * titulus, genus, ambitus. Exitus 1 si instrumentarium fractum */
interior s32
_instrumenta_monstrare (
    Piscina* piscina)
{
    CarmenInstrumentum* x;
                   i32  n;
                   i32  i;
                   i32  infima;
                   i32  summa;
        CarminisVitium  vitium;
    constans character* t;

    imprimere("praeparata (tibia.h):\n");
    per (i = ZEPHYRUM; (t = tibia_praeparati_titulus(i)) != NIHIL; i++)
    {
         constans TibiaParametra* p = tibia_praeparatum(t);
                             s32  g = (s32)(p->genus + 0.5f);

        imprimere("  %-20s %-10s", t,
                  tibia_generis_titulus((TibiaGenus)g) != NIHIL
                      ? tibia_generis_titulus((TibiaGenus)g) : "?");
        si (censura_ambitus_ordinarius(NIHIL, chorda_ex_literis(t,
                                       piscina), &infima, &summa))
        {
            imprimere(" ambitus %u..%u", (insignatus integer)infima,
                      (insignatus integer)summa);
        }
        imprimere("\n");
    }
    memset(&vitium, ZEPHYRUM, magnitudo(vitium));
    si (!instrumentarium_ordinarium(piscina, &x, &n, &vitium))
    {
        fprintf(stderr, "auditio: instrumentarium fractum: %s\n",
                vitium.causa != NIHIL ? vitium.causa : "?");
        redde I;
    }
    imprimere("instrumentarium (instrumentarium.stml):\n");
    per (i = ZEPHYRUM; i < n; i++)
    {
        s32 g = (s32)(x[i].parametra.genus + 0.5f);

        imprimere("  %-20.*s %-10s", (integer)x[i].titulus.mensura,
                  (constans character*)x[i].titulus.datum,
                  tibia_generis_titulus((TibiaGenus)g) != NIHIL
                      ? tibia_generis_titulus((TibiaGenus)g) : "?");
        si (x[i].infima != ZEPHYRUM || x[i].summa != CXXVII)
        {
            imprimere(" ambitus %u..%u",
                (insignatus integer)x[i].infima,
                      (insignatus integer)x[i].summa);
        }
        imprimere("\n");
    }
    redde ZEPHYRUM;
}

/* vitium libri: carmen, pars, frustum, offset, causa */
interior vacuum
_vitium_carminis (
         constans character* via_libri,
    constans CarminisVitium* vitium)
{
    fflush(stdout);   /* ordo cum stdout in canali */
    fprintf(stderr,
        "auditio: %s: carmen '%.*s' pars '%.*s' frustum %d offset %u: "
            "%s\n",
            via_libri != NIHIL ? via_libri : "carmina.stml",
            (integer)vitium->carmen.mensura,
            (constans character*)vitium->carmen.datum,
            (integer)vitium->pars.mensura,
            (constans character*)vitium->pars.datum,
            (integer)vitium->frustum, vitium->offset, vitium->causa);
}

/* titulus ex via partiturae: nomen plagulae sine directorio et sine
 * extensione ultima ('musica/nata_lux_80317.mxl' -> 'nata_lux_80317').
 * Pro partitura sine titulo operis aut motus (aliter conversor
 * 'musicxml' scriberet); conversor eum plicat */
interior chorda
_titulus_ex_via (
    constans character* via,
               Piscina* piscina)
{
     constans character* initium = strrchr(via, '/');
     constans character* punctum;
                 chorda  titulus;

    initium = initium != NIHIL ? initium + I : via;
    punctum = strrchr(initium, '.');
    titulus = chorda_ex_literis(initium, piscina);
    si (punctum != NIHIL && punctum > initium)
    {
        titulus = chorda_sectio(titulus, ZEPHYRUM,
            (i32)(punctum - initium));
    }
    redde titulus;
}

/* finis communis -musicxml et -gabc (M12, gabc G12): relatio
 * conversoris in stderr; carmen conversum -> liber '<carmina>' relectus
 * in *liber, titulus eius in *titulus_carminis. Exitus 0, 3 cum
 * approximationibus, 1 non scriptum (causa) aut liber non legitur */
interior integer
_conversionem_perficere (
      constans character*  via,
                     b32   scriptum,
      constans character*  causa,
                  chorda   carmen,
                  chorda   relatio,
                     i32   approximationes,
                 Piscina*  piscina,
                  chorda*  liber,
      constans character** titulus_carminis)
{
    ChordaAedificator* b = chorda_aedificator_creare(piscina,
        MMMCMXCIX);
               Carmina relectus;
        CarminisVitium vitium;

    fflush(stdout);
    fprintf(stderr, "%.*s", (integer)relatio.mensura,
            (constans character*)relatio.datum);
    si (!scriptum)
    {
        fprintf(stderr, "auditio: %s: %s\n", via, causa);
        redde I;
    }
    si (b == NIHIL)
    {
        fprintf(stderr, "auditio: memoria deficit\n");
        redde I;
    }
    chorda_aedificator_appendere_literis(b, "<carmina>\n");
    chorda_aedificator_appendere_chorda(b, carmen);
    chorda_aedificator_appendere_literis(b, "</carmina>\n");
    *liber = chorda_aedificator_finire(b);
    si (   !carmina_legere(*liber, piscina, &relectus, &vitium)
        || relectus.numerus == ZEPHYRUM)
    {
        _vitium_carminis(via, &vitium);
        redde I;
    }
    *titulus_carminis =
        chorda_ut_cstr(relectus.carmina[ZEPHYRUM].titulus,
        piscina);
    redde approximationes > ZEPHYRUM ? III : ZEPHYRUM;
}

/* -musicxml (M12): partitura (.xml/.mxl) -> liber '<carmina>' in
 * *liber, titulus carminis in *titulus_carminis. Monita lectoris et
 * relatio conversionis in stderr. Exitus 0 sine approximatione, 3 cum
 * approximationibus, 1 partitura illegibilis, VITIUM lectoris aut
 * conversio recusata (strictus) */
interior integer
_musicxml_convertere (
     constans character*  via,
                    b32   strictus,
     constans character*  titulus,
                Piscina*  piscina,
                 chorda*  liber,
     constans character** titulus_carminis)
{
                  chorda  datum   = filum_legere_totum(via, piscina);
       ChordaAedificator* a       = chorda_aedificator_creare(piscina,
                                        MMMCMXCIX);
       ChordaAedificator* r       = chorda_aedificator_creare(piscina,
                                        MXXIV);
            MusicxmlOpus* opus;
     MusicxmlCarmenForma  forma;
   MusicxmlCarmenRelatio  relatio;
                     b32  scriptum;

    si (datum.mensura == ZEPHYRUM)
    {
        fprintf(stderr, "auditio: partitura '%s' legi non potuit\n",
            via);
        redde I;
    }
    opus = musicxml_legere(datum, piscina);
    si (opus == NIHIL || a == NIHIL || r == NIHIL)
    {
        fprintf(stderr, "auditio: memoria deficit\n");
        redde I;
    }
    (vacuum)musicxml_vitia_scribere(opus, NIHIL, via, r);
    scriptum                         = FALSUM;
    relatio.numerus_approximationum  = ZEPHYRUM;
    si (musicxml_successus(opus))
    {
        musicxml_carmen_formam_ordinariam(&forma);
        forma.strictus = strictus;
        si (titulus != NIHIL)
        {
            forma.titulus = chorda_ex_literis(titulus, piscina);
        }
        alioquin si (   opus->titulus_operis.mensura == ZEPHYRUM
                     && opus->titulus_motus.mensura  == ZEPHYRUM)
        {
            forma.titulus = _titulus_ex_via(via, piscina);
        }
        scriptum = musicxml_carmen_scribere(opus, NIHIL, &forma,
            piscina,
            a, &relatio);
        (vacuum)musicxml_relationem_scribere(&relatio, via, r);
    }
    redde _conversionem_perficere(via, scriptum,
        !musicxml_successus(opus) ? "partitura non legitur"
        : strictus ? "conversio recusata (strictus)"
                   : "conversio fracta",
        chorda_aedificator_finire(a), chorda_aedificator_finire(r),
        relatio.numerus_approximationum, piscina, liber,
        titulus_carminis);
}

/* -gabc (gabc G12): cantus gabc -> liber '<carmina>', ut -musicxml.
 * datum: textus plagulae via (aut gabc psalmi, -psalmus); vacuum =
 * plagula illegibilis. do_fixum: MIDI do aut -1 (nota altissima in
 * summo, gabc_carmen.h); cantus sine name et sine -titulus ->
 * titulus = nomen plagulae */
interior integer
_gabc_convertere (
     constans character*  via,
                 chorda   datum,
                    b32   strictus,
     constans character*  titulus,
                    s32   do_fixum,
                Piscina*  piscina,
                 chorda*  liber,
     constans character** titulus_carminis)
{
       ChordaAedificator* a       = chorda_aedificator_creare(piscina,
                                        MMMCMXCIX);
       ChordaAedificator* r       = chorda_aedificator_creare(piscina,
                                        MXXIV);
              GabcCantus* cantus;
         GabcCarmenForma  forma;
       GabcCarmenRelatio  relatio;
                     b32  scriptum;

    si (datum.mensura == ZEPHYRUM)
    {
        fprintf(stderr, "auditio: cantus '%s' legi non potuit\n", via);
        redde I;
    }
    cantus = gabc_legere(datum, piscina);
    si (cantus == NIHIL || a == NIHIL || r == NIHIL)
    {
        fprintf(stderr, "auditio: memoria deficit\n");
        redde I;
    }
    (vacuum)gabc_vitia_scribere(cantus, via, r);
    gabc_carmen_formam_ordinariam(&forma);
    forma.strictus = strictus;
    forma.do_fixum = do_fixum;
    si (titulus != NIHIL)
    {
        forma.titulus = chorda_ex_literis(titulus, piscina);
    }
    alioquin si (cantus->titulus.mensura == ZEPHYRUM)
    {
        forma.titulus = _titulus_ex_via(via, piscina);
    }
    scriptum = gabc_carmen_scribere(cantus, &forma, piscina, a,
        &relatio);
    (vacuum)gabc_relationem_scribere(&relatio, via, r);
    redde _conversionem_perficere(via, scriptum,
        !gabc_successus(cantus) ? "cantus non legitur"
        : strictus && relatio.numerus_approximationum > ZEPHYRUM
            ? "conversio recusata (strictus)"
            : "conversio fracta (cantus sine notis?)",
        chorda_aedificator_finire(a), chorda_aedificator_finire(r),
        relatio.numerus_approximationum, piscina, liber,
        titulus_carminis);
}

/* -psalmus (psalmodia plan-2 T7): textus punctatus + signum toni ->
 * gabc in *gabc, per tabulam infixam (toni_psalmorum_infixum.h).
 * Admonitiones psalmi in stderr 'via:linea:columna: causa'. Exitus 0;
 * 1 plagula illegibilis, tabula vitiosa, signum ignotum, -antiqua sine
 * mediatione ad libitum (*gabc vacuum), aut admonitiones (*gabc tamen
 * scriptum) */
interior integer
_psalmum_aptare (
         constans character* via,
         constans character* signum,
         constans character* titulus,
                        b32  sine_gloria,
                        b32  antiqua,
                    Piscina* piscina,
                     chorda* gabc)
{
                        chorda textus = filum_legere_totum(via,
                                    piscina);
             ChordaAedificator* causa  = chorda_aedificator_creare(
                                    piscina, CCLVI);
             ChordaAedificator* exitus = chorda_aedificator_creare(
                                    piscina, MMMCMXCIX);
               PsalmodiaTabula* tabula;
    constans PsalmodiaClausula* terminatio;
       constans PsalmodiaTonus* tonus  = NIHIL;
              PsalmodiaPsalmus* psalmus;
             PsalmodiaOptiones  optiones;
                        chorda  c;

    gabc->datum    = NIHIL;
    gabc->mensura  = ZEPHYRUM;
    si (textus.mensura == ZEPHYRUM)
    {
        fprintf(stderr, "auditio: psalmus '%s' legi non potuit (aut "
            "vacuus est)\n", via);
        redde I;
    }
    tabula = psalmodia_tabulam_legere(toni_psalmorum_infixum_textus(
        piscina), piscina);
    si (tabula == NIHIL || causa == NIHIL || exitus == NIHIL)
    {
        fprintf(stderr, "auditio: memoria deficit\n");
        redde I;
    }
    si (!psalmodia_successus(tabula))
    {
        (vacuum)psalmodia_vitia_scribere(tabula,
            "musica/toni_psalmorum.stml (infixa)", causa);
        c = chorda_aedificator_finire(causa);
        fprintf(stderr, "%.*s", (integer)c.mensura,
            (constans character*)c.datum);
        redde I;
    }
    terminatio = psalmodia_signum_invenire(tabula,
        chorda_ex_literis(signum, piscina), &tonus, causa);
    si (terminatio == NIHIL)
    {
        c = chorda_aedificator_finire(causa);
        fprintf(stderr, "auditio: -signum \"%s\": %.*s\n", signum,
            (integer)c.mensura, (constans character*)c.datum);
        redde I;
    }
    si (   antiqua
        && psalmodia_mediationem_eligere(tonus, VERUM)
               == psalmodia_mediationem_eligere(tonus, FALSUM))
    {
        fprintf(stderr, "auditio: -antiqua: tonus %.*s mediationem ad "
            "libitum non habet\n", (integer)tonus->modus.mensura,
            (constans character*)tonus->modus.datum);
        redde I;
    }
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    si (titulus != NIHIL)
    {
        optiones.titulus = chorda_ex_literis(titulus, piscina);
    }
    optiones.sine_gloria  = sine_gloria;
    optiones.antiqua      = antiqua;
    psalmus = psalmodia_aptare(tonus, terminatio, textus, &optiones,
        piscina);
    si (   psalmus == NIHIL
        || !psalmodia_admonitiones_scribere(psalmus, via, causa)
        || !psalmodia_gabc_scribere(psalmus, &optiones, exitus))
    {
        fprintf(stderr, "auditio: memoria deficit\n");
        redde I;
    }
    c = chorda_aedificator_finire(causa);
    fprintf(stderr, "%.*s", (integer)c.mensura,
        (constans character*)c.datum);
    *gabc = chorda_aedificator_finire(exitus);
    redde psalmus->numerus_admonitionum > ZEPHYRUM ? I : ZEPHYRUM;
}

/* liber ordinarius; indicare = carmina monstrat; aliter carmen per
 * titulum (et pars sola si data). NIHIL: vitium monstratum aut index */
interior Carmen*
_ex_carminibus (
     constans character* via_libri,   /* NIHIL = liber ordinarius */
                 chorda  liber_datus, /* -musicxml: textus pro filo */
                    b32  indicare,
     constans character* titulus,
     constans character* pars,
                    b32  solum,       /* pars solus fit (sonare) */
                Piscina* piscina,
                    b32* bene)
{
           Carmina  liber;
    CarminisVitium  vitium;
            Carmen* k = NIHIL;
            chorda  textus;
               b32  lectum;
               i32  i;

    *bene = FALSUM;
    si (liber_datus.mensura > ZEPHYRUM)
    {
        lectum = carmina_legere(liber_datus, piscina, &liber, &vitium);
    }
    alioquin si (via_libri != NIHIL)
    {
        textus = filum_legere_totum(via_libri, piscina);
        si (textus.mensura == ZEPHYRUM)
        {
            fprintf(stderr, "auditio: liber '%s' legi non potuit\n",
                    via_libri);
            redde NIHIL;
        }
        lectum = carmina_legere(textus, piscina, &liber, &vitium);
    }
    alioquin
    {
        lectum = carmina_ordinaria(piscina, &liber, &vitium);
    }
    si (!lectum)
    {
        _vitium_carminis(via_libri, &vitium);
        redde NIHIL;
    }
    per (i = ZEPHYRUM; i < liber.numerus; i++)
    {
        si (indicare)
        {
            _carmen_monstrare(&liber.carmina[i], piscina);
        }
        alioquin si (chorda_aequalis_literis(liber.carmina[i].titulus,
                                             titulus))
        {
            k = &liber.carmina[i];
        }
    }
    si (indicare)
    {
        *bene = VERUM;
        redde NIHIL;
    }
    si (k == NIHIL)
    {
        fprintf(stderr, "auditio: nullum carmen '%s'\n", titulus);
        redde NIHIL;
    }
    si (pars != NIHIL)
    {
        b32 inventa = FALSUM;

        per (i = ZEPHYRUM; i < k->numerus_partium; i++)
        {
            si (chorda_aequalis_literis(k->partes[i].titulus, pars))
            {
                k->partes[i].solus  = k->partes[i].solus || solum;
                inventa             = VERUM;
            }
        }
        si (!inventa)
        {
            fprintf(stderr, "auditio: nulla pars '%s'\n", pars);
            redde NIHIL;
        }
    }
    *bene = VERUM;
    redde k;
}

/* instrumenta partium resolvuntur (resolutor ordinarius cantoris):
 * ignotum = vitium hic, non silentium in sonando */
interior b32
_instrumenta_probare (
    constans Carmen* k)
{
    i32 i;

    per (i = ZEPHYRUM; i < k->numerus_partium; i++)
    {
        si (   carmen_instrumentum(k, k->partes[i].instrumentum)
            == NIHIL
            && cantor_tibia_ordinaria(NIHIL, k->partes[i].instrumentum)
                   == NIHIL)
        {
            fprintf(stderr,
                "auditio: pars '%.*s': instrumentum ignotum "
                    "'%.*s'\n", (integer)k->partes[i].titulus.mensura,
                    (constans character*)k->partes[i].titulus.datum,
                    (integer)k->partes[i].instrumentum.mensura,
                    (constans character*)
                        k->partes[i].instrumentum.datum);
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* carmen vivum per concentum (exitus auditus) et cantorem. Pulsus X ms:
 * concentus_agere, deinde cantor_agere; finis = cantor tacet et nulla
 * vox vivit (caudae inclusae); Ctrl-C sistit (evanescentia) */
interior b32
_carmen_sonare (
    constans Carmen* k,
                b32  iterare,
            Piscina* piscina)
{
       MixturaForma  forma;
    ConcentusExitus* exitus;
          Concentus* concentus  = NIHIL;
             Cantor* cantor     = NIHIL;
                s64  nunc       = ZEPHYRUM;
                i32  mensura    = ZEPHYRUM;
                i32  transitus  = I;
                s64  prior      = ZEPHYRUM;
                i32  mensurae   = _mensurae(k);
                b32  sistitur   = FALSUM;

    forma.voces   = LXIV;
    forma.iussa   = CCLVI;
    forma.nuntii  = CXXVIII;
    exitus        = concentus_exitus_auditus(piscina, &forma);
    si (exitus != NIHIL)
    {
        concentus = concentus_creare(piscina, &forma, exitus);
    }
    si (concentus != NIHIL)
    {
        cantor = cantor_creare(piscina, concentus, NIHIL);
    }
    si (cantor == NIHIL)
    {
        fprintf(stderr, "auditio: memoria deest\n");
        redde FALSUM;
    }
    cantor_regio(cantor, iterare, ZEPHYRUM, ZEPHYRUM);
    si (!cantor_incipere(cantor, k, ZEPHYRUM))
    {
        fprintf(stderr,
            "auditio: exitus soni non apertus (sine sono)\n");
        concentus_destruere(concentus);
        redde FALSUM;
    }
    (vacuum)signal(SIGINT, _interrumpere);
    per (;;)
    {
        b32 vivit;

        si (interruptum && !sistitur)
        {
            cantor_sistere(cantor);
            sistitur = VERUM;
        }
        vivit = concentus_agere(concentus, nunc);
        vivit = cantor_agere(cantor) || vivit;
        si (cantor_sonat(cantor))
        {
            s64 p = cantor_pulsus(cantor);
            i32 m = _mensura_pulsus(k, p);

            m = m > mensurae ? mensurae : m;   /* finis ipse */
            si (p < prior)
            {
                transitus++;
            }
            prior = p;
            si (m != mensura)
            {
                mensura = m;
                imprimere("transitus %u  mensura %u/%u\n", transitus, m,
                          mensurae);
                fflush(stdout);
            }
        }
        si (!vivit)
        {
            frange;
        }
        _dormire_ms(AUDITIO_PULSUS_MS);
        nunc += AUDITIO_PULSUS_MS;
    }
    concentus_destruere(concentus);
    redde VERUM;
}

/* carmen semel offline (auscultatio_reddere) in WAV stereo */
interior b32
_carmen_scribere (
       constans Carmen* k,
    constans character* via,
               Piscina* piscina)
{
    f32* exempla;
    i32  quadra;

    si (!auscultatio_reddere(k, NIHIL, piscina, &exempla, &quadra))
    {
        fprintf(stderr, "auditio: memoria deest\n");
        redde FALSUM;
    }
    si (!sonus_wav_scribere(via, exempla, quadra, II, SONUS_FREQUENTIA,
                            piscina))
    {
        fprintf(stderr, "auditio: scribi non potuit '%s'\n", via);
        redde FALSUM;
    }
    imprimere("carmen -> %s (%.3f s)\n", via,
        (duplex)quadra / (duplex)SONUS_FREQUENTIA);
    redde VERUM;
}

/* amplitudo -> dBFS (20 log10; silentium -120) */
interior duplex
_gradus_soni (
    f32 x)
{
    redde x > 1e-6f ? 20.0 * log10((duplex)x) : -120.0;
}

/* numeri reddendi: totum, pars quaeque sola, mensura quaeque. Exitus 0,
 * 3 si tonsura aut mensura tacita quae sonare debet, 1 memoria */
interior integer
_auscultare (
    constans Carmen* k,
            Piscina* piscina)
{
    AuscultatioSummarium  s;
    AuscultatioSummarium  p;
           MixturaCensus  census;
                     f32* exempla;
                     i32  quadra;
                     i32* tacitae;
                     i32  numerus;
                     i32  i;
                     i32  t = ZEPHYRUM;

    si (   !auscultatio_reddere_censum(k, NIHIL, piscina, &exempla,
                                      &quadra, &census)
        || !auscultatio_metiri(k, exempla, quadra, piscina, &s))
    {
        fprintf(stderr, "auditio: memoria deest\n");
        redde I;
    }
    imprimere("auscultatio %.*s: %.3f s, apex %.3f (%.1f dBFS), "
              "tonsa %u, rms %.3f (%.1f dBFS)",
              (integer)k->titulus.mensura,
              (constans character*)k->titulus.datum,
              (duplex)quadra / (duplex)SONUS_FREQUENTIA, (duplex)s.apex,
              _gradus_soni(s.apex), s.tonsa, (duplex)s.rms,
              _gradus_soni(s.rms));
    /* limitator summae (mixtura.h): apex verus mixturae et reductio */
    si (census.limitata > ZEPHYRUM)
    {
        imprimere(", limitator %u quadra (%.1f dB; mixtura %.1f dBFS)",
                  census.limitata, _gradus_soni(census.reductio),
                  _gradus_soni(census.apex));
    }
    imprimere("\n");
    per (i = ZEPHYRUM; i < k->numerus_partium; i++)
    {
        si (!auscultatio_partem(k, i, NIHIL, piscina, &p))
        {
            redde I;
        }
        imprimere("  pars %-10.*s rms %.3f (%.1f dBFS)  apex %.3f\n",
                  (integer)k->partes[i].titulus.mensura,
                  (constans character*)k->partes[i].titulus.datum,
                  (duplex)p.rms, _gradus_soni(p.rms), (duplex)p.apex);
    }
    tacitae = (i32*)piscina_allocare(piscina,
        (memoriae_index)s.numerus * magnitudo(i32));
    numerus = tacitae != NIHIL
        ? auscultatio_tacitae(k, &s, tacitae, s.numerus) : ZEPHYRUM;
    per (i = ZEPHYRUM; i < s.numerus; i++)
    {
        b32 tacita = t < numerus && tacitae[t] == i + I;

        imprimere("  mensura %3u  rms %.3f (%.1f dBFS)%s\n", i + I,
                  (duplex)s.mensurae[i], _gradus_soni(s.mensurae[i]),
                  tacita ? "  TACITA (notae sonant)" : "");
        t += tacita ? I : ZEPHYRUM;
    }
    redde s.tonsa > ZEPHYRUM || numerus > ZEPHYRUM ? III : ZEPHYRUM;
}


/* forma censurae: carminis (ordinaria, stylus, <censura regulae>;
 * censura.h STYLUS), deinde "-regulae" vocantis ("+a,-b" mutat, "a,b"
 * hae solae). FALSUM: regula ignota (monstrata) */
interior b32
_formam_censurae (
       constans Carmen* k,
    constans character* index,
          CensuraForma* forma,
               Piscina* piscina)
{
    chorda ignota;

    si (!censura_carminis_forma(k, forma, &ignota))
    {
        fprintf(stderr,
            "auditio: regula ignota '%.*s' in stylo carminis\n",
                (integer)ignota.mensura,
                (constans character*)ignota.datum);
        redde FALSUM;
    }
    si (   index != NIHIL
        && !censura_regulas_legere(chorda_ex_literis(index, piscina),
        forma,
                                   &ignota))
    {
        CensuraRegula g;

        fprintf(stderr, "auditio: regula ignota '%.*s' (",
                (integer)ignota.mensura,
                (constans character*)ignota.datum);
        per (g = CENSURA_LINEAE; g < CENSURA_REGULAE;
             g = (CensuraRegula)(g + I))
        {
            fprintf(stderr, "%s%s", g == CENSURA_LINEAE ? "" : ", ",
                    censura_titulus(g));
        }
        fprintf(stderr, ")\n");
        redde FALSUM;
    }
    redde VERUM;
}

/* tonus in stdout: "tonus pars: I (dorius authenticus): ..." per partem
 * monodicam in clave modali; nulla: linea una. Exitus 0, 1 memoria */
interior integer
_tonum_scribere (
    constans Carmen* k,
            Piscina* piscina)
{
    ChordaAedificator* a = chorda_aedificator_creare(piscina, M);
                  i32  i;
                  i32  n = ZEPHYRUM;
               chorda  t;

    si (a == NIHIL)
    {
        redde I;
    }
    per (i = ZEPHYRUM; i < k->numerus_partium; i++)
    {
        Tonus x;

        si (!tonus_partis(k, i, &x))
        {
            perge;
        }
        (vacuum)chorda_aedificator_appendere_literis(a, "tonus ");
        (vacuum)chorda_aedificator_appendere_chorda(a,
            k->partes[i].titulus);
        (vacuum)chorda_aedificator_appendere_literis(a, ": ");
        (vacuum)tonus_scribere(k, &x, a);
        (vacuum)chorda_aedificator_appendere_character(a, '\n');
        n++;
    }
    si (n == ZEPHYRUM)
    {
        (vacuum)chorda_aedificator_appendere_literis(a,
            "tonus: nulla pars monodica in clave modali\n");
    }
    t = chorda_aedificator_finire(a);
    fwrite(t.datum, I, (size_t)t.mensura, stdout);
    redde ZEPHYRUM;
}

/* censura in stdout: linea per inventum, deinde summa. Exitus 0 nulla,
 * 3 inventa, 1 memoria */
interior integer
_censuram_scribere (
          constans Carmen* k,
    constans CensuraForma* forma,
                  Piscina* piscina)
{
      CensuraInventum* inventa;
    ChordaAedificator* a = chorda_aedificator_creare(piscina, M);
                  i32  capacitas = CCLVI;
                  i32  n;
                  i32  i;
               chorda  t;

    inventa = (CensuraInventum*)piscina_allocare(piscina,
        (memoriae_index)capacitas * magnitudo(CensuraInventum));
    si (inventa == NIHIL || a == NIHIL)
    {
        redde I;
    }
    n = censura_iudicare(k, forma, inventa, capacitas);
    si (n > capacitas)
    {
        capacitas = n;
        inventa = (CensuraInventum*)piscina_allocare(piscina,
            (memoriae_index)capacitas * magnitudo(CensuraInventum));
        si (inventa == NIHIL)
        {
            redde I;
        }
        n = censura_iudicare(k, forma, inventa, capacitas);
    }
    per (i = ZEPHYRUM; i < n; i++)
    {
        (vacuum)censura_inventum_scribere(k, &inventa[i], a);
    }
    t = chorda_aedificator_finire(a);
    fwrite(t.datum, I, (size_t)t.mensura, stdout);
    imprimere("censura: %u inventa (regulae:", n);
    per (i = ZEPHYRUM; i < (i32)CENSURA_REGULAE; i++)
    {
        si (forma->activae[i])
        {
            imprimere(" %s", censura_titulus((CensuraRegula)i));
        }
    }
    imprimere(")\n");
    redde n > ZEPHYRUM ? III : ZEPHYRUM;
}

/* recensio in stdout: textus aut JSON (pulchrum). Exitus 0 sine
 * monitis, 3 cum monitis, 2 regula ignota, 1 memoria */
interior integer
_recensere (
       constans Carmen* k,
    constans character* regulae,
                   b32  partitura,
                   b32  harmonia,
                   b32  forma_json,
               Piscina* piscina)
{
       RecensioForma f;
    RecensioCarminis r;
              chorda t;

    recensio_carminis_ordinaria(&f);
    si (!_formam_censurae(k, regulae, &f.censura, piscina))
    {
        redde II;
    }
    f.partitura  = partitura;
    f.harmonia   = harmonia;
    si (!recensio_carminis_facere(k, &f, NIHIL, piscina, &r))
    {
        fprintf(stderr, "auditio: memoria deest\n");
        redde I;
    }
    si (forma_json)
    {
        JsonValor* v = recensio_carminis_json(&r, piscina);

        si (v == NIHIL)
        {
            redde I;
        }
        t = json_scribere_pulchrum(v, piscina);
        fwrite(t.datum, I, (size_t)t.mensura, stdout);
        imprimere("\n");
    }
    alioquin
    {
        ChordaAedificator* a = chorda_aedificator_creare(piscina, M);

        si (a == NIHIL || !recensio_carminis_textus(&r, a))
        {
            redde I;
        }
        t = chorda_aedificator_finire(a);
        fwrite(t.datum, I, (size_t)t.mensura, stdout);
    }
    redde recensio_carminis_monita(&r) > ZEPHYRUM ? III : ZEPHYRUM;
}

/* partitura (partitura.h) in stdout; prima/ultima 0 = carmen totum */
interior b32
_partituram_scribere (
       constans Carmen* k,
                   i32  prima,
                   i32  ultima,
    constans character* pars,
                   b32  acorda,
                   b32  harmonia,
                   b32  explicare,
                   b32  functionem,
               Piscina* piscina)
{
       PartituraForma  forma;
    ChordaAedificator* a = chorda_aedificator_creare(piscina, M);
           Explicatio  e;
              Functio  fx;
                  i32  n = ZEPHYRUM;
               chorda  t;

    memset(&forma, ZEPHYRUM, magnitudo(forma));
    si (   (explicare || functionem)
        && (   !explicatio_carminis(k, piscina, &e)
            || (functionem && !functio_carminis(k, &e, piscina, &fx))))
    {
        fprintf(stderr, "auditio: explicatio: memoria deest\n");
        redde FALSUM;
    }
    /* lineae additae ordine: acorda (declarata), harmonia, explicatio,
     * functio */
    si (acorda)
    {
        forma.additae[n].titulus   = "acorda";
        forma.additae[n].scribere  = harmonia_acorda_lineam_scribere;
        n++;
    }
    si (harmonia)
    {
        forma.additae[n].titulus   = "harmonia";
        forma.additae[n].scribere  = harmonia_lineam_scribere;
        n++;
    }
    si (explicare)
    {
        forma.additae[n].titulus   = "explicatio";
        forma.additae[n].scribere  = explicatio_lineam_scribere;
        forma.additae[n].ctx       = &e;
        n++;
    }
    si (functionem)
    {
        forma.additae[n].titulus   = "functio";
        forma.additae[n].scribere  = functio_lineam_scribere;
        forma.additae[n].ctx       = &fx;
    }
    forma.prima         = prima;
    forma.ultima        = ultima;
    forma.pars.datum    = NIHIL;
    forma.pars.mensura  = ZEPHYRUM;
    si (pars != NIHIL)
    {
        forma.pars = chorda_ex_literis(pars, piscina);
    }
    si (a == NIHIL || !partitura_scribere(k, &forma, a))
    {
        fprintf(stderr,
            "auditio: partitura: mensurae extra carmen (I..%u) "
                "aut memoria deest\n", _mensurae(k));
        redde FALSUM;
    }
    t = chorda_aedificator_finire(a);
    fwrite(t.datum, I, (size_t)t.mensura, stdout);
    redde VERUM;
}

/* potentia II minima >= numerus, numquam < XVI */
interior i32
_capacitas (
    i32 numerus)
{
    i32 c = XVI;

    dum (c < numerus)
    {
        c *= II;
    }
    redde c;
}

nomen structura {
          Cantilena  cantilena;
       MixturaForma  forma;
            Mixtura* mixtura;
      MixturaRector* rector;
      MixturaIussum* iussa;
                i32  sonantes;   /* iussa cum ansa non nulla */
                s64  finis;      /* quadrum post caudam ultimam (ab 0) */
} AuditioCantus;

/* legit, mixturam et rectorem creat, iussa ad momentum 0 parat;
 * FALSUM cum vitio monstrato. nuntiare: linea 'cantus: N notae' in
 * stdout (-inspicere eam tacet: stdout relatio sola) */
interior b32
_cantum_parare (
    constans character* textus,
    constans character* praeparatum,
                   b32  intactus,
                   i64  semen,
                   b32  nuntiare,
               Piscina* piscina,
         AuditioCantus* a)
{
                  CantusForma  forma;
                 CantusVitium  vitium;
    constans SonitusParametra* color;
                          i32  i;

    color = sonitus_praeparatum(praeparatum);
    si (color == NIHIL)
    {
        fprintf(stderr, "auditio: praeparatum ignotum '%s'\n",
                praeparatum);
        redde FALSUM;
    }
    si (!cantus_legere(chorda_ex_literis(textus, piscina), piscina,
                       &a->cantilena, &vitium))
    {
        _vitium_monstrare(textus, &vitium);
        redde FALSUM;
    }
    a->forma.voces   = _capacitas(a->cantilena.numerus);
    a->forma.iussa   = a->forma.voces;
    a->forma.nuntii  = II * a->forma.voces;
    a->mixtura       = mixtura_creare(piscina, &a->forma);
    a->rector        = mixtura_rectorem_creare(piscina, a->forma.voces);
    a->iussa    = (MixturaIussum*)piscina_allocare(piscina,
        (memoriae_index)a->forma.voces * magnitudo(MixturaIussum));
    si (a->mixtura == NIHIL || a->rector == NIHIL || a->iussa == NIHIL)
    {
        fprintf(stderr, "auditio: memoria deest\n");
        redde FALSUM;
    }

    forma.color      = color;
    forma.resolutor  = NIHIL;
    forma.contextus  = NIHIL;
    forma.tenere     = !intactus;
    forma.grex       = MIXTURA_GREX_MUSICA;
    forma.lucrum     = 1.0f;
    forma.prioritas  = I;
    forma.semen      = semen;
    forma.momentum   = ZEPHYRUM;
    si (!cantus_iussa_parare(&a->cantilena, &forma, a->rector, a->iussa,
                             &vitium))
    {
        _vitium_monstrare(textus, &vitium);
        redde FALSUM;
    }

    a->sonantes  = ZEPHYRUM;
    a->finis     = a->cantilena.longitudo;
    per (i = ZEPHYRUM; i < a->cantilena.numerus; i++)
    {
        s64 cauda;

        si (mixtura_ansa_nulla(a->iussa[i].ansa))
        {
            perge;
        }
        a->sonantes++;
        cauda = a->iussa[i].momentum
              + (s64)sonitus_longitudo(&a->iussa[i].parametra,
                                       a->iussa[i].semen);
        si (cauda > a->finis)
        {
            a->finis = cauda;
        }
    }
    si (!nuntiare)
    {
        redde VERUM;
    }
    imprimere("cantus: %u notae, %.3f s (caudis inclusis %.3f s)\n",
              a->cantilena.numerus,
              (duplex)a->cantilena.longitudo / (duplex)SONUS_FREQUENTIA,
              (duplex)a->finis / (duplex)SONUS_FREQUENTIA);
    redde VERUM;
}

/* offline: iussa in mixturam, finis quadra semel redduntur (stereo);
 * buffer quod -via scribit et -inspicere metitur */
interior b32
_cantum_reddere (
    AuditioCantus*  a,
          Piscina*  piscina,
              f32** exitus,
              i32*  quadra)
{
    i32 i;

    *quadra = (i32)a->finis;
    per (i = ZEPHYRUM; i < a->cantilena.numerus; i++)
    {
        si (!mixtura_ansa_nulla(a->iussa[i].ansa))
        {
            (vacuum)mixtura_iubere(a->mixtura, &a->iussa[i]);
        }
    }
    *exitus = (f32*)piscina_allocare(piscina,
        (memoriae_index)*quadra * II * magnitudo(f32));
    si (*exitus == NIHIL)
    {
        fprintf(stderr, "auditio: memoria deest\n");
        redde FALSUM;
    }
    mixtura_reddere(a->mixtura, *exitus, *quadra);
    redde VERUM;
}

/* offline in WAV stereo */
interior b32
_cantum_scribere (
         AuditioCantus* a,
    constans character* via,
               Piscina* piscina)
{
    f32* exitus;
    i32  quadra;

    si (!_cantum_reddere(a, piscina, &exitus, &quadra))
    {
        redde FALSUM;
    }
    si (!sonus_wav_scribere(via, exitus, quadra, II, SONUS_FREQUENTIA,
                            piscina))
    {
        fprintf(stderr, "auditio: scribi non potuit '%s'\n", via);
        redde FALSUM;
    }
    imprimere("cantus -> %s\n", via);
    redde VERUM;
}

/* vivum: aperit, iubet ad nunc + mora + margo, exspectat donec omnes
 * voces finitae (terminus: finis + I s), claudit */
interior b32
_cantum_sonare (
     AuditioCantus* a,
          Piscina* piscina)
{
      AuditusForma forma;
    MixturaNuntius n;
     MixturaIussum iussum;
               s64 initium;
               s64 terminus;
               i32 finitae = ZEPHYRUM;
               i32 i;

    forma.iussa   = a->forma.iussa;
    forma.nuntii  = a->forma.nuntii;
    si (!auditus_aperire(a->mixtura, &forma, piscina))
    {
        fprintf(stderr,
            "auditio: exitus soni non apertus (sine sono)\n");
        redde FALSUM;
    }
    _dormire_ms(C);
    initium = auditus_momentum() + (s64)auditus_mora()
        + AUDITIO_MARGO;
    terminus = initium + a->finis + (s64)SONUS_FREQUENTIA;
    per (i = ZEPHYRUM; i < a->cantilena.numerus; i++)
    {
        si (mixtura_ansa_nulla(a->iussa[i].ansa))
        {
            perge;
        }
        iussum           = a->iussa[i];
        iussum.momentum  += initium;
        (vacuum)auditus_iubere(&iussum);   /* anulus >= notae */
    }
    dum (finitae < a->sonantes && auditus_momentum() < terminus)
    {
        dum (auditus_nuntium_legere(&n))
        {
            si (n.genus == MIXTURA_NUNTIUS_VOX_FINITA)
            {
                finitae++;
            }
            mixtura_rector_tractare(a->rector, &n);
        }
        _dormire_ms(X);
    }
    auditus_claudere();
    si (finitae < a->sonantes)
    {
        fprintf(stderr, "auditio: voces finitae %u/%u\n", finitae,
                a->sonantes);
        redde FALSUM;
    }
    redde VERUM;
}

/* chorda -> litterae C in piscina */
interior constans character*
_litterae (
     chorda  c,
    Piscina* piscina)
{
    character* b = (character*)piscina_allocare(piscina,
        (memoriae_index)c.mensura + I);

    si (b != NIHIL)
    {
        memcpy(b, c.datum, (size_t)c.mensura);
        b[c.mensura] = '\0';
    }
    redde b;
}

/* liber ordinarius: indicare = cantiones monstrat; aliter cantionem
 * per genus (sorte) aut titulum eligit et textum eius in 'cantus'
 * ponit. FALSUM: vitium monstratum */
interior b32
_ex_cantuali (
                    b32   indicare,
     constans character*  genus,
     constans character*  titulus,
                    i64   semen,
                Piscina*  piscina,
     constans character** cantus,
                    b32*  intactus)
{
            Cantuale  liber;
      CantualeVitium  vitium;
     constans Cantio* c = NIHIL;
                 i32  i;
                 i32  g;

    si (!cantuale_ordinarium(piscina, &liber, &vitium))
    {
        fprintf(stderr, "auditio: cantuale.stml '%.*s' %u: %s\n",
                (integer)vitium.titulus.mensura,
                (constans character*)vitium.titulus.datum,
                vitium.offset, vitium.causa);
        redde FALSUM;
    }
    si (indicare)
    {
        per (i = ZEPHYRUM; i < liber.numerus; i++)
        {
            c = &liber.cantiones[i];
            imprimere("  %-14.*s", (integer)c->titulus.mensura,
                      (constans character*)c->titulus.datum);
            per (g = ZEPHYRUM; g < c->genera_numerus; g++)
            {
                imprimere("%s%.*s", g == ZEPHYRUM ? "" : " ",
                          (integer)c->genera[g].mensura,
                          (constans character*)c->genera[g].datum);
            }
            imprimere("%s\n      %.*s\n",
                c->intactus ? "  (intactus)" : "",
                      (integer)c->textus.mensura,
                      (constans character*)c->textus.datum);
        }
        redde VERUM;
    }
    si (genus != NIHIL)
    {
        Sors sors;

        sors_seminare(&sors, semen, ZEPHYRUM);
        c = cantuale_eligere(&liber, chorda_ex_literis(genus, piscina),
                             &sors, NIHIL);
    }
    alioquin
    {
        c = cantuale_invenire(&liber, chorda_ex_literis(titulus,
            piscina));
    }
    si (c == NIHIL)
    {
        fprintf(stderr, "auditio: nulla cantilena '%s'\n",
                genus != NIHIL ? genus : titulus);
        redde FALSUM;
    }
    imprimere("cantilena: %.*s\n", (integer)c->titulus.mensura,
              (constans character*)c->titulus.datum);
    *cantus    = _litterae(c->textus, piscina);
    *intactus  = *intactus || c->intactus;
    redde *cantus != NIHIL;
}

externus constans ProvenientiaRelatio provenientia_auditio;


/* ==================================================
 * Emendatio per locum (emendatio.h, E3)
 * ================================================== */

/* linea partis in partitura mensurae unius (notae post titulum); vacua
 * si nulla */
interior chorda
_linea_partis (
    constans Carmen* k,
                i32  mensura,
             chorda  pars,
            Piscina* piscina)
{
       PartituraForma  forma;
    ChordaAedificator* a = chorda_aedificator_creare(piscina, CCLVI);
               chorda  t;
               chorda  vacua;
                  i32  i;

    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;
    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.prima   = mensura;
    forma.ultima  = mensura;
    forma.pars    = pars;
    si (a == NIHIL || !partitura_scribere(k, &forma, a))
    {
        redde vacua;
    }
    t = chorda_aedificator_finire(a);
    /* linea ultima: "  pars  notae\n" */
    dum (t.mensura > ZEPHYRUM && t.datum[t.mensura - I] == '\n')
    {
        t.mensura--;
    }
    i = t.mensura;
    dum (i > ZEPHYRUM && t.datum[i - I] != '\n')
    {
        i--;
    }
    i += II + pars.mensura;
    dum (i < t.mensura && t.datum[i] == ' ')
    {
        i++;
    }
    si (i > t.mensura)
    {
        redde vacua;
    }
    t.datum    += i;
    t.mensura  -= i;
    redde t;
}

/* "o3 l4 v100 @punctum" */
interior chorda
_status_scribere (
    constans CantusStatus* s,
                  Piscina* piscina)
{
    ChordaAedificator* a = chorda_aedificator_creare(piscina, XXXII);
               chorda  vacua;

    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;
    si (   a == NIHIL || !chorda_aedificator_appendere_character(a, 'o')
        || !chorda_aedificator_appendere_s32(a, s->octava)
        || !chorda_aedificator_appendere_literis(a, " l")
        || !partitura_valorem_scribere((s64)s->ordinaria, a)
        || !chorda_aedificator_appendere_literis(a, " v")
        || !chorda_aedificator_appendere_i32(a, s->lucrum))
    {
        redde vacua;
    }
    si (   s->praeparatum.mensura > ZEPHYRUM
        && (   !chorda_aedificator_appendere_literis(a, " @")
            || !chorda_aedificator_appendere_chorda(a, s->praeparatum)))
    {
        redde vacua;
    }
    redde chorda_aedificator_finire(a);
}

/* copia: "M[-N]" fontis, "[Q:]K" metae; intervallum, semitonia,
 * repetitiones ex argumentis. Exitus ut _emendare */
hic_manens s32 copia_intervallum   = ZEPHYRUM;
hic_manens b32 copia_semitonia     = FALSUM;
hic_manens i32 copia_repetitiones  = I;

interior integer
_copiare (
     constans character* via_libri,
                 chorda  liber,
     constans character* carmen,
     constans character* pars,
     constans character* fontes,
     constans character* meta,
                    b32  scribere,
                Piscina* piscina)
{
       EmendatioCopia  x;
              Carmina  vetus;
              Carmina  relectus;
       CarminisVitium  vitium;
      constans Carmen* k;
      constans Carmen* k2;
               chorda  novus;
               chorda  q;
               chorda  t = chorda_ex_literis(carmen, piscina);
                  i32  mutatae;
                  i32  i;
            character* finis;
   constans character* duo = strchr(meta, ':');

    memset(&x, ZEPHYRUM, magnitudo(x));
    x.pars_fons  = chorda_ex_literis(pars, piscina);
    x.prima      = (i32)strtoul(fontes, &finis, X);
    x.ultima     = x.prima;
    si (*finis == '-')
    {
        x.ultima = (i32)strtoul(finis + I, &finis, X);
    }
    si (*finis != '\0' || x.prima == ZEPHYRUM || x.ultima < x.prima)
    {
        fprintf(stderr, "auditio: -copiare: mensurae M aut M-N, non "
                "'%s'\n", fontes);
        redde II;
    }
    si (duo != NIHIL)
    {
        x.pars_meta          = chorda_ex_literis(meta, piscina);
        x.pars_meta.mensura  = (i32)(duo - meta);
        meta                 = duo + I;
    }
    x.meta = (i32)strtoul(meta, &finis, X);
    si (*finis != '\0' || x.meta == ZEPHYRUM)
    {
        fprintf(stderr, "auditio: -copiare: meta [Q:]K, non '%s'\n",
                meta);
        redde II;
    }
    x.modus         = copia_semitonia ? EMENDATIO_SEMITONIA
                                      : EMENDATIO_DIATONICE;
    x.intervallum   = copia_intervallum;
    x.repetitiones  = copia_repetitiones;
    si (!emendatio_mensuras_copiare(liber, t, &x, piscina, &novus,
                                    &mutatae, &vitium))
    {
        _vitium_carminis(via_libri, &vitium);
        redde I;
    }
    (vacuum)carmina_legere(liber, piscina, &vetus, &vitium);
    (vacuum)carmina_legere(novus, piscina, &relectus, &vitium);
    k   = carmina_invenire(&vetus, t);
    k2  = carmina_invenire(&relectus, t);
    q   = x.pars_meta.mensura > ZEPHYRUM ? x.pars_meta : x.pars_fons;
    imprimere("%s %s %u-%u -> %.*s %u (%+d %s, x%u)\n", carmen, pars,
              x.prima, x.ultima, (integer)q.mensura,
              (constans character*)q.datum, x.meta,
              (integer)x.intervallum,
              copia_semitonia ? "semitonia" : "gradus", x.repetitiones);
    per (i = ZEPHYRUM; i < mutatae; i++)
    {
        chorda ante = _linea_partis(k, x.meta + i, q, piscina);
        chorda post = _linea_partis(k2, x.meta + i, q, piscina);

        imprimere("  mensura %-3u ante  %.*s\n"
                  "               post  %.*s\n", x.meta + i,
                  (integer)ante.mensura,
                  (constans character*)ante.datum,
                  (integer)post.mensura,
                  (constans character*)post.datum);
    }
    si (!scribere)
    {
        imprimere("siccum: -scribere librum scribit\n");
        redde ZEPHYRUM;
    }
    si (!filum_scribere(via_libri, novus))
    {
        fprintf(stderr, "auditio: '%s' scribi non potuit\n", via_libri);
        redde I;
    }
    imprimere("scriptum: %s\n", via_libri);
    redde ZEPHYRUM;
}

/* modus 'm' monstrat, 'p' ponit, 's' substituit; siccum nisi scribere.
 * Exitus 0 bene, 1 recusatum aut liber fractus, 2 usus */
interior integer
_emendare (
     constans character* via_libri,
     constans character* carmen,
              character  modus,
     constans character* pars,
     constans character* locus,
     constans character* novum,
                    b32  scribere,
                Piscina* piscina)
{
             chorda  liber;
             chorda  novus;
            Carmina  vetus;
            Carmina  relectus;
     CarminisVitium  vitium;
    constans Carmen* k;
    constans Carmen* k2;
     EmendatioLocus  l;
   EmendatioMensura  m;
   EmendatioMutatio  mutatio;
             chorda  status;
             chorda  ante;
             chorda  post;
             chorda  p = chorda_ex_literis(pars, piscina);
             chorda  t = chorda_ex_literis(carmen, piscina);
                i32  mensura;
                b32  factum;
          character* finis;

    liber = via_libri != NIHIL ? filum_legere_totum(via_libri, piscina)
                               : carmina_infixum_textus(piscina);
    si (liber.mensura == ZEPHYRUM)
    {
        fprintf(stderr, "auditio: liber '%s' legi non potuit\n",
                via_libri != NIHIL ? via_libri : "carmina.stml");
        redde I;
    }
    si (!carmina_legere(liber, piscina, &vetus, &vitium))
    {
        _vitium_carminis(via_libri, &vitium);
        redde I;
    }
    k = carmina_invenire(&vetus, t);
    si (k == NIHIL)
    {
        fprintf(stderr, "auditio: nullum carmen '%s'\n", carmen);
        redde I;
    }

    si (modus == 'c')
    {
        redde _copiare(via_libri, liber, carmen, pars, locus, novum,
                       scribere, piscina);
    }
    /* locus: "M" (mensura) aut "M:T[+P]" (ponere) */
    si (modus == 'p')
    {
        si (!emendatio_locum_legere(chorda_ex_literis(locus, piscina),
            &l))
        {
            fprintf(stderr, "auditio: locus 'M:T' aut 'M:T+P' (M, T >= "
                    "1), non '%s'\n", locus);
            redde II;
        }
        mensura = l.mensura;
        imprimere("%s %s %s (mensura %u)\n", carmen, pars, locus,
                  mensura);
    }
    alioquin
    {
        mensura = (i32)strtoul(locus, &finis, X);
        si (*finis != '\0' || mensura == ZEPHYRUM)
        {
            fprintf(stderr, "auditio: mensura N (N >= 1), non '%s'\n",
                    locus);
            redde II;
        }
        si (!emendatio_mensuram_invenire(k, p, mensura, &m, &vitium))
        {
            _vitium_carminis(via_libri, &vitium);
            redde I;
        }
        status = _status_scribere(&m.status, piscina);
        imprimere("%s %s mensura %u (frustum %d; status initii: "
                  "%.*s)\n",
                  carmen, pars, mensura, (integer)m.frustum,
                  (integer)status.mensura,
                  (constans character*)status.datum);
        si (modus == 'm')
        {
            imprimere("  textus  %.*s\n", (integer)m.textus.mensura,
                      (constans character*)m.textus.datum);
            redde ZEPHYRUM;
        }
    }

    /* emendatio (siccum: liber novus in memoria) */
    factum = modus == 'p'
        ? emendatio_notam_ponere(liber, t, p, &l,
              chorda_ex_literis(novum, piscina), piscina, &novus,
              &mutatio, &vitium)
        : emendatio_mensuram_substituere(liber, t, p, mensura,
              chorda_ex_literis(novum, piscina), piscina, &novus,
              &mutatio, &vitium);
    si (!factum)
    {
        _vitium_carminis(via_libri, &vitium);
        redde I;
    }
    si (!carmina_legere(novus, piscina, &relectus, &vitium))
    {
        _vitium_carminis(via_libri, &vitium);
        redde I;
    }
    k2    = carmina_invenire(&relectus, t);
    ante  = _linea_partis(k, mensura, p, piscina);
    post  = _linea_partis(k2, mensura, p, piscina);
    imprimere("  vetus   %.*s\n  novum   %.*s\n  ante    %.*s\n"
              "  post    %.*s\n",
              (integer)mutatio.vetus.mensura,
              (constans character*)mutatio.vetus.datum,
              (integer)mutatio.novum.mensura,
              (constans character*)mutatio.novum.datum,
              (integer)ante.mensura, (constans character*)ante.datum,
              (integer)post.mensura, (constans character*)post.datum);
    si (!scribere)
    {
        imprimere("siccum: -scribere librum scribit\n");
        redde ZEPHYRUM;
    }
    si (!filum_scribere(via_libri, novus))
    {
        fprintf(stderr, "auditio: '%s' scribi non potuit\n", via_libri);
        redde I;
    }
    imprimere("scriptum: %s\n", via_libri);
    si (strstr(via_libri, "carmina.stml") != NIHIL)
    {
        imprimere("  liber ordinarius: ./tools/carmina_infigere.sh "
                  "infigit\n");
    }
    redde ZEPHYRUM;
}

integer
principale (
      integer   argc,
    character** argv)
{
                 Piscina* piscina;
      constans character* titulus         = NIHIL;
      constans character* via             = NIHIL;
      constans character* cantus          = NIHIL;
      constans character* color           = "tonus";
      constans character* genus           = NIHIL;
      constans character* cantilena       = NIHIL;
      constans character* carmen          = NIHIL;
      constans character* pars            = NIHIL;
                     b32  carmina         = FALSUM;
                     b32  instrumenta     = FALSUM;
                     b32  iterare         = FALSUM;
      constans character* liber           = NIHIL;
                     b32  partitura       = FALSUM;
                     b32  harmonia        = FALSUM;
                     b32  acorda          = FALSUM;
                     b32  explicare       = FALSUM;
                     b32  functionem      = FALSUM;
                     b32  censura         = FALSUM;
                     b32  tonum           = FALSUM;
                     b32  auscultare      = FALSUM;
                     b32  recensio        = FALSUM;
                     b32  forma_json      = FALSUM;
      constans character* regulae         = NIHIL;
                     b32  mensurae_datae  = FALSUM;
                     i32  prima           = ZEPHYRUM;
                     i32  ultima          = ZEPHYRUM;
                     b32  indicare        = FALSUM;
                     b32  intactus        = FALSUM;
                     i64  semen           = I;
                     b32  semen_datum     = FALSUM;
                     b32  omnes           = FALSUM;
               character  modus           = '\0';
      constans character* emendanda       = NIHIL;
      constans character* locus           = NIHIL;
      constans character* novum           = NIHIL;
                     b32  scribere        = FALSUM;
      constans character* musicxml        = NIHIL;
      constans character* gabc            = NIHIL;
      constans character* psalmus         = NIHIL;
      constans character* signum          = NIHIL;
                     b32  sine_gloria     = FALSUM;
                     b32  antiqua         = FALSUM;
               character* do_datum        = NIHIL;
      constans character* conversum       = NIHIL;
                     s32  do_fixum        = -I;
                     b32  strictus        = FALSUM;
                     b32  sonare          = FALSUM;
      constans character* titulus_dandus  = NIHIL;
                     b32  inspicere       = FALSUM;
      constans character* imago           = NIHIL;
      constans character* conferre        = NIHIL;
                     b32  circulus        = FALSUM;
      constans character* via_wav         = NIHIL;
            AuditioSonus  sonus;
                  chorda  liber_conversus;
                     b32  bene            = VERUM;
                 integer  k_exitus;
                 integer  k;

    si (provenientia_respondere((s32)argc, argv, &provenientia_auditio))
    {
        redde ZEPHYRUM;
    }
    liber_conversus.datum    = NIHIL;
    liber_conversus.mensura  = ZEPHYRUM;
    per (k = I; k < argc; k++)
    {
        si (strcmp(argv[k], "-omnes") == ZEPHYRUM)
        {
            omnes = VERUM;
        }
        alioquin si (   strcmp(argv[k], "-via") == ZEPHYRUM
                     && k + I < argc)
        {
            via = argv[++k];
        }
        alioquin si (   strcmp(argv[k], "-cantus") == ZEPHYRUM
                     && k + I < argc)
        {
            cantus = argv[++k];
        }
        alioquin si (   strcmp(argv[k], "-praeparatum") == ZEPHYRUM
                     && k + I < argc)
        {
            color = argv[++k];
        }
        alioquin si (strcmp(argv[k], "-intactus") == ZEPHYRUM)
        {
            intactus = VERUM;
        }
        alioquin si (strcmp(argv[k], "-cantuale") == ZEPHYRUM)
        {
            indicare = VERUM;
        }
        alioquin si (   strcmp(argv[k], "-genus") == ZEPHYRUM
                     && k + I < argc)
        {
            genus = argv[++k];
        }
        alioquin si (   strcmp(argv[k], "-cantilena") == ZEPHYRUM
                     && k + I < argc)
        {
            cantilena = argv[++k];
        }
        alioquin si (   strcmp(argv[k], "-carmen") == ZEPHYRUM
                     && k + I < argc)
        {
            carmen = argv[++k];
        }
        alioquin si (strcmp(argv[k], "-carmina") == ZEPHYRUM)
        {
            carmina = VERUM;
        }
        alioquin si (strcmp(argv[k], "-instrumenta") == ZEPHYRUM)
        {
            instrumenta = VERUM;
        }
        alioquin si (strcmp(argv[k], "-iterare") == ZEPHYRUM)
        {
            iterare = VERUM;
        }
        alioquin si (   strcmp(argv[k], "-liber") == ZEPHYRUM
                     && k + I < argc)
        {
            liber = argv[++k];
        }
        alioquin si (strcmp(argv[k], "-recensio") == ZEPHYRUM)
        {
            recensio = VERUM;
        }
        alioquin si (strcmp(argv[k], "-json") == ZEPHYRUM)
        {
            forma_json = VERUM;
        }
        alioquin si (strcmp(argv[k], "-auscultare") == ZEPHYRUM)
        {
            auscultare = VERUM;
        }
        alioquin si (strcmp(argv[k], "-censura") == ZEPHYRUM)
        {
            censura = VERUM;
        }
        alioquin si (strcmp(argv[k], "-tonus") == ZEPHYRUM)
        {
            tonum = VERUM;
        }
        alioquin si (   strcmp(argv[k], "-regulae") == ZEPHYRUM
                     && k + I < argc)
        {
            regulae = argv[++k];
        }
        alioquin si (strcmp(argv[k], "-harmonia") == ZEPHYRUM)
        {
            harmonia = VERUM;
        }
        alioquin si (strcmp(argv[k], "-explicatio") == ZEPHYRUM)
        {
            explicare = VERUM;
        }
        alioquin si (strcmp(argv[k], "-acorda") == ZEPHYRUM)
        {
            acorda = VERUM;
        }
        alioquin si (strcmp(argv[k], "-functio") == ZEPHYRUM)
        {
            functionem = VERUM;
        }
        alioquin si (strcmp(argv[k], "-partitura") == ZEPHYRUM)
        {
            partitura = VERUM;
        }
        alioquin si (   strcmp(argv[k], "-mensurae") == ZEPHYRUM
                     && k + I < argc)
        {
            character* finis;

            mensurae_datae  = VERUM;
            prima           = (i32)strtoul(argv[++k], &finis, X);
            ultima          = prima;
            si (*finis == '-')
            {
                ultima = (i32)strtoul(finis + I, &finis, X);
            }
            si (*finis != '\0' || prima == ZEPHYRUM || ultima < prima)
            {
                fprintf(stderr,
                    "auditio: -mensurae N aut N-M (N >= 1)\n");
                redde II;
            }
        }
        alioquin si (   strcmp(argv[k], "-pars") == ZEPHYRUM
                     && k + I < argc)
        {
            pars = argv[++k];
        }
        alioquin si (   strcmp(argv[k], "-mensura") == ZEPHYRUM
                     && k + II < argc && modus == '\0')
        {
            modus      = 'm';
            emendanda  = argv[++k];
            locus      = argv[++k];
        }
        alioquin si (   (   strcmp(argv[k], "-ponere") == ZEPHYRUM
                         || strcmp(argv[k], "-substituere") == ZEPHYRUM)
                     && k + III < argc && modus == '\0')
        {
            modus      = argv[k][I] == 'p' ? 'p' : 's';
            emendanda  = argv[++k];
            locus      = argv[++k];
            novum      = argv[++k];
        }
        alioquin si (strcmp(argv[k], "-scribere") == ZEPHYRUM)
        {
            scribere = VERUM;
        }
        alioquin si (   strcmp(argv[k], "-copiare") == ZEPHYRUM
                     && k + III < argc && modus == '\0')
        {
            modus      = 'c';
            emendanda  = argv[++k];
            locus      = argv[++k];
            novum      = argv[++k];
            /* intervallum optionale: [+-]N */
            si (   k + I < argc
                && (   (argv[k + I][ZEPHYRUM] >= '0'
                        && argv[k + I][ZEPHYRUM] <= '9')
                    || (   (   argv[k + I][ZEPHYRUM] == '+'
                            || argv[k + I][ZEPHYRUM] == '-')
                        && argv[k + I][I] >= '0'
                        && argv[k + I][I] <= '9')))
            {
                copia_intervallum = (s32)strtol(argv[++k], NIHIL, X);
            }
        }
        alioquin si (   strcmp(argv[k], "-musicxml") == ZEPHYRUM
                     && k + I < argc)
        {
            musicxml = argv[++k];
        }
        alioquin si (   strcmp(argv[k], "-gabc") == ZEPHYRUM
                     && k + I < argc)
        {
            gabc = argv[++k];
        }
        alioquin si (   strcmp(argv[k], "-psalmus") == ZEPHYRUM
                     && k + I < argc)
        {
            psalmus = argv[++k];
        }
        alioquin si (   strcmp(argv[k], "-signum") == ZEPHYRUM
                     && k + I < argc)
        {
            signum = argv[++k];
        }
        alioquin si (strcmp(argv[k], "-sine-gloria") == ZEPHYRUM)
        {
            sine_gloria = VERUM;
        }
        alioquin si (strcmp(argv[k], "-antiqua") == ZEPHYRUM)
        {
            antiqua = VERUM;
        }
        alioquin si (strcmp(argv[k], "-do") == ZEPHYRUM && k + I < argc)
        {
            do_datum = argv[++k];
        }
        alioquin si (strcmp(argv[k], "-strictus") == ZEPHYRUM)
        {
            strictus = VERUM;
        }
        alioquin si (strcmp(argv[k], "-sonare") == ZEPHYRUM)
        {
            sonare = VERUM;
        }
        alioquin si (   strcmp(argv[k], "-titulus") == ZEPHYRUM
                     && k + I < argc)
        {
            titulus_dandus = argv[++k];
        }
        alioquin si (strcmp(argv[k], "-semitonia") == ZEPHYRUM)
        {
            copia_semitonia = VERUM;
        }
        alioquin si (   strcmp(argv[k], "-repetere") == ZEPHYRUM
                     && k + I < argc)
        {
            copia_repetitiones = (i32)strtoul(argv[++k], NIHIL, X);
        }
        alioquin si (strcmp(argv[k], "-inspicere") == ZEPHYRUM)
        {
            inspicere = VERUM;
        }
        alioquin si (   strcmp(argv[k], "-imago") == ZEPHYRUM
                     && k + I < argc)
        {
            imago = argv[++k];
        }
        alioquin si (   strcmp(argv[k], "-conferre") == ZEPHYRUM
                     && k + I < argc)
        {
            conferre = argv[++k];
        }
        alioquin si (strcmp(argv[k], "-circulus") == ZEPHYRUM)
        {
            circulus = VERUM;
        }
        alioquin si (   strcmp(argv[k], "-wav") == ZEPHYRUM
                     && k + I < argc)
        {
            via_wav = argv[++k];
        }
        alioquin si (argv[k][ZEPHYRUM] == '-')
        {
            fprintf(stderr, "auditio: vexillum ignotum '%s'\n",
                argv[k]);
            redde II;
        }
        alioquin si (   titulus == NIHIL && cantus == NIHIL
                     && genus   == NIHIL && cantilena == NIHIL
                     && carmen  == NIHIL)
        {
            titulus = argv[k];
        }
        alioquin
        {
            semen        = (i64)strtoul(argv[k], NIHIL, X);
            semen_datum  = VERUM;
        }
    }
    conversum = musicxml != NIHIL ? musicxml : gabc;
    si (conversum == NIHIL)
    {
        conversum = psalmus;
    }
    si (   (musicxml != NIHIL) + (gabc != NIHIL) + (psalmus != NIHIL)
        > I)
    {
        fprintf(stderr,
            "auditio: -musicxml, -gabc, -psalmus non simul\n");
        redde II;
    }
    si (   (psalmus != NIHIL && signum == NIHIL)
        || (   psalmus == NIHIL
            && (signum != NIHIL || sine_gloria || antiqua)))
    {
        fprintf(stderr,
            "auditio: -psalmus VIA -signum S (\"8 G\") "
                "[-sine-gloria] [-antiqua]: -signum necessarium; "
                "-signum, -sine-gloria, -antiqua solum cum -psalmus\n");
        redde II;
    }
    si (do_datum != NIHIL)
    {
               chorda t;
        PartituraNota n;
                  i32 altitudo = ZEPHYRUM;

        t.datum    = (i8*)do_datum;
        t.mensura  = (i32)strlen(do_datum);
        si (   (gabc == NIHIL && psalmus == NIHIL)
            || !partitura_notam_legere(t, &n, &altitudo))
        {
            fprintf(stderr, "auditio: -do P solum cum -gabc aut "
                "-psalmus; P nota ut \"F4\", \"Bb3\" (non '%s')\n",
                do_datum);
            redde II;
        }
        do_fixum = (s32)altitudo;
    }
    si (   (iterare || pars != NIHIL || partitura || censura
        || auscultare || recensio)
        && (   (carmen == NIHIL && conversum == NIHIL)
            || (via != NIHIL && iterare)))
    {
        fprintf(stderr,
            "auditio: -iterare, -pars, -partitura solum cum "
                "-carmen (-iterare non cum -via)\n");
        redde II;
    }
    si (   (   (   mensurae_datae || harmonia || acorda || explicare
                || functionem)
            && !partitura)
        || (partitura && (iterare || via != NIHIL))
        || (regulae != NIHIL && !censura && !recensio)
        || (forma_json && !recensio && !inspicere)
        || (recensio && (censura || auscultare || iterare
                         || via != NIHIL || pars != NIHIL
                         || mensurae_datae))
        || (censura && (partitura || iterare || via != NIHIL))
        || (auscultare && (censura || partitura || iterare
                           || via != NIHIL || pars != NIHIL))
        || (liber != NIHIL && carmen == NIHIL && !carmina))
    {
        fprintf(stderr,
            "auditio: -mensurae cum -partitura, -regulae cum -censura "
                "(neutrum cum -iterare, -via); -liber cum -carmen aut "
                "-carmina\n");
        redde II;
    }
    si (   (modus != '\0'
            && (   carmen == NIHIL || carmina || partitura || censura
                || recensio || auscultare || iterare || via != NIHIL
                || pars != NIHIL || regulae != NIHIL))
        || (scribere
            && (modus == '\0' || modus == 'm' || liber == NIHIL))
        || (   (copia_semitonia || copia_repetitiones != I)
            && modus != 'c'))
    {
        fprintf(stderr,
            "auditio: -mensura P M, -ponere P M:T NOTA, "
                "-substituere P M MML solum cum -carmen (sine "
                "-partitura, -censura, -pars ...); -scribere cum "
                "-ponere/-substituere et -liber\n");
        redde II;
    }
    si (   ((strictus || sonare || titulus_dandus != NIHIL)
            && conversum == NIHIL)
        || (sonare
            && (   via != NIHIL || censura || partitura || recensio
                || auscultare || tonum))
        || (conversum != NIHIL
            && (   liber != NIHIL || modus != '\0' || carmina
                || cantus != NIHIL || genus != NIHIL
                || cantilena != NIHIL
                || titulus != NIHIL || omnes || indicare
                || instrumenta)))
    {
        fprintf(stderr,
            "auditio: -musicxml VIA | -gabc VIA [-do P] [-strictus] "
                "[-titulus T] | -psalmus VIA -signum S [-titulus T] "
                "[-sine-gloria] [-antiqua] solum, aut "
                "cum -sonare, -carmen, -censura, -partitura, "
                "-recensio, -auscultare, -tonus, -pars, -iterare, -via "
                "(non cum "
                "-liber, -carmina, emendatione; -sonare non cum -via "
                "aut analysi)\n");
        redde II;
    }
    si (   (   (imago != NIHIL || conferre != NIHIL || circulus
                || via_wav != NIHIL)
            && !inspicere)
        || (inspicere
            && (   via != NIHIL || sonare || iterare || partitura
                || censura || recensio || auscultare || tonum || omnes
                || indicare || carmina || instrumenta || modus != '\0'))
        || (circulus
            && (   carmen != NIHIL || conversum != NIHIL
            || cantus != NIHIL
                || genus != NIHIL || cantilena != NIHIL))
        || (via_wav != NIHIL
            && (   titulus != NIHIL || carmen != NIHIL
            || conversum != NIHIL
                || cantus != NIHIL || genus != NIHIL
                || cantilena != NIHIL))
        || (   inspicere && via_wav == NIHIL && titulus == NIHIL
            && carmen == NIHIL && conversum == NIHIL && cantus == NIHIL
            && genus == NIHIL && cantilena == NIHIL))
    {
        fprintf(stderr,
            "auditio: -inspicere [-imago x.png] [-json] [-conferre "
                "B.wav|praeparatum[:semen]] cum praeparato, -cantus, "
                "-genus, -cantilena, -carmen, -gabc, -musicxml, "
                "-psalmus "
                "aut -wav VIA (non cum -via, -sonare, analysi alia); "
                "-circulus solum cum praeparato aut -wav; -imago, "
                "-conferre, -circulus, -wav solum cum -inspicere\n");
        redde II;
    }
    si (instrumenta)
    {
        piscina = piscina_generare_dynamicum("auditio", M * M);
        si (piscina == NIHIL)
        {
            redde I;
        }
        k_exitus = _instrumenta_monstrare(piscina);
        piscina_destruere(piscina);
        redde k_exitus;
    }
    si (   !omnes && !indicare && titulus == NIHIL && cantus == NIHIL
        && genus == NIHIL && cantilena == NIHIL && carmen == NIHIL
        && !carmina && conversum == NIHIL && via_wav == NIHIL)
    {
        imprimere("auditio: praeparata sonitus (auditio TITULUS [semen] "
                  "[-via x.wav] | -omnes | -cantus TEXTUS [-praeparatum T] "
                  "[-intactus] [-via x.wav] [semen] | -cantuale | -genus G "
                  "| -cantilena T | -carmina | -instrumenta "
                  "| -carmen T [-iterare] "
                  "[-pars P] [-via x.wav] [-partitura [-mensurae N-M] "
                  "[-harmonia] [-acorda]] "
                  "[-censura [-regulae R,+R,-R]] [-auscultare] "
                  "[-recensio [-regulae ...] [-json]] "
                  "[-mensura P M | -ponere P M:T NOTA | "
                  "-substituere P M MML | -copiare P M-N [Q:]K [+-g] "
                  "[-semitonia] [-repetere R]] [-scribere]] "
                  "[-liber via.stml]) | -musicxml VIA [-strictus] "
                  "[-titulus T] [-sonare | -carmen T ...] | -gabc VIA "
                  "[-do P] [-strictus] [-titulus T] [-sonare | -carmen T "
                  "...] | -psalmus VIA -signum S [-titulus T] "
                  "[-sine-gloria] [-antiqua] [-sonare | -carmen T "
                  "...] | (TITULUS [semen] [-circulus] | -cantus ... | "
                  "-carmen T | -gabc/-musicxml/-psalmus ... | -wav VIA "
                  "[-circulus]) -inspicere [-imago x.png] [-json] "
                  "[-conferre B.wav|praeparatum[:semen]]\n");
        _praeparata_monstrare();
        redde ZEPHYRUM;
    }

    piscina = piscina_generare_dynamicum("auditio", M * M);
    si (piscina == NIHIL)
    {
        redde I;
    }
    si (via_wav != NIHIL)
    {
        k_exitus = _wav_legere(via_wav, piscina, &sonus)
            ? _inspicere(&sonus, circulus, imago, forma_json, conferre,
                         piscina)
            : I;
        piscina_destruere(piscina);
        redde k_exitus;
    }
    si (conversum != NIHIL)
    {
        constans character* titulus_conversus = NIHIL;
                       b32  solum = carmen == NIHIL && !sonare
                           && !censura
                           && !partitura && !recensio && !auscultare
                           && !tonum && !inspicere
                           && !iterare && pars == NIHIL && via == NIHIL;

        si (psalmus != NIHIL)
        {
            chorda gabc_psalmi;

            /* admonitiones (exitus 1): gabc solum scribitur, non
             * sonatur - textus prius emendandus */
            k_exitus = _psalmum_aptare(psalmus, signum, titulus_dandus,
                sine_gloria, antiqua, piscina, &gabc_psalmi);
            si (k_exitus != ZEPHYRUM || solum)
            {
                si (solum && gabc_psalmi.mensura > ZEPHYRUM)
                {
                    (vacuum)fwrite(gabc_psalmi.datum, (size_t)I,
                        (size_t)gabc_psalmi.mensura, stdout);
                }
                piscina_destruere(piscina);
                redde k_exitus;
            }
            k_exitus = _gabc_convertere(psalmus, gabc_psalmi, strictus,
                titulus_dandus, do_fixum, piscina, &liber_conversus,
                &titulus_conversus);
        }
        alioquin
        {
            k_exitus = musicxml != NIHIL
                ? _musicxml_convertere(musicxml, strictus,
                      titulus_dandus, piscina, &liber_conversus,
                      &titulus_conversus)
                : _gabc_convertere(gabc, filum_legere_totum(gabc,
                      piscina), strictus, titulus_dandus, do_fixum,
                      piscina, &liber_conversus, &titulus_conversus);
        }
        si (k_exitus == I || solum)
        {
            si (k_exitus != I)
            {
                (vacuum)fwrite(liber_conversus.datum, (size_t)I,
                    (size_t)liber_conversus.mensura, stdout);
            }
            piscina_destruere(piscina);
            redde k_exitus;
        }
        si (carmen == NIHIL)
        {
            carmen = titulus_conversus;
        }
        liber = conversum;   /* nomen in vitiis */
    }
    si (modus != '\0')
    {
        k_exitus = _emendare(liber, carmen, modus, emendanda, locus,
            novum,
                             scribere, piscina);
        piscina_destruere(piscina);
        redde k_exitus;
    }
    si (carmina || carmen != NIHIL)
    {
        Carmen* k = _ex_carminibus(liber, liber_conversus, carmina,
            carmen, pars,
            !partitura, piscina, &bene);

        si (k != NIHIL && inspicere)
        {
            character* fons = (character*)piscina_allocare(piscina,
                (memoriae_index)k->titulus.mensura + XVI);

            sonus.canales     = II;
            sonus.frequentia  = SONUS_FREQUENTIA;
            k_exitus          = I;
            si (   fons == NIHIL
                || !auscultatio_reddere(k, NIHIL, piscina,
                &sonus.exempla,
                                        &sonus.quadra))
            {
                fprintf(stderr, "auditio: memoria deest\n");
            }
            alioquin
            {
                sprintf(fons, "carmen %.*s",
                    (integer)k->titulus.mensura,
                        (constans character*)k->titulus.datum);
                sonus.fons  = fons;
                k_exitus    = _inspicere(&sonus, FALSUM, imago,
                    forma_json,
                                         conferre, piscina);
            }
            piscina_destruere(piscina);
            redde k_exitus;
        }
        alioquin si (k != NIHIL && recensio)
        {
            k_exitus = _recensere(k, regulae, partitura, harmonia,
                forma_json, piscina);
            piscina_destruere(piscina);
            redde k_exitus;
        }
        alioquin si (k != NIHIL && auscultare)
        {
            k_exitus = _auscultare(k, piscina);
            piscina_destruere(piscina);
            redde k_exitus;
        }
        alioquin si (k != NIHIL && tonum)
        {
            k_exitus = _tonum_scribere(k, piscina);
            piscina_destruere(piscina);
            redde k_exitus;
        }
        alioquin si (k != NIHIL && censura)
        {
            CensuraForma forma;

            si (!_formam_censurae(k, regulae, &forma, piscina))
            {
                piscina_destruere(piscina);
                redde II;
            }
            k_exitus = _censuram_scribere(k, &forma, piscina);
            piscina_destruere(piscina);
            redde k_exitus;
        }
        alioquin si (k != NIHIL && partitura)
        {
            bene = _partituram_scribere(k, prima, ultima, pars,
                acorda, harmonia, explicare, functionem, piscina);
        }
        alioquin si (k != NIHIL)
        {
            _carmen_monstrare(k, piscina);
            bene = _instrumenta_probare(k)
                && (via != NIHIL ? _carmen_scribere(k, via, piscina)
                                 : _carmen_sonare(k, iterare, piscina));
        }
        piscina_destruere(piscina);
        redde bene ? ZEPHYRUM : I;
    }
    si (indicare || genus != NIHIL || cantilena != NIHIL)
    {
        si (genus != NIHIL && !semen_datum)
        {
            semen = (i64)time(NIHIL);
        }
        bene = _ex_cantuali(indicare, genus, cantilena, semen, piscina,
                            &cantus, &intactus);
        si (indicare)
        {
            cantus = NIHIL;
        }
    }
    si (!bene || indicare)
    {
        /* vitium iam monstratum, aut index scriptus */
    }
    alioquin si (cantus != NIHIL)
    {
        AuditioCantus a;

        bene = _cantum_parare(cantus, color, intactus, semen,
            !inspicere,
                              piscina, &a);
        si (bene && inspicere)
        {
            sonus.canales     = II;
            sonus.frequentia  = SONUS_FREQUENTIA;
            sonus.fons        = _fons_praeparati("cantus", semen,
                FALSUM,
                                                 piscina);
            k_exitus = _cantum_reddere(&a, piscina, &sonus.exempla,
                                       &sonus.quadra)
                ? _inspicere(&sonus, FALSUM, imago, forma_json,
                conferre,
                             piscina)
                : I;
            piscina_destruere(piscina);
            redde k_exitus;
        }
        bene = bene
            && (via != NIHIL ? _cantum_scribere(&a, via, piscina)
                             : _cantum_sonare(&a, piscina));
    }
    alioquin si (omnes)
    {
        per (k = ZEPHYRUM; k
            < (integer)sonitus_praeparatorum_numerus(); k++)
        {
            constans character* t = sonitus_praeparati_titulus((i32)k);

            si (!_audire(t, semen, _via_temporaria(t, piscina), VERUM,
                         piscina))
            {
                bene = FALSUM;
            }
        }
    }
    alioquin si (inspicere)
    {
        k_exitus = _praeparatum_sonus(titulus, semen, circulus, piscina,
                                      &sonus)
            ? _inspicere(&sonus, circulus, imago, forma_json, conferre,
                         piscina)
            : I;
        piscina_destruere(piscina);
        redde k_exitus;
    }
    alioquin
    {
        bene = _audire(titulus, semen,
                       via != NIHIL ? via
                                    : _via_temporaria(titulus, piscina),
                       via == NIHIL, piscina);
    }
    piscina_destruere(piscina);
    redde bene ? ZEPHYRUM : I;
}
