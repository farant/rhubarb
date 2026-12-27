/* umbratores_conditi.c - vide umbratores_conditi.h
 *
 * PLAGULA: signum VIII octeti | longitudo clavis i32 | longitudo
 * codicis i32 (LE) | clavis | codex | SHA-1 omnium priorum.
 * CLAVIS: numerus partium, deinde quaeque pars cum longitudine. */

#include "umbratores_conditi.h"
#include "filum.h"
#include "friatio.h"
#include <stdio.h>
#include <string.h>

#define SIGNUM        "UMBRATI1"
#define CAPUT         XVI
#define VIA_MAXIMA    1024
#define SEDES_MAXIMA  900
#define CORPUS_SUMMUM 0x04000000u    /* supra hoc nihil conditur */

interior vacuum
_numerum_ponere (
     i8* d,
    i32  n)
{
    d[0]    = (i8)(n & 0xFFu);
    d[I]    = (i8)((n >> VIII) & 0xFFu);
    d[II]   = (i8)((n >> XVI) & 0xFFu);
    d[III]  = (i8)((n >> XXIV) & 0xFFu);
}

interior i32
_numerum_legere (
    constans i8* d)
{
    redde (i32)d[0] | ((i32)d[I] << VIII) | ((i32)d[II] << XVI)
        | ((i32)d[III] << XXIV);
}

/* clavem unam ex partibus facere; mensura 0: nimis longa */
interior chorda
_clavem_facere (
    constans chorda* partes,
                i32  numerus,
            Piscina* piscina)
{
    chorda clavis;
       i32 k;
       i32 locus = IV;

    clavis.datum    = NIHIL;
    clavis.mensura  = ZEPHYRUM;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (partes[k].mensura > CORPUS_SUMMUM - locus - IV)
        {
            redde clavis;
        }
        locus += IV + partes[k].mensura;
    }
    clavis.datum = (i8*)piscina_allocare(piscina, locus);
    si (!clavis.datum)
    {
        redde clavis;
    }
    clavis.mensura = locus;
    _numerum_ponere(clavis.datum, numerus);
    locus = IV;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        _numerum_ponere(clavis.datum + locus, partes[k].mensura);
        locus += IV;
        si (partes[k].mensura > ZEPHYRUM)
        {
            memcpy(clavis.datum + locus, partes[k].datum,
                partes[k].mensura);
        }
        locus += partes[k].mensura;
    }
    redde clavis;
}

interior vacuum
_viam_facere (
    constans character* sedes,
                chorda  clavis,
             character* via)
{
     i8 digestum[SHA1_DIGEST_MENSURA];
    i32 k;
    i32 n;

    sha1_friare_chorda(clavis, digestum);
    n = (i32)sprintf(via, "%s/", sedes);
    per (k = ZEPHYRUM; k < SHA1_DIGEST_MENSURA; k++)
    {
        n += (i32)sprintf(via + n, "%02x", (insignatus)digestum[k]);
    }
    strcpy(via + n, ".umbra");
}

interior b32
_sedes_valet (
    constans character* sedes)
{
    redde sedes && sedes[ZEPHYRUM] != '\0'
        && strlen(sedes) < SEDES_MAXIMA;
}

b32
umbratores_conditi_legere (
    constans character* sedes,
       constans chorda* partes,
                   i32  numerus,
               Piscina* piscina,
                chorda* codex)
{
    character via[VIA_MAXIMA];
           i8 digestum[SHA1_DIGEST_MENSURA];
       chorda clavis;
       chorda plagula;
          i32 corpus;
          i32 longitudo;

    si (!_sedes_valet(sedes))
    {
        redde FALSUM;
    }
    clavis = _clavem_facere(partes, numerus, piscina);
    si (!clavis.datum)
    {
        redde FALSUM;
    }
    _viam_facere(sedes, clavis, via);
    si (!filum_existit(via))
    {
        redde FALSUM;
    }
    plagula = filum_legere_totum(via, piscina);
    si (   !plagula.datum
        || plagula.mensura < CAPUT + SHA1_DIGEST_MENSURA
        || memcmp(plagula.datum, SIGNUM, VIII)   != ZEPHYRUM
        || _numerum_legere(plagula.datum + VIII) != clavis.mensura)
    {
        redde FALSUM;
    }
    corpus     = plagula.mensura - CAPUT - SHA1_DIGEST_MENSURA;
    longitudo  = _numerum_legere(plagula.datum + XII);
    si (   corpus < clavis.mensura || longitudo == ZEPHYRUM
        || longitudo != corpus - clavis.mensura
        || memcmp(plagula.datum + CAPUT, clavis.datum, clavis.mensura)
            != ZEPHYRUM)
    {
        redde FALSUM;
    }
    sha1_friare(plagula.datum, CAPUT + corpus, digestum);
    si (memcmp(digestum, plagula.datum + CAPUT + corpus,
        SHA1_DIGEST_MENSURA) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    codex->datum    = plagula.datum + CAPUT + clavis.mensura;
    codex->mensura  = longitudo;
    redde VERUM;
}

b32
umbratores_conditi_scribere (
    constans character* sedes,
                   i32  signum,
       constans chorda* partes,
                   i32  numerus,
                chorda  codex)
{
    character  via[VIA_MAXIMA];
    character  temporaria[VIA_MAXIMA + XXXII];
      Piscina* piscina;
       chorda  clavis;
       chorda  plagula;
          i32  corpus;
          b32  fructus = FALSUM;

    si (   !_sedes_valet(sedes) || !codex.datum
        || codex.mensura == ZEPHYRUM || codex.mensura > CORPUS_SUMMUM
        || !filum_directorium_creare_cum_parentibus(sedes))
    {
        redde FALSUM;
    }
    piscina = piscina_generare_dynamicum("umbratores_conditi", 65536);
    si (!piscina)
    {
        redde FALSUM;
    }
    clavis = _clavem_facere(partes, numerus, piscina);
    si (clavis.datum)
    {
        corpus           = CAPUT + clavis.mensura + codex.mensura;
        plagula.mensura  = corpus + SHA1_DIGEST_MENSURA;
        plagula.datum    = (i8*)piscina_allocare(piscina,
            plagula.mensura);
        si (plagula.datum)
        {
            memcpy(plagula.datum, SIGNUM, VIII);
            _numerum_ponere(plagula.datum + VIII, clavis.mensura);
            _numerum_ponere(plagula.datum + XII, codex.mensura);
            memcpy(plagula.datum + CAPUT, clavis.datum,
                clavis.mensura);
            memcpy(plagula.datum + CAPUT + clavis.mensura,
                codex.datum, codex.mensura);
            sha1_friare(plagula.datum, corpus, plagula.datum + corpus);
            _viam_facere(sedes, clavis, via);
            sprintf(temporaria, "%s.%u", via, signum);
            fructus = filum_scribere(temporaria, plagula)
                && filum_movere(temporaria, via);
            si (!fructus && filum_existit(temporaria))
            {
                (vacuum)filum_delere(temporaria);
            }
        }
    }
    piscina_destruere(piscina);
    redde fructus;
}
