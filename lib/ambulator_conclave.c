/* ambulator_conclave.c - vide ambulator_conclave.h */

#include "ambulator_conclave.h"
#include "delineare_mandata.h"
#include "ligamina.h"
#include "mundus_lusor.h"
#include <string.h>

#define UNITAS            ((f32)CONCLAVE_UNITAS)
#define GRADUS_MAXIMUS    0.05f    /* secundae */

enumeratio {
    ACTIO_DEXTRORSUM = 0,
    ACTIO_SINISTRORSUM,
    ACTIO_SURSUM,
    ACTIO_DEORSUM,
    ACTIO_EXI,
    ACTIONUM
};

hic_manens constans Ligamen LIGAMINA[] = {
    { ACTIO_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER },
    { ACTIO_DEXTRORSUM, LIGAMEN_RUNA, 'd' },
    { ACTIO_DEXTRORSUM, LIGAMEN_BULLA, MODERAMEN_BULLA_CRUX_DEXTRA },
    { ACTIO_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { ACTIO_SINISTRORSUM, LIGAMEN_RUNA, 'a' },
    { ACTIO_SINISTRORSUM, LIGAMEN_BULLA,
      MODERAMEN_BULLA_CRUX_SINISTRA },
    { ACTIO_SURSUM, LIGAMEN_CLAVIS, CLAVIS_SURSUM },
    { ACTIO_SURSUM, LIGAMEN_RUNA, 'w' },
    { ACTIO_SURSUM, LIGAMEN_BULLA, MODERAMEN_BULLA_CRUX_SURSUM },
    { ACTIO_DEORSUM, LIGAMEN_CLAVIS, CLAVIS_DEORSUM },
    { ACTIO_DEORSUM, LIGAMEN_RUNA, 's' },
    { ACTIO_DEORSUM, LIGAMEN_BULLA, MODERAMEN_BULLA_CRUX_DEORSUM },
    { ACTIO_EXI, LIGAMEN_CLAVIS, CLAVIS_EFFUGIUM },
    { ACTIO_EXI, LIGAMEN_BULLA, MODERAMEN_BULLA_DEXTRA }
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

structura AmbulatorConclave {
          StatuaPictrix* sp;
                Piscina* piscina;    /* conclavis parati: cum eo
                                      * vacatur */
                Piscina* quadri;
                    s32  clavis;     /* -I: nullum paratum */
                    s32  coepta;     /* cuius statuae nunc feruntur */
                    s32  latae;      /* quot ex IV iam in machina */
               Conclave  conclave;
        ConclaveStatuae  statuae;
            MundusSolum* solum;
            MundusLusor  lusor;
               Ligamina  ligamina;
                    b32  solutus;    /* baculus post introitum semel
                                      * quievit aut persona iam ivit */
                    f32  automaton;
                    f32  tempus;
          ConclaveLumen* lumen;      /* NIHIL: machina negavit */
                    s32  via;        /* CONCLAVE_LUMEN_*, petita */
                    f32  claritas;
                    s32  via_facta;  /* petitio ultima huius conclavis */
           StatuaLocata  fixae[II];  /* ex quibus cellae fiunt */
     StereometriaVector  ad_lucem;   /* quadri ultimi */
    StatuaPictrixNumeri  numeri;
                    b32  limen_tacet; /* intratum baculo foras tento: exitus
                                      * clausus donec quiescat aut intro
                                      * eatur */
};

AmbulatorConclave*
ambulator_conclave_creare (
          Piscina* piscina,
    StatuaPictrix* sp,
          Pictrix* pictrix,
         Opifices* opifices)
{
    AmbulatorConclave* a = (AmbulatorConclave*)
        piscina_allocare_ordinatum(piscina, magnitudo(*a), VIII);

    si (!a)
    {
        redde NIHIL;
    }
    memset(a, ZEPHYRUM, magnitudo(*a));
    a->sp        = sp;
    a->clavis    = -I;
    a->coepta    = -I;
    a->claritas  = CONCLAVE_LUMINIS_CLARITAS;
    a->ad_lucem  = stereometria_vector(-0.45f, 0.95f, 0.8f);
    a->lumen     = conclave_lumen_creare(piscina, pictrix, opifices);
    a->piscina   = piscina_generare_dynamicum("conclave", M * M);
    a->quadri = piscina_generare_dynamicum("conclave quadri",
        M * LXIV);
    si (   !a->piscina || !a->quadri
        || !ligamina_initiare(&a->ligamina, LIGAMINA, LIGAMINUM,
               ACTIONUM))
    {
        redde NIHIL;
    }
    redde a;
}

vacuum
ambulator_conclave_lumen_ponere (
    AmbulatorConclave* a,
                  s32  via,
                  f32  claritas)
{
    a->via       = a->lumen ? via : CONCLAVE_LUMEN_NULLUM;
    a->claritas  = claritas;
}

vacuum
ambulator_conclave_oblivisci (
    AmbulatorConclave* a)
{
    conclave_lumen_oblivisci(a->lumen);
    a->via_facta = CONCLAVE_LUMEN_NULLUM;
}

/* lux conclavis petitur si via mutata est, et opus finitum metitur.
 * Redde: VERUM si nihil exspectatur */
interior b32
_lumen_curare (
    AmbulatorConclave* a)
{
    b32 quietum = conclave_lumen_curare(a->lumen);

    si (   quietum && a->via != CONCLAVE_LUMEN_NULLUM
        && a->via != a->via_facta && a->fixae[ZEPHYRUM].matrices)
    {
        /* semel: quod fieri non potuit non iteratur */
        a->via_facta = a->via;
        redde !conclave_lumen_petere(a->lumen, &a->conclave, a->fixae,
            a->fixae[I].matrices ? II : I, a->ad_lucem, a->via)
            || conclave_lumen_curare(a->lumen);
    }
    redde quietum;
}

/* statua stans in origine conclavis, memoria conclavis */
interior StatuaLocata
_fixam_locare (
             Piscina* piscina,
     constans Statua* statua)
{
          StatuaLocata  l;
    StereometriaMatrix* matrices;

    memset(&l, ZEPHYRUM, magnitudo(l));
    si (statua)
    {
        matrices = (StereometriaMatrix*)piscina_allocare_ordinatum(
            piscina, statua->nodorum * magnitudo(StereometriaMatrix),
            VIII);
        si (matrices)
        {
            statua_positura(statua, -I, 0.0f, matrices);
        }
        l.statua    = statua;
        l.locatio   = stereometria_identitas();
        l.matrices  = matrices;
    }
    redde l;
}

interior vacuum
_statuas (
    constans AmbulatorConclave* a,
               constans Statua* s[IV])
{
    s[ZEPHYRUM]  = a->statuae.fixa;
    s[I]         = a->statuae.perpetua;
    s[II]        = a->statuae.ignis;
    s[III]       = a->statuae.lucernae;
}

interior vacuum
_solvere (
    AmbulatorConclave* a)
{
    constans Statua* s[IV];
                s32  k;

    _statuas(a, s);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        si (s[k])
        {
            statua_pictrix_dimittere(a->sp, s[k]);
        }
    }
    memset(&a->statuae, ZEPHYRUM, magnitudo(a->statuae));
    memset(a->fixae, ZEPHYRUM, magnitudo(a->fixae));
    a->via_facta  = CONCLAVE_LUMEN_NULLUM;
    a->solum      = NIHIL;
    a->clavis     = -I;
    a->coepta     = -I;
    a->latae      = ZEPHYRUM;
    piscina_vacare(a->piscina);
}

b32
ambulator_conclave_parare (
           AmbulatorConclave* a,
                         s32  clavis,
    constans ConclavePetitio* petitio,
   constans ConclaveTexturae* texturae)
{
    constans Statua* s[IV];

    si (a->clavis == clavis)
    {
        redde VERUM;
    }
    si (a->coepta == clavis)
    {
        si (a->latae == IV)
        {
            a->clavis = _lumen_curare(a) ? clavis : -I;
            redde VERUM;
        }
        _statuas(a, s);
        si (s[a->latae] && !statua_pictrix_parare(a->sp, s[a->latae]))
        {
            _solvere(a);
            redde FALSUM;
        }
        a->latae++;
        a->clavis = a->latae == IV && _lumen_curare(a) ? clavis : -I;
        redde VERUM;
    }
    si (!conclave_lumen_solvere(a->lumen))
    {
        redde VERUM;    /* opus statuas priores adhuc legit */
    }
    _solvere(a);
    si (   !conclave_disponere(petitio, &a->conclave)
        || !conclave_statuas_struere(a->piscina, &a->conclave, texturae,
               &a->statuae))
    {
        redde FALSUM;
    }
    a->solum = conclave_solum_struere(a->piscina, &a->conclave);
    si (!a->solum)
    {
        redde FALSUM;
    }
    a->fixae[ZEPHYRUM]  = _fixam_locare(a->piscina, a->statuae.fixa);
    a->fixae[I]         = _fixam_locare(a->piscina,
        a->statuae.perpetua);
    a->coepta           = clavis;
    redde VERUM;
}

s32
ambulator_conclave_paratum (
    constans AmbulatorConclave* a)
{
    redde a->clavis;
}

b32
ambulator_conclave_intrare (
       AmbulatorConclave* a,
    constans MundusForma* forma)
{
    si (a->clavis < ZEPHYRUM)
    {
        redde FALSUM;
    }
    mundus_lusor_initiare(&a->lusor, NIHIL);
    mundus_lusor_solum_ponere(&a->lusor, a->solum);
    si (!mundus_lusor_ponere(&a->lusor, (f32)a->conclave.introitus_x
        / UNITAS, (f32)a->conclave.introitus_z / UNITAS))
    {
        redde FALSUM;
    }
    a->lusor.forma         = *forma;
    a->lusor.oculus_liber  = VERUM;
    a->lusor.oculi_gyrus    = a->conclave.petitio.oculus
        == CONCLAVE_OCULUS_PRIMUS ? 0.0f : conclave_gyrus(&a->conclave);
    a->lusor.oculi_inclinatio  = 0.0f;
    a->lusor.corpus.facies     = 180.0f;      /* ad -z: in conclave */
    a->solutus                 = FALSUM;
    a->limen_tacet             = VERUM;
    a->tempus                  = 0.0f;
    ligamina_liberare(&a->ligamina);
    ligamina_bullam_tacere(&a->ligamina, ACTIO_EXI);
    redde VERUM;
}

vacuum
ambulator_conclave_clavis (
    AmbulatorConclave* a,
     constans Eventus* e)
{
    (vacuum)ligamina_eventum_accipere(&a->ligamina, e);
}

vacuum
ambulator_conclave_notitia (
            AmbulatorConclave* a,
    constans ModeramenNotitia* notitia)
{
    ligamina_notitiam_accipere(&a->ligamina, notitia);
}

vacuum
ambulator_conclave_automaton_ponere (
    AmbulatorConclave* a,
                  f32  secundae)
{
    a->automaton = secundae;
}

b32
ambulator_conclave_agere (
    AmbulatorConclave* a,
                  s64  ms)
{
    ModeramenIntentum b       = ligamina_baculus(&a->ligamina);
                  f32 restat  = (f32)ms / 1000.0f;
                  f32 dextrorsum;
                  f32 sursum;

    restat     = restat > 0.25f ? 0.25f : restat;
    a->tempus  += restat;
    dextrorsum  = ligamina_axis(&a->ligamina, ACTIO_SINISTRORSUM,
        ACTIO_DEXTRORSUM, b.dextrorsum);
    sursum      = ligamina_axis(&a->ligamina, ACTIO_DEORSUM,
        ACTIO_SURSUM, b.sursum);
    si (a->automaton > 0.0f && a->tempus > a->automaton)
    {
        redde FALSUM;
    }
    si (ligamina_ictum(&a->ligamina, ACTIO_EXI))
    {
        redde FALSUM;
    }
    /* manus foris inclinata alio oculo spectabat: per dimidiam secundam
     * persona recta in conclave it, deinde manui paret */
    a->solutus = a->solutus || a->tempus > 0.5f || (dextrorsum == 0.0f
        && sursum == 0.0f);
    a->lusor.manus_dextrorsum  = a->solutus ? dextrorsum : 0.0f;
    a->lusor.manus_sursum      = a->solutus ? sursum : 0.0f;
    si (a->limen_tacet)
    {
        f32 x;
        f32 z;

        /* baculus ipse, etiam dum 'solutus' eum tacet */
        a->limen_tacet = (dextrorsum != 0.0f || sursum != 0.0f)
            && a->lusor.corpus.z > -2.2f;
        si (   a->limen_tacet
            && mundus_lusor_intentum(&a->lusor, &x, &z) && z > 0.0f)
        {
            a->lusor.manus_dextrorsum  = 0.0f;
            a->lusor.manus_sursum      = 0.0f;
        }
    }
    dextrorsum  = a->lusor.manus_dextrorsum;
    sursum      = a->lusor.manus_sursum;
    dum (restat > 0.0f)
    {
        f32 dt = restat > GRADUS_MAXIMUS ? GRADUS_MAXIMUS : restat;

        a->lusor.manus_dextrorsum  = dextrorsum;
        a->lusor.manus_sursum      = sursum;
        si (a->conclave.petitio.oculus != CONCLAVE_OCULUS_PRIMUS)
        {
            conclave_lusorem_ducere(&a->conclave, &a->lusor);
        }
        mundus_lusor_gradi(&a->lusor, dt);
        restat -= dt;
    }
    redde !conclave_in_limine(&a->conclave, a->lusor.corpus.x,
        a->lusor.corpus.z);
}

/* statua quae non movetur, in origine conclavis */
interior b32
_locare (
    AmbulatorConclave* a,
        StatuaLocatae* index,
      constans Statua* statua)
{
          StatuaLocata  l;
    StereometriaMatrix* matrices;

    si (!statua)
    {
        redde VERUM;
    }
    matrices = (StereometriaMatrix*)piscina_allocare(a->quadri,
        statua->nodorum * magnitudo(StereometriaMatrix));
    si (!matrices)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, matrices);
    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = statua;
    l.matrices  = matrices;
    l.locatio   = stereometria_translatio(stereometria_vector(0.0f,
        0.0f,
        0.0f));
    redde statua_locatae_addere(index, &l);
}

b32
ambulator_conclave_pingere (
          AmbulatorConclave* a,
                    Pictrix* pictrix,
              StatuaLocatae* index,
    constans ConclaveStatus* status,
         StereometriaVector  ad_lucem)
{
        StatuaOculus oculus;
    StatuaPictrixLux lux;
        StatuaLocata persona;
                 i32 latitudo;
                 i32 altitudo;
                 b32 bene;

    pictrix_magnitudo(pictrix, &latitudo, &altitudo);
    si (latitudo == ZEPHYRUM || altitudo == ZEPHYRUM)
    {
        redde FALSUM;
    }
    piscina_vacare(a->quadri);
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    oculus.illuminatum  = VERUM;
    oculus.lux          = ad_lucem;
    oculus.gyrus        = a->lusor.oculi_gyrus;
    oculus.inclinatio   = a->lusor.oculi_inclinatio;
    conclave_oculum_ponere(&a->conclave, a->lusor.corpus.x,
        a->lusor.corpus.y, a->lusor.corpus.z, (f32)latitudo
        / (f32)altitudo, &oculus);
    lux = conclave_lux(&a->conclave, status);
    statua_locatae_vacare(index);
    bene = _locare(a, index, a->statuae.fixa)
        && _locare(a, index, a->statuae.perpetua);
    si (status->viget)
    {
        bene = _locare(a, index, a->statuae.ignis) && bene;
    }
    si (conclave_lucernae_ardent(status))
    {
        bene = _locare(a, index, a->statuae.lucernae) && bene;
    }
    si (   a->conclave.petitio.oculus != CONCLAVE_OCULUS_PRIMUS
        && mundus_corpus_locare(&a->lusor.corpus, &a->lusor.forma,
               &persona, a->quadri))
    {
        bene = statua_locatae_addere(index, &persona) && bene;
    }
    (vacuum)statua_locatae_parare(index, a->sp);
    a->ad_lucem = ad_lucem;
    (vacuum)_lumen_curare(a);
    si (a->via != CONCLAVE_LUMEN_NULLUM)
    {
        (vacuum)conclave_lumen_accendere(a->lumen, &a->conclave, status,
            ad_lucem, a->claritas, &lux);
    }
    redde statua_locatae_scaenam_pingere(index, a->sp, &oculus,
        ZEPHYRUM,
        ZEPHYRUM, latitudo, altitudo, &lux, &a->numeri) && bene;
}

constans StatuaPictrixNumeri*
ambulator_conclave_numeri (
    constans AmbulatorConclave* a)
{
    redde &a->numeri;
}

StereometriaVector
ambulator_conclave_locus (
    constans AmbulatorConclave* a)
{
    redde stereometria_vector(a->lusor.corpus.x, a->lusor.corpus.y,
        a->lusor.corpus.z);
}

f32
ambulator_conclave_gyrus (
    constans AmbulatorConclave* a)
{
    redde a->lusor.oculi_gyrus;
}

vacuum
ambulator_conclave_ianua (
    constans AmbulatorConclave* a,
                           f32* x,
                           f32* z)
{
    /* paries ianuae in z 0 */
    *x = (f32)a->conclave.petitio.ianua.x / UNITAS;
    *z = 1.0f;
}
