/* <portabile/> probationibus sub glibc probata 2026-08-03 */
#include "piscina.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#ifndef PISCINA_DEBUG
#define PISCINA_DEBUG FALSUM /* Muta ad VERUM pro imprimere debugging,
                              * vel -DPISCINA_DEBUG=1 in linea compilandi */
#endif

/* VENENUM (modus probandi, -DPISCINA_VENENUM=1): piscina_reficere
 * octetos liberatos PISCINA_OCTETUS_VENENI implet. Sine eo memoria
 * post refectionem valores veteres servat, et valor qui refectionem
 * superstat (vitium vitae) recte legi videtur - recensio polynomium-II
 * duo talia vitia plantata invenit quae suita ordinaria non videbat.
 * Porta: tools/venenum_probare.sh. */
#ifndef PISCINA_VENENUM
#define PISCINA_VENENUM FALSUM
#endif
#define PISCINA_OCTETUS_VENENI 0xA5


/* ===========================================================
 * Structura Alvei - allocatio singularis
 * =========================================================== */

nomen structura Alveus {
              vacuum* buffer;
      memoriae_index  capacitas;
      memoriae_index  offset;
    structura Alveus* sequens;
} Alveus;


/* ===========================================================
 * Structura Piscinae - regit alveos multiples
 * =========================================================== */

structura Piscina {
            Alveus* primus;
            Alveus* nunc;
    memoriae_index  mensura_alvei_initia;
         character* titulus;
               b32  est_dynamicum;
        memoriae_index  maximus_usus;
    memoriae_index  usus_currens;           /* summa offsetuum, incrementalis */
    memoriae_index  numerus_allocationum;   /* historia, numquam minuitur */
};


/* ===========================================================
 * ADIUTORES INTERNI
 * =========================================================== */

#define MEMORIAE_INDEX_MAXIMUS \
    ((memoriae_index)~(memoriae_index)ZEPHYRUM)

/* Sedes allocationis in alveo: offset ad ordinationem promotus
 * (*ordinatus) et finis allocationis (*necessaria). FALSUM si
 * ordinatio nulla aut summa circumiret (parcum …1Q6158) - vocans ut
 * defectum tractat, nihil mutatum. Probatio per spatium RELIQUUM
 * (a > MAXIMUS - b), numquam per summam: summa insignata tacite
 * circumit et 'capit' falso dicit (offset retro, allocatio proxima
 * vivam superponebat). */
interior b32
_sedem_computare (
    memoriae_index  offset,
    memoriae_index  ordinatio,
    memoriae_index  mensura,
    memoriae_index* ordinatus,
    memoriae_index* necessaria)
{
    memoriae_index promotus;

    si (   ordinatio == ZEPHYRUM
        || ordinatio - I > MEMORIAE_INDEX_MAXIMUS - offset)
    {
        redde FALSUM;
    }
    promotus = offset + (ordinatio - I);
    promotus -= promotus % ordinatio;
    si (mensura > MEMORIAE_INDEX_MAXIMUS - promotus)
    {
        redde FALSUM;
    }
    *ordinatus   = promotus;
    *necessaria  = promotus + mensura;
    redde VERUM;
}

interior vacuum
_debug_imprimere (
    constans character* piscinae_titulum,
    constans character* operatio,
        memoriae_index  mensura)
{
    si (PISCINA_DEBUG)
    {
        imprimere("[PISCINA %s] %s: %lu bytes\n", piscinae_titulum,
                  operatio, (insignatus longus)mensura);
    }
}


/* ===========================================================
 * REGIO ALVEI
 * =========================================================== */

interior Alveus*
_alveus_nova (
    memoriae_index capacitas)
{
    Alveus* alveus = (Alveus*)memoriae_allocare(magnitudo(Alveus));
    si (!alveus) redde NIHIL;

    alveus->buffer = memoriae_allocare(capacitas);
    si (!alveus->buffer)
    {
        liberare(alveus);
        redde NIHIL;
    }

    alveus->capacitas  = capacitas;
    alveus->offset     = ZEPHYRUM;
    alveus->sequens    = NIHIL;

    redde alveus;
}

interior vacuum
_alveus_destruere (
        Alveus* alveus)
{
    si (!alveus) redde;

    si (alveus->buffer) liberare(alveus->buffer);
    liberare(alveus);
}

interior vacuum
_catena_alveus_destruere (
        Alveus* alveus)
{
    dum (alveus)
    {
        Alveus* sequens_temporalis = alveus->sequens;
        _alveus_destruere(alveus);
        alveus = sequens_temporalis;
    }
}

interior vacuum
_catena_alveus_vacare (
        Alveus* alveus)
{
    dum (alveus)
    {
        memset(alveus->buffer, ZEPHYRUM, alveus->capacitas);
        alveus->offset  = ZEPHYRUM;
        alveus          = alveus->sequens;
    }
}


/* ===========================================================
 * ALLOCATIO FUNDAMENTALIS LOGICA
 * =========================================================== */

/* petitio quae circumiret (aut ordinatio nulla): ut defectus -
 * fatalis exit, conari NIHIL; piscina intacta */
interior vacuum*
_exundatio (
    constans Piscina* piscina,
      memoriae_index  mensura,
                 b32  fatalis)
{
    si (fatalis)
    {
        imprimere("ALLOCATIO PISCINAE FRACTA: %s (exundatio: mensura"
                  " %lu aut ordinatio nulla)\n",
                  piscina->titulus ? piscina->titulus : "nemo",
                  (insignatus longus)mensura);
        exire(I);
    }
    redde NIHIL;
}

/* VIA TARDA: semantica tota (alvei sequentes, alveus novus, exundatio,
 * refutatio). Extra lineam (noinline) ut via rapida infra parva maneat
 * et in vocatores inseratur. */
#if defined(__clang__) || defined(__GNUC__)
/* <tolera codex="EXTENSIO_COMPILATORIS" (>noinline, custodia GNU */
#define PISCINA_TARDA_GENUS __attribute__((noinline)) vacuum*
#else
#define PISCINA_TARDA_GENUS vacuum*
#endif
/* Macro genus reditus portat, numquam VACUA (probatio_silva_canon_
 * corpus asserit corpus nullam invocationem ZERO lexematum ferre -
 * silva ramum non-GNU legit); 'interior' visibile manet (amalgamator
 * 'static' addit functionibus sine eo). */
interior PISCINA_TARDA_GENUS
_allocare_tarde (
               Piscina* piscina,
        memoriae_index  mensura,
        memoriae_index  ordinatio,
                   b32  fatalis)
{
        memoriae_index  ordinatus_offset;
        memoriae_index  necessaria;
                vacuum* ptr;

    si (!piscina || mensura == ZEPHYRUM) redde NIHIL;

    si (!_sedem_computare(piscina->nunc->offset, ordinatio, mensura,
        &ordinatus_offset, &necessaria))
    {
        redde _exundatio(piscina, mensura, fatalis);
    }

    /* Si allocatio in alveum nunc non capit, invenire vel generare alveum novum */
    dum (necessaria > piscina->nunc->capacitas)
    {
        si (piscina->nunc->sequens)
        {
            /* Transire ad alveum sequentem */
            piscina->nunc = piscina->nunc->sequens;
            si (!_sedem_computare(piscina->nunc->offset, ordinatio,
                mensura, &ordinatus_offset, &necessaria))
            {
                redde _exundatio(piscina, mensura, fatalis);
            }
        }
        alioquin si (piscina->est_dynamicum)
        {
            Alveus* alveus_novum;

            /* Generare alveum novum: alveus n-tus n bases capit, ne
             * piscina magna alveos innumeros habeat (reficere omnes
             * percurrit) */
            memoriae_index numerus = piscina_numerus_alveorum(piscina)
                + I;
            memoriae_index capacitas_nova =
                piscina->mensura_alvei_initia
                    > MEMORIAE_INDEX_MAXIMUS / numerus
                ? piscina->mensura_alvei_initia
                : piscina->mensura_alvei_initia * numerus;

            /* Petitio maior: alveus ad mensuram petitionis
             * (+ basis), BASIS INTACTA. Olim basis ad hanc mensuram
             * ratchetabatur et numquam decrescebat: lib/stml.c alvei
             * 1, 2, 3, 6, 9, 18, 27, 54 MB, ultimo 54 MB VII tenente -
             * XXXIX% otiosum (RP §6, 2026-09-02).
             * Alveus novus VACUUS est: petitio sola capienda, non
             * 'necessaria', quae offset alvei PLENI continet: olim
             * crescebant alvei hoc casu, sed post allocationem magnam
             * etiam minima alveum aeque magnum petebat (2026-12-31:
             * statua III MB, alveus sequens III MB otiosus). */
            si (mensura > capacitas_nova)
            {
                /* mensura + basis circumiret: petitio numquam
                 * satisfieri potest - refutatur ANTE malloc (olim
                 * alveus minimus et gyrus sine fine; sub ASan malloc
                 * immanis abortat) */
                si (   mensura > MEMORIAE_INDEX_MAXIMUS
                                 - piscina->mensura_alvei_initia)
                {
                    redde _exundatio(piscina, mensura, fatalis);
                }
                capacitas_nova = mensura
                    + piscina->mensura_alvei_initia;
            }

            alveus_novum = _alveus_nova(capacitas_nova);
            si (!alveus_novum)
            {
                si (fatalis)
                {
                    imprimere("CREATIO ALVEI FRACTA: %s\n",
                              piscina->titulus ? piscina->titulus : "nemo");
                    exire(I);
                }
                redde NIHIL;
            }

            piscina->nunc->sequens  = alveus_novum;
            piscina->nunc           = alveus_novum;

            /* alveus novus vacuus: sedes prima 0 est, capacitas >=
             * mensura, ergo sedes semper computatur et capit */
            (vacuum)_sedem_computare(piscina->nunc->offset, ordinatio,
                mensura, &ordinatus_offset, &necessaria);

            _debug_imprimere(
                    piscina->titulus ? piscina->titulus : "nemo",
                    "alveus_novum",
                    capacitas_nova);
        }
        alioquin
        {
            /* Non dynamicum et nulli alvei reliqui */
            si (fatalis)
            {
                imprimere("ALLOCATIO PISCINAE FRACTA: %s (indigentia %lu)\n",
                          piscina->titulus ? piscina->titulus : "nemo",
                          (insignatus longus)necessaria);
                exire(I);
            }
            redde NIHIL;
        }
    }


        /* Allocare ex alveo nunc. Apex INCREMENTALITER (2026-09-02): olim
     * omnes alvei per allocationem percurrebantur (I.II M allocationes
     * x XVII alvei in lib/stml.c = XIII% foliorum profili); summa
     * offsetuum mutatur solum hic (delta), in vacare (nihil) et in
     * reficere (recomputata semel). */
    ptr = (character*)(piscina->nunc->buffer) + ordinatus_offset;
    piscina->usus_currens += necessaria - piscina->nunc->offset;
    piscina->nunc->offset = necessaria;
    si (piscina->usus_currens > piscina->maximus_usus)
    {
        piscina->maximus_usus = piscina->usus_currens;
    }
    piscina->numerus_allocationum += I;

    _debug_imprimere(piscina->titulus ? piscina->titulus : "nemo",
        "allocare", mensura);

    redde ptr;
}

/* VIA RAPIDA (budget B1 C2, 2026-10-28): alveus nunc capit et
 * ordinatio potentia binaria (omnes vocantes domus) - larva pro
 * divisione (olim udiv per allocationem), prologus parvus (via tarda
 * extra lineam). Eadem semantica: promotus = offset ad ordinationem;
 * probationes circuitus explicitae (promotus >= offset, necessaria >=
 * promotus). Circuitus, alveus plenus aut PISCINA_DEBUG -> via tarda,
 * quae refutat aut alveum novum generat. Rationes (usus_currens,
 * maximus_usus, numerus_allocationum) eaedem: aurum computi
 * immutatum. 10.4 -> 4.0 ns per allocationem. */
interior vacuum*
_allocare_interna (
               Piscina* piscina,
        memoriae_index  mensura,
        memoriae_index  ordinatio,
                   b32  fatalis)
{
            Alveus* alveus;
    memoriae_index  promotus;
    memoriae_index  necessaria;

    si (   !PISCINA_DEBUG && piscina != NIHIL && mensura != ZEPHYRUM
        && ordinatio                     != ZEPHYRUM
        && (ordinatio & (ordinatio - I)) == ZEPHYRUM)
    {
        alveus = piscina->nunc;
        promotus = (alveus->offset + (ordinatio - I)) & ~(ordinatio
            - I);
        necessaria = promotus + mensura;
        si (   promotus   >= alveus->offset
            && necessaria >= promotus
            && necessaria <= alveus->capacitas)
        {
            piscina->usus_currens  += necessaria - alveus->offset;
            alveus->offset         = necessaria;
            si (piscina->usus_currens > piscina->maximus_usus)
            {
                piscina->maximus_usus = piscina->usus_currens;
            }
            piscina->numerus_allocationum += I;
            redde (character*)(alveus->buffer) + promotus;
        }
    }
    redde _allocare_tarde(piscina, mensura, ordinatio, fatalis);
}


/* ===========================================================
 * GENERATIO
 * =========================================================== */

Piscina*
piscina_generare_dynamicum (
    constans character* piscinae_titulum,
        memoriae_index  mensura_alvei_initia)
{
    Alveus* alveus_primus;

    Piscina* piscina = (Piscina*)memoriae_allocare(magnitudo(Piscina));
    si (!piscina) redde NIHIL;

    alveus_primus = _alveus_nova(mensura_alvei_initia);
    si (!alveus_primus)
    {
        liberare(piscina);
        redde NIHIL;
    }

    piscina->primus                = alveus_primus;
    piscina->nunc                  = alveus_primus;
    piscina->mensura_alvei_initia  = mensura_alvei_initia;
        piscina->est_dynamicum     = VERUM;
    piscina->maximus_usus          = ZEPHYRUM;
    piscina->usus_currens          = ZEPHYRUM;
    piscina->numerus_allocationum  = ZEPHYRUM;

    si (piscinae_titulum)
    {
        memoriae_index mensura_tituli = strlen(piscinae_titulum);
        piscina->titulus = (character*)memoriae_allocare(mensura_tituli
            + I);

        si (piscina->titulus)
        {
            strcpy(piscina->titulus, piscinae_titulum);
        }
        alioquin
        {
            piscina->titulus = NIHIL;
        }
    }
    alioquin
    {
        piscina->titulus = NIHIL;
    }

    redde piscina;
}

Piscina*
piscina_generare_certae_magnitudinis (
    constans character* piscinae_titulum,
        memoriae_index  mensura_buffer)
{
    Alveus* alveus_primus;

    Piscina* piscina = (Piscina*)memoriae_allocare(magnitudo(Piscina));
    si (!piscina) redde NIHIL;

    alveus_primus = _alveus_nova(mensura_buffer);
    si (!alveus_primus)
    {
        liberare(piscina);
        redde NIHIL;
    }

    piscina->primus                = alveus_primus;
    piscina->nunc                  = alveus_primus;
    piscina->mensura_alvei_initia  = mensura_buffer;
        piscina->est_dynamicum     = FALSUM;
    piscina->numerus_allocationum  = ZEPHYRUM;
    piscina->maximus_usus          = ZEPHYRUM;
    piscina->usus_currens          = ZEPHYRUM;

    si (piscinae_titulum)
    {
        memoriae_index mensura_tituli = strlen(piscinae_titulum);
        piscina->titulus = (character*)memoriae_allocare(mensura_tituli
            + I);
        si (piscina->titulus)
        {
            strcpy(piscina->titulus, piscinae_titulum);
        }
        alioquin
        {
            piscina->titulus = NIHIL;
        }
    }
    alioquin
    {
        piscina->titulus = NIHIL;
    }

    redde piscina;
}


/* ===========================================================
 * DESTRUCTIO
 * =========================================================== */

vacuum
piscina_destruere (
        Piscina* piscina)
{
    si (!piscina) redde;

    si (piscina->primus) _catena_alveus_destruere(piscina->primus);
    si (piscina->titulus) liberare(piscina->titulus);

    liberare(piscina);
}


/* ===========================================================
 * ALLOCATIO - EXITIUM SI DEFECIT
 * =========================================================== */

vacuum*
piscina_allocare (
           Piscina* piscina,
    memoriae_index  mensura)
{
    redde _allocare_interna(piscina, mensura,
        PISCINA_ORDINATIO_ORDINARIA, VERUM);
}

vacuum*
piscina_allocare_ordinatum (
           Piscina* piscina,
    memoriae_index  mensura,
    memoriae_index  ordinatio)
{
    redde _allocare_interna(piscina, mensura, ordinatio, VERUM);
}


/* ===========================================================
 * ALLOCATIO - REDDE NIHIL SI DEFECIT
 * =========================================================== */

vacuum*
piscina_conari_allocare (
           Piscina* piscina,
    memoriae_index  mensura)
{
    redde _allocare_interna(piscina, mensura,
        PISCINA_ORDINATIO_ORDINARIA, FALSUM);
}

vacuum*
piscina_conari_allocare_ordinatum (
           Piscina* piscina,
    memoriae_index  mensura,
    memoriae_index  ordinatio)
{
    redde _allocare_interna(piscina, mensura, ordinatio, FALSUM);
}


/* ==================================================
 * AMPLIATIO (2026-10-21) - vide caput
 * ================================================== */

interior vacuum
_usum_augere (
           Piscina* piscina,
    memoriae_index  incrementum)
{
    piscina->usus_currens += incrementum;
    si (piscina->usus_currens > piscina->maximus_usus)
    {
        piscina->maximus_usus = piscina->usus_currens;
    }
}

vacuum*
piscina_conari_ampliare (
           Piscina* piscina,
            vacuum* datum,
    memoriae_index  mensura_vetus,
    memoriae_index  mensura_nova)
{
            Alveus* alveus;
    memoriae_index  incrementum;
            vacuum* buffer_novum;

    si (   !piscina || !piscina->nunc || !datum
        || mensura_nova < mensura_vetus)
    {
        redde NIHIL;
    }
    alveus       = piscina->nunc;
    incrementum  = mensura_nova - mensura_vetus;

    /* ULTIMA alvei currentis? (aequalitas monstratorum tantum) */
    si ((i8*)datum + mensura_vetus != (i8*)alveus->buffer
        + alveus->offset)
    {
        redde NIHIL;
    }

    /* I. in loco */
    si (incrementum <= alveus->capacitas - alveus->offset)
    {
        alveus->offset += incrementum;
        _usum_augere(piscina, incrementum);
        redde datum;
    }

    /* II. SOLA alvei: nemo alius in eum monstrat, ergo alveus ipse
     * moveri potest. Piscina certae magnitudinis numquam crescit. */
    si (!piscina->est_dynamicum || datum != alveus->buffer)
    {
        redde NIHIL;
    }
    si (PISCINA_VENENUM)
    {
        /* semper movere, vetus veneno implere: spectatio pendens
         * venenum legit, non contenta vetera quae recte viderentur */
        buffer_novum = memoriae_allocare(mensura_nova);
        si (!buffer_novum)
        {
            redde NIHIL;
        }
        memcpy(buffer_novum, alveus->buffer, mensura_vetus);
        memset(alveus->buffer, PISCINA_OCTETUS_VENENI,
            alveus->capacitas);
        liberare(alveus->buffer);
    }
    alioquin
    {
        buffer_novum = realloc(alveus->buffer, mensura_nova);
        si (!buffer_novum)
        {
            redde NIHIL;
        }
    }
    alveus->buffer     = buffer_novum;
    alveus->capacitas  = mensura_nova;
    alveus->offset     = mensura_nova;
    _usum_augere(piscina, incrementum);
    _debug_imprimere(piscina->titulus ? piscina->titulus : "nemo",
        "ampliare (alveus motus)", mensura_nova);
    redde buffer_novum;
}


/* ===========================================================
 * CYCLUS VITAE
 * =========================================================== */

vacuum
piscina_vacare (
        Piscina* piscina)
{
        si (!piscina) redde;
    _catena_alveus_vacare(piscina->primus);
    piscina->nunc          = piscina->primus;
    piscina->usus_currens  = ZEPHYRUM;
    _debug_imprimere(piscina->titulus ? piscina->titulus : "nemo",
        "vacare", ZEPHYRUM);
}


/* ===========================================================
 * QUAESTIO
 * =========================================================== */

memoriae_index
piscina_summa_usus (
        constans Piscina* piscina)
{
    constans Alveus* b;
     memoriae_index  summa;

    si (!piscina) redde ZEPHYRUM;

    summa = ZEPHYRUM;
    per (b = piscina->primus; b; b = b->sequens)
    {
        summa += b->offset;
    }
    redde summa;
}

memoriae_index
piscina_summa_inutilis_allocatus (
        constans Piscina* piscina)
{
    constans Alveus* b;
     memoriae_index  reliqua;

    si (!piscina) redde ZEPHYRUM;

    reliqua = ZEPHYRUM;
    per (b = piscina->primus; b; b = b->sequens)
    {
        reliqua += (b->capacitas - b->offset);
    }
    redde reliqua;
}

memoriae_index
piscina_reliqua_antequam_cresca_alvei (
        constans Piscina* piscina)
{
    si (!piscina || !piscina->nunc) redde ZEPHYRUM;
    redde piscina->nunc->capacitas - piscina->nunc->offset;
}

memoriae_index
piscina_summa_apex_usus (
        constans Piscina* piscina)
{
    redde piscina ? piscina->maximus_usus : ZEPHYRUM;
}

memoriae_index
piscina_numerus_alveorum (
        constans Piscina* piscina)
{
    constans Alveus* b;
     memoriae_index  numerus;

    si (!piscina) redde ZEPHYRUM;

    numerus = ZEPHYRUM;
    per (b = piscina->primus; b; b = b->sequens)
    {
        numerus += I;
    }
    redde numerus;
}

memoriae_index
piscina_numerus_allocationum (
        constans Piscina* piscina)
{
    redde piscina ? piscina->numerus_allocationum : ZEPHYRUM;
}


/* ===========================================================
 * NOTATIO - MARK/RESET PATTERN
 * =========================================================== */

PiscinaNotatio
piscina_notare (
        Piscina* piscina)
{
    PiscinaNotatio notatio;

    si (!piscina)
    {
        notatio.alveus_nunc  = NIHIL;
        notatio.positus      = ZEPHYRUM;
        redde notatio;
    }

    notatio.alveus_nunc  = piscina->nunc;
    notatio.positus      = piscina->nunc->offset;

    _debug_imprimere(
            piscina->titulus ? piscina->titulus : "nemo",
            "notare",
            notatio.positus);

    redde notatio;
}

vacuum
piscina_reficere (
               Piscina* piscina,
        PiscinaNotatio  notatio)
{
    Alveus* alveus_notatus;
    Alveus* alveus_iter;

    si (!piscina || !notatio.alveus_nunc) redde;

    alveus_notatus = (Alveus*)notatio.alveus_nunc;

    si (PISCINA_VENENUM)
    {
        /* octeti liberati: pars alvei notati post positum, et alvei
         * sequentes toti (usque ad offset suum) */
        si (alveus_notatus->offset > notatio.positus)
        {
            memset((i8*)alveus_notatus->buffer + notatio.positus,
                PISCINA_OCTETUS_VENENI,
                alveus_notatus->offset - notatio.positus);
        }
        per (alveus_iter = alveus_notatus->sequens; alveus_iter;
             alveus_iter = alveus_iter->sequens)
        {
            memset(alveus_iter->buffer, PISCINA_OCTETUS_VENENI,
                alveus_iter->offset);
        }
    }

    /* Reficere alveum notatum ad positionem notatam */
    alveus_notatus->offset = notatio.positus;

    /* Vacare omnes alveos post alveum notatum */
    per (alveus_iter =
        alveus_notatus->sequens; alveus_iter; alveus_iter =
        alveus_iter->sequens)
    {
        alveus_iter->offset = ZEPHYRUM;
    }

        /* Reficere piscina->nunc ad alveum notatum; summa offsetuum
     * recomputata SEMEL (alvei ante notatum offsetus servant) */
    piscina->nunc          = alveus_notatus;
    piscina->usus_currens  = ZEPHYRUM;
    per (alveus_iter = piscina->primus; alveus_iter;
         alveus_iter = alveus_iter->sequens)
    {
        piscina->usus_currens += alveus_iter->offset;
    }

    _debug_imprimere(
            piscina->titulus ? piscina->titulus : "nemo",
            "reficere",
            notatio.positus);
}

b32
piscina_potesne_allocare (
        constans Piscina* piscina,
          memoriae_index  mensura)
{
    memoriae_index reliqua;

    si (!piscina || !piscina->nunc) redde FALSUM;

    reliqua = piscina->nunc->capacitas - piscina->nunc->offset;

    /* Pro piscinis dynamicis, semper possibile (crescet) */
    si (piscina->est_dynamicum) redde VERUM;

    /* Pro piscinis certae magnitudinis, verificare spatium */
    redde mensura <= reliqua ? VERUM : FALSUM;
}
