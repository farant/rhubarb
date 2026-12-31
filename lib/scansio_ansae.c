/* scansio_ansae.c - vide scansio_ansae.h */

#include "scansio_ansae.h"
#include "corpora_index.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define SPATIUM_ANSARUM   0.2f     /* inter ansas costae unius */
#define ANSAE_PROXIMAE    0.09f    /* propiores una fiunt */
#define SUPERIOR_MINIMA   0.45f    /* normalis.y faciei superioris */
#define DIFFERENTIA       0.22f    /* quanto inferior magis pendeat */
#define COSTAE_CLIVUS     0.65f
#define ACIES_MAXIMA      0.94f    /* cosinus: planius non tenetur */
#define INTUS_PROCUL      12.0f
#define SPATIUM_MANUS     0.12f
#define CANDIDATI         2048u    /* domus genitae densae sunt */
#define UNCIA             1024.0f  /* loci verticum aequandi */

nomen structura {
    StereometriaVector a;
    StereometriaVector b;
    StereometriaVector c;
    StereometriaVector normalis;
                   b32 libera;
                   i32 forma;
} Triangulum;

/* costa trianguli unius; extrema ordinata, ut par eius iuxta cadat */
nomen structura {
    s32 loci[VI];
    i32 triangulum;
} Costa;

structura ScansioFacies {
      Triangulum* triangula;
             i32  triangulorum;
    CorporaIndex* index;
     ScansioAnsa* ansae;
             i32  ansarum;
    CorporaIndex* index_ansarum;
};

interior StereometriaVector
_verticem_legere (
                constans Statua* statua,
    constans StereometriaMatrix* m,
                            i32  index)
{
    constans f32* p = statua->positiones + (memoriae_index)index * III;

    redde stereometria_punctum_transformare(*m, stereometria_vector(
        p[ZEPHYRUM], p[I], p[II]), NIHIL);
}

interior CorporaCapsa
_capsa_trianguli (
    constans Triangulum* t)
{
    CorporaCapsa k;

    k.imum      = t->a;
    k.imum.x    = t->b.x < k.imum.x ? t->b.x : k.imum.x;
    k.imum.x    = t->c.x < k.imum.x ? t->c.x : k.imum.x;
    k.imum.y    = t->b.y < k.imum.y ? t->b.y : k.imum.y;
    k.imum.y    = t->c.y < k.imum.y ? t->c.y : k.imum.y;
    k.imum.z    = t->b.z < k.imum.z ? t->b.z : k.imum.z;
    k.imum.z    = t->c.z < k.imum.z ? t->c.z : k.imum.z;
    k.summum    = t->a;
    k.summum.x  = t->b.x > k.summum.x ? t->b.x : k.summum.x;
    k.summum.x  = t->c.x > k.summum.x ? t->c.x : k.summum.x;
    k.summum.y  = t->b.y > k.summum.y ? t->b.y : k.summum.y;
    k.summum.y  = t->c.y > k.summum.y ? t->c.y : k.summum.y;
    k.summum.z  = t->b.z > k.summum.z ? t->b.z : k.summum.z;
    k.summum.z  = t->c.z > k.summum.z ? t->c.z : k.summum.z;
    redde k;
}

interior i32
_triangula_numerare (
    constans Statua* statua)
{
    i32 totum = ZEPHYRUM;
    i32 n;
    i32 p;

    per (n = ZEPHYRUM; statua && n < statua->nodorum; n++)
    {
        si (statua->nodi[n].rete >= ZEPHYRUM)
        {
            constans StatuaRete* r = &statua->retia[
                statua->nodi[n].rete];

            per (p = ZEPHYRUM; p < r->partium; p++)
            {
                totum += statua->partes[r->pars_prima + p].indicum
                    / III;
            }
        }
    }
    redde totum;
}

interior b32
_triangula_legere (
      ScansioFacies* f,
    constans Statua* statua,
       constans b32* liberae,
                i32  forma,
            Piscina* piscina)
{
    StereometriaMatrix* matrices;
                   i32  n;
                   i32  p;
                   i32  k;

    si (!statua)
    {
        redde VERUM;
    }
    matrices = (StereometriaMatrix*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(statua->nodorum + I)
        * magnitudo(StereometriaMatrix), VIII);
    si (!matrices)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, matrices);
    per (n = ZEPHYRUM; n < statua->nodorum; n++)
    {
        constans StatuaRete* r;

        si (statua->nodi[n].rete < ZEPHYRUM)
        {
            perge;
        }
        r = &statua->retia[statua->nodi[n].rete];
        per (p = ZEPHYRUM; p < r->partium; p++)
        {
            constans StatuaPars* pars = &statua->partes[
                r->pars_prima + p];

            per (k = ZEPHYRUM; k + II < pars->indicum; k += III)
            {
                Triangulum* t = &f->triangula[f->triangulorum];
              constans i32* i = statua->indices + pars->index_primus
                  + k;

                t->a = _verticem_legere(statua, &matrices[n], i[0]);
                t->b = _verticem_legere(statua, &matrices[n], i[I]);
                t->c = _verticem_legere(statua, &matrices[n], i[II]);
                t->normalis = stereometria_normalizare(
                    stereometria_crux(stereometria_subtrahere(t->b,
                        t->a), stereometria_subtrahere(t->c, t->a)));
                t->forma = forma;
                t->libera = liberae && pars->materia >= ZEPHYRUM
                    && liberae[pars->materia];
                si (stereometria_longitudo(t->normalis) < 0.5f)
                {
                    perge;
                }
                f->triangulorum++;
            }
        }
    }
    redde VERUM;
}


/* ==================================================
 * Radii
 * ================================================== */

interior b32
_radius_triangulum (
        constans Triangulum* t,
         StereometriaVector  origo,
         StereometriaVector  directio,
                        f32* distantia)
{
    StereometriaVector ab  = stereometria_subtrahere(t->b, t->a);
    StereometriaVector ac  = stereometria_subtrahere(t->c, t->a);
    StereometriaVector p   = stereometria_crux(directio, ac);
                   f32 d   = stereometria_productum(ab, p);
    StereometriaVector s;
    StereometriaVector q;
                   f32 u;
                   f32 w;

    si (d < 0.0000001f && d > -0.0000001f)
    {
        redde FALSUM;
    }
    s           = stereometria_subtrahere(origo, t->a);
    u           = stereometria_productum(s, p) / d;
    q           = stereometria_crux(s, ab);
    w           = stereometria_productum(directio, q) / d;
    *distantia  = stereometria_productum(ac, q) / d;
    redde u >= -0.00001f && w >= -0.00001f && u + w <= 1.00002f
        && *distantia > 0.0f;
}

b32
scansio_radium_mittere (
    constans ScansioFacies* f,
        StereometriaVector  origo,
        StereometriaVector  directio,
                       f32  distantia,
             ScansioTactus* tactus)
{
    i32 signa[CANDIDATI];
    i32 n = corpora_index_radius(f->index, origo, stereometria_scalare(
        directio, distantia), signa, NIHIL, CANDIDATI);
    i32 k;
    b32 inventus = FALSUM;

    n = n > CANDIDATI ? CANDIDATI : n;
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans Triangulum* t = &f->triangula[signa[k]];
                        f32  d;

        si (   _radius_triangulum(t, origo, directio, &d)
            && d <= distantia && (!inventus || d < tactus->distantia))
        {
            inventus           = VERUM;
            tactus->distantia  = d;
            tactus->normalis   = t->normalis;
            tactus->libera     = t->libera;
            tactus->forma      = t->forma;
            tactus->adversa     = stereometria_productum(t->normalis,
                directio) < 0.0f;
            tactus->locus       = stereometria_addere(origo,
                stereometria_scalare(directio, d));
        }
    }
    redde inventus;
}


/* ==================================================
 * Ansae
 * ================================================== */

interior integer
_costas_comparare (
    constans vacuum* a,
    constans vacuum* b)
{
    constans Costa* p = (constans Costa*)a;
    constans Costa* q = (constans Costa*)b;
               i32  k;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        si (p->loci[k] != q->loci[k])
        {
            redde p->loci[k] < q->loci[k] ? -I : I;
        }
    }
    redde p->triangulum < q->triangulum ? -I
        : p->triangulum > q->triangulum ? I : ZEPHYRUM;
}

interior vacuum
_costam_scribere (
                 Costa* costa,
    StereometriaVector  a,
    StereometriaVector  b,
                   i32  triangulum)
{
    s32 loci[VI];
    i32 k;
    b32 inversa = FALSUM;

    loci[ZEPHYRUM]  = (s32)floor((f64)(a.x * UNCIA) + 0.5);
    loci[I]         = (s32)floor((f64)(a.y * UNCIA) + 0.5);
    loci[II]        = (s32)floor((f64)(a.z * UNCIA) + 0.5);
    loci[III]       = (s32)floor((f64)(b.x * UNCIA) + 0.5);
    loci[IV]        = (s32)floor((f64)(b.y * UNCIA) + 0.5);
    loci[V]         = (s32)floor((f64)(b.z * UNCIA) + 0.5);
    per (k = ZEPHYRUM; k < III; k++)
    {
        si (loci[k] != loci[k + III])
        {
            inversa = loci[k] > loci[k + III];
            frange;
        }
    }
    per (k = ZEPHYRUM; k < VI; k++)
    {
        costa->loci[k] = loci[inversa ? (k + III) % VI : k];
    }
    costa->triangulum = triangulum;
}

/* manus et frons eius patent? punctum paulo ante costam non in solido
 * iacet et inter id et costam nihil est */
interior b32
_ansa_patet (
    constans ScansioFacies* f,
      constans ScansioAnsa* ansa)
{
    StereometriaVector ante = stereometria_addere(ansa->locus,
        stereometria_vector(ansa->foras.x * SPATIUM_MANUS,
            0.05f, ansa->foras.z * SPATIUM_MANUS));
    StereometriaVector supra = stereometria_vector(
        ansa->locus.x - ansa->foras.x * 0.03f, ansa->locus.y + 0.02f,
        ansa->locus.z - ansa->foras.z * 0.03f);
         ScansioTactus t;

    /* intra solidum: facies prima a tergo offenditur */
    si (   scansio_radium_mittere(f, ante, ansa->foras, INTUS_PROCUL,
               &t)
        && !t.adversa)
    {
        redde FALSUM;
    }
    /* digiti supra costam locum habent */
    redde !scansio_radium_mittere(f, supra, stereometria_vector(0.0f,
        1.0f, 0.0f), SPATIUM_MANUS, &t);
}

interior vacuum
_ansam_addere (
         ScansioFacies* f,
    StereometriaVector  locus,
    StereometriaVector  foras,
                   f32  bonitas)
{
     ScansioAnsa* ansa = &f->ansae[f->ansarum];
    CorporaCapsa  capsa;
             i32  proxima;

    ansa->locus    = locus;
    ansa->foras    = foras;
    ansa->bonitas  = bonitas;
    si (   scansio_ansas_quaerere(f, locus, ANSAE_PROXIMAE, &proxima, I)
           > ZEPHYRUM
        || !_ansa_patet(f, ansa))
    {
        redde;
    }
    capsa.imum    = locus;
    capsa.summum  = locus;
    si (corpora_index_inserere(f->index_ansarum, capsa, f->ansarum)
        != CORPORA_FOLIUM_NULLUM)
    {
        f->ansarum++;
    }
}

/* @scribendum FALSUM: numerat tantum. Redde: ansae costae */
interior i32
_costam_iudicare (
     ScansioFacies* f,
    constans Costa* c,
               i32  alterum,
               b32  scribendum)
{
     constans Triangulum* p = &f->triangula[c->triangulum];
     constans Triangulum* q = &f->triangula[alterum];
     constans Triangulum* permutatum;
      StereometriaVector  a = stereometria_vector(
          (f32)c->loci[ZEPHYRUM] / UNCIA, (f32)c->loci[I] / UNCIA,
          (f32)c->loci[II] / UNCIA);
      StereometriaVector b = stereometria_vector(
          (f32)c->loci[III] / UNCIA, (f32)c->loci[IV] / UNCIA,
          (f32)c->loci[V] / UNCIA);
      StereometriaVector via        = stereometria_subtrahere(b, a);
                     f32 longitudo  = stereometria_longitudo(via);
      StereometriaVector medium;
      StereometriaVector foras;
                     f32 acies;
                     i32 numerus;
                     i32 k;

    si (q->normalis.y > p->normalis.y)
    {
        permutatum  = p;
        p           = q;
        q           = permutatum;
    }
    acies = stereometria_productum(p->normalis, q->normalis);
    si (   longitudo < 0.02f || p->normalis.y < SUPERIOR_MINIMA
        || p->normalis.y - q->normalis.y < DIFFERENTIA
        || acies > ACIES_MAXIMA
        || fabs((f64)via.y) > (f64)(COSTAE_CLIVUS * longitudo))
    {
        redde ZEPHYRUM;
    }
    /* convexa: centrum inferioris infra planum superioris iacet */
    medium = stereometria_scalare(stereometria_addere(q->a,
        stereometria_addere(q->b, q->c)), 1.0f / 3.0f);
    si (stereometria_productum(stereometria_subtrahere(medium, a),
        p->normalis) > -0.0001f)
    {
        redde ZEPHYRUM;
    }
    foras = stereometria_vector(q->normalis.x, 0.0f, q->normalis.z);
    si (stereometria_longitudo(foras) < 0.15f)
    {
        redde ZEPHYRUM;
    }
    foras    = stereometria_normalizare(foras);
    numerus  = (i32)(longitudo / SPATIUM_ANSARUM) + I;
    si (scribendum)
    {
        f32 bonitas = p->normalis.y * (1.0f - (acies > 0.0f ? acies
            : 0.0f));

        per (k = ZEPHYRUM; k < numerus; k++)
        {
            _ansam_addere(f, stereometria_miscere(a, b, ((f32)k + 0.5f)
                / (f32)numerus), foras, bonitas);
        }
    }
    redde numerus;
}

interior i32
_costas_percurrere (
     ScansioFacies* f,
    constans Costa* costae,
               i32  costarum,
               b32  scribendum)
{
    i32 totum = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k + I < costarum; k++)
    {
        si (memcmp(costae[k].loci, costae[k + I].loci,
            magnitudo(costae[k].loci)) == ZEPHYRUM)
        {
            totum += _costam_iudicare(f, &costae[k],
                costae[k + I].triangulum, scribendum);
            k++;
        }
    }
    redde totum;
}

/* triangula iam collecta: index, costae, ansae */
b32
scansio_facies_perficere (
    ScansioFacies* f,
          Piscina* piscina)
{
    Costa* costae;
      i32  totum;
      i32  k;
      i32  bona = ZEPHYRUM;

    si (!f || !piscina || f->index || f->triangulorum == ZEPHYRUM)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < f->triangulorum; k++)
    {
        Triangulum t = f->triangula[k];

        t.normalis = stereometria_normalizare(stereometria_crux(
            stereometria_subtrahere(t.b, t.a), stereometria_subtrahere(
                t.c, t.a)));
        /* sine area: nec tenetur nec obstat */
        si (stereometria_longitudo(t.normalis) > 0.5f)
        {
            f->triangula[bona++] = t;
        }
    }
    f->triangulorum = bona;
    si (bona == ZEPHYRUM)
    {
        redde FALSUM;
    }
    f->index = corpora_index_creare(piscina, f->triangulorum, 0.001f);
    si (!f->index)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < f->triangulorum; k++)
    {
        si (corpora_index_inserere(f->index, _capsa_trianguli(
            &f->triangula[k]), k) == CORPORA_FOLIUM_NULLUM)
        {
            redde FALSUM;
        }
    }
    costae = (Costa*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)f->triangulorum * III * magnitudo(Costa),
        VIII);
    si (!costae)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < f->triangulorum; k++)
    {
        constans Triangulum* t = &f->triangula[k];

        _costam_scribere(&costae[k * III], t->a, t->b, k);
        _costam_scribere(&costae[k * III + I], t->b, t->c, k);
        _costam_scribere(&costae[k * III + II], t->c, t->a, k);
    }
    qsort(costae, (size_t)(f->triangulorum * III), magnitudo(Costa),
        _costas_comparare);
    totum = _costas_percurrere(f, costae, f->triangulorum * III, FALSUM)
        + I;
    f->ansae = (ScansioAnsa*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)totum * magnitudo(ScansioAnsa), VIII);
    f->index_ansarum = corpora_index_creare(piscina, totum, 0.0f);
    si (!f->ansae || !f->index_ansarum)
    {
        redde FALSUM;
    }
    (vacuum)_costas_percurrere(f, costae, f->triangulorum * III, VERUM);

    redde VERUM;
}

ScansioFacies*
scansio_facies_ex_statuis (
    constans Statua* constans* statuae,
       constans b32* constans* liberae,
                          i32  numerus,
                      Piscina* piscina)
{
    ScansioFacies* f;
              i32  totum;
              i32  k;

    si (!statuae || !piscina)
    {
        redde NIHIL;
    }
    f = (ScansioFacies*)piscina_allocare_ordinatum(piscina,
        magnitudo(ScansioFacies), VIII);
    si (!f)
    {
        redde NIHIL;
    }
    memset(f, ZEPHYRUM, magnitudo(*f));
    totum = ZEPHYRUM;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        totum += _triangula_numerare(statuae[k]);
    }
    si (totum == ZEPHYRUM)
    {
        redde NIHIL;
    }
    f->triangula = (Triangulum*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)totum * magnitudo(Triangulum), VIII);
    si (!f->triangula)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (!_triangula_legere(f, statuae[k], liberae ? liberae[k]
            : NIHIL, k, piscina))
        {
            redde NIHIL;
        }
    }
    redde scansio_facies_perficere(f, piscina) ? f : NIHIL;
}

interior b32
_capsae_tangunt (
    constans CorporaCapsa* a,
       StereometriaVector  imum,
       StereometriaVector  summum)
{
    redde a->imum.x <= summum.x && a->summum.x >= imum.x
        && a->imum.y <= summum.y && a->summum.y >= imum.y
        && a->imum.z <= summum.z && a->summum.z >= imum.z;
}

/* pars per sphaeram suam (si nota) capsam attingere potest? */
interior b32
_pars_prope (
          constans StatuaSphaera* sphaera,
     constans StereometriaMatrix* m,
              StereometriaVector  imum,
              StereometriaVector  summum)
{
    StereometriaVector c;
    StereometriaVector o;
          CorporaCapsa capsa;
                   f32 modus = 0.0f;
                   i32 k;

    si (!sphaera)
    {
        redde VERUM;
    }
    c = stereometria_punctum_transformare(*m, stereometria_vector(
        sphaera->x, sphaera->y, sphaera->z), NIHIL);
    o = stereometria_punctum_transformare(*m, stereometria_vector(0.0f,
        0.0f, 0.0f), NIHIL);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 l = stereometria_longitudo(stereometria_subtrahere(
            stereometria_punctum_transformare(*m, stereometria_vector(
                k == ZEPHYRUM ? 1.0f : 0.0f, k == I ? 1.0f : 0.0f,
                k == II ? 1.0f : 0.0f), NIHIL), o));

        modus = l > modus ? l : modus;
    }
    modus         *= sphaera->radius;
    capsa.imum    = stereometria_vector(c.x - modus, c.y - modus,
        c.z - modus);
    capsa.summum  = stereometria_vector(c.x + modus, c.y + modus,
        c.z + modus);
    redde _capsae_tangunt(&capsa, imum, summum);
}

nomen structura {
         ScansioFacies* f;
                   i32  copia;
    StereometriaVector  imum;
    StereometriaVector  summum;
               Piscina* piscina;
                   b32  deficit;
} Collectio;

/* @capsa: quae sub inversa @m capsam mundi collectionis continet.
 * FALSUM: @m plana est */
interior b32
_capsam_figurae (
             constans Collectio* q,
    constans StereometriaMatrix* m,
                   CorporaCapsa* capsa)
{
    StereometriaVector a = stereometria_vector(m->e[ZEPHYRUM], m->e[I],
        m->e[II]);
    StereometriaVector b = stereometria_vector(m->e[IV], m->e[V],
        m->e[VI]);
    StereometriaVector c = stereometria_vector(m->e[VIII], m->e[IX],
        m->e[X]);
    StereometriaVector bc  = stereometria_crux(b, c);
    StereometriaVector ca  = stereometria_crux(c, a);
    StereometriaVector ab  = stereometria_crux(a, b);
                   f32 d   = stereometria_productum(a, bc);
                   i32 k;

    si (fabs((f64)d) < 1.0e-12)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        StereometriaVector p;
        StereometriaVector r;

        p.x = (k & I ? q->summum.x : q->imum.x) - m->e[XII];
        p.y = (k & II ? q->summum.y : q->imum.y) - m->e[XIII];
        p.z = (k & IV ? q->summum.z : q->imum.z) - m->e[XIV];
        r = stereometria_vector(stereometria_productum(p, bc) / d,
            stereometria_productum(p, ca) / d,
            stereometria_productum(p, ab) / d);
        si (k == ZEPHYRUM)
        {
            capsa->imum    = r;
            capsa->summum  = r;
        }
        capsa->imum.x = r.x < capsa->imum.x ? r.x : capsa->imum.x;
        capsa->imum.y = r.y < capsa->imum.y ? r.y : capsa->imum.y;
        capsa->imum.z = r.z < capsa->imum.z ? r.z : capsa->imum.z;
        capsa->summum.x  = r.x > capsa->summum.x ? r.x
            : capsa->summum.x;
        capsa->summum.y  = r.y > capsa->summum.y ? r.y
            : capsa->summum.y;
        capsa->summum.z  = r.z > capsa->summum.z ? r.z
            : capsa->summum.z;
    }
    redde VERUM;
}

interior vacuum
_triangulum_addere (
              Collectio* q,
    constans Triangulum* t)
{
    ScansioFacies* f = q->f;

    si (f->triangulorum == q->copia)
    {
                i32  copia = q->copia ? q->copia * II : 4096u;
         Triangulum* nova =
             (Triangulum*)piscina_conari_allocare_ordinatum(q->piscina,
             (memoriae_index)copia * magnitudo(Triangulum), VIII);

        si (!nova)
        {
            q->deficit = VERUM;
            redde;
        }
        si (f->triangulorum)
        {
            memcpy(nova, f->triangula, (memoriae_index)f->triangulorum
                * magnitudo(Triangulum));
        }
        f->triangula  = nova;
        q->copia      = copia;
    }
    f->triangula[f->triangulorum++] = *t;
}

/* Locus calidus est: vertices NUDI cum capsa in spatium figurae
 * lata conferuntur; soli qui eam attingunt in mundum feruntur */
interior vacuum
_locatam_legere (
                 Collectio* q,
     constans StatuaLocata* l,
                       b32  libera,
                       i32  forma)
{
    constans Statua* statua = l->statua;
                i32  n;
                i32  p;
                i32  k;

    per (n = ZEPHYRUM; statua && l->matrices && n < statua->nodorum;
        n++)
    {
        constans StatuaRete* r;
         StereometriaMatrix  m;
               CorporaCapsa  capsa;
                        b32  parata = FALSUM;

        si (statua->nodi[n].rete < ZEPHYRUM)
        {
            perge;
        }
        r = &statua->retia[statua->nodi[n].rete];
        m = stereometria_multiplicare(l->locatio, l->matrices[n]);
        per (p = ZEPHYRUM; p < r->partium; p++)
        {
            constans StatuaPars* pars = &statua->partes[
                r->pars_prima + p];
            constans f32* v = statua->positiones;

            /* folia excisa, vitra, aqua: nihil teneri potest */
            si (   (pars->materia >= ZEPHYRUM
                && (statua->materiae[pars->materia].limen_alpha
                    >= 0.0f
                    || statua->materiae[pars->materia].fluens
                    || statua->materiae[pars->materia].color[III]
                        < 0.99f))
                || !_pars_prope(l->sphaerae ? &l->sphaerae[
                    r->pars_prima + p] : NIHIL, &m, q->imum, q->summum))
            {
                perge;
            }
            si (!parata && !_capsam_figurae(q, &m, &capsa))
            {
                frange;
            }
            parata = VERUM;
            per (k = ZEPHYRUM; k + II < pars->indicum; k += III)
            {
                constans i32* i = statua->indices + pars->index_primus
                    + k;
                constans f32* a = v + (memoriae_index)i[0] * III;
                constans f32* b = v + (memoriae_index)i[I] * III;
                constans f32* c = v + (memoriae_index)i[II] * III;
                  Triangulum  t;

                si (   (a[0] < capsa.imum.x && b[0] < capsa.imum.x
                        && c[0] < capsa.imum.x)
                    || (a[0] > capsa.summum.x && b[0] > capsa.summum.x
                        && c[0] > capsa.summum.x)
                    || (a[II] < capsa.imum.z && b[II] < capsa.imum.z
                        && c[II] < capsa.imum.z)
                    || (a[II] > capsa.summum.z && b[II] > capsa.summum.z
                        && c[II] > capsa.summum.z)
                    || (a[I] < capsa.imum.y && b[I] < capsa.imum.y
                        && c[I] < capsa.imum.y)
                    || (a[I] > capsa.summum.y && b[I] > capsa.summum.y
                        && c[I] > capsa.summum.y))
                {
                    perge;
                }
                t.a         = _verticem_legere(statua, &m, i[0]);
                t.b         = _verticem_legere(statua, &m, i[I]);
                t.c         = _verticem_legere(statua, &m, i[II]);
                t.normalis  = t.a;    /* perficere eam scribit */
                t.forma     = forma;
                t.libera    = libera;
                _triangulum_addere(q, &t);
            }
        }
    }
}

ScansioFacies*
scansio_facies_colligere (
    constans StatuaLocata* locatae,
             constans b32* liberae,
                      i32  numerus,
       StereometriaVector  imum,
       StereometriaVector  summum,
                  Piscina* piscina)
{
    Collectio q;
          i32 k;

    si (!locatae || !piscina)
    {
        redde NIHIL;
    }
    memset(&q, ZEPHYRUM, magnitudo(q));
    q.imum     = imum;
    q.summum   = summum;
    q.piscina  = piscina;
    q.f = (ScansioFacies*)piscina_conari_allocare_ordinatum(piscina,
        magnitudo(ScansioFacies), VIII);
    si (!q.f)
    {
        redde NIHIL;
    }
    memset(q.f, ZEPHYRUM, magnitudo(*q.f));
    per (k = ZEPHYRUM; k < numerus && !q.deficit; k++)
    {
        _locatam_legere(&q, &locatae[k], liberae && liberae[k], k);
    }
    redde q.deficit || q.f->triangulorum == ZEPHYRUM ? NIHIL : q.f;
}

ScansioFacies*
scansio_facies_struere (
    constans Statua* statua,
       constans b32* liberae,
            Piscina* piscina)
{
    redde scansio_facies_ex_statuis(&statua, &liberae, I, piscina);
}

i32
scansio_triangulorum (
    constans ScansioFacies* f)
{
    redde f ? f->triangulorum : ZEPHYRUM;
}

constans ScansioAnsa*
scansio_ansae (
    constans ScansioFacies* f,
                       i32* numerus)
{
    si (numerus)
    {
        *numerus = f->ansarum;
    }
    redde f->ansae;
}

i32
scansio_ansas_quaerere (
    constans ScansioFacies* f,
        StereometriaVector  centrum,
                       f32  radius,
                       i32* indices,
                       i32  capacitas)
{
             i32 signa[CANDIDATI];
    CorporaCapsa capsa;
             i32 n;
             i32 k;
             i32 scriptae = ZEPHYRUM;

    capsa.imum = stereometria_vector(centrum.x - radius,
        centrum.y - radius, centrum.z - radius);
    capsa.summum = stereometria_vector(centrum.x + radius,
        centrum.y + radius, centrum.z + radius);
    n = corpora_index_quaerere(f->index_ansarum, capsa, signa,
        CANDIDATI);
    n = n > CANDIDATI ? CANDIDATI : n;
    per (k = ZEPHYRUM; k < n && scriptae < capacitas; k++)
    {
        si (stereometria_longitudo(stereometria_subtrahere(
            f->ansae[signa[k]].locus, centrum)) <= radius)
        {
            indices[scriptae++] = signa[k];
        }
    }
    redde scriptae;
}
