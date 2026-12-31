/* orbis_viae_condita.c - vide orbis_viae_condita.h */
#include "orbis_viae_condita.h"
#include <string.h>

/* caput: IV numeri tabularum, III numeri retis, XX octeti signi, XX
 * octeti summae corporis */
#define NUMERI        VII
#define CAPUT         (NUMERI * IV + II * SHA1_DIGEST_MENSURA)
#define NUMERUS_MAXIMUS  (1 << 22)

b32
orbis_viarum_signum (
    constans OrbisViarumTerra* terra,
    constans OrbisViarumMores* mores,
    constans OrbisViarumFinis* fines,
                          s32  finium,
                           i8  signum[SHA1_DIGEST_MENSURA])
{
    SHA1Contextus ctx;
              s32 caput[VII];
              i32 n;

    si (   !terra || !mores || !fines || !signum || !terra->altitudo
        || !terra->aqua || terra->latus < I
        || terra->latus > ORBIS_VIARUM_LATUS_MAXIMUM
        || finium < ZEPHYRUM || finium > ORBIS_VIARUM_FINES)
    {
        redde FALSUM;
    }
    n                = (i32)(terra->latus * terra->latus);
    caput[ZEPHYRUM]  = ORBIS_VIARUM_VERSIO;
    caput[I]         = terra->x0;
    caput[II]        = terra->z0;
    caput[III]       = terra->latus;
    caput[IV]        = terra->passus;
    caput[V]         = finium;
    caput[VI]        = terra->genus ? I : ZEPHYRUM;
    sha1_initiare(&ctx);
    sha1_addere(&ctx, (constans i8*)caput, (i32)magnitudo(caput));
    sha1_addere(&ctx, (constans i8*)mores, (i32)magnitudo(*mores));
    sha1_addere(&ctx, (constans i8*)fines,
        (i32)finium * (i32)magnitudo(*fines));
    sha1_addere(&ctx, (constans i8*)terra->altitudo, n * IV);
    sha1_addere(&ctx, (constans i8*)terra->aqua, n * IV);
    si (terra->genus)
    {
        sha1_addere(&ctx, terra->genus, n);
    }
    sha1_finire(&ctx, signum);
    redde VERUM;
}

/* quattuor tabulae eodem ordine scribuntur et leguntur */
nomen structura {
    memoriae_index puncta;
    memoriae_index viae;
    memoriae_index bivia;
    memoriae_index transitus;
} Partes;

interior Partes
_partes (
    s32 punctorum,
    s32 viarum,
    s32 biviorum,
    s32 transituum)
{
    Partes p;

    p.puncta     = (memoriae_index)punctorum
        * magnitudo(OrbisViaePunctum);
    p.viae       = (memoriae_index)viarum * magnitudo(OrbisVia);
    p.bivia      = (memoriae_index)biviorum * magnitudo(OrbisBivium);
    p.transitus  = (memoriae_index)transituum
        * magnitudo(OrbisTransitus);
    redde p;
}

chorda
orbis_vias_in_octetos (
               Piscina* piscina,
    constans OrbisViae* viae,
           constans i8* signum)
{
            chorda  c;
            Partes  p;
    memoriae_index  corpus;
               s32  numeri[NUMERI];
                i8* q;

    c.mensura  = ZEPHYRUM;
    c.datum    = NIHIL;
    si (!piscina || !viae || !signum)
    {
        redde c;
    }
    p = _partes(viae->punctorum, viae->viarum, viae->biviorum,
        viae->transituum);
    corpus  = p.puncta + p.viae + p.bivia + p.transitus;
    q       = (i8*)piscina_conari_allocare(piscina, CAPUT + corpus);
    si (!q)
    {
        redde c;
    }
    numeri[ZEPHYRUM]  = viae->punctorum;
    numeri[I]         = viae->viarum;
    numeri[II]        = viae->biviorum;
    numeri[III]       = viae->transituum;
    numeri[IV]        = viae->nexuum;
    numeri[V]         = viae->relicti;
    numeri[VI]        = viae->disiuncti;
    c.datum           = q;
    c.mensura         = (i32)(CAPUT + corpus);
    memcpy(q, numeri, magnitudo(numeri));
    memcpy(q + magnitudo(numeri), signum, SHA1_DIGEST_MENSURA);
    q += CAPUT;
    si (p.puncta > ZEPHYRUM)
    {
        memcpy(q, viae->puncta, p.puncta);
    }
    q += p.puncta;
    si (p.viae > ZEPHYRUM)
    {
        memcpy(q, viae->viae, p.viae);
    }
    q += p.viae;
    si (p.bivia > ZEPHYRUM)
    {
        memcpy(q, viae->bivia, p.bivia);
    }
    q += p.bivia;
    si (p.transitus > ZEPHYRUM)
    {
        memcpy(q, viae->transitus, p.transitus);
    }
    sha1_friare(c.datum + CAPUT, (i32)corpus,
        c.datum + CAPUT - SHA1_DIGEST_MENSURA);
    redde c;
}

interior b32
_indices_valent (
    constans OrbisViae* v)
{
    s32 k;

    per (k = ZEPHYRUM; k < v->viarum; k++)
    {
        constans OrbisVia* w = &v->viae[k];

        si (   w->primum < ZEPHYRUM || w->numerus < II
            || w->primum > v->punctorum - w->numerus
            || w->genus >= (i32)ORBIS_VIARUM_GENERA
            || w->caput < ZEPHYRUM || w->caput >= v->biviorum
            || w->finis < ZEPHYRUM || w->finis >= v->biviorum)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* tabula propria: octeti dati ordinati esse non debent */
interior vacuum*
_partem_sumere (
            Piscina*  piscina,
        constans i8** q,
     memoriae_index   octeti)
{
    vacuum* t = piscina_conari_allocare(piscina, octeti + I);

    si (t && octeti > ZEPHYRUM)
    {
        memcpy(t, *q, octeti);
    }
    *q += octeti;
    redde t;
}

OrbisViae*
orbis_vias_ex_octetis (
        Piscina* piscina,
         chorda  octeti,
    constans i8* signum)
{
      OrbisViae* v;
         Partes  p;
            s32  numeri[NUMERI];
             i8  summa[SHA1_DIGEST_MENSURA];
    constans i8* q;
            s32  k;

    si (   !piscina || !signum || !octeti.datum
        || octeti.mensura < (i32)CAPUT
        || memcmp(octeti.datum + magnitudo(numeri), signum,
               SHA1_DIGEST_MENSURA) != ZEPHYRUM)
    {
        redde NIHIL;
    }
    memcpy(numeri, octeti.datum, magnitudo(numeri));
    per (k = ZEPHYRUM; k < NUMERI; k++)
    {
        si (numeri[k] < ZEPHYRUM || numeri[k] > NUMERUS_MAXIMUS)
        {
            redde NIHIL;
        }
    }
    p = _partes(numeri[ZEPHYRUM], numeri[I], numeri[II], numeri[III]);
    si ((memoriae_index)octeti.mensura != CAPUT + p.puncta + p.viae
            + p.bivia + p.transitus)
    {
        redde NIHIL;
    }
    sha1_friare(octeti.datum + CAPUT, octeti.mensura - (i32)CAPUT, summa);
    si (memcmp(summa, octeti.datum + CAPUT - SHA1_DIGEST_MENSURA,
            SHA1_DIGEST_MENSURA) != ZEPHYRUM)
    {
        redde NIHIL;
    }
    v = (OrbisViae*)piscina_conari_allocare(piscina,
        magnitudo(OrbisViae));
    si (!v)
    {
        redde NIHIL;
    }
    q              = octeti.datum + CAPUT;
    v->punctorum   = numeri[ZEPHYRUM];
    v->viarum      = numeri[I];
    v->biviorum    = numeri[II];
    v->transituum  = numeri[III];
    v->nexuum      = numeri[IV];
    v->relicti     = numeri[V];
    v->disiuncti   = numeri[VI];
    v->puncta      = (OrbisViaePunctum*)_partem_sumere(piscina, &q,
        p.puncta);
    v->viae        = (OrbisVia*)_partem_sumere(piscina, &q, p.viae);
    v->bivia       = (OrbisBivium*)_partem_sumere(piscina, &q, p.bivia);
    v->transitus   = (OrbisTransitus*)_partem_sumere(piscina, &q,
        p.transitus);
    redde v->puncta && v->viae && v->bivia && v->transitus
        && _indices_valent(v) ? v : NIHIL;
}
