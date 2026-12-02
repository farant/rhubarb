/* arca_forma.c - obiectum sigillatum arcae (vide include/arca_forma.h)
 *
 * Nihil hic in errores aut acta scribit. Claves in acervo ante
 * reditum delentur; rivus mortuus clavem non tenet. */
#include "arca_forma.h"
#include "aead.h"
#include "moneta.h"

#include <string.h>

#define FORMA             I
#define LOCUS_FORMAE      IV
#define LOCUS_GENERIS     V
#define LOCUS_MAGISTRAE   VIII
#define LOCUS_FRUSTI      XII
#define LOCUS_VECTORIS    XVI
#define LOCUS_CLAVIS      XXVIII
#define LOCUS_SIGNI       LX
#define CAPUT_COMMUNE     XVI     /* octeti 0..15: in aad involucri */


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

/* vector frusti: VII zephyri + index (IV) + ultimum (I) */
interior vacuum
_vector_frusti (
     i8* vector,
    i32  index,
    b32  ultimum)
{
    memset(vector, ZEPHYRUM, AEAD_VECTOR);
    _ordo_magnus_scribere(vector + VII, index);
    vector[XI] = (i8)(ultimum ? I : ZEPHYRUM);
}

/* aad involucri: caput[0..15] + titulus; mensura aut 0 si titulus
 * malus */
interior i32
_aad_involucri (
    constans i8* caput,
         chorda  titulus,
             i8* aad)
{
    si (   !titulus.datum || titulus.mensura < I
        || titulus.mensura > ARCA_TITULUS_MAXIMUS)
    {
        redde ZEPHYRUM;
    }
    memcpy(aad, caput, CAPUT_COMMUNE);
    memcpy(aad + CAPUT_COMMUNE, titulus.datum, (size_t)titulus.mensura);
    redde CAPUT_COMMUNE + (i32)titulus.mensura;
}

interior vacuum
_rivum_vivificare (
      ArcaRivus* rivus,
    constans i8* clavis,
    constans i8* caput)
{
    memcpy(rivus->clavis, clavis, ARCA_CLAVIS);
    memcpy(rivus->caput, caput, ARCA_CAPUT_MENSURA);
    rivus->index    = ZEPHYRUM;
    rivus->vivus    = VERUM;
    rivus->finitus  = FALSUM;
}


/* ==================================================
 * caput
 * ================================================== */

vacuum
arca_rivum_delere (
    ArcaRivus* rivus)
{
    si (rivus)
    {
        memset(rivus, ZEPHYRUM, magnitudo(*rivus));
    }
}

b32
arca_caput_inspicere (
    constans i8* caput,
      ArcaGenus* genus,
            i32* magistra)
{
    i32 g;
    i32 m;

    si (   !caput || caput[0] != 'A' || caput[1] != 'R'
        || caput[2] != 'C' || caput[3] != 'A'
        || caput[LOCUS_FORMAE] != FORMA
        || caput[VI] != ZEPHYRUM || caput[VII] != ZEPHYRUM
        || _ordo_magnus_legere(caput + LOCUS_FRUSTI) != ARCA_FRUSTUM)
    {
        redde FALSUM;
    }
    g = (i32)caput[LOCUS_GENERIS];
    m = _ordo_magnus_legere(caput + LOCUS_MAGISTRAE);
    si (g < (i32)ARCA_SEGMENTUM || g > (i32)ARCA_ANULUS)
    {
        redde FALSUM;
    }
    /* genera 1-3 magistram habent; genus 4 nullam */
    si ((g == (i32)ARCA_ANULUS) != (m == ZEPHYRUM))
    {
        redde FALSUM;
    }
    si (genus)
    {
        *genus = (ArcaGenus)g;
    }
    si (magistra)
    {
        *magistra = m;
    }
    redde VERUM;
}


/* ==================================================
 * sigillare
 * ================================================== */

b32
arca_sigillare_incipere (
              ArcaRivus* rivus,
    constans ArcaAnulus* anulus,
              ArcaGenus  genus,
                 chorda  titulus,
            constans i8* fortuita,
                     i8* caput)
{
     i8 clavis_involucri[ARCA_CLAVIS];
     i8 aad[CAPUT_COMMUNE + ARCA_TITULUS_MAXIMUS];
    i32 aad_n;

    si (   !rivus || rivus->vivus || !anulus || !fortuita || !caput
        || (i32)genus < (i32)ARCA_SEGMENTUM
        || (i32)genus > (i32)ARCA_MASSA)
    {
        redde FALSUM;
    }
    memset(caput, ZEPHYRUM, ARCA_CAPUT_MENSURA);
    caput[0]              = 'A';
    caput[1]              = 'R';
    caput[2]              = 'C';
    caput[3]              = 'A';
    caput[LOCUS_FORMAE]   = FORMA;
    caput[LOCUS_GENERIS]  = (i8)genus;
    _ordo_magnus_scribere(caput + LOCUS_MAGISTRAE, anulus->numerus);
    _ordo_magnus_scribere(caput + LOCUS_FRUSTI, ARCA_FRUSTUM);
    aad_n = _aad_involucri(caput, titulus, aad);
    si (   aad_n == ZEPHYRUM
        || !arca_anulum_clavem_involucri(anulus, anulus->numerus,
               clavis_involucri))
    {
        memset(caput, ZEPHYRUM, ARCA_CAPUT_MENSURA);
        redde FALSUM;
    }
    memcpy(caput + LOCUS_VECTORIS, fortuita + ARCA_CLAVIS, AEAD_VECTOR);
    memcpy(caput + LOCUS_CLAVIS, fortuita, ARCA_CLAVIS);
    aead_sigillare(clavis_involucri, caput + LOCUS_VECTORIS, aad, aad_n,
        caput + LOCUS_CLAVIS, ARCA_CLAVIS, caput + LOCUS_SIGNI);
    memset(clavis_involucri, ZEPHYRUM, magnitudo(clavis_involucri));
    _rivum_vivificare(rivus, fortuita, caput);
    redde VERUM;
}

b32
arca_sigillare_incipere_fortuito (
              ArcaRivus* rivus,
    constans ArcaAnulus* anulus,
              ArcaGenus  genus,
                 chorda  titulus,
                     i8* caput)
{
     i8 fortuita[ARCA_FORTUITA_MENSURA];
    b32 bene;

    si (!moneta_octeti_fortuiti(fortuita, ARCA_FORTUITA_MENSURA))
    {
        redde FALSUM;
    }
    bene = arca_sigillare_incipere(rivus, anulus, genus, titulus,
        fortuita, caput);
    memset(fortuita, ZEPHYRUM, magnitudo(fortuita));
    redde bene;
}

i32
arca_sigillare_frustum (
    ArcaRivus* rivus,
           i8* data,
          i32  n,
          b32  ultimum)
{
    i8 vector[AEAD_VECTOR];

    si (!rivus || !rivus->vivus)
    {
        redde ZEPHYRUM;
    }
    si (   !data || n > ARCA_FRUSTUM || (!ultimum && n != ARCA_FRUSTUM)
        || rivus->index == 0xffffffff)
    {
        arca_rivum_delere(rivus);
        redde ZEPHYRUM;
    }
    _vector_frusti(vector, rivus->index, ultimum);
    aead_sigillare(rivus->clavis, vector, rivus->caput,
        ARCA_CAPUT_MENSURA, data, n, data + n);
    rivus->index++;
    si (ultimum)
    {
        arca_rivum_delere(rivus);
        rivus->finitus = VERUM;
    }
    redde n + ARCA_SIGNUM;
}


/* ==================================================
 * aperire
 * ================================================== */

b32
arca_aperire_incipere (
              ArcaRivus* rivus,
    constans ArcaAnulus* anulus,
                 chorda  titulus,
            constans i8* caput,
              ArcaGenus* genus)
{
           i8 clavis_involucri[ARCA_CLAVIS];
           i8 clavis[ARCA_CLAVIS];
           i8 aad[CAPUT_COMMUNE + ARCA_TITULUS_MAXIMUS];
    ArcaGenus g;
          i32 magistra;
          i32 aad_n;
          b32 bene;

    si (   !rivus || rivus->vivus || !anulus
        || !arca_caput_inspicere(caput, &g, &magistra)
        || g == ARCA_ANULUS)
    {
        redde FALSUM;
    }
    aad_n = _aad_involucri(caput, titulus, aad);
    si (   aad_n == ZEPHYRUM
        || !arca_anulum_clavem_involucri(anulus, magistra,
               clavis_involucri))
    {
        redde FALSUM;
    }
    memcpy(clavis, caput + LOCUS_CLAVIS, ARCA_CLAVIS);
    bene = aead_aperire(clavis_involucri, caput + LOCUS_VECTORIS, aad,
        aad_n, clavis, ARCA_CLAVIS, caput + LOCUS_SIGNI);
    memset(clavis_involucri, ZEPHYRUM, magnitudo(clavis_involucri));
    si (bene)
    {
        _rivum_vivificare(rivus, clavis, caput);
        rivus->aperiens = VERUM;
        si (genus)
        {
            *genus = g;
        }
    }
    memset(clavis, ZEPHYRUM, magnitudo(clavis));
    redde bene;
}

s32
arca_aperire_frustum (
    ArcaRivus* rivus,
           i8* data,
          i32  n,
          b32  ultimum)
{
     i8 vector[AEAD_VECTOR];
    i32 plana;

    si (!rivus || !rivus->vivus)
    {
        redde -I;
    }
    si (   !data || n < ARCA_SIGNUM || n > ARCA_FRUSTUM + ARCA_SIGNUM
        || (!ultimum && n != ARCA_FRUSTUM + ARCA_SIGNUM)
        || rivus->index == 0xffffffff)
    {
        si (data && n > ZEPHYRUM && n <= ARCA_FRUSTUM + ARCA_SIGNUM)
        {
            memset(data, ZEPHYRUM, (size_t)n);
        }
        arca_rivum_delere(rivus);
        redde -I;
    }
    plana = n - ARCA_SIGNUM;
    _vector_frusti(vector, rivus->index, ultimum);
    si (!aead_aperire(rivus->clavis, vector, rivus->caput,
            ARCA_CAPUT_MENSURA, data, plana, data + plana))
    {
        memset(data, ZEPHYRUM, (size_t)n);
        arca_rivum_delere(rivus);
        redde -I;
    }
    rivus->index++;
    si (ultimum)
    {
        arca_rivum_delere(rivus);
        rivus->finitus   = VERUM;
        rivus->aperiens  = VERUM;
    }
    redde (s32)plana;
}

b32
arca_aperire_finire (
    ArcaRivus* rivus)
{
    b32 totum;

    si (!rivus)
    {
        redde FALSUM;
    }
    totum = rivus->finitus && rivus->aperiens && !rivus->vivus;
    arca_rivum_delere(rivus);
    redde totum;
}

b32
arca_rivum_clave_parare (
      ArcaRivus* rivus,
    constans i8* clavis,
    constans i8* caput)
{
    si (   !rivus || rivus->vivus || !clavis
        || !arca_caput_inspicere(caput, NIHIL, NIHIL))
    {
        redde FALSUM;
    }
    _rivum_vivificare(rivus, clavis, caput);
    redde VERUM;
}


/* ==================================================
 * totum in memoria
 * ================================================== */

chorda
arca_sigillare_totum_cum (
    constans ArcaAnulus* anulus,
              ArcaGenus  genus,
                 chorda  titulus,
                 chorda  planum,
            constans i8* fortuita,
                Piscina* piscina)
{
       chorda exitus;
    ArcaRivus rivus;
          i32 n      = (i32)planum.mensura;
          i32 frusta = n == ZEPHYRUM ? I
                     : (n + ARCA_FRUSTUM - I) / ARCA_FRUSTUM;
          i32  locus = ZEPHYRUM;
          i32  sedes = ARCA_CAPUT_MENSURA;
           i8* capsa;
          b32  ultimum;

    exitus.datum    = NIHIL;
    exitus.mensura  = ZEPHYRUM;
    si (!piscina || (n > ZEPHYRUM && !planum.datum))
    {
        redde exitus;
    }
    capsa = (i8*)piscina_allocare(piscina, (memoriae_index)
        ARCA_CAPUT_MENSURA + (memoriae_index)n
        + (memoriae_index)ARCA_SIGNUM * (memoriae_index)frusta);
    si (!capsa)
    {
        redde exitus;
    }
    arca_rivum_delere(&rivus);
    si (!arca_sigillare_incipere(&rivus, anulus, genus, titulus,
            fortuita, capsa))
    {
        redde exitus;
    }
    fac
    {
        i32 pars = n - locus > ARCA_FRUSTUM ? ARCA_FRUSTUM : n - locus;
        i32 scripta;

        ultimum = locus + pars == n;
        si (pars > ZEPHYRUM)
        {
            memcpy(capsa + sedes, planum.datum + locus, (size_t)pars);
        }
        scripta = arca_sigillare_frustum(&rivus, capsa + sedes, pars,
            ultimum);
        si (scripta == ZEPHYRUM)
        {
            arca_rivum_delere(&rivus);
            redde exitus;
        }
        locus += pars;
        sedes += scripta;
    }
    dum (!ultimum);
    exitus.datum    = capsa;
    exitus.mensura  = sedes;
    redde exitus;
}

chorda
arca_sigillare_totum (
    constans ArcaAnulus* anulus,
              ArcaGenus  genus,
                 chorda  titulus,
                 chorda  planum,
                Piscina* piscina)
{
        i8 fortuita[ARCA_FORTUITA_MENSURA];
    chorda exitus;

    exitus.datum    = NIHIL;
    exitus.mensura  = ZEPHYRUM;
    si (!moneta_octeti_fortuiti(fortuita, ARCA_FORTUITA_MENSURA))
    {
        redde exitus;
    }
    exitus = arca_sigillare_totum_cum(anulus, genus, titulus, planum,
        fortuita, piscina);
    memset(fortuita, ZEPHYRUM, magnitudo(fortuita));
    redde exitus;
}

b32
arca_aperire_totum (
    constans ArcaAnulus* anulus,
                 chorda  titulus,
                 chorda  obiectum,
                Piscina* piscina,
                 chorda* planum,
              ArcaGenus* genus)
{
    ArcaRivus  rivus;
          i32  plenum = ARCA_FRUSTUM + ARCA_SIGNUM;
          i32  corpus;
          i32  sedes = ARCA_CAPUT_MENSURA;
          i32  locus = ZEPHYRUM;
           i8* capsa;
          b32  ultimum;

    si (planum)
    {
        planum->datum    = NIHIL;
        planum->mensura  = ZEPHYRUM;
    }
    si (   !planum || !piscina || !obiectum.datum
        || obiectum.mensura < ARCA_CAPUT_MENSURA + ARCA_SIGNUM)
    {
        redde FALSUM;
    }
    corpus = (i32)obiectum.mensura - ARCA_CAPUT_MENSURA;
    arca_rivum_delere(&rivus);
    si (!arca_aperire_incipere(&rivus, anulus, titulus, obiectum.datum,
            genus))
    {
        redde FALSUM;
    }
    /* capsa: corpus totum (signa includit - satis pro plano) */
    capsa = (i8*)piscina_allocare(piscina, (memoriae_index)corpus);
    si (!capsa)
    {
        arca_rivum_delere(&rivus);
        redde FALSUM;
    }
    fac
    {
        i32 restat  = (i32)obiectum.mensura - sedes;
        i32 pars    = restat > plenum ? plenum : restat;
        s32 plana;

        ultimum = sedes + pars == (i32)obiectum.mensura;
        /* frustum in locum suum plani: signum post planum iacet et
         * a frusto sequenti superscribitur */
        memmove(capsa + locus, obiectum.datum + sedes, (size_t)pars);
        plana = arca_aperire_frustum(&rivus, capsa + locus, pars,
            ultimum);
        si (plana < ZEPHYRUM)
        {
            memset(capsa, ZEPHYRUM, (size_t)corpus);
            redde FALSUM;
        }
        locus += (i32)plana;
        sedes += pars;
    }
    dum (!ultimum);
    si (!arca_aperire_finire(&rivus))
    {
        memset(capsa, ZEPHYRUM, (size_t)corpus);
        redde FALSUM;
    }
    planum->datum    = capsa;
    planum->mensura  = locus;
    redde VERUM;
}
