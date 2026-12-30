/* probatio_ambulator_stelae.c - lapides scripti in ludo: stant,
 * aperiuntur, ducuntur, mundus interim stat */

#include "latina.h"
#include "ambulator_silva.h"
#include "ambulator_stelae.h"
#include "castra.h"
#include "credo.h"
#include "eruditio.h"
#include "kana.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "stelae.h"
#include "stelae_notae.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define FONS   "linguae/iaponica/iaponica.otf"
#define PASSUS 16

hic_manens AmbulatorStelae A;
hic_manens     StelaeNotae NOTAE;
hic_manens        Eruditio ERUDITIO;

/* usque ad finem ludi; redde: exitus maximus */
interior i32
_ludere (
    f32 x,
    f32 z,
    i32 gradus)
{
    i32 maximus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < gradus; k++)
    {
        i32 exitus = (i32)ambulator_stelae_agere(&A, &NOTAE, &ERUDITIO,
            x, z, PASSUS);

        maximus = exitus > maximus ? exitus : maximus;
    }
    redde maximus;
}

interior vacuum
probare_ludum (
    Piscina* piscina)
{
     TerrenumRegio  regio  = ambulator_regio(VII,
         TERRENUM_PLAGA_PINETUM);
       CastraIndex  castra;
     StatuaLocatae* index   = statua_locatae_creare(piscina, CCLVI);
      StatuaOculus  mundi;
      StatuaOculus  o;
      StatuaLocata  corpus;
    constans Stela* p;
             Stela  s;
               i32  numerus;
               i32  k;
               f32  x;
               f32  z;

    castra_indicem_incipere(&castra, VII);
    dum (!castra_index_quietus(&castra))
    {
        (vacuum)castra_indicem_curare(&castra, &regio, 40.0f, 40.0f);
    }
    stelae_notas_incipere(&NOTAE);
    eruditio_incipere(&ERUDITIO);
    CREDO_VERUM(ambulator_stelas_incipere(&A, piscina, VII, ZEPHYRUM));
    ambulator_stelae_omnes(&A, &regio, &castra, 40.0f, 40.0f);
    p = stela_proxima(&A.index, 40.0f, 40.0f);
    CREDO_VERUM(p != NIHIL);
    s  = *p;
    x  = s.x + 0.2f;
    z  = s.z + 1.6f;
    (vacuum)ambulator_stelae_curare(&A, &regio, &castra, x, z);
    CREDO_VERUM(A.numerus > ZEPHYRUM);
    CREDO_VERUM(A.gressus[ZEPHYRUM] == A.solidum);

    /* sine machina ludi non potest */
    (vacuum)_ludere(x, z, II);
    CREDO_FALSUM(ambulator_stelae_ad_lapidem(&A));
    CREDO_VERUM(ambulator_stelas_machinae_ligare(&A, NIHIL, NIHIL,
        FONS, NIHIL));
    (vacuum)_ludere(s.x, s.z - 1.6f, II);
    CREDO_FALSUM(ambulator_stelae_ad_lapidem(&A));      /* a tergo */
    (vacuum)_ludere(x, z, II);
    CREDO_VERUM(ambulator_stelae_ad_lapidem(&A));
    CREDO_FALSUM(ambulator_stelae_tenet(&A));

    /* nullo ludo oculus et corpus manent */
    memset(&mundi, ZEPHYRUM, magnitudo(mundi));
    mundi.locus       = stereometria_vector(x, s.y + 12.0f, z + 20.0f);
    mundi.inclinatio  = 30.0f;
    mundi.campus      = 30.0f;
    mundi.prope       = 0.5f;
    o                 = mundi;
    ambulator_stelae_oculum_ponere(&A, &o, 1600, 1000);
    CREDO_VERUM(memcmp(&o, &mundi, magnitudo(o)) == ZEPHYRUM);
    statua_locatae_vacare(index);
    ambulator_stelas_locare(&A, index);
    (vacuum)statua_locatae_omnes(index, &numerus);
    CREDO_VERUM(numerus >= I);         /* muscus */

    /* aperire: littera eligitur, mundus stat; relinqui potest */
    CREDO_VERUM(ambulator_stelam_aperire(&A, &NOTAE, &ERUDITIO));
    CREDO_AEQUALIS_I32(NOTAE.numerus, I);
    CREDO_VERUM(ambulator_stelae_tenet(&A));
    CREDO_FALSUM(ambulator_stelam_aperire(&A, &NOTAE, &ERUDITIO));
    CREDO_AEQUALIS_I32(_ludere(x, z, CXX), ZEPHYRUM);
    o = mundi;
    ambulator_stelae_oculum_ponere(&A, &o, 1600, 1000);
    CREDO_VERUM(fabs((f64)(o.locus.x - s.x)) < 0.05);
    CREDO_VERUM(o.locus.z > s.z + 1.0f && o.locus.z < s.z + 4.0f);
    CREDO_VERUM(fabs((f64)o.gyrus) < 1.0
        && fabs((f64)o.inclinatio) < 1.0);
    memset(&corpus, ZEPHYRUM, magnitudo(corpus));
    corpus.locatio.e[XII]  = x;
    corpus.locatio.e[XIV]  = z;
    ambulator_stelae_seponere(&A, &corpus, I);
    CREDO_VERUM(corpus.locatio.e[XII] < s.x - 2.0f);
    {
        Eventus e;

        memset(&e, ZEPHYRUM, magnitudo(e));
        e.genus               = EVENTUS_CLAVIS_DEPRESSUS;
        e.datum.clavis.clavis = CLAVIS_EFFUGIUM;
        ambulator_stelae_eventum(&A, &e);
    }
    CREDO_AEQUALIS_I32(_ludere(x, z, CCC), ZEPHYRUM);
    CREDO_VERUM(A.modus == AMBULATOR_STELAE_QUIES);
    CREDO_AEQUALIS_I32(eruditio_signa_numerare(&ERUDITIO,
        LINGUA_IAPONICA), ZEPHYRUM);
    CREDO_FALSUM(NOTAE.notae[ZEPHYRUM].perfecta);

    /* manus ficta: muscus, tractus, littera nota; deinde sponte exit */
    ambulator_stelae_automaton_ponere(&A, VERUM);
    A.automati_mora = 0.0f;
    per (k = ZEPHYRUM; k < 4000 && !NOTAE.notae[ZEPHYRUM].perfecta; k++)
    {
        (vacuum)_ludere(x, z, I);
    }
    CREDO_VERUM(NOTAE.notae[ZEPHYRUM].perfecta);
    CREDO_AEQUALIS_I32(NOTAE.numerus, I);
    CREDO_VERUM(eruditio_signum_notum(&ERUDITIO, LINGUA_IAPONICA,
        NOTAE.notae[ZEPHYRUM].signum));
    (vacuum)_ludere(x, z, 700);
    CREDO_VERUM(A.modus == AMBULATOR_STELAE_QUIES);
    CREDO_VERUM(A.facies[NOTAE.notae[ZEPHYRUM].signum].parata);

    /* iterum: exercetur, nihil novi */
    ambulator_stelae_automaton_ponere(&A, FALSUM);
    CREDO_VERUM(ambulator_stelam_aperire(&A, &NOTAE, &ERUDITIO));
    CREDO_VERUM(A.exercet);
    CREDO_AEQUALIS_I32(NOTAE.numerus, I);
    ambulator_stelas_dimittere(&A);
    CREDO_FALSUM(ambulator_stelae_tenet(&A));
    ambulator_stelas_solvere(&A);
}

/* servatum alterum in eodem mundo: facies litterae per partes paratur
 * cum lapis perfectus appropinquat */
interior vacuum
probare_facies (
    Piscina* piscina)
{
    TerrenumRegio regio = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
          Stela s;
       StelaeId id;
            i32 signum;

    stelae_notas_incipere(&NOTAE);
    eruditio_incipere(&ERUDITIO);
    CREDO_VERUM(ambulator_stelas_incipere(&A, piscina, VII, ZEPHYRUM));
    ambulator_stelae_omnes(&A, &regio, NIHIL, 40.0f, 40.0f);
    CREDO_VERUM(ambulator_stelas_machinae_ligare(&A, NIHIL, NIHIL,
        FONS, NIHIL));
    s             = *stela_proxima(&A.index, 40.0f, 40.0f);
    id.terrenum   = VII;
    id.orbis      = ZEPHYRUM;
    id.cella_x    = s.cella_x;
    id.cella_z    = s.cella_z;
    id.castrorum  = ZEPHYRUM;
    signum = stelam_aperire(&NOTAE, &ERUDITIO, &id, s.locus)->signum;
    (vacuum)stelam_perficere(&NOTAE, &ERUDITIO, &id);
    (vacuum)ambulator_stelae_curare(&A, &regio, NIHIL, s.x, s.z
        + 30.0f);
    (vacuum)_ludere(s.x, s.z + 30.0f, III);
    CREDO_FALSUM(A.facies[signum].parata);
    (vacuum)_ludere(s.x, s.z + 30.0f, XX);
    CREDO_VERUM(A.facies[signum].parata);
    CREDO_VERUM(A.facies[signum].forma.statua != NIHIL);
    ambulator_stelas_solvere(&A);
}

s32
principale (
    vacuum)
{
    Piscina* piscina = piscina_generare_dynamicum(
        "probatio_ambulator_stelae", 1048576);
        b32 praeteritus;

    credo_aperire(piscina);
    probare_ludum(piscina);
    probare_facies(piscina);
    credo_imprimere_compendium();
    praeteritus = credo_omnia_praeterierunt();
    credo_claudere();
    piscina_destruere(piscina);
    redde praeteritus ? ZEPHYRUM : I;
}
