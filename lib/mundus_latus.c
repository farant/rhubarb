/* mundus_latus.c - latus mundi (vide include/mundus_latus.h)
 *
 * Arbor: radix "mundus" (PARTES_TABULA, figura tota) cum liberis qui
 * areae ictus sunt - "pictura", "sagitta_prior", "sagitta_proxima".
 *
 * Pulsus: volumen inspicit (locus, personae), mundum tempore vero
 * promovet (intentum ex clavibus tentis), quadrum reficit cum clavis
 * eius mutatur. Clavis quadri = sigillum personae, locus et positura
 * corporis, mensura. Et pulsus et compositor quadrum curant; solus
 * pulsus mundum promovet.
 *
 * Ostia (ostium-plan T3): index in piscina_indicis cum indicibus
 * relegitur (ostia sola mutata locum non mutant). Ostium propinquum
 * solus pulsus computat, post gradum mundi; figura et compositor
 * mundus_latus_signum rogant, quae ex statu praesenti capsam dat -
 * area "ostium" et capsa picta semper congruunt.
 *
 * Scaena hospitata (ostium-plan T4): ScaenaLatusMontatio in ramo
 * EODEM (campi 'prospectus', 'tactum' lateris huius sunt). Intus =
 * campus 'prospectus' non vacuus - ex statu solo, numquam ex
 * memoria: latus restitutum intus incipit. Intus eventus, figura et
 * areae ad scaenam mittuntur; locus et persona legi pergunt (exitus
 * eis eget), mundus non promovetur, quadrum mundi non reficitur.
 */
#include "mundus_latus.h"
#include "membrum__praecepta.h"
#include "statua_glb.h"
#include "statuae_repositorium.h"
#include "dithering.h"
#include "stereometria.h"
#include "fons.h"
#include "thema.h"
#include "motus.h"
#include "destinatio.h"
#include "mandatum.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define LATUS_LATITUDO    CCCLX   /* superficies ordinaria */
#define LATUS_ALTITUDO    CDL
#define ORDO_ALTITUDO     XII     /* ordo capitis */
#define LIMBUS            II
#define SAGITTA_LATITUDO  XII
/* globulus modi humi: "exemplaria" + limbi */
#define HUMUS_LATITUDO    LXVIII
#define HUMUS_EXEMPLARIA  "exemplaria"
#define HUMUS_ATKINSON    "atkinson"
#define VISUS_OCULUS      "oculus"
#define LITTERA_LATITUDO  VI
#define LITTERA_ALTITUDO  VIII
#define VISUS_MUNDI       I
/* index quadri ubi locus non tegit: pixelum perlucidum (fundus
 * thematis sub pictura apparet) */
#define INDEX_FUNDI       0xFF
/* persona ordinaria: prima cuius titulus hoc continet */
#define PERSONA_ORDINARIA "mushroom"

hic_manens constans character actio_mundi[] = "mundus.agere";

/* dispositio lateris (spatium radicis) */
nomen structura {
    Fines prior;
    Fines proxima;
    Fines humus;        /* globulus modi humi, in fine capitis */
    Fines pictura;
      s32 numerus_x;    /* textus "2/5" */
      s32 titulus_x;
      s32 titulus_latitudo;
} Dispositio;


/* ==================================================
 * Status (ramus)
 * ================================================== */

interior s32
attributum_s32 (
    constans InsulaRamus* ramus,
      constans character* titulus,
                     s32  praestitutum)
{
    chorda* a = insula_ramus_attributum(ramus, titulus);
       s32  v;

    si (!a || !chorda_ut_s32(*a, &v))
    {
        redde praestitutum;
    }
    redde v;
}

nomen structura {
    constans character* titulus;
    constans character* valor;
} ParCampi;

interior vacuum
campum_ponere (
              StmlNodus* radix,
                Piscina* p,
    InternamentumChorda* in,
                 vacuum* ctx)
{
    ParCampi* par = (ParCampi*)ctx;

    si (!par->valor || !par->valor[ZEPHYRUM])
    {
        (vacuum)insula_attributum_tollere(radix, par->titulus);
        redde;
    }
    insula_attributum_ponere(radix, p, in, par->titulus, par->valor);
}

/* campi scriptura, scriptore lateris (vocatur etiam extra actionem);
 * valor vacuus campum tollit */
interior b32
campum_scribere (
    MundusLatusMontatio* m,
     constans character* titulus,
     constans character* valor)
{
    ParCampi par;
      chorda prior = m->ramus.repo->scriptor;
         b32 ok;

    par.titulus  = titulus;
    par.valor    = valor;
    insula_scriptorem_ponere(m->ramus.repo, chorda_ex_literis(
        actio_mundi, m->piscina));
    ok = mutare_ramum(&m->ramus, campum_ponere, &par);
    insula_scriptorem_ponere(m->ramus.repo, prior);
    redde ok;
}

b32
mundus_latus_visus_liber (
    constans MundusLatusMontatio* m)
{
    chorda* a;

    si (!m || !m->oculi_locus)
    {
        redde FALSUM;
    }
    a = insula_ramus_attributum(&m->ramus, "visus");
    redde a && chorda_aequalis_literis(*a, VISUS_OCULUS);
}

b32
mundus_latus_intus (
    constans MundusLatusMontatio* m)
{
    chorda* a;

    si (!m)
    {
        redde FALSUM;
    }
    a = insula_ramus_attributum(&m->ramus, "prospectus");
    redde a && a->mensura > ZEPHYRUM;
}

/* campi scaenae: 'prospectus' et 'ostium' (vacuus aut NIHIL
 * tollit); 'tactum' semper tollitur */
nomen structura {
    constans character* prospectus;
    constans character* ostium;
} ParScaenae;

interior vacuum
scaenam_ponere (
              StmlNodus* radix,
                Piscina* p,
    InternamentumChorda* in,
                 vacuum* ctx)
{
    ParScaenae* par = (ParScaenae*)ctx;

    (vacuum)insula_attributum_tollere(radix, "tactum");
    si (par->prospectus && par->prospectus[ZEPHYRUM])
    {
        insula_attributum_ponere(radix, p, in, "prospectus",
            par->prospectus);
    }
    alioquin
    {
        (vacuum)insula_attributum_tollere(radix, "prospectus");
    }
    si (par->ostium && par->ostium[ZEPHYRUM])
    {
        insula_attributum_ponere(radix, p, in, "ostium", par->ostium);
    }
    alioquin
    {
        (vacuum)insula_attributum_tollere(radix, "ostium");
    }
}

/* campos scaenae mutatione UNA scribere. Solum ex actione lateris
 * vocatur (intrare, egredi): scriptor iam actio_mundi est */
interior b32
scaenam_scribere (
    MundusLatusMontatio* m,
     constans character* prospectus,
     constans character* ostium)
{
    ParScaenae par;

    par.prospectus  = prospectus;
    par.ostium      = ostium;
    redde mutare_ramum(&m->ramus, scaenam_ponere, &par);
}

interior s64
nunc (
    constans MundusLatusMontatio* m)
{
    redde m->porta.nunc ? m->porta.nunc(m->porta.ctx) : ZEPHYRUM;
}


/* ==================================================
 * Indices, locus, persona
 * ================================================== */

interior i32
personarum_numerus (
    constans MundusLatusMontatio* m)
{
    redde m->personae ? xar_numerus(m->personae) : ZEPHYRUM;
}

interior StatuaeInscriptio*
inscriptio (
    constans MundusLatusMontatio* m,
                             i32  k)
{
    redde (StatuaeInscriptio*)xar_obtinere(m->personae, k);
}

/* titulus fragmentum continet? (litterae ut scriptae) */
interior b32
titulus_continet (
                chorda  titulus,
    constans character* fragmentum)
{
    i32 longitudo = (i32)strlen(fragmentum);
    i32 k;

    per (k = ZEPHYRUM; k + longitudo <= titulus.mensura; k++)
    {
        si (memcmp(titulus.datum + k, fragmentum, longitudo)
            == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* locus personae currentis in indice: titulus status; aliter prima
 * cuius titulus PERSONA_ORDINARIA continet; aliter prima; -1 si index
 * vacuus */
interior s32
locus_personae (
    constans MundusLatusMontatio* m)
{
    chorda* a = insula_ramus_attributum(&m->ramus, "persona");
       i32  k;

    si (personarum_numerus(m) == ZEPHYRUM)
    {
        redde -I;
    }
    per (k = ZEPHYRUM; a && k < personarum_numerus(m); k++)
    {
        si (chorda_aequalis(inscriptio(m, k)->titulus, *a))
        {
            redde (s32)k;
        }
    }
    per (k = ZEPHYRUM; k < personarum_numerus(m); k++)
    {
        si (titulus_continet(inscriptio(m, k)->titulus,
                PERSONA_ORDINARIA))
        {
            redde (s32)k;
        }
    }
    redde ZEPHYRUM;
}

interior vacuum
indices_relegere (
    MundusLatusMontatio* m)
{
    piscina_vacare(m->piscina_indicis);
    m->personae  = m->volumen
        ? statuae_enumerare(m->volumen, m->piscina_indicis) : NIHIL;
    m->loci      = m->volumen
        ? statuae_enumerare_generis(m->volumen, STATUAE_GENUS_LOCUS,
              m->piscina_indicis)
        : NIHIL;
    /* ostia loci ostensi (primi indicis) */
    m->ostia     = m->volumen && m->loci
        && xar_numerus(m->loci) > ZEPHYRUM
        ? mundus_ostia_legere(m->volumen,
              ((StatuaeInscriptio*)xar_obtinere(m->loci, ZEPHYRUM))
                  ->titulus, m->piscina_indicis)
        : NIHIL;
    m->ostium_propinquum = -I;
    m->seq_visum = m->volumen ? volumen_seq_ultimum(m->volumen)
                              : ZEPHYRUM;
}

/* locum ex memoria tollere */
interior vacuum
locum_tollere (
    MundusLatusMontatio* m)
{
    piscina_vacare(m->piscina_loci);
    piscina_vacare(m->piscina_humi);
    m->generatio_statuarum++;
    m->locus         = NIHIL;
    m->solum         = NIHIL;
    m->humus         = NIHIL;
    m->oculi_locus   = NIHIL;
    m->oculus_valet  = FALSUM;
    memset(m->versae, ZEPHYRUM, magnitudo(m->versae));
    m->versio_dextrorsum      = 0.0f;
    m->versio_sursum          = 0.0f;
    m->sigillum_loci.mensura  = ZEPHYRUM;
    m->causa_loci.mensura     = ZEPHYRUM;
    m->positum                = FALSUM;
    m->mundus.solum           = NIHIL;
    m->mundus.corporum        = ZEPHYRUM;
    memset(m->tentae, ZEPHYRUM, magnitudo(m->tentae));
    m->manus_dextrorsum  = 0.0f;
    m->manus_sursum      = 0.0f;
}

/* locum legere si alius (aut nullus) nunc videndus est: statua,
 * tabula gressus, humus; corpus in initio ponitur. VERUM si quid
 * mutatum */
interior b32
locum_curare (
    MundusLatusMontatio* m)
{
    StatuaeInscriptio* x;
        StatuaFructus  f;
               chorda  octeti;
                  f32  x_initii = 0.0f;
                  f32  z_initii = 0.0f;
                  b32  inventum = FALSUM;

    si (m->locus_datus)
    {
        redde FALSUM;
    }
    si (!m->loci || xar_numerus(m->loci) == ZEPHYRUM)
    {
        si (   !m->locus && m->sigillum_loci.mensura == ZEPHYRUM
            && m->causa_loci.mensura == ZEPHYRUM)
        {
            redde FALSUM;
        }
        locum_tollere(m);
        redde VERUM;
    }
    x = (StatuaeInscriptio*)xar_obtinere(m->loci, ZEPHYRUM);
    si (   m->sigillum_loci.mensura > ZEPHYRUM
        && chorda_aequalis(m->sigillum_loci, x->sigillum_hex))
    {
        redde FALSUM;
    }
    locum_tollere(m);
    m->sigillum_loci = chorda_transcribere(x->sigillum_hex,
        m->piscina_loci);
    octeti = volumen_massam_promere(m->volumen, x->sigillum_hex,
        m->piscina_loci, &inventum);
    si (!inventum)
    {
        m->causa_loci = chorda_ex_literis("the place's data is missing "
            "from the volume", m->piscina_loci);
        redde VERUM;
    }
    f = statua_glb_legere(octeti, m->piscina_loci);
    si (!f.successus)
    {
        m->causa_loci = f.error;
        redde VERUM;
    }
    m->locus = f.statua;
    m->solum = mundus_solum_struere(m->locus, m->piscina_loci);
    si (!m->solum)
    {
        m->locus       = NIHIL;
        m->causa_loci  = chorda_ex_literis("the place is too large to "
            "walk in", m->piscina_loci);
        redde VERUM;
    }
    memset(&m->corpus, ZEPHYRUM, magnitudo(m->corpus));
    m->corpus.radius   = MUNDUS_CORPORIS_RADIUS;
    m->mundus.solum    = m->solum;
    m->mundus.corpora  = &m->corpus;
    si (   !mundus_solum_initium(m->solum, m->corpus.radius, &x_initii,
               &z_initii)
        || !mundus_corpus_ponere(&m->mundus, &m->corpus, x_initii,
               z_initii))
    {
        m->locus       = NIHIL;
        m->causa_loci  = chorda_ex_literis("the place has nowhere to "
            "walk", m->piscina_loci);
        redde VERUM;
    }
    m->mundus.corporum  = I;
    m->positum          = VERUM;
    m->hora_gradus      = m->hora_visa;
    /* deficit: visus fixus solus manet */
    m->oculi_locus = mundus_oculi_locus_creare(m->locus,
        m->piscina_loci);
    redde VERUM;
}

/* modus humi quem status vult (ignotus aut absens = Atkinson) */
interior MundusHumiModus
humi_modus_status (
    constans MundusLatusMontatio* m)
{
    chorda* a = insula_ramus_attributum(&m->ramus, "humus");

    redde a && chorda_aequalis_literis(*a, HUMUS_EXEMPLARIA)
        ? MUNDUS_HUMUS_EXEMPLARIA : MUNDUS_HUMUS_ATKINSON;
}

/* humum loci curare: nulla dum locus nullus; nova (piscina vacata,
 * regiones veteres abiectae) cum locus novus est aut modus mutatus.
 * VERUM si quid mutatum */
interior b32
humum_curare (
    MundusLatusMontatio* m)
{
    MundusHumiModus modus = humi_modus_status(m);

    si (!m->locus)
    {
        redde FALSUM;
    }
    si (m->humus && m->humi_modus == modus)
    {
        redde FALSUM;
    }
    piscina_vacare(m->piscina_humi);
    m->humus       = mundus_humus_creare_modi(m->locus, m->activi,
        modus,
        m->piscina_humi);
    m->humi_modus  = modus;
    /* quadrum vetus ex humo vetere factum est */
    m->quadri_clavis[ZEPHYRUM] = '\0';
    redde VERUM;
}

/* personam legere si alia (aut nulla) nunc videnda est; VERUM si
 * quid mutatum */
interior b32
personam_curare (
    MundusLatusMontatio* m)
{
    StatuaeInscriptio* x;
        StatuaFructus  f;
               chorda  octeti;
                  s32  locus     = locus_personae(m);
                  b32  inventum  = FALSUM;

    si (locus < ZEPHYRUM)
    {
        si (   !m->persona && m->sigillum_personae.mensura == ZEPHYRUM
            && m->causa_personae.mensura == ZEPHYRUM)
        {
            redde FALSUM;
        }
        piscina_vacare(m->piscina_personae);
        m->generatio_statuarum++;
        m->persona                    = NIHIL;
        m->sigillum_personae.mensura  = ZEPHYRUM;
        m->causa_personae.mensura     = ZEPHYRUM;
        memset(&m->forma, ZEPHYRUM, magnitudo(m->forma));
        redde VERUM;
    }
    x = inscriptio(m, (i32)locus);
    si (   m->sigillum_personae.mensura > ZEPHYRUM
        && chorda_aequalis(m->sigillum_personae, x->sigillum_hex))
    {
        redde FALSUM;
    }
    piscina_vacare(m->piscina_personae);
    m->generatio_statuarum++;
    m->persona            = NIHIL;
    m->sigillum_personae  = chorda_transcribere(x->sigillum_hex,
        m->piscina_personae);
    m->causa_personae.mensura = ZEPHYRUM;
    memset(&m->forma, ZEPHYRUM, magnitudo(m->forma));
    octeti = volumen_massam_promere(m->volumen, x->sigillum_hex,
        m->piscina_personae, &inventum);
    si (!inventum)
    {
        m->causa_personae = chorda_ex_literis("the character's data is "
            "missing from the volume", m->piscina_personae);
        redde VERUM;
    }
    f = statua_glb_legere(octeti, m->piscina_personae);
    si (!f.successus)
    {
        m->causa_personae = f.error;
        redde VERUM;
    }
    m->persona  = f.statua;
    m->forma    = mundus_forma(m->persona, m->piscina_personae);
    /* persona nova a passu primo incipit */
    m->corpus.tempus_motus = 0.0f;
    redde VERUM;
}


/* ==================================================
 * Dispositio
 * ================================================== */

interior s32
superficies (
    constans MundusLatusMontatio* m,
                             b32  latitudo)
{
    s32 v = latitudo ? (s32)m->latitudo : (s32)m->altitudo;

    si (v <= ZEPHYRUM)
    {
        v = latitudo ? LATUS_LATITUDO : LATUS_ALTITUDO;
    }
    v = attributum_s32(&m->ramus, latitudo ? "superficies_latitudo"
        : "superficies_altitudo", v);
    redde v < ZEPHYRUM ? ZEPHYRUM : v;
}

interior Fines
fines (
    s32 x,
    s32 y,
    s32 latitudo,
    s32 altitudo)
{
    Fines f;

    f.x         = x;
    f.y         = y;
    f.latitudo  = latitudo < ZEPHYRUM ? ZEPHYRUM : latitudo;
    f.altitudo  = altitudo < ZEPHYRUM ? ZEPHYRUM : altitudo;
    redde f;
}

/* numerus "k/n" ("0/0" si index vacuus) */
interior vacuum
numerum_formare (
    constans MundusLatusMontatio* m,
                       character* alveus)
{
    sprintf(alveus, "%d/%u", (integer)(locus_personae(m) + I),
        (insignatus)personarum_numerus(m));
}

interior vacuum
disponere (
    constans MundusLatusMontatio* m,
                      Dispositio* d)
{
    character numerus[XXXII];
          s32 latitudo = superficies(m, VERUM);
          s32 altitudo = superficies(m, FALSUM);
          s32 x;

    numerum_formare(m, numerus);
    d->prior      = fines(LIMBUS, ZEPHYRUM, SAGITTA_LATITUDO,
        ORDO_ALTITUDO);
    d->numerus_x  = LIMBUS + SAGITTA_LATITUDO + LIMBUS;
    x             = d->numerus_x
        + (s32)strlen(numerus) * LITTERA_LATITUDO + LIMBUS;
    d->proxima    = fines(x, ZEPHYRUM, SAGITTA_LATITUDO, ORDO_ALTITUDO);
    d->titulus_x  = x + SAGITTA_LATITUDO + LIMBUS * II;
    d->humus = fines(latitudo - HUMUS_LATITUDO - LIMBUS, ZEPHYRUM,
        HUMUS_LATITUDO, ORDO_ALTITUDO);
    d->titulus_latitudo = d->humus.x - d->titulus_x - LIMBUS;
    si (d->titulus_latitudo < ZEPHYRUM)
    {
        d->titulus_latitudo = ZEPHYRUM;
    }
    d->pictura = fines(ZEPHYRUM, ORDO_ALTITUDO, latitudo,
        altitudo - ORDO_ALTITUDO);
}


/* ==================================================
 * Mundus et quadrum
 * ================================================== */

/* intentum corporis ex clavibus tentis, aliter ex manu: directio
 * schirmi (dextrorsum, sursum) per gyrum visus in mundum versa */
/* intentum in mundo (x, z); VERUM si quid intenditur */
interior b32
intentum_legere (
    constans MundusLatusMontatio* m,
                             f32* x,
                             f32* z)
{
    f32 angulus  = (mundus_latus_visus_liber(m) ? m->oculi_gyrus
        : MUNDUS_GYRUS) * STEREOMETRIA_PI / 180.0f;
    f32 cosinus  = (f32)cos((f64)angulus);
    f32 sinus    = (f32)sin((f64)angulus);
    f32 dextrorsum;
    f32 sursum;

    dextrorsum  = (m->tentae[MUNDUS_LATUS_DEXTRUM] ? 1.0f : 0.0f)
        - (m->tentae[MUNDUS_LATUS_SINISTRUM] ? 1.0f : 0.0f);
    sursum      = (m->tentae[MUNDUS_LATUS_SURSUM] ? 1.0f : 0.0f)
        - (m->tentae[MUNDUS_LATUS_DEORSUM] ? 1.0f : 0.0f);
    si (dextrorsum == 0.0f && sursum == 0.0f)
    {
        dextrorsum  = m->manus_dextrorsum;
        sursum      = m->manus_sursum;
    }
    *x = dextrorsum * cosinus + sursum * sinus;
    *z = dextrorsum * sinus - sursum * cosinus;
    redde dextrorsum != 0.0f || sursum != 0.0f;
}

interior vacuum
intentum_ponere (
    MundusLatusMontatio* m)
{
    f32 x = 0.0f;
    f32 z = 0.0f;

    m->corpus.intendit        = intentum_legere(m, &x, &z);
    m->corpus.currere_vult    = m->cursus_manus || m->cursus_clavis;
    m->corpus.saltum_dimisit  = !m->saltus_manus && !m->saltus_clavis;
    /* sine cyclo pendendi persona muros non prehendit */
    m->corpus.scandere_potest = m->persona != NIHIL
        && m->forma.cyclus_pendendi >= ZEPHYRUM;
    m->corpus.intentum_x = x;
    m->corpus.intentum_z = z;
    si (m->tormentum.status != TORMENTUM_QUIES)
    {
        /* tormentum: persona stat; intentum metam movet */
        m->corpus.intendit      = FALSUM;
        m->corpus.currere_vult  = FALSUM;
        m->corpus.intentum_x    = 0.0f;
        m->corpus.intentum_z    = 0.0f;
    }
}

/* solum sub meta: a vocante, aliter ex tabula gressus loci */
interior b32
solum_procul (
    constans MundusLatusMontatio* m,
                             f32  x,
                             f32  z,
                             f32* y)
{
    f32 superficies = 0.0f;

    si (m->solum_procul)
    {
        redde m->solum_procul(m->solum_procul_ctx, x, z, y);
    }
    si (mundus_solum_altitudo(m->solum, x, z, y))
    {
        redde VERUM;
    }
    si (mundus_solum_aqua(m->solum, x, z, &superficies, NIHIL))
    {
        *y = superficies;
        redde VERUM;
    }
    *y = m->corpus.y;
    redde FALSUM;
}

/* tormentum per 'secundae' promovere: metam movere, solum rogare */
interior vacuum
tormentum_curare (
    MundusLatusMontatio* m,
                    f32  secundae)
{
    Tormentum* t = &m->tormentum;
          f32  x = 0.0f;
          f32  z = 0.0f;
          f32  y = 0.0f;
          f32  facies;
          b32  licet;
          s32  eventus;

    eventus = tormentum_gradi(t, secundae);
    si (   t->status == TORMENTUM_VOLAT
        || eventus   == TORMENTUM_EVENTUS_ADVENIT)
    {
        /* volatus: persona per arcum fertur, facie secundum iter;
         * emissa: oculus post eam; in meta dimittitur et more solito
         * descendit aut natat */
        facies = (f32)(atan2((f64)t->iactus.directio_x,
            (f64)t->iactus.directio_z) * 180.0
            / (f64)STEREOMETRIA_PI);
        si (eventus == TORMENTUM_EVENTUS_EMISSUM)
        {
            m->oculi_gyrus = mundus_oculi_gyrus_post(facies < 0.0f
                ? facies + 360.0f : facies);
        }
        tormentum_iactus_locus(&t->iactus, t->tempus_volatus, &x, &y,
            &z);
        /* ascendens: cyclus ictus, qui in fine suo manet; descendens:
         * cyclus cadendi */
        mundus_corpus_ferre(&m->corpus, x, y, z, facies,
            tormentum_descendit(t) || eventus
                    == TORMENTUM_EVENTUS_ADVENIT
                ? MUNDUS_STATUS_CADIT : MUNDUS_STATUS_ICIT, secundae);
        si (eventus == TORMENTUM_EVENTUS_ADVENIT)
        {
            mundus_corpus_dimittere(&m->corpus);
        }
        redde;
    }
    si (t->status != TORMENTUM_DIRIGIT)
    {
        redde;
    }
    si (intentum_legere(m, &x, &z))
    {
        tormentum_metam_movere(&m->tormentum,
            x * MUNDUS_LATUS_TORMENTI_CELERITAS * secundae,
            z * MUNDUS_LATUS_TORMENTI_CELERITAS * secundae);
    }
    /* quoque pulsu: solum procul interim strui potest */
    licet = solum_procul(m, m->tormentum.meta_x, m->tormentum.meta_z,
        &y);
    tormentum_solum_dare(&m->tormentum, y, licet);
}

/* oculus quadri: tormentum dirigens altus super medium inter
 * personam et metam; aliter post personam */
interior b32
oculum_ponere (
    MundusLatusMontatio* m)
{
    MundusOculiSitus situs = mundus_oculi_situs(m->oculi_gyrus);

    si (   m->tormentum.status == TORMENTUM_DIRIGIT
        || m->tormentum.status == TORMENTUM_NUMERAT)
    {
        constans Tormentum* t    = &m->tormentum;
                       f32  dx   = t->meta_x - t->origo_x;
                       f32  d_z  = t->meta_z - t->origo_z;

        /* arcus totus capiatur: mensura visus est iter aut altitudo
         * arcus, utra maior (meta propinqua arcum altum habet) */
        TormentumIactus arcus;
                    f32 mensura  = (f32)sqrt((f64)(dx * dx
                        + d_z * d_z));
                    f32 altum    = 0.0f;

        si (tormentum_iactum_computare(t->origo_x, t->origo_y,
                t->origo_z, t->meta_x, t->meta_y, t->meta_z,
                TORMENTUM_CELERITAS, TORMENTUM_GRAVITAS, &arcus))
        {
            altum = arcus.summum - t->origo_y;
        }
        si (altum * MUNDUS_LATUS_TORMENTI_ALTITUDINIS_PARS > mensura)
        {
            mensura = altum * MUNDUS_LATUS_TORMENTI_ALTITUDINIS_PARS;
        }
        situs.inclinatio  = MUNDUS_LATUS_TORMENTI_INCLINATIO;
        situs.distantia   = MUNDUS_LATUS_TORMENTI_DISTANTIA
            + MUNDUS_LATUS_TORMENTI_DISTANTIA_PER_ITER * mensura;
        redde mundus_oculum_in_punctum(stereometria_vector(
            t->origo_x + dx * 0.5f,
            t->origo_y + altum * MUNDUS_LATUS_TORMENTI_SCOPI_PARS,
            t->origo_z + d_z * 0.5f), &situs, &m->oculus);
    }
    situs.inclinatio = m->oculi_inclinatio;
    /* distantia lenita; sub minima mundus_oculum_ponere ipse oculum
     * supra superficiem tollit, ergo non infra eam traditur */
    si (   m->oculi_distantia > 0.0f
        && m->oculi_distantia < situs.distantia)
    {
        situs.distantia = m->oculi_distantia
            > MUNDUS_OCULI_DISTANTIA_MINIMA ? m->oculi_distantia
            : MUNDUS_OCULI_DISTANTIA_MINIMA;
    }
    redde mundus_oculum_ponere(&m->mundus, ZEPHYRUM,
        m->forma.altitudo, &situs, &m->oculus);
}

/* lusor ambulare iubet? (clavis tenta aut manus) */
interior b32
ambulare_iubetur (
    constans MundusLatusMontatio* m)
{
    redde m->tentae[ZEPHYRUM] || m->tentae[I] || m->tentae[II]
        || m->tentae[III] || m->manus_dextrorsum != 0.0f
        || m->manus_sursum != 0.0f || m->cursus_manus;
}

/* passus primus post quietem ab hoc momento metitur, non ab
 * inspectione ultima; ANTE clavem aut manum novam vocatur. Hospes qui
 * etiam in quiete crebro pulsat (ambulator) nihil amittit: pulsus
 * recens horam servat et quadrum primum iam movet */
interior vacuum
passum_incipere (
    MundusLatusMontatio* m)
{
    s64 hora;

    si (ambulare_iubetur(m) || m->corpus.movetur)
    {
        redde;
    }
    hora = nunc(m);
    si (hora - m->hora_gradus > MUNDUS_LATUS_MORA_MOTUS)
    {
        m->hora_gradus = hora;
    }
}

/* signa ictus: octogona III unitates lata, in angulo picturae */
#define ICTUS_SIGNI_UNITAS  VI
#define ICTUS_SIGNI_SPATIUM VIII
#define ICTUS_SIGNI_MARGO   X

/* tormentum: lineae arcus et signi metae */
#define TORMENTI_LINEA           III    /* pixela */
#define TORMENTI_ARCUS_PARTES    XXXII
#define TORMENTI_CIRCULI_PARTES  XXIV
#define TORMENTI_SUPRA_SOLUM     0.15f
#define TORMENTI_NUMERI_LIMBUS   IV     /* pixela */
#define TORMENTI_VIRGAE_SPATIUM  VI
#define TORMENTI_VIRGAE_ALTITUDO VIII
#define TORMENTI_REFECTIONIS_GRADUS VIII /* gradus picti per s */

/* persona in saltu est (aut eum petit): pulsus crebri */
interior b32
salit (
    constans MundusLatusMontatio* m)
{
    /* natans quoque: cyclus aquae etiam quiescentis currit */
    redde m->corpus.salire_vult || m->corpus.in_aere
        || m->corpus.descensus_restat > 0.0f
        || m->corpus.status >= MUNDUS_STATUS_NATAT
        /* ictus, et copia eius dum reficitur (signa crescunt) */
        || m->corpus.icere_vult || m->corpus.ictus_restat > 0.0f
        || m->corpus.ictus_copia < (f32)MUNDUS_ICTUS_COPIA
        /* tormentum: meta movetur, numeratio, volatus, refectio */
        || m->tormentum.status != TORMENTUM_QUIES
        || m->tormentum.refectio_restat > 0.0f;
}

b32
mundus_latus_salire (
    MundusLatusMontatio* m)
{
    si (   !m || mundus_latus_intus(m) || !m->positum
        || m->ostium_propinquum >= ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (m->tormentum.status != TORMENTUM_QUIES)
    {
        /* tormentum: persona non salit; dum dirigit eadem bulla
         * metam confirmat (numeratio incipit si iactus valet) */
        (vacuum)tormentum_confirmare(&m->tormentum);
        redde VERUM;
    }
    si (!salit(m))
    {
        passum_incipere(m);
    }
    m->corpus.salire_vult = VERUM;
    redde VERUM;
}

b32
mundus_latus_prosilire (
    MundusLatusMontatio* m)
{
    si (   !m || mundus_latus_intus(m) || !m->positum
        || !m->corpus.scandit)
    {
        redde FALSUM;
    }
    m->corpus.prosilire_vult = VERUM;
    redde VERUM;
}

b32
mundus_latus_icere (
    MundusLatusMontatio* m)
{
    si (!m || mundus_latus_intus(m) || !m->positum)
    {
        redde FALSUM;
    }
    si (m->tormentum.status != TORMENTUM_QUIES)
    {
        /* tormentum: eadem bulla desinit. Volans DESCENDENS ictu
         * aeris exit (si ictus paratus est): dimittitur et icit */
        si (   m->corpus.ictus_copia >= 1.0f
            && tormentum_abrumpere(&m->tormentum))
        {
            mundus_corpus_dimittere(&m->corpus);
            m->corpus.icere_vult = VERUM;
            redde VERUM;
        }
        (vacuum)tormentum_desinere(&m->tormentum);
        redde VERUM;
    }
    si (!salit(m))
    {
        passum_incipere(m);
    }
    m->corpus.icere_vult = VERUM;
    redde VERUM;
}

b32
mundus_latus_tormentum_incipere (
    MundusLatusMontatio* m)
{
    si (   !m || mundus_latus_intus(m) || !m->positum
        || !mundus_latus_visus_liber(m)
        || m->corpus.status > MUNDUS_STATUS_CURRIT)
    {
        redde FALSUM;
    }
    si (!salit(m))
    {
        passum_incipere(m);
    }
    si (!tormentum_incipere(&m->tormentum, m->corpus.x, m->corpus.y,
            m->corpus.z, m->corpus.facies))
    {
        redde FALSUM;
    }
    tormentum_curare(m, 0.0f);
    redde VERUM;
}

b32
mundus_latus_tormentum_desinere (
    MundusLatusMontatio* m)
{
    redde m && tormentum_desinere(&m->tormentum);
}

b32
mundus_latus_focus (
    constans MundusLatusMontatio* m,
                             f32* x,
                             f32* z)
{
    si (!m || !x || !z || !m->positum)
    {
        redde FALSUM;
    }
    *x = m->corpus.x;
    *z = m->corpus.z;
    si (m->tormentum.status != TORMENTUM_QUIES)
    {
        *x = (m->tormentum.origo_x + m->tormentum.meta_x) * 0.5f;
        *z = (m->tormentum.origo_z + m->tormentum.meta_z) * 0.5f;
    }
    redde VERUM;
}

b32
mundus_latus_tormentum_dirigit (
    constans MundusLatusMontatio* m)
{
    redde m && m->tormentum.status == TORMENTUM_DIRIGIT;
}

vacuum
mundus_latus_solum_procul_ponere (
       MundusLatusMontatio* m,
    MundusLatusSolumProcul  functio,
                    vacuum* ctx)
{
    si (m)
    {
        m->solum_procul      = functio;
        m->solum_procul_ctx  = ctx;
    }
}

vacuum
mundus_latus_saltum_tenere (
    MundusLatusMontatio* m,
                    b32  tenetur)
{
    si (m)
    {
        m->saltus_manus = tenetur;
    }
}

vacuum
mundus_latus_cursum_ponere (
    MundusLatusMontatio* m,
                    b32  cursus)
{
    si (!m || mundus_latus_intus(m))
    {
        redde;
    }
    si (cursus)
    {
        passum_incipere(m);
    }
    m->cursus_manus = cursus;
}

vacuum
mundus_latus_intentum_ponere (
    MundusLatusMontatio* m,
                    f32  dextrorsum,
                    f32  sursum)
{
    si (!m || mundus_latus_intus(m))
    {
        redde;
    }
    si (dextrorsum != 0.0f || sursum != 0.0f)
    {
        passum_incipere(m);
    }
    m->manus_dextrorsum  = dextrorsum;
    m->manus_sursum      = sursum;
}

/* versio oculi iussa: sagittae tentae, aliter manus */
interior vacuum
versionem_legere (
    constans MundusLatusMontatio* m,
                             f32* dextrorsum,
                             f32* sursum)
{
    *dextrorsum = (m->versae[MUNDUS_LATUS_DEXTRUM] ? 1.0f : 0.0f)
        - (m->versae[MUNDUS_LATUS_SINISTRUM] ? 1.0f : 0.0f);
    *sursum     = (m->versae[MUNDUS_LATUS_SURSUM] ? 1.0f : 0.0f)
        - (m->versae[MUNDUS_LATUS_DEORSUM] ? 1.0f : 0.0f);
    si (*dextrorsum == 0.0f && *sursum == 0.0f)
    {
        *dextrorsum  = m->versio_dextrorsum;
        *sursum      = m->versio_sursum;
    }
}

interior b32
verti_iubetur (
    constans MundusLatusMontatio* m)
{
    f32 dextrorsum;
    f32 sursum;

    si (!mundus_latus_visus_liber(m))
    {
        redde FALSUM;
    }
    versionem_legere(m, &dextrorsum, &sursum);
    redde dextrorsum != 0.0f || sursum != 0.0f;
}

/* distantiam oculi per 'secundae' lenire: quantum linea plena libera
 * sit quaeritur; propius statim, longius leniter */
interior vacuum
oculi_distantiam_curare (
    MundusLatusMontatio* m,
                    f32  secundae)
{
    MundusOculiSitus situs = mundus_oculi_situs(m->oculi_gyrus);
                 f32 libera;

    situs.inclinatio  = m->oculi_inclinatio;
    libera            = mundus_oculi_distantia_libera(&m->mundus,
        ZEPHYRUM, m->forma.altitudo, &situs);
    si (!(libera > 0.0f))
    {
        /* nihil liberum (aut mundus nondum paratus): linea plena;
         * mundus_oculum_ponere ipse providet */
        libera = situs.distantia;
    }
    si (!(m->oculi_distantia > 0.0f))
    {
        m->oculi_distantia = libera;
    }
    m->oculi_distantia = mundus_oculi_distantiam_lenire(
        m->oculi_distantia, libera, secundae);
}

/* oculum liberum per 'secundae' vertere */
interior vacuum
oculum_vertere (
    MundusLatusMontatio* m,
                    f32  secundae)
{
    f32 dextrorsum;
    f32 sursum;

    si (!mundus_latus_visus_liber(m))
    {
        redde;
    }
    versionem_legere(m, &dextrorsum, &sursum);
    m->oculi_gyrus += dextrorsum * MUNDUS_LATUS_OCULI_CELERITAS
        * secundae;
    dum (m->oculi_gyrus >= 360.0f)
    {
        m->oculi_gyrus -= 360.0f;
    }
    dum (m->oculi_gyrus < 0.0f)
    {
        m->oculi_gyrus += 360.0f;
    }
    m->oculi_inclinatio -= sursum
        * MUNDUS_LATUS_OCULI_CELERITAS_INCLINATIONIS * secundae;
    si (m->oculi_inclinatio > MUNDUS_LATUS_OCULI_INCLINATIO_MAXIMA)
    {
        m->oculi_inclinatio = MUNDUS_LATUS_OCULI_INCLINATIO_MAXIMA;
    }
    si (m->oculi_inclinatio < MUNDUS_LATUS_OCULI_INCLINATIO_MINIMA)
    {
        m->oculi_inclinatio = MUNDUS_LATUS_OCULI_INCLINATIO_MINIMA;
    }
}

vacuum
mundus_latus_oculum_vertere (
    MundusLatusMontatio* m,
                    f32  dextrorsum,
                    f32  sursum)
{
    si (!m || mundus_latus_intus(m))
    {
        redde;
    }
    si (   (dextrorsum != 0.0f || sursum != 0.0f)
        && !verti_iubetur(m) && !ambulare_iubetur(m)
        && !m->corpus.movetur)
    {
        /* versio prima post quietem ab hoc momento metitur */
        passum_incipere(m);
    }
    m->versio_dextrorsum  = dextrorsum;
    m->versio_sursum      = sursum;
}

vacuum
mundus_latus_signum_ponere (
    MundusLatusMontatio* m,
     constans character* signum,
     constans character* monitum)
{
    si (!m || !signum)
    {
        redde;
    }
    m->signum          = signum;
    m->scaena.monitum  = monitum;
}

/* ostium propinquum computare: punctum a centro personae non plus
 * radio suo distans; ex pluribus proximum, ex paribus prius. VERUM
 * si mutatum */
interior b32
ostium_curare (
    MundusLatusMontatio* m)
{
    s32 novum    = -I;
    f32 optimum  = 0.0f;
    i32 numerus  = m->ostia ? xar_numerus(m->ostia) : ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; m->positum && k < numerus; k++)
    {
        constans MundusOstium* o =
            (constans MundusOstium*)xar_obtinere(m->ostia, k);
                          f32 radius  =
                              (f32)o->radius_millesimae / 1000.0f;
                          f32 spatium_x  = m->corpus.x
                              - (f32)o->x_millesimae / 1000.0f;
                          f32 spatium_z  = m->corpus.z
                              - (f32)o->z_millesimae / 1000.0f;
                          f32 quadratum  = spatium_x * spatium_x
                              + spatium_z * spatium_z;

        si (   quadratum <= radius * radius
            && (novum < ZEPHYRUM || quadratum < optimum))
        {
            novum    = (s32)k;
            optimum  = quadratum;
        }
    }
    si (novum == m->ostium_propinquum)
    {
        redde FALSUM;
    }
    m->ostium_propinquum = novum;
    redde VERUM;
}

b32
mundus_latus_signum (
    constans MundusLatusMontatio* m,
                           Fines* exitus)
{
    constans MundusOstium* o;
               Dispositio  d;
                      f32  x;
                      f32  z;
                      f32  y         = 0.0f;
                      s32  puncti_x  = ZEPHYRUM;
                      s32  puncti_y  = ZEPHYRUM;
                      s32  origo_x   = ZEPHYRUM;
                      s32  origo_y   = ZEPHYRUM;
                      s32  latitudo;
                      s32  altitudo;
                      s32  capsa_x;
                      s32  capsa_y;

    si (   !m || !exitus || !m->ostia || !m->positum
        || (!m->quadrum.pixela && !m->machinae_valet)
        || m->ostium_propinquum < ZEPHYRUM
        || (i32)m->ostium_propinquum >= xar_numerus(m->ostia))
    {
        redde FALSUM;
    }
    o  = (constans MundusOstium*)xar_obtinere(m->ostia,
        (i32)m->ostium_propinquum);
    x = (f32)o->x_millesimae / 1000.0f;
    z = (f32)o->z_millesimae / 1000.0f;
    /* ostium in pariete solum gressibile non habet: altitudo
     * personae */
    si (!mundus_solum_altitudo(m->solum, x, z, &y))
    {
        y = m->corpus.y;
    }
    si (m->oculus_valet)
    {
        /* oculus liber: per oculum quadri ultimi; ostium post oculum:
         * medium imum picturae */
        f32 fractum_x    = 0.0f;
        f32 fractum_y    = 0.0f;
        f32 profunditas  = 0.0f;
        i32 divisor      = m->oculi_divisor > ZEPHYRUM
            ? m->oculi_divisor : I;

        puncti_x = (s32)(m->quadrum.latitudo / II);
        puncti_y = (s32)m->quadrum.altitudo;
        si (statua_oculus_proicere(&m->oculus,
                (m->quadrum.latitudo + divisor - I) / divisor,
                (m->quadrum.altitudo + divisor - I) / divisor,
                stereometria_vector(x, y + MUNDUS_LATUS_SIGNI_ALTITUDO,
                    z), &fractum_x, &fractum_y, &profunditas))
        {
            /* ad fines sanos ante conversionem in integrum */
            si (fractum_x < -100000.0f)
            {
                fractum_x = -100000.0f;
            }
            si (fractum_x > 100000.0f)
            {
                fractum_x = 100000.0f;
            }
            si (fractum_y < -100000.0f)
            {
                fractum_y = -100000.0f;
            }
            si (fractum_y > 100000.0f)
            {
                fractum_y = 100000.0f;
            }
            puncti_x = (s32)floor((f64)fractum_x * (f64)divisor);
            puncti_y = (s32)floor((f64)fractum_y * (f64)divisor);
        }
    }
    alioquin
    {
        si (!mundus_quadri_origo(&m->mundus, ZEPHYRUM,
                m->quadrum.latitudo, m->quadrum.altitudo, &origo_x,
                &origo_y))
        {
            redde FALSUM;
        }
        mundus_pixelum_puncti(stereometria_vector(x,
            y + MUNDUS_LATUS_SIGNI_ALTITUDO, z), &puncti_x, &puncti_y);
    }
    disponere(m, &d);
    latitudo  = (s32)strlen(m->signum)
        * LITTERA_LATITUDO + II * MUNDUS_LATUS_SIGNI_LIMBUS;
    altitudo  = LITTERA_ALTITUDO + II * MUNDUS_LATUS_SIGNI_LIMBUS;
    /* medio horizontali supra punctum, ima in puncto */
    capsa_x = d.pictura.x + (puncti_x - origo_x) - latitudo / II;
    capsa_y = d.pictura.y + (puncti_y - origo_y) - altitudo;
    /* ad marginem picturae coacta */
    si (capsa_x + latitudo > d.pictura.x + (s32)d.pictura.latitudo)
    {
        capsa_x = d.pictura.x + (s32)d.pictura.latitudo - latitudo;
    }
    si (capsa_y + altitudo > d.pictura.y + (s32)d.pictura.altitudo)
    {
        capsa_y = d.pictura.y + (s32)d.pictura.altitudo - altitudo;
    }
    si (capsa_x < d.pictura.x)
    {
        capsa_x = d.pictura.x;
    }
    si (capsa_y < d.pictura.y)
    {
        capsa_y = d.pictura.y;
    }
    *exitus = fines(capsa_x, capsa_y, latitudo, altitudo);
    redde VERUM;
}

/* claves tentae purgantur, persona quiescit */
interior vacuum
quiescere (
    MundusLatusMontatio* m)
{
    memset(m->tentae, ZEPHYRUM, magnitudo(m->tentae));
    memset(m->versae, ZEPHYRUM, magnitudo(m->versae));
    m->manus_dextrorsum     = 0.0f;
    m->manus_sursum         = 0.0f;
    m->versio_dextrorsum    = 0.0f;
    m->versio_sursum        = 0.0f;
    m->cursus_manus         = FALSUM;
    m->cursus_clavis        = FALSUM;
    m->saltus_manus         = FALSUM;
    m->saltus_clavis        = FALSUM;
    m->corpus.intendit      = FALSUM;
    m->corpus.currere_vult  = FALSUM;
}

/* per ostium propinquum in scaenam eius intrare; FALSUM si nullum */
interior b32
intrare (
    MundusLatusMontatio* m)
{
    constans MundusOstium* o;
                character  titulus[SCAENA_TITULUS_MAXIMUS + I];
                character  locus[LXXX];

    si (   !m->scaena_montata || !m->ostia
        || m->ostium_propinquum < ZEPHYRUM
        || (i32)m->ostium_propinquum >= xar_numerus(m->ostia))
    {
        redde FALSUM;
    }
    o  = (constans MundusOstium*)xar_obtinere(m->ostia,
        (i32)m->ostium_propinquum);
    si (   o->scaena.mensura == ZEPHYRUM
        || o->scaena.mensura > SCAENA_TITULUS_MAXIMUS)
    {
        redde FALSUM;
    }
    sprintf(titulus, "%.*s", (integer)o->scaena.mensura,
        (constans character*)o->scaena.datum);
    sprintf(locus, "%d %d %d", (integer)o->x_millesimae,
        (integer)o->z_millesimae, (integer)o->radius_millesimae);
    si (!scaenam_scribere(m, titulus, locus))
    {
        redde FALSUM;
    }
    quiescere(m);
    m->scaena.super = ZEPHYRUM;
    redde VERUM;
}

/* ex scaena in mundum redire: campi vacantur; persona in cella
 * puncto 'ostium' proxima (intra radium eius), aliter in initio
 * loci */
interior b32
egredi (
    MundusLatusMontatio* m)
{
       chorda* a = insula_ramus_attributum(&m->ramus, "ostium");
    character  alveus[LXIV];
    character  cauda;
      integer  puncti_x  = ZEPHYRUM;
      integer  puncti_z  = ZEPHYRUM;
      integer  radius    = ZEPHYRUM;
          b32  lectum    = FALSUM;
          f32  loci_x    = 0.0f;
          f32  loci_z    = 0.0f;

    /* ante scripturam legitur: scriptura attributum tollit */
    si (   a && a->mensura > ZEPHYRUM
        && a->mensura < (i32)magnitudo(alveus))
    {
        memcpy(alveus, a->datum, a->mensura);
        alveus[a->mensura] = '\0';
        lectum = sscanf(alveus, "%d %d %d %c", &puncti_x, &puncti_z,
            &radius, &cauda) == III;
    }
    si (!scaenam_scribere(m, NIHIL, NIHIL))
    {
        redde FALSUM;
    }
    /* claves ab introitu purgatae manent (intus nulla tenetur);
     * locus nullus aut sine solo: utraque positio recusat */
    si (   !lectum
        || !mundus_ostia_locus_proximus(m->solum,
               (f32)puncti_x / 1000.0f, (f32)puncti_z / 1000.0f,
               (f32)radius / 1000.0f, m->corpus.radius, &loci_x,
               &loci_z)
        || !mundus_corpus_ponere(&m->mundus, &m->corpus, loci_x,
               loci_z))
    {
        si (mundus_solum_initium(m->solum, m->corpus.radius, &loci_x,
            &loci_z))
        {
            (vacuum)mundus_corpus_ponere(&m->mundus, &m->corpus,
                loci_x, loci_z);
        }
    }
    /* signum ostii statim redit (pulsus horam gradus etiam intus
     * promovet) */
    (vacuum)ostium_curare(m);
    redde VERUM;
}

/* quadrum tollere; VERUM si quid erat */
interior b32
quadrum_tollere (
    MundusLatusMontatio* m)
{
    si (!m->quadrum.pixela && m->quadri_clavis[ZEPHYRUM] == '\0')
    {
        redde FALSUM;
    }
    piscina_vacare(m->piscina_quadri);
    m->quadrum.pixela           = NIHIL;
    m->quadrum.latitudo         = ZEPHYRUM;
    m->quadrum.altitudo         = ZEPHYRUM;
    m->quadri_clavis[ZEPHYRUM]  = '\0';
    m->oculus_valet             = FALSUM;
    m->machinae_valet           = FALSUM;
    redde VERUM;
}

/* quadrum oculo libero: minus pictum (divisor) et pixelis integris
 * auctum in indices latitudo * altitudo */
interior b32
quadrum_oculo_pingere (
    MundusLatusMontatio* m,
                    i32  latitudo,
                    i32  altitudo,
                     i8* indices)
{
                 i32  divisor = I;
                 i32  lata;
                 i32  alta;
                 i32  x;
                 i32  y;
                  i8* parva;
         constans i8* linea;

    dum (latitudo / divisor > MUNDUS_LATUS_OCULI_LATITUDO)
    {
        divisor++;
    }
    lata = (latitudo + divisor - I) / divisor;
    alta = (altitudo + divisor - I) / divisor;
    parva  = (i8*)piscina_allocare(m->piscina_quadri,
        (memoriae_index)lata * alta);
    si (   !parva
        || !oculum_ponere(m)
        || !mundus_oculi_quadrum_pingere(m->oculi_locus, &m->mundus,
               &m->forma, I, &m->oculus, m->activi, (i8)INDEX_FUNDI,
               lata, alta, parva, m->piscina_quadri))
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < altitudo; y++)
    {
        linea = parva + (memoriae_index)(y / divisor) * lata;
        per (x = ZEPHYRUM; x < latitudo; x++)
        {
            indices[(memoriae_index)y * latitudo + x]
                = linea[x / divisor];
        }
    }
    m->oculi_divisor  = divisor;
    m->oculus_valet   = VERUM;
    redde VERUM;
}

/* quadrum machinae: nihil pingitur; oculus et locatae parantur ut
 * vocans ea machinae det. Si parari non possunt, quadrum nullum */
interior vacuum
quadrum_machinae_parare (
    MundusLatusMontatio* m,
                    i32  latitudo,
                    i32  altitudo)
{
    m->corpus.forma        = ZEPHYRUM;
    m->oculus_valet        = FALSUM;
    m->quadrum.pixela      = NIHIL;
    m->quadrum.latitudo    = ZEPHYRUM;
    m->quadrum.altitudo    = ZEPHYRUM;
    m->machinae_locatarum  = ZEPHYRUM;
    m->machinae_locatae    = (StatuaLocata*)piscina_allocare(
        m->piscina_quadri, ((memoriae_index)m->mundus.corporum + I)
            * magnitudo(StatuaLocata));
    si (!m->machinae_locatae || !oculum_ponere(m))
    {
        redde;
    }
    m->machinae_locatarum = mundus_oculi_locatas_parare(m->oculi_locus,
        &m->mundus, &m->forma, I, m->machinae_locatae,
        m->mundus.corporum + I, NIHIL, m->piscina_quadri);
    si (m->machinae_locatarum == ZEPHYRUM)
    {
        redde;
    }
    /* mensura sine pixelis: signum ostii per eam proicitur */
    m->quadrum.latitudo  = latitudo;
    m->quadrum.altitudo  = altitudo;
    m->oculi_divisor     = I;
    m->oculus_valet      = VERUM;
    m->machinae_valet    = VERUM;
}

/* quadrum reficere si clavis mutata; VERUM si mutatum */
interior b32
quadrum_curare (
    MundusLatusMontatio* m)
{
        Dispositio  d;
         character  clavis[CCXL];
    memoriae_index  pixela;
    memoriae_index  k;
                i8* indices;
                i8* p;
               i32  latitudo;
               i32  altitudo;
               b32  liber = mundus_latus_visus_liber(m);
               b32  pictum;

    disponere(m, &d);
    latitudo = (i32)d.pictura.latitudo;
    altitudo = (i32)d.pictura.altitudo;
    si (   !m->locus || !m->humus || !m->positum || !m->persona
        || latitudo == ZEPHYRUM || altitudo == ZEPHYRUM)
    {
        redde quadrum_tollere(m);
    }
    sprintf(clavis,
        "%.64s|%d|%d|%d|%d|%d|%d|%d|%d|%d|%ux%u|%d|%d|%d|%d|%d|%d|%d|"
        "%d|%d",
        m->sigillum_personae.mensura >= LXIV
            ? (constans character*)m->sigillum_personae.datum : "",
        (integer)m->humi_modus,
        (integer)(m->corpus.x * 1000.0f),
        (integer)(m->corpus.z * 1000.0f),
        (integer)(m->corpus.y * 1000.0f),
        (integer)(m->corpus.facies * 10.0f), (integer)m->corpus.status,
        (integer)((m->corpus.status >= MUNDUS_STATUS_SALIT
            ? m->corpus.tempus_status : m->corpus.tempus_motus)
            * 1000.0f),
        /* tempus quietis quadrum mutat solum si cyclus quietis est */
        m->forma.cyclus_quietis >= ZEPHYRUM
            ? (integer)(m->corpus.tempus_quietis * 1000.0f) : ZEPHYRUM,
        /* transitus posituram mutat etiam corpore stante */
        (integer)(m->corpus.transitus_restat * 1000.0f),
        (insignatus)latitudo, (insignatus)altitudo, (integer)liber,
        liber ? (integer)(m->oculi_gyrus * 10.0f) : ZEPHYRUM,
        liber ? (integer)(m->oculi_inclinatio * 10.0f) : ZEPHYRUM,
        (integer)(liber && m->machina),
        /* signa ictus: gradus refectionis visibiles */
        (integer)(m->corpus.ictus_copia * (f32)ICTUS_SIGNI_UNITAS),
        /* tormentum: meta mota et solum eius picturam mutant */
        (integer)m->tormentum.status
            + (m->tormentum.iactus_valet ? X : ZEPHYRUM)
            + C * (integer)tormentum_numerus(&m->tormentum)
            + M * (integer)(m->tormentum.refectio_restat
                * (f32)TORMENTI_REFECTIONIS_GRADUS),
        (integer)(m->tormentum.meta_x * 20.0f),
        (integer)(m->tormentum.meta_z * 20.0f),
        (integer)(m->tormentum.meta_y * 20.0f));

    si (strcmp(clavis, m->quadri_clavis) == ZEPHYRUM)
    {
        redde FALSUM;
    }
    strcpy(m->quadri_clavis, clavis);
    piscina_vacare(m->piscina_quadri);
    m->machinae_valet = FALSUM;
    si (liber && m->machina)
    {
        quadrum_machinae_parare(m, latitudo, altitudo);
        redde VERUM;
    }
    pixela   = (memoriae_index)latitudo * altitudo;
    indices  = (i8*)piscina_allocare(m->piscina_quadri, pixela);
    m->quadrum.pixela = (i8*)piscina_allocare(m->piscina_quadri,
        pixela * IV);
    m->corpus.forma = ZEPHYRUM;
    m->oculus_valet = FALSUM;
    pictum = indices && m->quadrum.pixela
        && (liber
            ? quadrum_oculo_pingere(m, latitudo, altitudo, indices)
            : mundus_quadrum_pingere(m->humus, &m->mundus, &m->forma,
                  I, ZEPHYRUM, m->activi, (i8)INDEX_FUNDI, latitudo,
                  altitudo, indices, m->piscina_quadri));
    si (!pictum)
    {
        m->oculus_valet      = FALSUM;
        m->quadrum.pixela    = NIHIL;
        m->quadrum.latitudo  = ZEPHYRUM;
        m->quadrum.altitudo  = ZEPHYRUM;
        redde VERUM;
    }
    m->quadrum.latitudo = latitudo;
    m->quadrum.altitudo = altitudo;
    per (k = ZEPHYRUM; k < pixela; k++)
    {
        p = m->quadrum.pixela + k * IV;
        si (indices[k] >= XVI)
        {
            memset(p, ZEPHYRUM, IV);
            perge;
        }
        p[ZEPHYRUM]  = AQUINAS_PALETTE[indices[k]][ZEPHYRUM];
        p[I]         = AQUINAS_PALETTE[indices[k]][I];
        p[II]        = AQUINAS_PALETTE[indices[k]][II];
        p[III]       = 255;
    }
    redde VERUM;
}

b32
mundus_latus_pulsare (
    vacuum* ctx)
{
    MundusLatusMontatio* m = (MundusLatusMontatio*)ctx;
                    s64  hora;
                    s64  spatium;
                    b32  mutatum = FALSUM;
                    b32  intus;

    si (!m)
    {
        redde FALSUM;
    }
    /* horologium SEMEL per pulsum legitur */
    hora          = nunc(m);
    m->hora_visa  = hora;
    si (   m->volumen
        && (   !m->inspectum
            || hora - m->inspectio_ms
                >= MUNDUS_LATUS_MORA_INSPECTIONIS))
    {
        m->inspectum     = VERUM;
        m->inspectio_ms  = hora;
        si (volumen_seq_ultimum(m->volumen) != m->seq_visum)
        {
            indices_relegere(m);
            mutatum = VERUM;
        }
    }
    si (locum_curare(m))
    {
        mutatum = VERUM;
    }
    si (humum_curare(m))
    {
        mutatum = VERUM;
    }
    si (personam_curare(m))
    {
        mutatum = VERUM;
    }
    intus = mundus_latus_intus(m);
    si (m->positum)
    {
        /* mundus tempore vero: spatium ab ultimo gradu (mundus_gradi
         * id ad 0.1 s cogit - mora longa personam non transfert) */
        spatium         = hora - m->hora_gradus;
        m->hora_gradus  = hora;
        /* intus mundus stat (tempus intus actum non numeratur) */
        si (!intus)
        {
            si (spatium > ZEPHYRUM)
            {
                /* oculus ANTE intentum: W ad oculum huius quadri */
                oculum_vertere(m, spatium > C ? 0.1f
                    : (f32)spatium / 1000.0f);
                oculi_distantiam_curare(m, spatium > C ? 0.1f
                    : (f32)spatium / 1000.0f);
                tormentum_curare(m, spatium > C ? 0.1f
                    : (f32)spatium / 1000.0f);
            }
            intentum_ponere(m);
            si (spatium > ZEPHYRUM)
            {
                mundus_gradi(&m->mundus,
                    spatium > M ? 1.0f : (f32)spatium / 1000.0f);
            }
        }
    }
    si (intus)
    {
        si (m->scaena_montata && scaena_latus_pulsare(&m->scaena))
        {
            mutatum = VERUM;
        }
        redde mutatum;
    }
    si (ostium_curare(m))
    {
        mutatum = VERUM;
    }
    si (quadrum_curare(m))
    {
        mutatum = VERUM;
    }
    redde mutatum;
}

Mora
mundus_latus_mora (
    vacuum* ctx)
{
    MundusLatusMontatio* m = (MundusLatusMontatio*)ctx;

    si (!m)
    {
        redde -I;
    }
    si (!mundus_latus_intus(m) && m->positum)
    {
        /* transitus inter cyclos quoque pulsus crebros vult */
        si (   ambulare_iubetur(m) || m->corpus.movetur || salit(m)
            || m->corpus.transitus_restat > 0.0f || verti_iubetur(m))
        {
            redde MUNDUS_LATUS_MORA_MOTUS;
        }
        /* stat: cyclus quietis currit, si persona eum habet */
        si (m->persona && m->forma.cyclus_quietis >= ZEPHYRUM)
        {
            redde MUNDUS_LATUS_MORA_QUIETIS;
        }
    }
    redde m->volumen ? MUNDUS_LATUS_MORA_INSPECTIONIS : -I;
}

constans Imago*
mundus_latus_imago_fons (
    chorda  provenientia,
    vacuum* ctx)
{
    MundusLatusMontatio* m = (MundusLatusMontatio*)ctx;

    si (   m && m->scaena_montata
        && chorda_aequalis(provenientia, m->scaenae_titulus))
    {
        redde mundus_latus_intus(m)
            ? scaena_latus_imago_fons(provenientia, &m->scaena)
            : NIHIL;
    }
    si (   !m || !m->quadrum.pixela
        || !chorda_aequalis(provenientia, m->quadri_titulus))
    {
        redde NIHIL;
    }
    redde &m->quadrum;
}

chorda
mundus_latus_titulus (
     vacuum* ctx,
    Piscina* piscina)
{
    MundusLatusMontatio* m = (MundusLatusMontatio*)ctx;
                    s32  locus;

    si (m && m->scaena_montata && mundus_latus_intus(m))
    {
        redde scaena_latus_titulus(&m->scaena, piscina);
    }
    si (!m || (locus = locus_personae(m)) < ZEPHYRUM)
    {
        redde chorda_ex_literis("", piscina);
    }
    redde chorda_transcribere(inscriptio(m, (i32)locus)->titulus,
        piscina);
}

vacuum
mundus_latus_focus_amissus (
    vacuum* ctx)
{
    MundusLatusMontatio* m = (MundusLatusMontatio*)ctx;

    si (!m)
    {
        redde;
    }
    quiescere(m);
}


/* ==================================================
 * Praecepta
 * ================================================== */

/* persona 'gradus' locis ab hac (circulo); corpus ubi stat manet */
interior b32
personam_mutare (
    MundusLatusMontatio* m,
                    s32  gradus)
{
    character titulus[STATUAE_TITULUS_MAXIMUS + I];
       chorda t;
          s32 n = (s32)personarum_numerus(m);
          s32 locus;

    si (n < II)
    {
        redde n > ZEPHYRUM;
    }
    locus  = (locus_personae(m) + gradus + n) % n;
    t      = inscriptio(m, (i32)locus)->titulus;
    sprintf(titulus, "%.*s", (integer)(t.mensura
        <= STATUAE_TITULUS_MAXIMUS ? t.mensura
                                   : STATUAE_TITULUS_MAXIMUS),
        (constans character*)t.datum);
    redde campum_scribere(m, "persona", titulus);
}

interior b32
fac_personam_priorem (
    vacuum* ctx)
{
    redde personam_mutare((MundusLatusMontatio*)ctx, -I);
}

interior b32
fac_personam_proximam (
    vacuum* ctx)
{
    redde personam_mutare((MundusLatusMontatio*)ctx, I);
}

/* dithering humi commutare: Atkinson <-> exemplaria */
interior b32
fac_humum (
    vacuum* ctx)
{
    MundusLatusMontatio* m = (MundusLatusMontatio*)ctx;

    redde campum_scribere(m, "humus",
        humi_modus_status(m) == MUNDUS_HUMUS_EXEMPLARIA
            ? "" : HUMUS_EXEMPLARIA);
}

vacuum
mundus_latus_locum_reddere (
    MundusLatusMontatio* m)
{
    si (!m || !m->locus_datus)
    {
        redde;
    }
    locum_tollere(m);
    m->locus_datus = FALSUM;
}

b32
mundus_latus_locum_dare (
    MundusLatusMontatio* m,
                 Statua* locus,
            MundusSolum* solum,
                    f32  x,
                    f32  z)
{
    si (!m || !locus || !solum)
    {
        redde FALSUM;
    }
    locum_tollere(m);
    m->locus_datus  = VERUM;
    m->locus        = locus;
    m->solum        = solum;
    memset(&m->corpus, ZEPHYRUM, magnitudo(m->corpus));
    m->corpus.radius   = MUNDUS_CORPORIS_RADIUS;
    m->mundus.solum    = solum;
    m->mundus.corpora  = &m->corpus;
    si (   !mundus_corpus_ponere(&m->mundus, &m->corpus, x, z)
        && (   !mundus_solum_initium(solum, m->corpus.radius, &x, &z)
            || !mundus_corpus_ponere(&m->mundus, &m->corpus, x, z)))
    {
        m->locus         = NIHIL;
        m->solum         = NIHIL;
        m->mundus.solum  = NIHIL;
        m->causa_loci    = chorda_ex_literis("the place has nowhere "
            "to walk", m->piscina_loci);
        redde FALSUM;
    }
    m->mundus.corporum  = I;
    m->positum          = VERUM;
    m->hora_gradus      = m->hora_visa;
    m->oculi_locus      = mundus_oculi_locus_creare(locus,
        m->piscina_loci);
    m->quadri_clavis[ZEPHYRUM] = '\0';
    redde VERUM;
}

vacuum
mundus_latus_pictorem_superiorem_ponere (
          MundusLatusMontatio* m,
    MundusLatusPictorSuperior  pictor_superior,
                       vacuum* ctx)
{
    si (m)
    {
        m->pictor_superior          = pictor_superior;
        m->pictoris_superioris_ctx  = ctx;
    }
}

vacuum
mundus_latus_machinam_ponere (
    MundusLatusMontatio* m,
                    b32  machina)
{
    si (m)
    {
        m->machina = machina ? VERUM : FALSUM;
    }
}

b32
mundus_latus_scaena_machinae (
    constans MundusLatusMontatio* m,
       MundusLatusScaenaMachinae* exitus)
{
    si (   !m || !exitus || !m->machinae_valet || !m->oculus_valet
        || mundus_latus_intus(m)
        || m->machinae_pictura.latitudo <= ZEPHYRUM
        || m->machinae_pictura.altitudo <= ZEPHYRUM)
    {
        redde FALSUM;
    }
    exitus->locatae  = m->machinae_locatae;
    exitus->numerus  = m->machinae_locatarum;
    exitus->oculus   = m->oculus;
    exitus->pictura  = m->machinae_pictura;
    exitus->fundus     = color_ad_pixelum(thema_color(
        COLOR_BACKGROUND));
    exitus->generatio  = m->generatio_statuarum;
    redde VERUM;
}

/* visum commutare: fixus <-> oculus liber */
interior b32
fac_visum (
    vacuum* ctx)
{
    MundusLatusMontatio* m = (MundusLatusMontatio*)ctx;
                 chorda* a = insula_ramus_attributum(&m->ramus,
                     "visus");

    memset(m->versae, ZEPHYRUM, magnitudo(m->versae));
    redde campum_scribere(m, "visus",
        a && chorda_aequalis_literis(*a, VISUS_OCULUS)
            ? "" : VISUS_OCULUS);
}

hic_manens constans Praeceptum TABULA_PRAECEPTORUM[] = {
    { "mundus.prior", "Previous character", "[", VISUS_MUNDI, ZEPHYRUM,
        fac_personam_priorem },
    { "mundus.proxima", "Next character", "]", VISUS_MUNDI, ZEPHYRUM,
        fac_personam_proximam },
    { "mundus.humus", "Ground dither: Atkinson / exemplaria", "g",
        VISUS_MUNDI, ZEPHYRUM, fac_humum },
    { "mundus.visus", "View: fixed / third person", "v", VISUS_MUNDI,
        ZEPHYRUM, fac_visum },
    { NIHIL, NIHIL, NIHIL, ZEPHYRUM, ZEPHYRUM, NIHIL }
};

interior b32
requisita_nulla (
       i32  requisita,
    vacuum* ctx)
{
    (vacuum)requisita;
    (vacuum)ctx;
    redde VERUM;
}


/* ==================================================
 * Actio
 * ================================================== */

/* clavis ambulandi eventus (w a s d sine modificante praeter Shift);
 * -1 si alia */
interior s32
clavis_ambulandi (
    constans Eventus* ev)
{
    si (ev->datum.clavis.modificantes
        & (MOD_SUPER | MOD_IMPERIUM | MOD_ALT))
    {
        redde -I;
    }
    commutatio (ev->datum.clavis.runa)
    {
        casus 'w':
            redde MUNDUS_LATUS_SURSUM;
        casus 'a':
            redde MUNDUS_LATUS_SINISTRUM;
        casus 's':
            redde MUNDUS_LATUS_DEORSUM;
        casus 'd':
            redde MUNDUS_LATUS_DEXTRUM;
        ordinarius:
            redde -I;
    }
}

/* sagitta (sine modificante praeter Shift): index ut claves
 * ambulandi; -1 si alia */
interior s32
clavis_vertendi (
    constans Eventus* ev)
{
    si (ev->datum.clavis.modificantes
        & (MOD_SUPER | MOD_IMPERIUM | MOD_ALT))
    {
        redde -I;
    }
    commutatio (ev->datum.clavis.clavis)
    {
        casus CLAVIS_SURSUM:
            redde MUNDUS_LATUS_SURSUM;
        casus CLAVIS_SINISTER:
            redde MUNDUS_LATUS_SINISTRUM;
        casus CLAVIS_DEORSUM:
            redde MUNDUS_LATUS_DEORSUM;
        casus CLAVIS_DEXTER:
            redde MUNDUS_LATUS_DEXTRUM;
        ordinarius:
            redde -I;
    }
}

/* E (sine modificante praeter Shift) depressa? */
interior b32
clavis_intrandi (
    constans Eventus* ev)
{
    redde ev->genus == EVENTUS_CLAVIS_DEPRESSUS
        && !(ev->datum.clavis.modificantes
            & (MOD_SUPER | MOD_IMPERIUM | MOD_ALT))
        && (   ev->datum.clavis.runa == 'e'
            || ev->datum.clavis.runa == 'E');
}

/* eventus dum latus scaenam ostendit */
interior b32
agere_intus (
    MundusLatusMontatio* m,
    constans Destinatio* des,
              Componens* nodus,
       constans Eventus* ev)
{
    si (!m->scaena_montata)
    {
        redde FALSUM;
    }
    /* scaena statum hunc sequatur antequam iudicatur */
    (vacuum)scaena_latus_pulsare(&m->scaena);
    si (!scaena_latus_valet(&m->scaena))
    {
        /* scaena quae ostendi non potest: E aut ictus ubivis exit */
        si (   clavis_intrandi(ev)
            || (   ev->genus == EVENTUS_MUS_DEPRESSUS
                && ev->datum.mus.botton == MUS_SINISTER))
        {
            redde egredi(m);
        }
        redde FALSUM;
    }
    commutatio (scaena_latus_agere_hospitis(&m->scaena, des, nodus, ev))
    {
        casus SCAENA_LATUS_FORAS:
            redde egredi(m);
        casus SCAENA_LATUS_MUTATUM:
            redde VERUM;
        ordinarius:
            redde FALSUM;
    }
}

interior b32
agere (
     InsulaRepositorium* repo,
                  Motus* motus,
    constans Destinatio* des,
              Componens* nodus,
       constans Eventus* ev,
                 vacuum* ctx)
{
     MundusLatusMontatio* m = (MundusLatusMontatio*)ctx;
     constans Praeceptum* t;
                     s32  clavis;

    (vacuum)repo;
    (vacuum)motus;
    si (mundus_latus_intus(m))
    {
        redde agere_intus(m, des, nodus, ev);
    }
    si (clavis_intrandi(ev))
    {
        redde intrare(m);
    }
    /* Spatium: saltus (repetitio clavis tentae non salit); dum
     * tenetur saltus plenus est */
    si (   ev->genus             == EVENTUS_CLAVIS_LIBERATUS
        && ev->datum.clavis.runa == ' ')
    {
        m->saltus_clavis = FALSUM;
        redde VERUM;
    }
    si (   ev->genus             == EVENTUS_CLAVIS_DEPRESSUS
        && ev->datum.clavis.runa == ' ')
    {
        m->saltus_clavis = VERUM;
        redde ev->datum.clavis.actio != EVENTUS_ACTIO_ITERATA
            && mundus_latus_salire(m);
    }
    /* X: in muro sursum prosilire */
    si (   ev->genus == EVENTUS_CLAVIS_DEPRESSUS
        && !(ev->datum.clavis.modificantes
            & (MOD_SUPER | MOD_IMPERIUM | MOD_ALT))
        && (   ev->datum.clavis.runa == 'x'
            || ev->datum.clavis.runa == 'X'))
    {
        redde ev->datum.clavis.actio != EVENTUS_ACTIO_ITERATA
            && mundus_latus_prosilire(m);
    }
    /* F: ictus (repetitio clavis tentae non icit) */
    si (   ev->genus == EVENTUS_CLAVIS_DEPRESSUS
        && !(ev->datum.clavis.modificantes
            & (MOD_SUPER | MOD_IMPERIUM | MOD_ALT))
        && (   ev->datum.clavis.runa == 'f'
            || ev->datum.clavis.runa == 'F'))
    {
        redde ev->datum.clavis.actio != EVENTUS_ACTIO_ITERATA
            && mundus_latus_icere(m);
    }
    /* C: tormentum incipit, aut desinit si iam dirigit */
    si (   ev->genus == EVENTUS_CLAVIS_DEPRESSUS
        && !(ev->datum.clavis.modificantes
            & (MOD_SUPER | MOD_IMPERIUM | MOD_ALT))
        && (   ev->datum.clavis.runa == 'c'
            || ev->datum.clavis.runa == 'C'))
    {
        si (ev->datum.clavis.actio == EVENTUS_ACTIO_ITERATA)
        {
            redde FALSUM;
        }
        redde m->tormentum.status != TORMENTUM_QUIES
            ? mundus_latus_tormentum_desinere(m)
            : mundus_latus_tormentum_incipere(m);
    }
    si (   ev->genus == EVENTUS_CLAVIS_DEPRESSUS
        || ev->genus == EVENTUS_CLAVIS_LIBERATUS)
    {
        clavis = clavis_ambulandi(ev);
        si (clavis >= ZEPHYRUM)
        {
            si (ev->genus == EVENTUS_CLAVIS_DEPRESSUS)
            {
                passum_incipere(m);
                m->tentae[clavis] = VERUM;
                /* Shift ex eventu clavis ambulandi legitur (clavis
                 * Shift ipsa eventum non in omni platforma dat):
                 * repetitio clavis tentae eum renovat */
                m->cursus_clavis = (ev->datum.clavis.modificantes
                    & MOD_SHIFT) != ZEPHYRUM;
            }
            alioquin
            {
                m->tentae[clavis] = FALSUM;
                si (   !m->tentae[ZEPHYRUM] && !m->tentae[I]
                    && !m->tentae[II] && !m->tentae[III])
                {
                    m->cursus_clavis = FALSUM;
                }
            }
            redde VERUM;
        }
        clavis = clavis_vertendi(ev);
        si (clavis >= ZEPHYRUM && mundus_latus_visus_liber(m))
        {
            si (ev->genus == EVENTUS_CLAVIS_DEPRESSUS)
            {
                si (!verti_iubetur(m))
                {
                    passum_incipere(m);
                }
                m->versae[clavis] = VERUM;
            }
            alioquin
            {
                m->versae[clavis] = FALSUM;
            }
            redde VERUM;
        }
    }
    si (ev->genus == EVENTUS_CLAVIS_DEPRESSUS)
    {
        t = praecepta_ad_clavem(TABULA_PRAECEPTORUM, VISUS_MUNDI, ev);
        redde t && praecepta_status(t, VISUS_MUNDI, requisita_nulla, m)
            == PRAECEPTUM_PRAESTO && t->fn(m);
    }
    si (   ev->genus            != EVENTUS_MUS_DEPRESSUS || !nodus
        || ev->datum.mus.botton != MUS_SINISTER)
    {
        redde FALSUM;
    }
    si (chorda_aequalis_literis(nodus->id, "sagitta_prior"))
    {
        redde fac_personam_priorem(m);
    }
    si (chorda_aequalis_literis(nodus->id, "sagitta_proxima"))
    {
        redde fac_personam_proximam(m);
    }
    si (chorda_aequalis_literis(nodus->id, "humus"))
    {
        redde fac_humum(m);
    }
    si (chorda_aequalis_literis(nodus->id, "ostium"))
    {
        redde intrare(m);
    }
    redde FALSUM;
}


/* ==================================================
 * Figura
 * ================================================== */

interior vacuum
textum_pingere (
       Mandata* md,
           s32  x,
           s32  y,
        chorda  textus,
    ColorThema  color)
{
    mandata_textus(md, x, y, textus, FONS_PARVUS,
        figura_color_thematis(color));
}

/* textus in lineas latitudinis datae fractus (ad spatia; verbum
 * longius linea scinditur) */
interior vacuum
textum_fractum_pingere (
       Mandata* md,
           s32  x,
           s32  y,
           s32  latitudo,
        chorda  textus,
    ColorThema  color)
{
    chorda linea;
       i32 per_lineam = latitudo / LITTERA_LATITUDO > ZEPHYRUM
           ? (i32)(latitudo / LITTERA_LATITUDO) : I;
       i32 initium    = ZEPHYRUM;
       i32 finis;
       i32 k;

    dum (initium < textus.mensura)
    {
        finis = initium + per_lineam;
        si (finis >= textus.mensura)
        {
            finis = textus.mensura;
        }
        alioquin
        {
            per (k = finis; k > initium; k--)
            {
                si (textus.datum[k] == ' ')
                {
                    finis = k;
                    frange;
                }
            }
        }
        linea.datum    = textus.datum + initium;
        linea.mensura  = finis - initium;
        textum_pingere(md, x, y, linea, color);
        y        += LITTERA_ALTITUDO + II;
        initium  = finis;
        dum (initium < textus.mensura && textus.datum[initium] == ' ')
        {
            initium++;
        }
    }
}

/* nuntius duarum partium loco picturae */
interior vacuum
nuntium_pingere (
                 Mandata* md,
     constans Dispositio* d,
      constans character* caput,
                  chorda  corpus)
{
    textum_pingere(md, LIMBUS * IV, d->pictura.y + XVI,
        chorda_ex_literis(caput, md->piscina), COLOR_TEXT);
    textum_fractum_pingere(md, LIMBUS * IV, d->pictura.y + XXXII,
        (s32)d->pictura.latitudo - LIMBUS * VIII, corpus,
        COLOR_TEXT_DIM);
}

/* octogonum III * unitas latum, angulo sinistro superiore (x, y) */
interior vacuum
polygonum_pingere (
       Mandata* md,
           s32  x,
           s32  y,
           s32  unitas,
    ColorThema  color,
           b32  plenum)
{
    Punctum p[VIII];

    p[ZEPHYRUM].x  = x + unitas;
    p[ZEPHYRUM].y  = y;
    p[I].x         = x + II * unitas;
    p[I].y         = y;
    p[II].x        = x + III * unitas;
    p[II].y        = y + unitas;
    p[III].x       = x + III * unitas;
    p[III].y       = y + II * unitas;
    p[IV].x        = x + II * unitas;
    p[IV].y        = y + III * unitas;
    p[V].x         = x + unitas;
    p[V].y         = y + III * unitas;
    p[VI].x        = x;
    p[VI].y        = y + II * unitas;
    p[VII].x       = x;
    p[VII].y       = y + unitas;
    mandata_polygonum(md, p, VIII, figura_color_thematis(color),
        plenum);
}

/* copia ictus: signum per ictum; clarum = paratus, obscurum =
 * consumptus, medium clarum crescens = refectio currens (colores
 * thematis: fundus clarus, textus obscurus) */
interior vacuum
ictus_signa_pingere (
                         Mandata* md,
    constans MundusLatusMontatio* m,
                           Fines  pictura)
{
    s32 k;

    per (k = ZEPHYRUM; k < MUNDUS_ICTUS_COPIA; k++)
    {
        s32 x     = pictura.x + ICTUS_SIGNI_MARGO
            + k * (III * ICTUS_SIGNI_UNITAS + ICTUS_SIGNI_SPATIUM);
        s32 y     = pictura.y + ICTUS_SIGNI_MARGO;
        f32 pars  = m->corpus.ictus_copia - (f32)k;
        s32 unitas;

        polygonum_pingere(md, x, y, ICTUS_SIGNI_UNITAS,
            COLOR_TEXT, VERUM);
        unitas = pars >= 1.0f ? ICTUS_SIGNI_UNITAS
            : pars > 0.0f ? (s32)(pars * (f32)ICTUS_SIGNI_UNITAS)
            : ZEPHYRUM;
        si (unitas > ZEPHYRUM)
        {
            s32 margo = III * (ICTUS_SIGNI_UNITAS - unitas) / II;

            polygonum_pingere(md, x + margo, y + margo, unitas,
                COLOR_BACKGROUND, VERUM);
        }
        polygonum_pingere(md, x, y, ICTUS_SIGNI_UNITAS, COLOR_TEXT,
            FALSUM);
    }
}

/* punctum mundi in punctum tabulae (per oculum quadri ultimi) */
interior b32
punctum_proicere (
    constans MundusLatusMontatio* m,
                           Fines  pictura,
              StereometriaVector  v,
                         Punctum* p)
{
    f32 x            = 0.0f;
    f32 y            = 0.0f;
    f32 profunditas  = 0.0f;
    i32 divisor      = m->oculi_divisor > ZEPHYRUM ? m->oculi_divisor
        : I;

    si (   !statua_oculus_proicere(&m->oculus,
               (m->quadrum.latitudo + divisor - I) / divisor,
               (m->quadrum.altitudo + divisor - I) / divisor, v, &x,
               &y, &profunditas)
        || x < -10000.0f || x > 10000.0f || y < -10000.0f
        || y > 10000.0f)
    {
        redde FALSUM;
    }
    p->x = pictura.x + (s32)floor((f64)x * (f64)divisor);
    p->y = pictura.y + (s32)floor((f64)y * (f64)divisor);
    redde VERUM;
}

/* lineam mundi pingere: obscura lata sub clara tenui, ut super
 * quodvis solum legatur */
interior vacuum
lineam_mundi_pingere (
                         Mandata* md,
    constans MundusLatusMontatio* m,
                           Fines  pictura,
              StereometriaVector  a,
              StereometriaVector  b,
                             i32  color)
{
         Punctum pa;
         Punctum pb;
    ColorMandati c;

    si (   !punctum_proicere(m, pictura, a, &pa)
        || !punctum_proicere(m, pictura, b, &pb))
    {
        redde;
    }
    c.genus = COLOR_MANDATI_RGBA;
    c.valor = MUNDUS_LATUS_TORMENTI_COLOR_LIMBI;
    mandata_linea(md, pa, pb, TORMENTI_LINEA + IV, c);
    c.valor  = color;
    mandata_linea(md, pa, pb, TORMENTI_LINEA, c);
}

/* rectangulum plenum coloris pixeli dati */
interior vacuum
rectangulum_pixeli (
    Mandata* md,
        s32  x,
        s32  y,
        s32  latitudo,
        s32  altitudo,
        i32  color)
{
    ColorMandati c;

    c.genus = COLOR_MANDATI_RGBA;
    c.valor = color;
    mandata_rectangulum(md, fines(x, y, latitudo, altitudo), c, VERUM);
}

/* numerus numerationis (I, II, III) magnus in medio superiore
 * picturae: septem segmenta, obscura lata sub claris */
interior vacuum
numerum_magnum_pingere (
    Mandata* md,
      Fines  pictura,
        s32  numerus)
{
    /* segmenta: a summum, b dextrum superius, c dextrum inferius,
     * d imum, e sinistrum inferius, f sinistrum superius, g medium */
    hic_manens constans i8 SEGMENTA[IV] = {
        0x00, 0x06 /* b c */, 0x5B /* a b d e g */, 0x4F /* a b c d g */
    };
    s32 alta    = pictura.altitudo / IV;
    s32 crassa  = alta / VIII;
    s32 lata    = alta / II;
    s32 x       = pictura.x + (pictura.latitudo - lata) / II;
    s32 y       = pictura.y + pictura.altitudo / VIII;
    s32 media   = (alta - crassa) / II;
    s32 limbus;
    i32 color;
     i8 s;

    si (numerus < I || numerus > III || crassa < I)
    {
        redde;
    }
    s = SEGMENTA[numerus];
    per (limbus = TORMENTI_NUMERI_LIMBUS; limbus >= ZEPHYRUM;
        limbus -= TORMENTI_NUMERI_LIMBUS)
    {
        color = limbus > ZEPHYRUM ? MUNDUS_LATUS_TORMENTI_COLOR_LIMBI
            : MUNDUS_LATUS_TORMENTI_COLOR_VALIDI;
        si (s & 0x01)
        {
            rectangulum_pixeli(md, x - limbus, y - limbus,
                lata + II * limbus, crassa + II * limbus, color);
        }
        si (s & 0x02)
        {
            rectangulum_pixeli(md, x + lata - crassa - limbus,
                y - limbus, crassa + II * limbus,
                media + crassa + II * limbus, color);
        }
        si (s & 0x04)
        {
            rectangulum_pixeli(md, x + lata - crassa - limbus,
                y + media - limbus, crassa + II * limbus,
                alta - media + II * limbus, color);
        }
        si (s & 0x08)
        {
            rectangulum_pixeli(md, x - limbus,
                y + alta - crassa - limbus, lata + II * limbus,
                crassa + II * limbus, color);
        }
        si (s & 0x10)
        {
            rectangulum_pixeli(md, x - limbus, y + media - limbus,
                crassa + II * limbus, alta - media + II * limbus,
                color);
        }
        si (s & 0x20)
        {
            rectangulum_pixeli(md, x - limbus, y - limbus,
                crassa + II * limbus, media + crassa + II * limbus,
                color);
        }
        si (s & 0x40)
        {
            rectangulum_pixeli(md, x - limbus, y + media - limbus,
                lata + II * limbus, crassa + II * limbus, color);
        }
        si (limbus == ZEPHYRUM)
        {
            frange;
        }
    }
}

/* refectio tormenti: virga sub signis ictus quae impletur; nulla
 * cum tormentum paratum est */
interior vacuum
refectionem_pingere (
                         Mandata* md,
    constans MundusLatusMontatio* m,
                           Fines  pictura)
{
    s32 x     = pictura.x + ICTUS_SIGNI_MARGO;
    s32 y     = pictura.y + ICTUS_SIGNI_MARGO
        + III * ICTUS_SIGNI_UNITAS + TORMENTI_VIRGAE_SPATIUM;
    s32 lata  = (s32)MUNDUS_ICTUS_COPIA * III * ICTUS_SIGNI_UNITAS
        + ((s32)MUNDUS_ICTUS_COPIA - I) * ICTUS_SIGNI_SPATIUM;
    f32 pars;

    si (!(m->tormentum.refectio_restat > 0.0f))
    {
        redde;
    }
    pars = 1.0f - m->tormentum.refectio_restat / TORMENTUM_REFECTIO;
    rectangulum_pixeli(md, x, y, lata, TORMENTI_VIRGAE_ALTITUDO,
        MUNDUS_LATUS_TORMENTI_COLOR_LIMBI);
    rectangulum_pixeli(md, x + I, y + I,
        (s32)((f32)(lata - II) * (pars < 0.0f ? 0.0f : pars)),
        TORMENTI_VIRGAE_ALTITUDO - II,
        MUNDUS_LATUS_TORMENTI_COLOR_VALIDI);
}

/* tormentum dirigens: arcus ab origine ad metam, et signum metae in
 * solo (circulus cum cruce obliqua). Color erroris ubi iactus non
 * valet; arcus tunc solum si attingitur */
interior vacuum
tormentum_pingere (
                         Mandata* md,
    constans MundusLatusMontatio* m,
                           Fines  pictura)
{
    constans Tormentum* t      = &m->tormentum;
                   i32  color  = t->iactus_valet
                       ? MUNDUS_LATUS_TORMENTI_COLOR_VALIDI
                       : MUNDUS_LATUS_TORMENTI_COLOR_VETITI;
    StereometriaVector a;
    StereometriaVector b;
       TormentumIactus arcus;
                   f32 x = 0.0f;
                   f32 y = 0.0f;
                   f32 z = 0.0f;
                   f32 r = MUNDUS_LATUS_TORMENTI_SIGNI_RADIUS;
                   f32 q = r * 0.7071f;
                   i32 k;

    refectionem_pingere(md, m, pictura);
    si (   (   t->status != TORMENTUM_DIRIGIT
            && t->status != TORMENTUM_NUMERAT)
        || !m->oculus_valet)
    {
        redde;
    }
    numerum_magnum_pingere(md, pictura, tormentum_numerus(t));
    y = t->meta_y + TORMENTI_SUPRA_SOLUM;
    per (k = ZEPHYRUM; k < TORMENTI_CIRCULI_PARTES; k++)
    {
        f64 u = (f64)k * 2.0 * (f64)STEREOMETRIA_PI
            / (f64)TORMENTI_CIRCULI_PARTES;
        f64 v = (f64)(k + I) * 2.0 * (f64)STEREOMETRIA_PI
            / (f64)TORMENTI_CIRCULI_PARTES;

        a = stereometria_vector(t->meta_x + r * (f32)cos(u), y,
            t->meta_z + r * (f32)sin(u));
        b = stereometria_vector(t->meta_x + r * (f32)cos(v), y,
            t->meta_z + r * (f32)sin(v));
        lineam_mundi_pingere(md, m, pictura, a, b, color);
    }
    lineam_mundi_pingere(md, m, pictura,
        stereometria_vector(t->meta_x - q, y, t->meta_z - q),
        stereometria_vector(t->meta_x + q, y, t->meta_z + q), color);
    lineam_mundi_pingere(md, m, pictura,
        stereometria_vector(t->meta_x - q, y, t->meta_z + q),
        stereometria_vector(t->meta_x + q, y, t->meta_z - q), color);
    /* arcus ad solum vetitum quoque monstratur; non si meta attingi
     * non potest */
    si (!tormentum_iactum_computare(t->origo_x, t->origo_y, t->origo_z,
            t->meta_x, t->meta_y, t->meta_z, TORMENTUM_CELERITAS,
            TORMENTUM_GRAVITAS, &arcus))
    {
        redde;
    }
    tormentum_iactus_locus(&arcus, 0.0f, &x, &y, &z);
    a = stereometria_vector(x, y, z);
    per (k = I; k <= TORMENTI_ARCUS_PARTES; k++)
    {
        tormentum_iactus_locus(&arcus, arcus.tempus * (f32)k
            / (f32)TORMENTI_ARCUS_PARTES, &x, &y, &z);
        b = stereometria_vector(x, y, z);
        lineam_mundi_pingere(md, m, pictura, a, b, color);
        a = b;
    }
}

interior vacuum
figura_mundi (
    constans Componens* c,
               Mandata* md,
                   i32  thema,
                vacuum* ctx)
{
    MundusLatusMontatio* m = (MundusLatusMontatio*)ctx;
             Dispositio  d;
                  Fines  f;
                 chorda  titulus;
              character  numerus[XXXII];
           ColorMandati  perlucidus;
                    s32  y_textus = (ORDO_ALTITUDO - LITTERA_ALTITUDO)
                        / II;
                    s32 locus;
                    b32 plures;

    (vacuum)thema;
    si (m && m->scaena_montata && mundus_latus_intus(m))
    {
        /* intus: scaena latus totum pingit */
        scaena_latus_pingere_hospitis(&m->scaena, c, md);
        redde;
    }
    f = fines(ZEPHYRUM, ZEPHYRUM, c->fines.latitudo, c->fines.altitudo);
    figura_mensam_pingere(md, f, chorda_aequalis_literis(c->titulus,
        "focatum"));
    si (!m)
    {
        redde;
    }
    disponere(m, &d);
    locus   = locus_personae(m);
    plures  = personarum_numerus(m) > I;
    /* caput: sagittae, numerus, titulus personae */
    figura_sagittam_pingere(md, d.prior, -I,
        plures ? ZEPHYRUM : FIGURA_OBSCURUM);
    numerum_formare(m, numerus);
    textum_pingere(md, d.numerus_x, y_textus,
        chorda_ex_literis(numerus, md->piscina), COLOR_TEXT_DIM);
    figura_sagittam_pingere(md, d.proxima, I,
        plures ? ZEPHYRUM : FIGURA_OBSCURUM);
    si (locus >= ZEPHYRUM)
    {
        titulus = inscriptio(m, (i32)locus)->titulus;
        si ((s32)titulus.mensura * LITTERA_LATITUDO
            > d.titulus_latitudo)
        {
            titulus.mensura = (i32)(d.titulus_latitudo
                / LITTERA_LATITUDO);
        }
        textum_pingere(md, d.titulus_x, y_textus, titulus, COLOR_TEXT);
    }
    /* globulus modi humi */
    figura_globulum_pingere(md, d.humus, chorda_ex_literis(
        humi_modus_status(m) == MUNDUS_HUMUS_EXEMPLARIA
            ? HUMUS_EXEMPLARIA : HUMUS_ATKINSON, md->piscina),
        humi_modus_status(m) == MUNDUS_HUMUS_EXEMPLARIA
            ? FIGURA_ELECTUM : ZEPHYRUM);
    si (m->machinae_valet)
    {
        /* pictor machinae: locus picturae PERLUCIDUS (alpha ZEPHYRUM)
         * - vocans scaenam sub tabula pingit */
        m->machinae_pictura = fines(c->fines.x + d.pictura.x,
            c->fines.y + d.pictura.y, d.pictura.latitudo,
            d.pictura.altitudo);
        perlucidus.genus = COLOR_MANDATI_RGBA;
        perlucidus.valor = ZEPHYRUM;
        mandata_rectangulum(md, d.pictura, perlucidus, VERUM);
    }
    alioquin
    {
        /* fundus sub pictura: color fundi thematis; quadrum extra
         * locum perlucidum est */
        mandata_rectangulum(md, d.pictura,
            figura_color_thematis(COLOR_BACKGROUND), VERUM);
    }
    si (m->quadrum.pixela || m->machinae_valet)
    {
        si (m->quadrum.pixela)
        {
            mandata_imago(md, m->quadri_titulus, fines(d.pictura.x,
                d.pictura.y, (s32)m->quadrum.latitudo,
                (s32)m->quadrum.altitudo));
        }
        si (m->positum)
        {
            ictus_signa_pingere(md, m, d.pictura);
            tormentum_pingere(md, m, d.pictura);
            si (m->pictor_superior)
            {
                m->pictor_superior(m->pictoris_superioris_ctx, md,
                    d.pictura.x,
                    d.pictura.y, d.pictura.latitudo,
                    d.pictura.altitudo);
            }
        }
        /* signum ostii propinqui: capsa plana, limbus, litterae */
        si (mundus_latus_signum(m, &f))
        {
            mandata_rectangulum(md, f,
                figura_color_thematis(COLOR_BACKGROUND), VERUM);
            mandata_rectangulum(md, f,
                figura_color_thematis(COLOR_TEXT), FALSUM);
            textum_pingere(md, f.x + MUNDUS_LATUS_SIGNI_LIMBUS,
                f.y + MUNDUS_LATUS_SIGNI_LIMBUS,
                chorda_ex_literis(m->signum, md->piscina), COLOR_TEXT);
        }
        redde;
    }
    /* nuntii: locus primum, deinde persona */
    si (m->causa_loci.mensura > ZEPHYRUM)
    {
        nuntium_pingere(md, &d, "This place cannot be shown:",
            m->causa_loci);
        redde;
    }
    si (!m->locus)
    {
        nuntium_pingere(md, &d, "No place yet", chorda_ex_literis(
            "statuae addere <file.glb> -volumen <volume> -locus",
            md->piscina));
        redde;
    }
    si (locus < ZEPHYRUM)
    {
        nuntium_pingere(md, &d, "No characters yet", chorda_ex_literis(
            "statuae addere <file.glb> -volumen <volume>",
            md->piscina));
        redde;
    }
    si (m->causa_personae.mensura > ZEPHYRUM)
    {
        nuntium_pingere(md, &d, "This character cannot be shown:",
            m->causa_personae);
    }
}


/* ==================================================
 * Componere et montare
 * ================================================== */

interior vacuum
aream_addere (
              Componens* radix,
                Piscina* piscina,
    InternamentumChorda* intern,
     constans character* id,
                  Fines  f)
{
    Componens* c = componens_creare(piscina, intern, id, PARTES_NULLUM);

    si (!c)
    {
        redde;
    }
    componens_ponere_fines(c, f);
    componens_ponere_actio(c, actio_mundi);
    componens_addere_liberum(radix, c);
}

Componens*
mundus_latus_componere (
     InsulaRepositorium* repo,
         constans Motus* motus,
                Piscina* piscina,
    InternamentumChorda* intern,
                 vacuum* ctx)
{
    MundusLatusMontatio* m = (MundusLatusMontatio*)ctx;
              Componens* radix;
             Dispositio  d;
                  Fines  signum;
                    b32  intus;

    (vacuum)repo;
    si (!m)
    {
        redde NIHIL;
    }

    intus = m->scaena_montata && mundus_latus_intus(m);
    /* pictura statum hunc sequatur (eventus personam aut scaenam
     * modo mutavit) */
    si (intus)
    {
        (vacuum)scaena_latus_pulsare(&m->scaena);
    }
    alioquin
    {
        (vacuum)personam_curare(m);
        (vacuum)humum_curare(m);
        (vacuum)quadrum_curare(m);
    }
    radix = componens_creare(piscina, intern, "mundus", PARTES_TABULA);
    si (!radix)
    {
        redde NIHIL;
    }
    disponere(m, &d);
    componens_ponere_fines(radix, fines(ZEPHYRUM, ZEPHYRUM,
        superficies(m, VERUM), superficies(m, FALSUM)));
    componens_ponere_focusabilis(radix, VERUM);
    componens_ponere_actio(radix, actio_mundi);
    si (motus_ramus_focatus(motus, m->ramus))
    {
        componens_ponere_titulum(radix, "focatum");
    }
    si (intus)
    {
        /* areae scaenae solae, actione lateris huius */
        scaena_latus_areas_addere(&m->scaena, radix, piscina, intern,
            actio_mundi);
        redde radix;
    }
    aream_addere(radix, piscina, intern, "pictura", d.pictura);
    aream_addere(radix, piscina, intern, "sagitta_prior", d.prior);
    aream_addere(radix, piscina, intern, "sagitta_proxima", d.proxima);
    aream_addere(radix, piscina, intern, "humus", d.humus);
    si (mundus_latus_signum(m, &signum))
    {
        aream_addere(radix, piscina, intern, "ostium", signum);
    }
    redde radix;
}

vacuum
mundus_latus_dimittere (
    MundusLatusMontatio* m)
{
    si (!m)
    {
        redde;
    }
    si (m->scaena_montata)
    {
        scaena_latus_dimittere(&m->scaena);
        m->scaena_montata = FALSUM;
    }
    si (m->piscina_indicis)
    {
        piscina_destruere(m->piscina_indicis);
    }
    si (m->piscina_loci)
    {
        piscina_destruere(m->piscina_loci);
    }
    si (m->piscina_humi)
    {
        piscina_destruere(m->piscina_humi);
    }
    si (m->piscina_personae)
    {
        piscina_destruere(m->piscina_personae);
    }
    si (m->piscina_quadri)
    {
        piscina_destruere(m->piscina_quadri);
    }
    m->piscina_indicis    = NIHIL;
    m->piscina_loci       = NIHIL;
    m->piscina_humi       = NIHIL;
    m->piscina_personae   = NIHIL;
    m->piscina_quadri     = NIHIL;
    m->personae           = NIHIL;
    m->loci               = NIHIL;
    m->ostia              = NIHIL;
    m->ostium_propinquum  = -I;
    m->locus              = NIHIL;
    m->solum              = NIHIL;
    m->locus_datus        = FALSUM;
    m->humus              = NIHIL;
    m->persona            = NIHIL;
    m->positum            = FALSUM;
    m->mundus.solum       = NIHIL;
    m->mundus.corporum    = ZEPHYRUM;
    m->quadrum.pixela     = NIHIL;
}

b32
mundus_latus_montare (
              MundusLatusMontatio* m,
                          Piscina* piscina,
              InternamentumChorda* intern,
                          Volumen* volumen,
               InsulaRepositorium* repo,
               constans character* id,
        constans MundusLatusPorta* porta,
                              i32  latitudo,
                              i32  altitudo,
                  StatusSystemata* systemata)
{
      Organum* organum;
    character  titulus[CXXVIII];

    si (!m || !piscina || !intern || !repo)
    {
        redde FALSUM;
    }
    memset(m, ZEPHYRUM, magnitudo(MundusLatusMontatio));
    m->piscina            = piscina;
    m->intern             = intern;
    m->volumen            = volumen;
    m->latitudo           = latitudo;
    m->altitudo           = altitudo;
    m->signum             = MUNDUS_LATUS_SIGNUM;
    m->ostium_propinquum  = -I;
    m->oculi_gyrus        = MUNDUS_GYRUS;
    tormentum_initiare(&m->tormentum);
    m->oculi_inclinatio   = MUNDUS_OCULI_INCLINATIO;
    si (porta)
    {
        m->porta = *porta;
    }
    dithering_praeparare_omnes(m->activi);
    m->ramus = id ? insula_ramus(repo, "mundus", id)
                  : insula_ramus_radix(repo);
    organum = organum_legere_genus(piscina, intern, "mundus", "mundus");
    si (   !organum
        || !organum_ramum_parare(organum, &m->ramus, systemata,
               " focus=\"mundus\"", id ? id : "mundus", piscina,
               intern))
    {
        redde FALSUM;
    }
    m->piscina_indicis   = piscina_generare_dynamicum("mundus_index",
        0x10000);
    m->piscina_loci      = piscina_generare_dynamicum("mundus_locus",
        0x400000);
    m->piscina_humi      = piscina_generare_dynamicum("mundus_humus",
        0x400000);
    m->piscina_personae  = piscina_generare_dynamicum("mundus_persona",
        0x100000);
    m->piscina_quadri    = piscina_generare_dynamicum("mundus_quadrum",
        0x400000);
    si (   !m->piscina_indicis || !m->piscina_loci || !m->piscina_humi
        || !m->piscina_personae || !m->piscina_quadri)
    {
        redde FALSUM;
    }
    sprintf(titulus, "mundus:%.100s", id ? id : "mundus");
    m->quadri_titulus  = chorda_ex_literis(titulus, piscina);
    sprintf(titulus, "mundus-scaena:%.100s", id ? id : "mundus");
    m->scaenae_titulus  = chorda_ex_literis(titulus, piscina);
    m->scaena_montata   = scaena_latus_montare_hospitem(&m->scaena,
        piscina, intern, volumen, m->ramus, actio_mundi, titulus,
        MUNDUS_LATUS_MONITUM, latitudo, altitudo);
    m->hora_visa    = nunc(m);
    m->hora_gradus  = m->hora_visa;
    indices_relegere(m);
    m->actiones  = actio_registrum_creare(piscina, intern);
    m->figurae   = figura_registrum_creare(piscina);
    redde m->scaena_montata && m->actiones && m->figurae
        && praecepta_verificare(TABULA_PRAECEPTORUM)
        && actio_registrare(m->actiones, actio_mundi, agere, m)
        && figura_registrare(m->figurae, PARTES_TABULA, ZEPHYRUM,
               figura_mundi, m);
}
