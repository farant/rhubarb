/* probatio_corpora_index.c - arbor capsarum (corpora_index.h)
 *
 * argumenta: fines, folia falsa. contra vim brutam: MM graduum
 * fortuitorum (inserere, movere, tollere), et quaerere, paria, radius
 * idem dant quod tabula simplex. ordo: signa crescentia, paria
 * ordinata, tabula parva minima tenet. octeti: arbor copiata pergit
 * ut prior. figura: ordo insertionis pessimus arborem non deformat.
 * bita: digestum fixum in omni machina.
 */
#include "latina.h"
#include "corpora_index.h"
#include "credo.h"
#include "piscina.h"
#include "sors.h"
#include "stereometria.h"
#include <stdio.h>
#include <string.h>

#define SEMEN                0x1DE5u
#define CORPORUM             CC
#define PARIA_MAXIMA         8192u
#define MARGO                0.05f
#define BITORUM_DIGESTUM     0xCC4B3EDCu

/* tabula simplex contra quam arbor iudicatur */
nomen structura {
    CorporaCapsa lata;     /* ut arbor eam tenet */
    CorporaCapsa capsa;
             s32 folium;
             b32 vivum;
} Testis;

interior f32
_inter (
    Sors* s,
     f32  imum,
     f32  summum)
{
    redde imum + (summum - imum) * sors_f32(s);
}

/* tria trahit, x y z ordine: argumenta vocationis ordine incerto
 * computantur */
interior StereometriaVector
_vector_inter (
    Sors* s,
     f32  imum,
     f32  summum)
{
    StereometriaVector v;

    v.x = _inter(s, imum, summum);
    v.y = _inter(s, imum, summum);
    v.z = _inter(s, imum, summum);
    redde v;
}

interior CorporaCapsa
_capsa_fortuita (
    Sors* s)
{
    CorporaCapsa c;

    c.imum.x    = _inter(s, -10.0f, 10.0f);
    c.imum.y    = _inter(s, -2.0f, 2.0f);
    c.imum.z    = _inter(s, -10.0f, 10.0f);
    c.summum.x  = c.imum.x + _inter(s, 0.0f, 2.0f);
    c.summum.y  = c.imum.y + _inter(s, 0.0f, 2.0f);
    c.summum.z  = c.imum.z + _inter(s, 0.0f, 2.0f);
    redde c;
}

interior b32
_tangunt (
    CorporaCapsa a,
    CorporaCapsa b)
{
    redde a.imum.x <= b.summum.x && b.imum.x <= a.summum.x
        && a.imum.y <= b.summum.y && b.imum.y <= a.summum.y
        && a.imum.z <= b.summum.z && b.imum.z <= a.summum.z;
}

/* signum corporis i: ordine alio atque folia */
interior i32
_signum (
    i32 i)
{
    redde (i * 77u) % CORPORUM;
}

interior i32
_digerere (
                i32  digestum,
    constans vacuum* data,
     memoriae_index  octeti)
{
    constans insignatus character* p =
        (constans insignatus character*)data;
                   memoriae_index  i;

    per (i = ZEPHYRUM; i < octeti; i++)
    {
        digestum = (digestum ^ (i32)p[i]) * 0x01000193u;
    }
    redde digestum;
}

/* paria et quaestio una contra testes. Redde: vitia */
interior i32
_conferre (
    constans CorporaIndex* index,
          constans Testis* testes,    /* per signum */
                     Sors* s,
               CorporaPar* paria,
                      i32* digestum)
{
             i32 signa[CORPORUM];
    CorporaCapsa capsa = _capsa_fortuita(s);
             i32 vitia = ZEPHYRUM;
             i32 numerus;
             i32 brutus;
             i32 i;
             i32 k;

    numerus  = corpora_index_quaerere(index, capsa, signa, CORPORUM);
    brutus   = ZEPHYRUM;
    per (i = ZEPHYRUM; i < CORPORUM; i++)
    {
        si (testes[i].vivum && _tangunt(testes[i].lata, capsa))
        {
            si (brutus >= numerus || signa[brutus] != i)
            {
                vitia++;
            }
            brutus++;
        }
    }
    vitia      += brutus != numerus ? I : ZEPHYRUM;
    *digestum   = _digerere(*digestum, signa, numerus
        * magnitudo(signa[ZEPHYRUM]));
    numerus  = corpora_index_paria(index, paria, PARIA_MAXIMA);
    brutus   = ZEPHYRUM;
    per (i = ZEPHYRUM; i < CORPORUM; i++)
    {
        per (k = i + I; k < CORPORUM; k++)
        {
            si (testes[i].vivum && testes[k].vivum
                && _tangunt(testes[i].lata, testes[k].lata))
            {
                si (brutus >= numerus || paria[brutus].minor != i
                    || paria[brutus].maior != k)
                {
                    vitia++;
                }
                brutus++;
            }
        }
    }
    vitia      += brutus != numerus ? I : ZEPHYRUM;
    *digestum   = _digerere(*digestum, paria, numerus
        * magnitudo(paria[ZEPHYRUM]));
    redde vitia;
}

/* segmentum contra testem per partes minutas non: per latera */
interior b32
_segmentum_tangit (
          CorporaCapsa c,
    StereometriaVector o,
    StereometriaVector d,
                   f64* t)
{
    f64 a = 0.0;
    f64 b = 1.0;
    i32 i;

    per (i = ZEPHYRUM; i < III; i++)
    {
        f64 q   = (f64)(i == ZEPHYRUM ? o.x : i == I ? o.y : o.z);
        f64 v   = (f64)(i == ZEPHYRUM ? d.x : i == I ? d.y : d.z);
        f64 im  = (f64)(i == ZEPHYRUM ? c.imum.x : i == I ? c.imum.y
            : c.imum.z);
        f64 su  = (f64)(i == ZEPHYRUM ? c.summum.x : i == I
            ? c.summum.y : c.summum.z);
        f64 p;
        f64 r;

        si (!(v > 0.0) && !(v < 0.0))
        {
            si (q < im || q > su)
            {
                redde FALSUM;
            }
            perge;
        }
        p = (v > 0.0 ? im - q : su - q) / v;
        r = (v > 0.0 ? su - q : im - q) / v;
        a = p > a ? p : a;
        b = r < b ? r : b;
    }
    *t = a;
    redde a <= b;
}


/* ========================================================================
 * SECTIONES
 * ======================================================================== */

interior vacuum
_sectio_argumenta (
    CredoContextus* c)
{
         Piscina* p = piscina_generare_dynamicum("index", LXIV * M);
    CorporaIndex* index;
    CorporaCapsa  capsa;
    CorporaCapsa  inversa;
      CorporaPar  paria[IV];
             i32  signa[IV];
             s32  a;
             s32  b;

    (vacuum)c;
    capsa.imum      = stereometria_vector(0.0f, 0.0f, 0.0f);
    capsa.summum    = stereometria_vector(1.0f, 1.0f, 1.0f);
    inversa         = capsa;
    inversa.imum.y  = 2.0f;
    CREDO_NIHIL (corpora_index_creare(p, ZEPHYRUM, 0.0f));
    CREDO_NIHIL (corpora_index_creare(p, II, -1.0f));
    CREDO_NIHIL (corpora_index_creare(NIHIL, II, 0.0f));
    CREDO_NIHIL (corpora_index_creare(p,
        CORPORA_INDEX_CAPACITAS_MAXIMA + I, 0.0f));
    index = corpora_index_creare(p, II, 0.0f);
    CREDO_NECESSE_NON_NIHIL (index);
    CREDO_VERUM (corpora_index_sanus(index));
    CREDO_AEQUALIS_I32 (corpora_index_paria(index, paria, IV),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32 (corpora_index_quaerere(index, capsa, signa, IV),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 (corpora_index_inserere(index, inversa, I),
        CORPORA_FOLIUM_NULLUM);
    a = corpora_index_inserere(index, capsa, VII);
    b = corpora_index_inserere(index, capsa, III);
    CREDO_VERUM (a >= ZEPHYRUM && b >= ZEPHYRUM && a != b);
    CREDO_AEQUALIS_S32 (corpora_index_inserere(index, capsa, V),
        CORPORA_FOLIUM_NULLUM);
    CREDO_AEQUALIS_I32 (corpora_index_numerus(index), II);
    CREDO_AEQUALIS_I32 (corpora_index_paria(index, paria, IV), I);
    CREDO_AEQUALIS_I32 (paria[ZEPHYRUM].minor, III);
    CREDO_AEQUALIS_I32 (paria[ZEPHYRUM].maior, VII);
    CREDO_AEQUALIS_I32 (corpora_index_paria(index, NIHIL, ZEPHYRUM), I);
    /* tabula I loci: minimum signum */
    CREDO_AEQUALIS_I32 (corpora_index_quaerere(index, capsa, signa, I),
        II);
    CREDO_AEQUALIS_I32 (signa[ZEPHYRUM], III);
    CREDO_FALSUM (corpora_index_tollere(index, -I));
    CREDO_FALSUM (corpora_index_tollere(index, C));
    CREDO_VERUM (corpora_index_tollere(index, a));
    CREDO_FALSUM (corpora_index_tollere(index, a));
    CREDO_FALSUM (corpora_index_movere(index, a, capsa, capsa.imum));
    /* intra latam: nihil fit */
    CREDO_FALSUM (corpora_index_movere(index, b, capsa, capsa.imum));
    /* extra latam: lata nova motum quoque continet */
    {
        CorporaCapsa longe;
        CorporaCapsa lata;

        longe.imum    = stereometria_vector(5.0f, 5.0f, 5.0f);
        longe.summum  = stereometria_vector(6.0f, 6.0f, 6.0f);
        CREDO_VERUM (corpora_index_movere(index, b, longe,
            stereometria_vector(-2.0f, 3.0f, 4.0f)));
        lata = corpora_index_capsa(index, b);
        CREDO_VERUM (lata.imum.x <= 3.0f && lata.imum.y <= 5.0f
            && lata.imum.z <= 5.0f && lata.summum.x >= 6.0f
            && lata.summum.y >= 9.0f && lata.summum.z >= 10.0f);
    }
    CREDO_VERUM (corpora_index_sanus(index));
    CREDO_VERUM (corpora_index_tollere(index, b));
    CREDO_AEQUALIS_I32 (corpora_index_numerus(index), ZEPHYRUM);
    CREDO_VERUM (corpora_index_sanus(index));
    piscina_destruere(p);
}

interior vacuum
_sectio_contra_brutam (
    CredoContextus* c)
{
         Piscina* p = piscina_generare_dynamicum("index", M * M);
      CorporaPar* paria;
      CorporaPar* paria_altera;
    CorporaIndex* index;
    CorporaIndex* copia;
          Testis  testes[CORPORUM];
            Sors  s;
  memoriae_index  octeti  = corpora_index_magnitudo(CORPORUM);
             i32  digestum = 0x811C9DC5u;
             i32  vitia   = ZEPHYRUM;
             i32  aegra   = ZEPHYRUM;
             i32  radii   = ZEPHYRUM;
             i32  copiae  = ZEPHYRUM;
             i32  k;

    (vacuum)c;
    sors_seminare(&s, SEMEN, I);
    memset(testes, ZEPHYRUM, magnitudo(testes));
    paria         = (CorporaPar*)piscina_allocare(p, PARIA_MAXIMA
        * magnitudo(CorporaPar));
    paria_altera  = (CorporaPar*)piscina_allocare(p, PARIA_MAXIMA
        * magnitudo(CorporaPar));
    index         = corpora_index_creare(p, CORPORUM, MARGO);
    copia         = corpora_index_creare(p, CORPORUM, MARGO);
    CREDO_NECESSE (index && copia && paria && paria_altera);
    per (k = ZEPHYRUM; k < MM; k++)
    {
        Testis* t = &testes[_signum(sors_intra(&s, CORPORUM))];
           i32  signum = (i32)(t - testes);
           i32  consilium = sors_intra(&s, X);

        si (!t->vivum)
        {
            t->capsa   = _capsa_fortuita(&s);
            t->folium  = corpora_index_inserere(index, t->capsa,
                signum);
            t->vivum   = VERUM;
        }
        alioquin si (consilium == ZEPHYRUM)
        {
            si (!corpora_index_tollere(index, t->folium))
            {
                vitia++;
            }
            t->vivum = FALSUM;
        }
        alioquin
        {
            StereometriaVector motus = _vector_inter(&s,
                -0.2f, 0.2f);

            t->capsa.imum    = stereometria_addere(t->capsa.imum,
                motus);
            t->capsa.summum  = stereometria_addere(t->capsa.summum,
                motus);
            corpora_index_movere(index, t->folium, t->capsa, motus);
        }
        si (t->vivum)
        {
            CorporaCapsa lata = corpora_index_capsa(index, t->folium);

            t->lata = lata;
            /* lata datam continet */
            si (lata.imum.x > t->capsa.imum.x
                || lata.imum.y > t->capsa.imum.y
                || lata.imum.z > t->capsa.imum.z
                || lata.summum.x < t->capsa.summum.x
                || lata.summum.y < t->capsa.summum.y
                || lata.summum.z < t->capsa.summum.z)
            {
                vitia++;
            }
        }
        si (!corpora_index_sanus(index))
        {
            aegra++;
        }
        si (k % X == ZEPHYRUM)
        {
            StereometriaVector origo = _capsa_fortuita(&s).imum;
            StereometriaVector directio = stereometria_scalare(
                _capsa_fortuita(&s).imum, 0.8f);
                           i32 signa[CORPORUM];
                           f32 introitus[CORPORUM];
                           i32 numerus;
                           i32 brutus = ZEPHYRUM;
                           i32 i;
                           i32 m;

            si (k % XXX == ZEPHYRUM)
            {
                directio.y = 0.0f;
            }
            vitia   += _conferre(index, testes, &s, paria, &digestum);
            numerus  = corpora_index_radius(index, origo, directio,
                signa, introitus, CORPORUM);
            per (i = ZEPHYRUM; i < CORPORUM; i++)
            {
                f64 t_verum;

                si (!testes[i].vivum || !_segmentum_tangit(
                    testes[i].lata, origo, directio, &t_verum))
                {
                    perge;
                }
                brutus++;
                per (m = ZEPHYRUM; m < numerus && signa[m] != i; m++)
                {
                }
                si (m == numerus || (f64)introitus[m] - t_verum
                    > 1.0e-5 || t_verum - (f64)introitus[m] > 1.0e-5)
                {
                    radii++;
                }
            }
            per (m = I; m < numerus; m++)
            {
                si (introitus[m] < introitus[m - I])
                {
                    radii++;
                }
            }
            radii    += brutus != numerus ? I : ZEPHYRUM;
            digestum  = _digerere(digestum, introitus, numerus
                * magnitudo(introitus[ZEPHYRUM]));
            /* proximum solum, sine introitu */
            si (numerus > ZEPHYRUM)
            {
                i32 primum;

                si (corpora_index_radius(index, origo, directio,
                    &primum, NIHIL, I) != numerus
                    || primum != signa[ZEPHYRUM])
                {
                    radii++;
                }
            }
        }
    }
    /* copia ipsius status: octeti pares, paria paria */
    memcpy(copia, index, octeti);
    per (k = ZEPHYRUM; k < C; k++)
    {
        Testis* t = &testes[sors_intra(&s, CORPORUM)];

        si (!t->vivum)
        {
            perge;
        }
        t->capsa = _capsa_fortuita(&s);
        corpora_index_movere(index, t->folium, t->capsa,
            t->capsa.imum);
        corpora_index_movere(copia, t->folium, t->capsa,
            t->capsa.imum);
    }
    si (memcmp(copia, index, octeti) != ZEPHYRUM
        || corpora_index_paria(copia, paria_altera, PARIA_MAXIMA)
        != corpora_index_paria(index, paria, PARIA_MAXIMA)
        || memcmp(paria, paria_altera, C * magnitudo(CorporaPar))
        != ZEPHYRUM)
    {
        copiae++;
    }
    CREDO_AEQUALIS_I32 (vitia, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (aegra, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (radii, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (copiae, ZEPHYRUM);
    si (digestum != BITORUM_DIGESTUM)
    {
        imprimere("\n    bita: digestum 0x%08Xu\n", digestum);
    }
    CREDO_AEQUALIS_I32 (digestum, BITORUM_DIGESTUM);
    /* vacare, deinde iterum implere */
    corpora_index_vacare(index);
    CREDO_VERUM (corpora_index_sanus(index));
    CREDO_AEQUALIS_I32 (corpora_index_numerus(index), ZEPHYRUM);
    per (k = ZEPHYRUM; k < CORPORUM; k++)
    {
        corpora_index_inserere(index, testes[k].capsa, k);
    }
    CREDO_AEQUALIS_I32 (corpora_index_numerus(index), CORPORUM);
    CREDO_VERUM (corpora_index_sanus(index));
    piscina_destruere(p);
}

/* capsae in linea, ordine crescente: arbor non fit catena */
interior vacuum
_sectio_figura (
    CredoContextus* c)
{
         Piscina* p = piscina_generare_dynamicum("index", M * M);
    CorporaIndex* index;
             i32  i;

    (vacuum)c;
    index = corpora_index_creare(p, M, 0.0f);
    CREDO_NECESSE_NON_NIHIL (index);
    per (i = ZEPHYRUM; i < M; i++)
    {
        CorporaCapsa capsa;

        capsa.imum    = stereometria_vector((f32)i * 2.0f, 0.0f, 0.0f);
        capsa.summum  = stereometria_vector((f32)i * 2.0f + 1.0f, 1.0f,
            1.0f);
        corpora_index_inserere(index, capsa, i);
    }
    CREDO_VERUM (corpora_index_sanus(index));
    imprimere("\n    figura: altitudo %u ex M in linea\n",
        corpora_index_altitudo(index));
    CREDO_MINOR_I32 (corpora_index_altitudo(index), XL);
    CREDO_AEQUALIS_I32 (corpora_index_paria(index, NIHIL, ZEPHYRUM),
        ZEPHYRUM);
    piscina_destruere(p);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "argumenta", _sectio_argumenta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "contra_brutam", _sectio_contra_brutam, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "figura", _sectio_figura, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("corpora_index", SECTIONES);
}
