/* arca_phrasis.c - phrasis recuperationis et anulus sub ea (vide
 * include/arca_phrasis.h)
 *
 * Nihil hic in errores aut acta scribit. Capsae quae phrasim, clavem
 * aut textum anuli tenuerunt ante reditum delentur. */
#include "arca_phrasis.h"
#include "arca_forma.h"
#include "argon2id.h"
#include "moneta.h"
#include "sigillum.h"

#include <string.h>

#define CROCKFORD        "0123456789ABCDEFGHJKMNPQRSTVWXYZ"
#define TITULUS_PHRASIS  "arca/phrasis/1:"
#define SIGNA            VIII
#define VERBA            V
#define VERBUM_MAXIMUM   VIII
#define SCRIPTA_MAXIMA   CCLVI    /* phrasis scripta longior recusatur */

#define LOCUS_SALIS      XVI
#define LOCUS_MEMORIAE   XLVIII
#define LOCUS_TRANSITUS  LII
#define LOCUS_LANARUM    LVI
#define LOCUS_VERSIONIS  LX
#define LOCUS_RESERVATI  LXIV


/* ==================================================
 * auxilia
 * ================================================== */

interior vacuum
_ordo_magnus_scribere (
     i8* exitus,
    i32  valor)
{
    exitus[0] = (i8)((valor >> XXIV) & 0xff);
    exitus[1] = (i8)((valor >> XVI) & 0xff);
    exitus[2] = (i8)((valor >> VIII) & 0xff);
    exitus[3] = (i8)(valor & 0xff);
}

interior i32
_ordo_magnus_legere (
    constans i8* o)
{
    redde ((i32)o[0] << XXIV) | ((i32)o[1] << XVI) | ((i32)o[2] << VIII)
        | (i32)o[3];
}

interior b32
_spatium (
    character c)
{
    redde c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

/* signum probationis super "septem verba" (canonica sine signo
 * VIII): CROCKFORD[octetus primus SHA-256 & 31] */
interior character
_signum_probationis (
    constans character* septem,
    constans character* verba)
{
    character nuntius[C];
     Sigillum s;
          i32 n   = ZEPHYRUM;
          i32 vn  = (i32)strlen(verba);

    memcpy(nuntius, TITULUS_PHRASIS, strlen(TITULUS_PHRASIS));
    n += (i32)strlen(TITULUS_PHRASIS);
    memcpy(nuntius + n, septem, SIGNA - I);
    n             += SIGNA - I;
    nuntius[n++]  = ' ';
    memcpy(nuntius + n, verba, (size_t)vn);
    n += vn;
    s = sigillum_computare(nuntius, (memoriae_index)n);
    memset(nuntius, ZEPHYRUM, magnitudo(nuntius));
    redde CROCKFORD[s.octeti[0] & 0x1f];
}

/* verbum scriptum (minusculum, n signa) -> index in ARCA_VERBA; -I
 * si brevius III, longius, ignotum aut non praefixum verbi */
interior s32
_verbum_quaerere (
    constans character* scriptum,
                   i32  n)
{
    i32 k;

    si (n < III || n > VERBUM_MAXIMUM)
    {
        redde -I;
    }
    per (k = ZEPHYRUM; k < ARCA_VERBA_NUMERUS; k++)
    {
        constans character* v = ARCA_VERBA[k];

        si (   strlen(v)                      >= (size_t)n
            && memcmp(v, scriptum, (size_t)n) == ZEPHYRUM)
        {
            redde (s32)k;
        }
    }
    redde -I;
}


/* ==================================================
 * phrasis
 * ================================================== */

vacuum
arca_phrasim_ex_octetis (
    constans i8* octeti,
      character* exitus)
{
    character verba[ARCA_PHRASIS_MENSURA];
          i64 v = ZEPHYRUM;
          i32 k;
          i32 n = ZEPHYRUM;

    per (k = ZEPHYRUM; k < V; k++)
    {
        v = (v << VIII) | (i64)octeti[k];
    }
    /* XXXV bit summi quadraginta: V bit singula */
    per (k = ZEPHYRUM; k < SIGNA - I; k++)
    {
        exitus[k] = CROCKFORD[(integer)((v >> (XXXV - V * k)) & 0x1f)];
    }
    per (k = ZEPHYRUM; k < VERBA; k++)
    {
        constans character* w          = ARCA_VERBA[octeti[V + k]];
                       i32  longitudo  = (i32)strlen(w);

        si (k > ZEPHYRUM)
        {
            verba[n++] = ' ';
        }
        memcpy(verba + n, w, (size_t)longitudo);
        n += longitudo;
    }
    verba[n]           = '\0';
    exitus[SIGNA - I]  = _signum_probationis(exitus, verba);
    exitus[SIGNA]      = ' ';
    memcpy(exitus + SIGNA + I, verba, (size_t)n + I);
    memset(verba, ZEPHYRUM, magnitudo(verba));
}

b32
arca_phrasim_generare (
    character* exitus)
{
    i8 octeti[ARCA_PHRASIS_OCTETI];

    si (!exitus)
    {
        redde FALSUM;
    }
    exitus[0] = '\0';
    si (!moneta_octeti_fortuiti(octeti, ARCA_PHRASIS_OCTETI))
    {
        redde FALSUM;
    }
    arca_phrasim_ex_octetis(octeti, exitus);
    memset(octeti, ZEPHYRUM, magnitudo(octeti));
    redde VERUM;
}

b32
arca_phrasim_normare (
       chorda  scripta,
    character* exitus)
{
    character canonica[ARCA_PHRASIS_MENSURA];
          i32 locus  = ZEPHYRUM;
          i32 n      = ZEPHYRUM;      /* in canonica */
          i32 signa  = ZEPHYRUM;
          i32 verba  = ZEPHYRUM;
          b32 bene   = FALSUM;

    si (!exitus)
    {
        redde FALSUM;
    }
    exitus[0] = '\0';
    si (!scripta.datum || scripta.mensura > SCRIPTA_MAXIMA)
    {
        redde FALSUM;
    }
    /* VIII signa: spatia et lineolae neglecta, O -> 0, I L -> 1 */
    dum (signa < SIGNA && locus < (i32)scripta.mensura)
    {
        character c = (character)scripta.datum[locus++];

        si (_spatium(c) || c == '-')
        {
            perge;
        }
        si (c >= 'a' && c <= 'z')
        {
            c = (character)(c - 'a' + 'A');
        }
        si (c == 'O')
        {
            c = '0';
        }
        si (c == 'I' || c == 'L')
        {
            c = '1';
        }
        si (c == '\0' || !strchr(CROCKFORD, (integer)c))
        {
            salta finis;
        }
        canonica[n++] = c;
        signa++;
    }
    si (signa != SIGNA)
    {
        salta finis;
    }
    /* V verba spatiis separata; nihil aliud */
    dum (locus < (i32)scripta.mensura)
    {
        character verbum[VERBUM_MAXIMUM + I];
              i32 vn = ZEPHYRUM;
              s32 index;
              i32 longitudo;

        si (_spatium((character)scripta.datum[locus]))
        {
            locus++;
            perge;
        }
        dum (   locus < (i32)scripta.mensura
             && !_spatium((character)scripta.datum[locus]))
        {
            character c = (character)scripta.datum[locus++];

            si (c >= 'A' && c <= 'Z')
            {
                c = (character)(c - 'A' + 'a');
            }
            si (c < 'a' || c > 'z' || vn >= VERBUM_MAXIMUM)
            {
                salta finis;
            }
            verbum[vn++] = c;
        }
        index = _verbum_quaerere(verbum, vn);
        si (index < ZEPHYRUM || verba >= VERBA)
        {
            salta finis;
        }
        longitudo      = (i32)strlen(ARCA_VERBA[index]);
        canonica[n++]  = ' ';
        memcpy(canonica + n, ARCA_VERBA[index], (size_t)longitudo);
        n += longitudo;
        verba++;
    }
    si (verba != VERBA)
    {
        salta finis;
    }
    canonica[n] = '\0';
    si (_signum_probationis(canonica, canonica + SIGNA + I)
        != canonica[SIGNA - I])
    {
        salta finis;
    }
    memcpy(exitus, canonica, (size_t)n + I);
    bene = VERUM;

finis:
    memset(canonica, ZEPHYRUM, magnitudo(canonica));
    redde bene;
}

/* canonica EXACTE canonica? (normata sibi aequalis) */
interior b32
_canonica_vera (
    constans character* canonica)
{
    character normata[ARCA_PHRASIS_MENSURA];
       chorda scripta;
          b32 bene;

    si (!canonica || strlen(canonica) >= ARCA_PHRASIS_MENSURA)
    {
        redde FALSUM;
    }
    scripta.mensura  = (i32)strlen(canonica);
    memcpy(normata, canonica, (size_t)scripta.mensura + I);
    scripta.datum    = (i8*)normata;
    {
        character exitus[ARCA_PHRASIS_MENSURA];

        bene = arca_phrasim_normare(scripta, exitus)
            && strcmp(exitus, canonica) == ZEPHYRUM;
        memset(exitus, ZEPHYRUM, magnitudo(exitus));
    }
    memset(normata, ZEPHYRUM, magnitudo(normata));
    redde bene;
}

chorda
arca_phrasim_monstrare (
    constans character* canonica,
               Piscina* piscina)
{
    chorda exitus;
       i32 n;

    exitus.datum    = NIHIL;
    exitus.mensura  = ZEPHYRUM;
    si (!piscina || !_canonica_vera(canonica))
    {
        redde exitus;
    }
    n = (i32)strlen(canonica);
    exitus.datum = (i8*)piscina_allocare(piscina,
        (memoriae_index)(n + II));
    si (!exitus.datum)
    {
        redde exitus;
    }
    memcpy(exitus.datum, canonica, IV);
    exitus.datum[IV] = '-';
    memcpy(exitus.datum + V, canonica + IV, (size_t)(n - IV));
    exitus.mensura = n + I;
    redde exitus;
}


/* ==================================================
 * anulus sub phrasi
 * ================================================== */

interior b32
_parametri_boni (
    i32 memoria,
    i32 transitus,
    i32 lanae)
{
    redde memoria >= ARCA_ARGON2ID_MEMORIA_MINIMA
        && memoria <= ARCA_ARGON2ID_MEMORIA_MAXIMA
        && transitus >= I && transitus <= ARCA_ARGON2ID_TRANSITUS_MAXIMI
        && lanae >= I && lanae <= ARCA_ARGON2ID_LANAE_MAXIMAE;
}

/* clavis obiecti ex phrasi canonica et sale */
interior b32
_clavem_derivare (
    constans character* canonica,
           constans i8* sal,
                   i32  memoria,
                   i32  transitus,
                   i32  lanae,
                    i8* clavis,
               Piscina* piscina)
{
    Argon2idParametri par;

    memset(&par, ZEPHYRUM, magnitudo(par));
    par.t_cost      = transitus;
    par.m_cost_kib  = memoria;
    par.lanae       = lanae;
    par.longitudo   = ARCA_CLAVIS;
    redde argon2id_computare(&par, (constans i8*)canonica,
        (i32)strlen(canonica), sal, ARCA_SAL_MENSURA, clavis, piscina);
}

chorda
arca_anulum_sigillare_cum (
    constans ArcaAnulus* anulus,
     constans character* canonica,
            constans i8* sal,
                    i32  memoria,
                    i32  transitus,
                    i32  lanae,
                    i32  versio,
                Piscina* piscina)
{
       chorda  exitus;
       chorda  textus;
    ArcaRivus  rivus;
           i8  clavis[ARCA_CLAVIS];
           i8* capsa;
          i32  scripta;

    exitus.datum    = NIHIL;
    exitus.mensura  = ZEPHYRUM;
    si (   !piscina || !sal || !_canonica_vera(canonica)
        || !_parametri_boni(memoria, transitus, lanae) || versio < I)
    {
        redde exitus;
    }
    textus = arca_anulum_scribere(anulus, piscina);
    si (textus.mensura == ZEPHYRUM)
    {
        redde exitus;
    }
    capsa = (i8*)piscina_allocare(piscina, (memoriae_index)(
        ARCA_CAPUT_MENSURA + textus.mensura + ARCA_SIGNUM));
    si (!capsa)
    {
        memset(textus.datum, ZEPHYRUM, (size_t)textus.mensura);
        redde exitus;
    }
    memset(capsa, ZEPHYRUM, ARCA_CAPUT_MENSURA);
    memcpy(capsa, "ARCA", IV);
    capsa[IV]  = I;
    capsa[V]   = (i8)ARCA_ANULUS;
    _ordo_magnus_scribere(capsa + XII, ARCA_FRUSTUM);
    memcpy(capsa + LOCUS_SALIS, sal, ARCA_SAL_MENSURA);
    _ordo_magnus_scribere(capsa + LOCUS_MEMORIAE, memoria);
    _ordo_magnus_scribere(capsa + LOCUS_TRANSITUS, transitus);
    _ordo_magnus_scribere(capsa + LOCUS_LANARUM, lanae);
    _ordo_magnus_scribere(capsa + LOCUS_VERSIONIS, versio);
    memcpy(capsa + ARCA_CAPUT_MENSURA, textus.datum,
        (size_t)textus.mensura);
    memset(textus.datum, ZEPHYRUM, (size_t)textus.mensura);
    arca_rivum_delere(&rivus);
    si (   !_clavem_derivare(canonica, sal, memoria, transitus,
               lanae, clavis, piscina)
        || !arca_rivum_clave_parare(&rivus, clavis, capsa))
    {
        memset(clavis, ZEPHYRUM, magnitudo(clavis));
        memset(capsa, ZEPHYRUM, (size_t)(ARCA_CAPUT_MENSURA
            + textus.mensura));
        redde exitus;
    }
    memset(clavis, ZEPHYRUM, magnitudo(clavis));
    scripta = arca_sigillare_frustum(&rivus, capsa + ARCA_CAPUT_MENSURA,
        (i32)textus.mensura, VERUM);
    arca_rivum_delere(&rivus);
    si (scripta == ZEPHYRUM)
    {
        memset(capsa, ZEPHYRUM, (size_t)(ARCA_CAPUT_MENSURA
            + textus.mensura));
        redde exitus;
    }
    exitus.datum    = capsa;
    exitus.mensura  = ARCA_CAPUT_MENSURA + scripta;
    redde exitus;
}

chorda
arca_anulum_sigillare (
    constans ArcaAnulus* anulus,
     constans character* canonica,
                    i32  versio,
                Piscina* piscina)
{
        i8 sal[ARCA_SAL_MENSURA];
    chorda exitus;

    exitus.datum    = NIHIL;
    exitus.mensura  = ZEPHYRUM;
    si (!moneta_octeti_fortuiti(sal, ARCA_SAL_MENSURA))
    {
        redde exitus;
    }
    redde arca_anulum_sigillare_cum(anulus, canonica, sal,
        ARCA_ARGON2ID_MEMORIA, ARCA_ARGON2ID_TRANSITUS,
        ARCA_ARGON2ID_LANAE, versio, piscina);
}

b32
arca_anulum_aperire (
        chorda  obiectum,
        chorda  scripta,
           i32  versio,
    ArcaAnulus* anulus,
       Piscina* piscina)
{
     character canonica[ARCA_PHRASIS_MENSURA];
            i8 capsa[ARCA_ANULUS_TEXTUS_MAXIMUS + ARCA_SIGNUM];
            i8 clavis[ARCA_CLAVIS];
     ArcaRivus rivus;
     ArcaGenus genus;
        chorda textus;
           i32 corpus;
           i32 memoria;
           i32 transitus;
           i32 lanae;
           i32 k;
           s32 plana;
           b32 bene = FALSUM;

    si (!anulus)
    {
        redde FALSUM;
    }
    arca_anulum_delere(anulus);
    /* I: caput et fines - nulla allocatio */
    si (   !piscina || !obiectum.datum
        || obiectum.mensura < ARCA_CAPUT_MENSURA + ARCA_SIGNUM + I
        || obiectum.mensura > ARCA_CAPUT_MENSURA
               + ARCA_ANULUS_TEXTUS_MAXIMUS + ARCA_SIGNUM
        || !arca_caput_inspicere(obiectum.datum, &genus, NIHIL)
        || genus != ARCA_ANULUS)
    {
        redde FALSUM;
    }
    per (k = LOCUS_RESERVATI; k < ARCA_CAPUT_MENSURA; k++)
    {
        si (obiectum.datum[k] != ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    memoria    = _ordo_magnus_legere(obiectum.datum + LOCUS_MEMORIAE);
    transitus  = _ordo_magnus_legere(obiectum.datum + LOCUS_TRANSITUS);
    lanae      = _ordo_magnus_legere(obiectum.datum + LOCUS_LANARUM);
    si (   !_parametri_boni(memoria, transitus, lanae) || versio < I
        || _ordo_magnus_legere(obiectum.datum + LOCUS_VERSIONIS)
               != versio)
    {
        redde FALSUM;
    }
    /* II: phrasis et signum probationis */
    si (!arca_phrasim_normare(scripta, canonica))
    {
        redde FALSUM;
    }
    /* III: Argon2id, deinde frustum unum */
    corpus = (i32)obiectum.mensura - ARCA_CAPUT_MENSURA;
    arca_rivum_delere(&rivus);
    si (   _clavem_derivare(canonica, obiectum.datum + LOCUS_SALIS,
               memoria, transitus, lanae, clavis, piscina)
        && arca_rivum_clave_parare(&rivus, clavis, obiectum.datum))
    {
        memcpy(capsa, obiectum.datum + ARCA_CAPUT_MENSURA,
            (size_t)corpus);
        plana = arca_aperire_frustum(&rivus, capsa, corpus, VERUM);
        si (plana > ZEPHYRUM && arca_aperire_finire(&rivus))
        {
            textus.datum    = capsa;
            textus.mensura  = (i32)plana;
            bene            = arca_anulum_legere(textus, anulus);
        }
    }
    arca_rivum_delere(&rivus);
    memset(clavis, ZEPHYRUM, magnitudo(clavis));
    memset(capsa, ZEPHYRUM, magnitudo(capsa));
    memset(canonica, ZEPHYRUM, magnitudo(canonica));
    si (!bene)
    {
        arca_anulum_delere(anulus);
    }
    redde bene;
}

i32
arca_anuli_versionem_legere (
    chorda obiectum)
{
    ArcaGenus genus;

    si (   !obiectum.datum || obiectum.mensura < ARCA_CAPUT_MENSURA
        || !arca_caput_inspicere(obiectum.datum, &genus, NIHIL)
        || genus != ARCA_ANULUS)
    {
        redde ZEPHYRUM;
    }
    redde _ordo_magnus_legere(obiectum.datum + LOCUS_VERSIONIS);
}
