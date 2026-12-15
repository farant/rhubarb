/* probatio_aead.c - ChaCha20-Poly1305 contra RFC 8439 (arca-plan-1 T1)
 *
 * Vectores ex probationes/fixa/arca/rfc8439.txt: lineae "campus=hex"
 * per scriptum ex textu RFC extractae (non manu scriptae). Campi a =
 * sectio 2.8.2, b = appendix A.5. */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "filum.h"
#include "credo.h"
#include "aead.h"
#include <stdio.h>
#include <string.h>

#define VIA_RFC "probationes/fixa/arca/rfc8439.txt"

nomen structura {
     i8* datum;
    i32  mensura;
} Octeti;

interior s32
_hex_valor (
    character c)
{
    si (c >= '0' && c <= '9')
    {
        redde (s32)(c - '0');
    }
    si (c >= 'a' && c <= 'f')
    {
        redde (s32)(c - 'a') + X;
    }
    redde -I;
}

/* campus "titulus=hex" ex textu fixi; mensura 0 et datum NIHIL si
 * abest aut hex malum */
interior Octeti
_campus (
                chorda  textus,
    constans character* titulus,
               Piscina* p)
{
    Octeti o;
       i32 tn  = (i32)strlen(titulus);
       i32 i   = ZEPHYRUM;

    o.datum    = NIHIL;
    o.mensura  = ZEPHYRUM;
    dum (i < (i32)textus.mensura)
    {
        i32 finis = i;

        dum (finis < (i32)textus.mensura && textus.datum[finis] != '\n')
        {
            finis++;
        }
        si (   finis - i > tn
            && memcmp(textus.datum + i, titulus, (size_t)tn) == ZEPHYRUM
            && textus.datum[i + tn]                          == '=')
        {
            i32 hex_n = finis - (i + tn + I);
            i32 k;

            si (hex_n % II != ZEPHYRUM)
            {
                redde o;
            }
            o.datum = (i8*)piscina_allocare(p,
                (memoriae_index)(hex_n / II + I));
            per (k = ZEPHYRUM; k < hex_n / II; k++)
            {
                s32 a = _hex_valor(
                    (character)textus.datum[i + tn + I + II * k]);
                s32 b = _hex_valor(
                    (character)textus.datum[i + tn + II + II * k]);

                si (a < ZEPHYRUM || b < ZEPHYRUM)
                {
                    o.datum = NIHIL;
                    redde o;
                }
                o.datum[k] = (i8)(a * XVI + b);
            }
            o.mensura = hex_n / II;
            redde o;
        }
        i = finis + I;
    }
    redde o;
}

interior i8*
_copia (
    Octeti  o,
   Piscina* p)
{
    i8* c = (i8*)piscina_allocare(p, (memoriae_index)(o.mensura + I));

    si (o.mensura > ZEPHYRUM)
    {
        memcpy(c, o.datum, (size_t)o.mensura);
    }
    redde c;
}

interior b32
_omnia_nulla (
    constans i8* d,
            i32  n)
{
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        si (d[k] != ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_suitam_parare (
    CredoContextus* c)
{
    chorda* t = (chorda*)piscina_allocare(c->piscina,
        magnitudo(chorda));

    CREDO_NECESSE_NON_NIHIL(t);
    *t = filum_legere_totum(VIA_RFC, c->piscina);
    CREDO_NECESSE(t->mensura > ZEPHYRUM);
    c->datum = t;
}

/* RFC 8439 2.8.2: sigillare dat cifratum et signum RFC; aperire
 * planum reddit */
interior vacuum
_sectio_vector_a (
    CredoContextus* c)
{
    chorda  t           = *(chorda*)c->datum;
    Octeti  planum      = _campus(t, "a.planum", c->piscina);
    Octeti  aad         = _campus(t, "a.aad", c->piscina);
    Octeti  clavis      = _campus(t, "a.clavis", c->piscina);
    Octeti  vector      = _campus(t, "a.vector", c->piscina);
    Octeti  cifra_data  = _campus(t, "a.cifratum", c->piscina);
    Octeti  signum      = _campus(t, "a.signum", c->piscina);
        i8* data;
        i8  computatum[AEAD_SIGNUM];

    CREDO_NECESSE(planum.mensura == (i32)114);
    CREDO_NECESSE(aad.mensura == XII);
    CREDO_NECESSE(clavis.mensura == AEAD_CLAVIS);
    CREDO_NECESSE(vector.mensura == AEAD_VECTOR);
    CREDO_NECESSE(cifra_data.mensura == planum.mensura);
    CREDO_NECESSE(signum.mensura == AEAD_SIGNUM);

    CREDO_GRADUS("sigillare");
    data = _copia(planum, c->piscina);
    memset(computatum, ZEPHYRUM, magnitudo(computatum));
    aead_sigillare(clavis.datum, vector.datum, aad.datum, aad.mensura,
        data, planum.mensura, computatum);
    CREDO_OCTETI_AEQUALES(data, cifra_data.datum, cifra_data.mensura);
    CREDO_OCTETI_AEQUALES(computatum, signum.datum, AEAD_SIGNUM);

    CREDO_GRADUS("aperire");
    CREDO_VERUM(aead_aperire(clavis.datum, vector.datum, aad.datum,
        aad.mensura, data, planum.mensura, signum.datum));
    CREDO_OCTETI_AEQUALES(data, planum.datum, planum.mensura);
}

/* RFC 8439 A.5: aperire succedit et planum RFC reddit */
interior vacuum
_sectio_vector_b (
    CredoContextus* c)
{
    chorda  t           = *(chorda*)c->datum;
    Octeti  planum      = _campus(t, "b.planum", c->piscina);
    Octeti  aad         = _campus(t, "b.aad", c->piscina);
    Octeti  clavis      = _campus(t, "b.clavis", c->piscina);
    Octeti  vector      = _campus(t, "b.vector", c->piscina);
    Octeti  cifra_data  = _campus(t, "b.cifratum", c->piscina);
    Octeti  signum      = _campus(t, "b.signum", c->piscina);
        i8* data;
        i8  computatum[AEAD_SIGNUM];

    CREDO_NECESSE(planum.mensura == (i32)265);
    CREDO_NECESSE(cifra_data.mensura == planum.mensura);
    CREDO_NECESSE(clavis.mensura == AEAD_CLAVIS);
    CREDO_NECESSE(vector.mensura == AEAD_VECTOR);
    CREDO_NECESSE(aad.mensura == XII);
    CREDO_NECESSE(signum.mensura == AEAD_SIGNUM);

    CREDO_GRADUS("aperire");
    data = _copia(cifra_data, c->piscina);
    CREDO_VERUM(aead_aperire(clavis.datum, vector.datum, aad.datum,
        aad.mensura, data, cifra_data.mensura, signum.datum));
    CREDO_OCTETI_AEQUALES(data, planum.datum, planum.mensura);

    CREDO_GRADUS("sigillare iterum");
    memset(computatum, ZEPHYRUM, magnitudo(computatum));
    aead_sigillare(clavis.datum, vector.datum, aad.datum, aad.mensura,
        data, planum.mensura, computatum);
    CREDO_OCTETI_AEQUALES(data, cifra_data.datum, cifra_data.mensura);
    CREDO_OCTETI_AEQUALES(computatum, signum.datum, AEAD_SIGNUM);
}

/* bit unum mutatum ubivis: aperire recusat et data nulla fiunt */
interior vacuum
_mutatum_recusatur (
    CredoContextus* c,
            Octeti  clavis,
            Octeti  vector,
            Octeti  aad,
            Octeti  cifra_data,
            Octeti  signum)
{
    i8* data = _copia(cifra_data, c->piscina);

    CREDO_FALSUM(aead_aperire(clavis.datum, vector.datum, aad.datum,
        aad.mensura, data, cifra_data.mensura, signum.datum));
    CREDO_VERUM(_omnia_nulla(data, cifra_data.mensura));
}

interior vacuum
_sectio_mutatio (
    CredoContextus* c)
{
    chorda t           = *(chorda*)c->datum;
    Octeti aad         = _campus(t, "a.aad", c->piscina);
    Octeti clavis      = _campus(t, "a.clavis", c->piscina);
    Octeti vector      = _campus(t, "a.vector", c->piscina);
    Octeti cifra_data  = _campus(t, "a.cifratum", c->piscina);
    Octeti signum      = _campus(t, "a.signum", c->piscina);
    Octeti m;
       i32 loci[III];
       i32 k;

    CREDO_NECESSE(cifra_data.mensura == (i32)114);

    CREDO_GRADUS("cifratum: primus, medius, ultimus");
    loci[0] = ZEPHYRUM;
    loci[1] = cifra_data.mensura / II;
    loci[2] = cifra_data.mensura - I;
    per (k = ZEPHYRUM; k < III; k++)
    {
        m.datum           = _copia(cifra_data, c->piscina);
        m.mensura         = cifra_data.mensura;
        m.datum[loci[k]]  = (i8)(m.datum[loci[k]] ^ I);
        _mutatum_recusatur(c, clavis, vector, aad, m, signum);
    }

    CREDO_GRADUS("signum");
    per (k = ZEPHYRUM; k < AEAD_SIGNUM; k++)
    {
        m.datum     = _copia(signum, c->piscina);
        m.mensura   = signum.mensura;
        m.datum[k]  = (i8)(m.datum[k] ^ (i8)0x80);
        _mutatum_recusatur(c, clavis, vector, aad, cifra_data, m);
    }

    CREDO_GRADUS("aad");
    m.datum     = _copia(aad, c->piscina);
    m.mensura   = aad.mensura;
    m.datum[0]  = (i8)(m.datum[0] ^ I);
    _mutatum_recusatur(c, clavis, vector, m, cifra_data, signum);

    CREDO_GRADUS("aad brevior");
    m.datum    = _copia(aad, c->piscina);
    m.mensura  = aad.mensura - I;
    _mutatum_recusatur(c, clavis, vector, m, cifra_data, signum);

    CREDO_GRADUS("clavis");
    m.datum        = _copia(clavis, c->piscina);
    m.mensura      = clavis.mensura;
    m.datum[XXXI]  = (i8)(m.datum[XXXI] ^ I);
    _mutatum_recusatur(c, m, vector, aad, cifra_data, signum);

    CREDO_GRADUS("vector");
    m.datum      = _copia(vector, c->piscina);
    m.mensura    = vector.mensura;
    m.datum[XI]  = (i8)(m.datum[XI] ^ I);
    _mutatum_recusatur(c, clavis, m, aad, cifra_data, signum);

    CREDO_GRADUS("cifratum brevius");
    m.datum    = _copia(cifra_data, c->piscina);
    m.mensura  = cifra_data.mensura - I;
    _mutatum_recusatur(c, clavis, vector, aad, m, signum);
}

/* data vacua cum aad; aad vacua cum datis */
interior vacuum
_sectio_vacua (
    CredoContextus* c)
{
    chorda  t       = *(chorda*)c->datum;
    Octeti  aad     = _campus(t, "a.aad", c->piscina);
    Octeti  clavis  = _campus(t, "a.clavis", c->piscina);
    Octeti  vector  = _campus(t, "a.vector", c->piscina);
    Octeti  planum  = _campus(t, "a.planum", c->piscina);
        i8* data;
        i8  signum_a[AEAD_SIGNUM];
        i8  signum_b[AEAD_SIGNUM];
        i8  malum[AEAD_SIGNUM];

    CREDO_NECESSE(planum.mensura == (i32)114);

    CREDO_GRADUS("n = 0 cum aad");
    memset(signum_a, ZEPHYRUM, magnitudo(signum_a));
    aead_sigillare(clavis.datum, vector.datum, aad.datum, aad.mensura,
        NIHIL, ZEPHYRUM, signum_a);
    CREDO_FALSUM(_omnia_nulla(signum_a, AEAD_SIGNUM));
    CREDO_VERUM(aead_aperire(clavis.datum, vector.datum, aad.datum,
        aad.mensura, NIHIL, ZEPHYRUM, signum_a));
    memcpy(malum, signum_a, AEAD_SIGNUM);
    malum[0] = (i8)(malum[0] ^ I);
    CREDO_FALSUM(aead_aperire(clavis.datum, vector.datum, aad.datum,
        aad.mensura, NIHIL, ZEPHYRUM, malum));

    CREDO_GRADUS("aad_n = 0 cum datis");
    data = _copia(planum, c->piscina);
    aead_sigillare(clavis.datum, vector.datum, NIHIL, ZEPHYRUM, data,
        planum.mensura, signum_b);
    CREDO_VERUM(memcmp(signum_a, signum_b, AEAD_SIGNUM) != ZEPHYRUM);
    CREDO_VERUM(memcmp(data, planum.datum, (size_t)planum.mensura)
        != ZEPHYRUM);
    CREDO_VERUM(aead_aperire(clavis.datum, vector.datum, NIHIL,
        ZEPHYRUM, data, planum.mensura, signum_b));
    CREDO_OCTETI_AEQUALES(data, planum.datum, planum.mensura);
    /* signum sine aad cum aad non aperit */
    data = _copia(planum, c->piscina);
    aead_sigillare(clavis.datum, vector.datum, NIHIL, ZEPHYRUM, data,
        planum.mensura, signum_b);
    CREDO_FALSUM(aead_aperire(clavis.datum, vector.datum, aad.datum,
        aad.mensura, data, planum.mensura, signum_b));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "vector 2.8.2", _sectio_vector_a, _suitam_parare, NIHIL, NIHIL,
        NIHIL },
    { "vector A.5", _sectio_vector_b, _suitam_parare, NIHIL, NIHIL,
        NIHIL },
    { "mutatio", _sectio_mutatio, _suitam_parare, NIHIL, NIHIL,
        NIHIL },
    { "vacua", _sectio_vacua, _suitam_parare, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("aead", SECTIONES);
}
