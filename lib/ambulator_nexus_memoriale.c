/* ambulator_nexus_memoriale.c - vide ambulator_nexus_memoriale.h */

#include "ambulator_nexus_memoriale.h"
#include "ambulator_nexus_tactus.h"
#include "delineare_mandata.h"
#include "harena_descensus.h"
#include "lectiones.h"
#include "mundus_lusor.h"
#include "mundus_solum.h"
#include "pictrix.h"
#include "tabula_pixelorum.h"
#include "pugna.h"
#include <stdio.h>
#include <string.h>

#define SEDES           ".rhubarb/memorialia"
#define VIAE_MS         L
#define RERUM_MS        M
#define SALTUS_LOCI     20.0f       /* unitates uno gradu: translatus */
#define PROPE           30.0f       /* hostis propinquus */
#define CAPUT_MAXIMUM   M

interior s32
_centesimae (
    f32 v,
    f32 scala)
{
    f32 p = v * scala;

    /* et NaN hic cadit */
    si (!(p > -2.0e9f && p < 2.0e9f))
    {
        redde ZEPHYRUM;
    }
    redde (s32)(p < 0.0f ? p - 0.5f : p + 0.5f);
}


/* ==================================================
 * Vita
 * ================================================== */

vacuum
ambulator_nexus_memoriale_aperire (
                Cursus* cursus,
     constans Optiones* optiones,
    constans character* commissum)
{
      MemorialisOptiones  o;
               character  via[DXII];
      constans character* domus;
      constans character* petita  = optiones->relatio.memoriale;
                     b32  occulta = optiones->fenestra.occulta[ZEPHYRUM]
                         > ZEPHYRUM;

    memset(&cursus->memoriale, ZEPHYRUM,
        magnitudo(cursus->memoriale));
    si (   (petita && strcmp(petita, "-") == ZEPHYRUM)
        || (!petita && (cursus->tempus.passus.activus
            || optiones->cursus.fumus > ZEPHYRUM)))
    {
        redde;
    }
    memset(&o, ZEPHYRUM, magnitudo(o));
    o.ludus        = "ambulator";
    o.directorium  = petita;
    si (!petita)
    {
        domus = lectiones_ambitus("HOME");
        domus = domus && domus[ZEPHYRUM] ? domus
            : lectiones_ambitus("USERPROFILE");
        si (!domus || !domus[ZEPHYRUM])
        {
            redde;
        }
        sprintf(via, "%.300s/%s%s", domus, SEDES, occulta ? "/occulta"
            : "");
        o.directorium = via;
    }
    cursus->memoriale.optiones   = optiones;
    cursus->memoriale.commissum  = commissum;
    cursus->memoriale.memoriale  = memoriale_creare(&o,
        cursus->piscina);
}

vacuum
ambulator_nexus_memoriale_claudere (
    Cursus* cursus)
{
    memoriale_destruere(cursus->memoriale.memoriale);
    cursus->memoriale.memoriale = NIHIL;
}

vacuum
ambulator_nexus_memoriale_incipere (
                Cursus* cursus,
    constans character* via)
{
    AmbulatorMemoriale* a = &cursus->memoriale;

    si (!a->memoriale)
    {
        redde;
    }
    memset(&a->baculi, ZEPHYRUM, magnitudo(a->baculi));
    memset(&a->visum, ZEPHYRUM, magnitudo(a->visum));
    a->capita_scripta  = FALSUM;
    a->ms_viae         = -VIAE_MS;
    a->ms_rerum        = -RERUM_MS;
    si (!memoriale_incipere(a->memoriale, via))
    {
        fprintf(stderr, "ambulator: memoriale scribi non potest\n");
    }
}

vacuum
ambulator_nexus_memoriale_finire (
    Cursus* cursus)
{
    memoriale_finire(cursus->memoriale.memoriale);
}

/* quid et unde luditur: gradu primo, cum mundus iam paratus est */
interior vacuum
_capita_scribere (
    Cursus* cursus)
{
                   Memoriale* m     = cursus->memoriale.memoriale;
    constans structura Optiones* o  = cursus->memoriale.optiones;
                   character linea[CAPUT_MAXIMUM];
                         i32 usus = ZEPHYRUM;
                         i32 k;

    cursus->memoriale.capita_scripta = VERUM;
    memoriale_rem(m, "aedificatio", cursus->memoriale.commissum);
    per (k = ZEPHYRUM; (integer)k < cursus->argumentorum
         && usus + CCC < CAPUT_MAXIMUM; k++)
    {
        usus += (i32)sprintf(linea + usus, "%s%.250s", k ? " " : "",
            cursus->argumenta[k]);
    }
    linea[usus] = '\0';
    memoriale_rem(m, "mandatum", linea);
    memoriale_rem(m, "volumen", cursus->via_voluminis);
    memoriale_rem_numeri(m, "volumen octeti",
        (s64)filum_mensura(cursus->via_voluminis));
    memoriale_rem_numeri(m, "semen terreni", o->terrenum.semen);
    memoriale_rem_numeri(m, "semen castellorum", o->castella.semen);
    memoriale_rem_numeri(m, "semen oppidi", o->oppidum.semen);
    memoriale_rem_numeri(m, "semen officinae", o->officina.semen);
    memoriale_rem_numeri(m, "semen aurae", (s64)cursus->aurae_semen);
    memoriale_rem_numeri(m, "mundus", (s64)cursus->mundus_indicis);
    memoriale_rem_numeri(m, "tempus ludi", ambulator_nunc(cursus));
    memoriale_rem(m, "persona", cursus->persona_titulus);
    memoriale_rem(m, "commentarius",
        commentarius_via(cursus->commentarius));
    si (cursus->terra.opifices)
    {
        OpificumNumeri numeri;

        opifices_numeri(cursus->terra.opifices, &numeri);
        memoriale_rem_numeri(m, "operarii", (s64)numeri.operarii);
    }
    si (cursus->constitutio.tabula)
    {
        Piscina* piscina = piscina_generare_dynamicum(
            "memoriale: constitutio", LXIV * MXXIV);

        si (piscina)
        {
            sprintf(linea, "%.700s/constitutio.txt", memoriale_via(m));
            memoriale_rem(m, "constitutio", filum_scribere(linea,
                constitutio_tabulam_scribere(
                    cursus->constitutio.tabula, piscina))
                ? "constitutio.txt" : "scribi non potuit");
            piscina_destruere(piscina);
        }
    }
}


/* ==================================================
 * Introitus
 * ================================================== */

vacuum
ambulator_nexus_memoriale_eventum (
              Cursus* cursus,
    constans Eventus* e)
{
    memoriale_eventum(cursus->memoriale.memoriale, e);
}

b32
ambulator_nexus_memoriale_haurire (
              Cursus* cursus,
    ModeramenNotitia* notitia)
{
    AmbulatorMemoriale* a = &cursus->memoriale;

    si (ambulator_nexus_tactus_haurire(cursus, notitia))
    {
        si (memoriale_currit(a->memoriale))
        {
            memoriale_moderamen(a->memoriale, notitia);
            si (ambulator_baculos_colare(&a->baculi, notitia,
                memoriale_ms(a->memoriale)))
            {
                ambulator_nexus_memoriale_signum(cursus, "baculi ambo");
            }
        }
        redde VERUM;
    }
    redde memoriale_currit(a->memoriale)
        && ambulator_baculos_solvere(&a->baculi, notitia,
               memoriale_ms(a->memoriale));
}

vacuum
ambulator_nexus_memoriale_signum (
                Cursus* cursus,
    constans character* causa)
{
    si (!memoriale_currit(cursus->memoriale.memoriale))
    {
        ambulator_notare(cursus, "memoriale: nullum");
        redde;
    }
    memoriale_signum(cursus->memoriale.memoriale, causa);
    commentarius_servare(cursus->commentarius, "signum memorialis");
    cursus->memoriale.signum_ms = AMBULATOR_SIGNI_MS;
    ambulator_notare(cursus, "memoriale: signum positum");
}


#define TITULI_LATITUDO   CCCXX
#define TITULI_ALTITUDO   CLXXX
#define TITULI_Y          XII
#define TITULI_COLOR      RGB(250, 250, 240)
#define TITULI_UMBRA      RGB(18, 22, 30)

vacuum
ambulator_nexus_memoriale_pingere (
    Cursus* cursus)
{
    hic_manens constans character  TITULUS[]  = "Bookmarked";
               AmbulatorMemoriale* a          =
                   &cursus->memoriale;
                   PiscinaNotatio nota;
                           chorda c;
                              i32 x = (TITULI_LATITUDO
                                  - (i32)(magnitudo(TITULUS) - I) * VI)
                                      / II;

    si (a->signum_ms <= ZEPHYRUM || !cursus->pro.pictrix)
    {
        redde;
    }
    si (!a->tabula)
    {
        a->tabula = tabula_pixelorum_creare_nuda(cursus->piscina,
            TITULI_LATITUDO, TITULI_ALTITUDO);
    }
    si (!a->tabula)
    {
        redde;
    }
    nota = piscina_notare(cursus->piscina);
    tabula_pixelorum_vacare(a->tabula, ZEPHYRUM);
    c = chorda_ex_literis(TITULUS, cursus->piscina);
    tabula_pixelorum_pingere_chordam(a->tabula, x + I, TITULI_Y + I, c,
        TITULI_UMBRA);
    tabula_pixelorum_pingere_chordam(a->tabula, x, TITULI_Y, c,
        TITULI_COLOR);
    (vacuum)pictrix_tabulam_pingere(cursus->pro.pictrix, a->tabula,
        VERUM);
    piscina_reficere(cursus->piscina, nota);
}


/* ==================================================
 * Gradus
 * ================================================== */

vacuum
ambulator_nexus_memoriale_gradus (
    Cursus* cursus,
       s64  ms)
{
    AmbulatorMemoriale* a = &cursus->memoriale;

    si (!a->memoriale)
    {
        redde;
    }
    a->signum_ms = a->signum_ms > ms ? a->signum_ms - ms : ZEPHYRUM;
    si (!memoriale_currit(a->memoriale))
    {
        si (cursus->in_electione || a->sine_servato)
        {
            redde;
        }
        /* mundus sine servato; semel temptatur */
        a->sine_servato = VERUM;
        ambulator_nexus_memoriale_incipere(cursus, NIHIL);
    }
    si (!memoriale_currit(a->memoriale))
    {
        redde;
    }
    si (!a->capita_scripta)
    {
        _capita_scribere(cursus);
    }
    memoriale_quadrum(a->memoriale, commentarius_quadri_numerus(
        cursus->commentarius));
    memoriale_gradus(a->memoriale, ms);
}

interior constans Pugna*
_pugna (
    constans Cursus* cursus)
{
    redde cursus->in_hypogeo
        ? ambulator_hypogeum_pugna(cursus->hypogeum)
        : cursus->pugna_valet ? &cursus->pugna.pugna : NIHIL;
}

/* creaturae vivae; @radius negativus: omnes */
interior s32
_hostes (
    constans Pugna* pugna,
               f32  radius)
{
    constans PugnaCreatura* c;
                       s32  numerus = ZEPHYRUM;
                       f32  d_x;
                       f32  d_z;
                       i32  k;

    per (k = ZEPHYRUM; pugna && k < PUGNA_CREATURAE; k++)
    {
        c    = &pugna->creaturae[k];
        d_x  = c->x - pugna->athletae[ZEPHYRUM].x;
        d_z  = c->z - pugna->athletae[ZEPHYRUM].z;
        si (   c->adest && !c->aliena && (radius < 0.0f
            || d_x * d_x + d_z * d_z < radius * radius))
        {
            numerus++;
        }
    }
    redde numerus;
}

interior vacuum
_viam_scribere (
    constans Cursus* cursus,
          Memoriale* m)
{
     constans MundusLusor* l = &cursus->ambulator.latus.lusor;
    constans MundusCorpus* c = &l->corpus;
             StatuaOculus  oculus;
                      s32  v[MEMORIALIS_MENSURAE];
                      f32  solum;

    v[ZEPHYRUM]  = _centesimae(c->x, 100.0f);
    v[I]         = _centesimae(c->y, 100.0f);
    v[II]        = _centesimae(c->z, 100.0f);
    v[III]       = _centesimae(c->facies, 10.0f);
    v[IV]        = _centesimae(c->celeritas_y, 100.0f);
    v[V]         = c->status;
    v[VI]        = l->mundus.solum && mundus_solum_altitudo(
        l->mundus.solum, c->x, c->z, &solum)
        ? _centesimae(c->y - solum, 100.0f) : -1;
    memoriale_mensuras(m, "persona", v, VII);

    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    mundus_lusor_oculum_ponere(l, &oculus);
    v[ZEPHYRUM]  = _centesimae(oculus.locus.x, 100.0f);
    v[I]         = _centesimae(oculus.locus.y, 100.0f);
    v[II]        = _centesimae(oculus.locus.z, 100.0f);
    v[III]       = _centesimae(oculus.gyrus, 100.0f);
    v[IV]        = _centesimae(oculus.inclinatio, 100.0f);
    v[V]         = _centesimae(oculus.campus, 100.0f);
    memoriale_mensuras(m, "oculus", v, VI);

    v[ZEPHYRUM]  = _centesimae(l->oculi_gyrus, 100.0f);
    v[I]         = _centesimae(l->oculi_inclinatio, 100.0f);
    v[II]        = _centesimae(l->oculi_distantia, 100.0f);
    v[III]       = _centesimae(l->mores.oculi_distantia, 100.0f);
    v[IV]        = _centesimae(l->oculi_elatio, 100.0f);
    v[V]         = _centesimae(l->oculi_impedita, 1000.0f);
    v[VI]        = _centesimae(l->oculi_angustiae, 1000.0f);
    v[VII]       = _centesimae(l->oculi_velum, 100.0f);
    v[VIII]      = _centesimae(l->oculi_caligo, 100.0f);
    v[IX]        = (s32)l->oculi_arcuum;
    v[X]         = (s32)l->oculi_sectiones;
    v[XI]        = _centesimae(l->versio_dextrorsum, 100.0f);
    v[XII]       = _centesimae(l->versio_sursum, 100.0f);
    memoriale_mensuras(m, "oculi causae", v, XIII);
}

/* semel per secundam */
interior vacuum
_res_scribere (
         constans Cursus* cursus,
               Memoriale* m,
          constans Pugna* pugna)
{
     constans TerrenumRegio* regio = &cursus->pulveris_regio;
      constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;
      constans Possessiones* p = &cursus->possessiones;
                  character  artes[LXIV];
                        s32  v[VI];
                        f32  hora = cursus->hora;
                        i32  k;
                        i32  usus = ZEPHYRUM;

    memcpy(&v[ZEPHYRUM], &hora, magnitudo(f32));
    v[I]    = (s32)cursus->dies_acti;
    v[II]   = (s32)cursus->tempus_anni;
    v[III]  = _hostes(pugna, PROPE);
    v[IV]   = -1;
    v[V]    = -1;
    si (   ambulator_in_terra(cursus) && !cursus->in_hypogeo
        && !cursus->in_conclavi && cursus->pulveris_regio_valet)
    {
        v[IV] = _centesimae(terrenum_silva(regio, c->x, c->z), 100.0f);
        si (regio->petra.quota)
        {
            v[V] = _centesimae(regio->petra.quota(regio->petra.datum,
                c->x, c->y, c->z), 100.0f);
        }
    }
    memoriale_mensuras(m, "circum", v, VI);
    memoriale_rem(m, "persona", cursus->persona_titulus);
    memoriale_rem_numeri(m, "constitutionis revisio",
        cursus->constitutio.tabula
        ? (s64)constitutio_revisio(cursus->constitutio.tabula)
        : (s64)ZEPHYRUM);
    per (k = ZEPHYRUM; k < ARTES_ARBORES && usus + XII < LXIV; k++)
    {
        usus += (i32)sprintf(artes + usus, "%s%lx", k ? " " : "",
            (insignatus longus)p->artes.nodi[k]);
    }
    artes[usus] = '\0';
    memoriale_rem(m, "artes", artes);
    memoriale_rem_numeri(m, "profunditas", cursus->in_hypogeo
        ? (s64)harena_descensus_profunditas(
            ambulator_hypogeum_descensus(cursus->hypogeum))
        : (s64)ZEPHYRUM);
}

/* quid inter gradum priorem et hunc factum sit */
interior vacuum
_momenta_notare (
            constans Cursus* cursus,
                  Memoriale* m,
             constans Pugna* pugna,
    AmbulatorMemorialeVisum* ante)
{
       constans MundusLusor* l = &cursus->ambulator.latus.lusor;
      constans MundusCorpus* c = &l->corpus;
    AmbulatorMemorialeVisum  nunc;
                        f32  d_x;
                        f32  d_z;

    memset(&nunc, ZEPHYRUM, magnitudo(nunc));
    nunc.valet       = VERUM;
    nunc.x           = c->x;
    nunc.z           = c->z;
    nunc.status      = c->status;
    nunc.in_aere     = c->in_aere;
    nunc.in_hypogeo  = cursus->in_hypogeo;
    nunc.vita        = pugna ? pugna->athletae[ZEPHYRUM].vita
        : ante->vita;
    nunc.nummi      = cursus->possessiones.peculium.nummi;
    nunc.hostes     = _hostes(pugna, -1.0f);
    nunc.sectiones  = l->oculi_sectiones;
    /* in hypogeo pugna alia est: vitae non conferuntur */
    si (!ante->valet || ante->in_hypogeo != nunc.in_hypogeo)
    {
        *ante = nunc;
        redde;
    }
    si (nunc.status != ante->status)
    {
        si (   nunc.status == MUNDUS_STATUS_SALIT
            || nunc.status == MUNDUS_STATUS_VOLVIT)
        {
            memoriale_momentum(m, "saluit", nunc.status);
        }
        si (nunc.status == MUNDUS_STATUS_ICIT)
        {
            memoriale_momentum(m, "icit", ZEPHYRUM);
        }
    }
    si (ante->in_aere && !nunc.in_aere)
    {
        memoriale_momentum(m, "descendit", ZEPHYRUM);
    }
    si (nunc.vita != ante->vita)
    {
        memoriale_momentum(m, nunc.vita <= ZEPHYRUM ? "cecidit"
            : nunc.vita < ante->vita ? "laesus" : "sanatus", nunc.vita);
    }
    si (nunc.nummi != ante->nummi)
    {
        memoriale_momentum(m, "nummi", nunc.nummi - ante->nummi);
    }
    si (nunc.hostes != ante->hostes)
    {
        memoriale_momentum(m, "hostes", nunc.hostes - ante->hostes);
    }
    si (nunc.sectiones != ante->sectiones)
    {
        memoriale_momentum(m, "oculi sectio", ZEPHYRUM);
    }
    d_x = nunc.x - ante->x;
    d_z = nunc.z - ante->z;
    si (d_x * d_x + d_z * d_z > SALTUS_LOCI * SALTUS_LOCI)
    {
        memoriale_momentum(m, "translatus", _centesimae(d_x * d_x
            + d_z * d_z, 1.0f));
    }
    *ante = nunc;
}

b32
ambulator_nexus_memoriale_curare (
                Cursus* cursus,
    constans character* scaena)
{
       AmbulatorMemoriale* a = &cursus->memoriale;
                Memoriale* m = a->memoriale;
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;
           constans Pugna* pugna;
                      b32  foris;
                      b32  debetur  = FALSUM;
                      s64  ms;

    /* servatum in gradu ipso mutari potuit: capita primum */
    si (!memoriale_currit(m) || !a->capita_scripta)
    {
        redde FALSUM;
    }
    ms     = memoriale_ms(m);
    pugna  = _pugna(cursus);
    foris  = !cursus->in_hypogeo && !cursus->in_conclavi
        && !cursus->in_electione && !cursus->in_horto;
    memoriale_messes(m, cursus->terra.opifices, "terra");
    memoriale_messes(m, castella_situs_index_opifices(
        cursus->castella.situs), "castella");
    memoriale_messes(m, castella_situs_index_opifices(
        cursus->castella.longe), "castella longe");
    memoriale_rem(m, "scaena", scaena);
    memoriale_spatium(m, "in unda", foris && cursus->undae_valet
        && ambulator_unda_tenet(&cursus->unda));
    memoriale_spatium(m, "volat", foris && cursus->aliger_valet
        && ambulator_aliger_tenet(&cursus->aliger));
    memoriale_spatium(m, "in aere", foris && c->in_aere);
    memoriale_spatium(m, "scandit", foris && c->scandit);
    memoriale_spatium(m, "natat", foris
        && (c->status == MUNDUS_STATUS_NATAT
        || c->status == MUNDUS_STATUS_FLUITAT));
    memoriale_spatium(m, "pugnat", cursus->in_hypogeo
        ? _hostes(pugna, PROPE) > ZEPHYRUM
        : foris && cursus->pugna_valet
            && ambulator_pugna_pugnatur(&cursus->pugna));
    memoriale_spatium(m, "in oppido", foris && cursus->oppidum_valet
        && cursus->oppidi_onus.locus
        && ambulator_oppidum_distantia(&cursus->oppidi_onus, c->x,
            c->z) <= 0.0f);
    memoriale_spatium(m, "via oculi clausa", foris
        && cursus->ambulator.latus.lusor.oculi_impedita > 0.0f);
    _momenta_notare(cursus, m, pugna, &a->visum);
    si (foris && ms - a->ms_viae >= VIAE_MS)
    {
        a->ms_viae = ms;
        _viam_scribere(cursus, m);
    }
    si (ms - a->ms_rerum >= RERUM_MS)
    {
        a->ms_rerum = ms;
        _res_scribere(cursus, m, pugna);
        debetur = VERUM;
    }
    memoriale_curare(m);
    redde debetur;
}

vacuum
ambulator_nexus_memoriale_friationem (
                Cursus* cursus,
    constans Signatura* signatura)
{
    character linea[SIGNATURAE_LINEA];

    si (signatura_scribere(signatura, linea, SIGNATURAE_LINEA))
    {
        memoriale_friationem(cursus->memoriale.memoriale, linea);
    }
}
