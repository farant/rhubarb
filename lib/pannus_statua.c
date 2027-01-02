/* pannus_statua.c - vide pannus_statua.h */

#include "pannus_statua.h"
#include <math.h>
#include <string.h>

#define PI         3.14159265f
#define ORA        0.004f     /* pars altitudinis: sectio ima et summa
                               * paulum intra oram */
#define MINIMUM    0.000001f
#define SECTIO_MINIMA  0.5f    /* pars sectionis latissimae */
#define SOLI_MARGO     0.015f
#define SUTURAE_RADIUS 0.016f   /* unitates */
/* axis corporis: cosinus unde syrma a solo tolli incipiat; celeritas */
#define ERECTUM        0.86f
#define PRONUM         0.62f
#define SUSPENDIUM     6.0f    /* per secundam */
#define INFRA_PLANTAS  0.5f    /* partes altitudinis panni */
#define TUBI_SUMMA     0.10f   /* pars tubi super ordinem primum: ibi in
                                * tholum coit */

/* vertex in cella retis: reliquum in axibus cellae */
nomen structura {
    i32 punctum;      /* angulus primus cellae */
    f32 u;            /* secundum columnas */
    f32 v;            /* secundum ordines */
    f32 reliquum[III];    /* tangens, transversa, normalis */
} Ligatura;

structura PannusStatua {
      PannusStatuaForma  forma;
                 Pannus* pannus;
                 Statua* statua;
               Ligatura* ligaturae;
     StereometriaMatrix  identitas;
     StereometriaMatrix  sedes;            /* nunc: quies -> mundus */
     StereometriaMatrix  inversa_sedis;    /* matrix quietis inversa */
     StereometriaMatrix  membra[PANNUS_MEMBRA_MAXIMA];
     StereometriaMatrix  inversae[PANNUS_MEMBRA_MAXIMA];
    PannusStatuaMembrum  loca_membrorum[PANNUS_MEMBRA_MAXIMA];
     StereometriaMatrix  inversa_innixi;
                    i32* sub_innixo;       /* puncta retis */
                    f32* altitudines;      /* eorum in quiete, supra
                                           * faciem innixi; >= 0 */
                   i32 sub_innixo_numerus;
    StereometriaVector centrum;          /* in quiete */
                   f32 radius;
                   f32 via;              /* quantum pannus vagari possit */
                   b32 pendet;           /* quies altera adest */
                   f32 altitudo;         /* vestis quiescentis */
                   b32 suspensa;
                   f32 suspensum;        /* lenitum, 0 .. 1 */
};

/* sectio nodi plano y */
nomen structura {
    f32 angulus_minimus;
    f32 angulus_maximus;
    b32 adest;
} Sectio;

nomen structura {
    StereometriaVector* loci;       /* III per triangulum, in quiete */
                   i32  numerus;
                   f32  imum;
                   f32  summum;
                   f32  angulus;    /* medius plagae */
    StereometriaVector  medium;     /* axis */
                   b32  tubus;
                Sectio* sectiones;  /* ordines */
} Plaga;


/* ==================================================
 * Sectio
 * ================================================== */

/* angulus contra medium plagae, in (-PI, PI] */
interior f32
_angulus (
    StereometriaVector q,
    StereometriaVector medium,
                   f32 contra)
{
    f32 a = (f32)atan2((f64)(q.x - medium.x), (f64)(q.z - medium.z))
        - contra;

    dum (a > PI)
    {
        a -= 2.0f * PI;
    }
    dum (a <= -PI)
    {
        a += 2.0f * PI;
    }
    redde a;
}

/* triangulum plano y secare: segmentum. Redde: secatur */
interior b32
_segmentum (
    constans StereometriaVector* t,
                            f32  y,
             StereometriaVector* a,
             StereometriaVector* b)
{
    i32 n = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        StereometriaVector p = t[k];
        StereometriaVector q = t[(k + I) % III];

        si ((p.y < y) != (q.y < y))
        {
            *(n ? b : a) = stereometria_miscere(p, q, (y - p.y) / (q.y
                - p.y));
            n++;
        }
    }
    redde n >= II;
}

interior f32
_altitudo_ordinis (
    constans Plaga* g,
               i32  ordo,
               i32  ordines)
{
    f32 h      = g->summum - g->imum;
    f32 supra  = g->tubus ? TUBI_SUMMA : ORA;

    redde g->summum - h * (supra + (1.0f - ORA - supra) * (f32)ordo
        / (f32)(ordines - I));
}

interior vacuum
_sectionem_metiri (
                 constans Plaga* g,
             StereometriaVector  medium,
                            f32  y,
                         Sectio* s)
{
    i32 k;

    memset(s, ZEPHYRUM, magnitudo(*s));
    per (k = ZEPHYRUM; k < g->numerus; k += III)
    {
        StereometriaVector p[II];
                       i32 j;

        si (!_segmentum(g->loci + k, y, &p[ZEPHYRUM], &p[I]))
        {
            perge;
        }
        per (j = ZEPHYRUM; j < II; j++)
        {
            f32 a = _angulus(p[j], medium, g->angulus);

            s->angulus_minimus = !s->adest || a < s->angulus_minimus
                ? a : s->angulus_minimus;
            s->angulus_maximus = !s->adest || a > s->angulus_maximus
                ? a : s->angulus_maximus;
            s->adest = VERUM;
        }
    }
    si (g->tubus)
    {
        s->angulus_minimus = -PI;
        s->angulus_maximus = PI;
    }
}

/* superficies extima plagae in plano y sub angulo; 0: nulla */
interior f32
_radius_sectionis (
          constans Plaga* g,
      StereometriaVector  medium,
                     f32  y,
                     f32  angulus)
{
    f32 dx  = (f32)sin((f64)(angulus + g->angulus));
    f32 dz  = (f32)cos((f64)(angulus + g->angulus));
    f32 r   = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < g->numerus; k += III)
    {
        StereometriaVector a;
        StereometriaVector b;
                       f32 ta;
                       f32 tb;
                       f32 u;

        si (!_segmentum(g->loci + k, y, &a, &b))
        {
            perge;
        }
        ta = (a.x - medium.x) * dz - (a.z - medium.z) * dx;
        tb = (b.x - medium.x) * dz - (b.z - medium.z) * dx;
        si ((ta < 0.0f) == (tb < 0.0f))
        {
            perge;
        }
        a = stereometria_miscere(a, b, ta / (ta - tb));
        u = (a.x - medium.x) * dx + (a.z - medium.z) * dz;
        r = u > r ? u : r;
    }
    redde r;
}

/* puncta plagae; FALSUM: sectio aliqua vacua est */
interior b32
_plagam_secare (
    constans PannusStatuaForma* f,
                         Plaga* g,
            StereometriaVector* puncta)
{
    f32 latissima = 0.0f;
    i32 o;
    i32 k;

    per (o = ZEPHYRUM; o < f->ordines; o++)
    {
           f32  y       = _altitudo_ordinis(g, o, f->ordines);
           f32  prior   = 0.0f;
           i32  vacuae  = ZEPHYRUM;
        Sectio* s       = &g->sectiones[o];

        _sectionem_metiri(g, g->medium, y, s);
        si (!s->adest)
        {
            redde FALSUM;
        }
        per (k = ZEPHYRUM; k < f->columnae; k++)
        {
            /* extremi paulum intra oram, ubi radius certus est */
            f32 t = (f32)k / (f32)(f->columnae - I);
            f32 a = s->angulus_minimus + (s->angulus_maximus
                - s->angulus_minimus) * t;
            f32 b = s->angulus_minimus + (s->angulus_maximus
                - s->angulus_minimus) * (0.01f + 0.98f * t);
            f32 r = _radius_sectionis(g, g->medium, y, b);
            i32 j;

            si (r <= 0.0f)
            {
                r       = prior;
                vacuae  += prior > 0.0f ? ZEPHYRUM : I;
            }
            alioquin si (vacuae)
            {
                /* ora prima sine superficie: radius proximus */
                per (j = ZEPHYRUM; j < vacuae; j++)
                {
                    StereometriaVector* q = &puncta[o * f->columnae
                        + j];

                    q->x = g->medium.x + q->x * r;
                    q->z = g->medium.z + q->z * r;
                }
                vacuae = ZEPHYRUM;
            }
            prior = r;
            {
                f32 dx = (f32)sin((f64)(a + g->angulus));
                f32 dz = (f32)cos((f64)(a + g->angulus));

                puncta[o * f->columnae + k] = r > 0.0f
                    ? stereometria_vector(g->medium.x + dx * r, y,
                        g->medium.z + dz * r)
                    : stereometria_vector(dx, y, dz);
            }
        }
        si (vacuae)
        {
            redde FALSUM;
        }
        latissima = s->angulus_maximus - s->angulus_minimus > latissima
            ? s->angulus_maximus - s->angulus_minimus : latissima;
    }
    /* sectio multo angustior ceteris non pannum sed rem prominentem
     * (filum, lorum) secat: vertices procul a reti ligarentur */
    per (o = ZEPHYRUM; o < f->ordines; o++)
    {
        si (g->sectiones[o].angulus_maximus - g->sectiones[
            o].angulus_minimus < latissima * SECTIO_MINIMA)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Ligaturae
 * ================================================== */

nomen structura {
    StereometriaVector locus;
    StereometriaVector tangens;
    StereometriaVector transversa;
    StereometriaVector normalis;
} Cella;

/* longitudo una; nulla manet nulla */
interior vacuum
_directionem_ponere (
    StereometriaVector* v)
{
    f32 l = (f32)sqrt((f64)(v->x * v->x + v->y * v->y + v->z * v->z));

    si (l > 0.0f)
    {
        l     = 1.0f / l;
        v->x  *= l;
        v->y  *= l;
        v->z  *= l;
    }
}

interior Cella
_cella (
    constans StereometriaVector* loci,
    constans StereometriaVector* normales,
              constans Ligatura* l,
                            i32  columnae)
{
    constans StereometriaVector* a   = loci + l->punctum;
    constans StereometriaVector* b   = a + columnae;
    constans StereometriaVector* na  = normales + l->punctum;
    constans StereometriaVector* nb  = na + columnae;
                            f32  u0   = (1.0f
                                - l->u) * (1.0f - l->v);
                            f32 u1   =
                                l->u * (1.0f - l->v);
                            f32 u2   = (1.0f
                                - l->u) * l->v;
                            f32 u3   =
                                l->u * l->v;
                            f32 w    = 1.0f
                                - l->v;
                            f32 d;
                          Cella c;

    c.locus.x = a[0].x * u0 + a[I].x * u1 + b[0].x * u2 + b[I].x * u3;
    c.locus.y = a[0].y * u0 + a[I].y * u1 + b[0].y * u2 + b[I].y * u3;
    c.locus.z = a[0].z * u0 + a[I].z * u1 + b[0].z * u2 + b[I].z * u3;
    /* scalares: vertices milia quoque quadro (pannus.worklog) */
    c.normalis.x  = na[0].x * u0 + na[I].x * u1 + nb[0].x * u2
        + nb[I].x * u3;
    c.normalis.y  = na[0].y * u0 + na[I].y * u1 + nb[0].y * u2
        + nb[I].y * u3;
    c.normalis.z  = na[0].z * u0 + na[I].z * u1 + nb[0].z * u2
        + nb[I].z * u3;
    _directionem_ponere(&c.normalis);
    c.tangens.x = (a[I].x - a[0].x) * w + (b[I].x - b[0].x) * l->v;
    c.tangens.y = (a[I].y - a[0].y) * w + (b[I].y - b[0].y) * l->v;
    c.tangens.z = (a[I].z - a[0].z) * w + (b[I].z - b[0].z) * l->v;
    d = c.tangens.x * c.normalis.x + c.tangens.y * c.normalis.y
        + c.tangens.z * c.normalis.z;
    c.tangens.x -= c.normalis.x * d;
    c.tangens.y -= c.normalis.y * d;
    c.tangens.z -= c.normalis.z * d;
    _directionem_ponere(&c.tangens);
    c.transversa.x = c.normalis.y * c.tangens.z - c.normalis.z
        * c.tangens.y;
    c.transversa.y = c.normalis.z * c.tangens.x - c.normalis.x
        * c.tangens.z;
    c.transversa.z = c.normalis.x * c.tangens.y - c.normalis.y
        * c.tangens.x;
    redde c;
}

/* @q in cella proxima retis dati: u et v in plano cellae */
interior vacuum
_cellam_proximam (
     constans PannusStatua* p,
                       i32  plaga,
        StereometriaVector  q,
                  Ligatura* l)
{
     constans PannusStatuaForma* f       = &p->forma;
    constans StereometriaVector* loci    = pannus_puncta(p->pannus);
                            f32  optima  = -1.0f;
                            i32  o;
                            i32  k;

    per (o = ZEPHYRUM; o + I < f->ordines; o++)
    {
        per (k = ZEPHYRUM; k + I < f->columnae; k++)
        {
            i32 n = (plaga * f->ordines + o) * f->columnae + k;
            StereometriaVector a = stereometria_subtrahere(loci[n + I],
                loci[n]);
            StereometriaVector b = stereometria_subtrahere(loci[n
                + f->columnae], loci[n]);
            StereometriaVector d = stereometria_subtrahere(q, loci[n]);
                           f32 aa =
                               stereometria_productum(a, a);
                           f32 ab =
                               stereometria_productum(a, b);
                           f32 bb =
                               stereometria_productum(b, b);
                           f32 da =
                               stereometria_productum(d, a);
                           f32 db =
                               stereometria_productum(d, b);
                           f32 det = aa * bb - ab * ab;
                           f32 u;
                           f32 v;
                           f32 s;

            si (det < MINIMUM * MINIMUM)
            {
                perge;
            }
            u = (da * bb - db * ab) / det;
            v = (db * aa - da * ab) / det;
            u = u < 0.0f ? 0.0f : u > 1.0f ? 1.0f : u;
            v = v < 0.0f ? 0.0f : v > 1.0f ? 1.0f : v;
            s = stereometria_longitudo(stereometria_subtrahere(d,
                stereometria_miscere(stereometria_scalare(a, u),
                    stereometria_addere(b, stereometria_scalare(
                        stereometria_subtrahere(loci[n + f->columnae
                            + I], loci[n + f->columnae]), u)), v)));
            si (optima < 0.0f || s < optima)
            {
                optima      = s;
                l->punctum  = n;
                l->u        = u;
                l->v        = v;
            }
        }
    }
}

/* punctum suturae proximum: tunica interior utriusque plagae eidem
 * puncto ligatur, ne rima pateat. VERUM si inventum */
interior b32
_suturam_quaerere (
     constans PannusStatua* p,
                       i32  plaga,
        StereometriaVector  q,
                  Ligatura* l)
{
     constans PannusStatuaForma* f     = &p->forma;
    constans StereometriaVector* loci  = pannus_puncta(p->pannus);
                            i32  o;
                            i32  k;

    per (o = ZEPHYRUM; f->consuta && o < f->ordines; o++)
    {
        per (k = ZEPHYRUM; k < II; k++)
        {
            i32 n = (plaga * f->ordines + o) * f->columnae
                + k * (f->columnae - I);

            si (stereometria_longitudo(stereometria_subtrahere(q,
                loci[n])) < SUTURAE_RADIUS)
            {
                b32 ima = o + I == f->ordines;

                l->punctum  = n - k - (ima ? f->columnae : ZEPHYRUM);
                l->u        = k ? 1.0f : 0.0f;
                l->v        = ima ? 1.0f : 0.0f;
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

interior vacuum
_ligare (
            PannusStatua* p,
          constans Plaga* g,
                     i32  plaga,
      StereometriaVector  q,
                Ligatura* l)
{
    constans PannusStatuaForma* f = &p->forma;
    f32 summa = _altitudo_ordinis(g, ZEPHYRUM, f->ordines);
    f32 ima = _altitudo_ordinis(g, f->ordines - I, f->ordines);
    f32 r = (summa - q.y) / (summa - ima) * (f32)(f->ordines - I);
    f32 minimus;
    f32 maximus;
    f32 c;
    i32 o;
    i32 k;
    b32 sutura = FALSUM;
    Cella cella;

    si (f->retia[plaga])
    {
        sutura = _suturam_quaerere(p, plaga, q, l);
        si (!sutura)
        {
            _cellam_proximam(p, plaga, q, l);
        }
        cella = _cella(pannus_puncta(p->pannus),
            pannus_normales(p->pannus), l, f->columnae);
        q = stereometria_subtrahere(q, cella.locus);
        l->reliquum[ZEPHYRUM] = stereometria_productum(q,
            cella.tangens);
        l->reliquum[I]   = stereometria_productum(q, cella.transversa);
        l->reliquum[II]  = stereometria_productum(q, cella.normalis);
        si (sutura)
        {
            /* normalis sola utrique plagae communis est */
            l->reliquum[ZEPHYRUM]  = 0.0f;
            l->reliquum[I]         = 0.0f;
        }
        redde;
    }
    r     = r < 0.0f ? 0.0f : r;
    o     = (i32)r;
    o     = o > f->ordines - II ? f->ordines - II : o;
    l->v  = r - (f32)o > 1.0f ? 1.0f : r - (f32)o;
    minimus  = g->sectiones[o].angulus_minimus * (1.0f - l->v)
        + g->sectiones[o + I].angulus_minimus * l->v;
    maximus  = g->sectiones[o].angulus_maximus * (1.0f - l->v)
        + g->sectiones[o + I].angulus_maximus * l->v;
    c        = (_angulus(q, g->medium, g->angulus) - minimus) / (maximus
        - minimus) * (f32)(f->columnae - I);
    c           = c < 0.0f ? 0.0f : c;
    k           = (i32)c;
    k           = k > f->columnae - II ? f->columnae - II : k;
    l->u        = c - (f32)k > 1.0f ? 1.0f : c - (f32)k;
    l->punctum  = (plaga * f->ordines + o) * f->columnae + k;
    cella    = _cella(pannus_puncta(p->pannus),
        pannus_normales(p->pannus), l, f->columnae);
    q = stereometria_subtrahere(q, cella.locus);
    l->reliquum[ZEPHYRUM] = stereometria_productum(q, cella.tangens);
    l->reliquum[I] = stereometria_productum(q, cella.transversa);
    l->reliquum[II] = stereometria_productum(q, cella.normalis);
}

/* vertices ex reti */
interior vacuum
_vertices_ponere (
    PannusStatua* p,
             f32  scala)
{
    constans StereometriaVector* loci      = pannus_puncta(p->pannus);
    constans StereometriaVector* normales  = pannus_normales(p->pannus);
                            f32* q         =
                                p->statua->positiones;
                            i32 k;

    per (k = ZEPHYRUM; k < p->statua->verticum; k++, q += III)
    {
        constans Ligatura* l = &p->ligaturae[k];
        Cella c = _cella(loci, normales, l, p->forma.columnae);
          f32 a = l->reliquum[ZEPHYRUM] * scala;
          f32 b = l->reliquum[I] * scala;
          f32 d = l->reliquum[II] * scala;

        q[ZEPHYRUM] = c.locus.x + c.tangens.x * a + c.transversa.x * b
            + c.normalis.x * d;
        q[I] = c.locus.y + c.tangens.y * a + c.transversa.y * b
            + c.normalis.y * d;
        q[II] = c.locus.z + c.tangens.z * a + c.transversa.z * b
            + c.normalis.z * d;
    }
}


/* ==================================================
 * Structura
 * ================================================== */

interior vacuum*
_allocare (
           Piscina* piscina,
    memoriae_index  mensura)
{
    vacuum* m = piscina_conari_allocare_ordinatum(piscina, mensura,
        VIII);

    si (m)
    {
        memset(m, ZEPHYRUM, mensura);
    }
    redde m;
}

/* matrix sine obliquitate, scala aequali: inversa */
interior StereometriaMatrix
_inversa (
    StereometriaMatrix m)
{
    StereometriaMatrix r = stereometria_identitas();
                   f32 s = m.e[ZEPHYRUM] * m.e[ZEPHYRUM] + m.e[I]
                       * m.e[I] + m.e[II] * m.e[II];
                   i32 k;
                   i32 j;

    s = s > MINIMUM ? 1.0f / s : 0.0f;
    per (k = ZEPHYRUM; k < III; k++)
    {
        per (j = ZEPHYRUM; j < III; j++)
        {
            r.e[k * IV + j] = m.e[j * IV + k] * s;
        }
    }
    per (j = ZEPHYRUM; j < III; j++)
    {
        r.e[XII + j] = -(r.e[j] * m.e[XII] + r.e[IV + j] * m.e[XIII]
            + r.e[VIII + j] * m.e[XIV]);
    }
    redde r;
}

/* statua panni: partes nodorum, vertices adhuc in quiete */
interior Statua*
_statuam_excerpere (
                         Piscina* piscina,
                 constans Statua* s,
      constans PannusStatuaForma* f,
     constans StereometriaMatrix* quies,
                           Plaga* plagae,
                             i32* plagae_verticum)
{
    Statua* r = (Statua*)_allocare(piscina, magnitudo(Statua));
       i32* nova;
       i32  partium = ZEPHYRUM;
       i32  indicum = ZEPHYRUM;
       i32  n;
       i32  k;
       i32  j;

    per (n = ZEPHYRUM; n < f->nodorum; n++)
    {
        constans StatuaRete* rete = &s->retia[s->nodi[f->nodi[n]].rete];

        partium            += rete->partium;
        plagae[n].numerus  = ZEPHYRUM;
        per (k = ZEPHYRUM; k < rete->partium; k++)
        {
            plagae[n].numerus += s->partes[rete->pars_prima
                + k].indicum;
        }
        indicum         += plagae[n].numerus;
        plagae[n].loci  = (StereometriaVector*)_allocare(piscina,
            (memoriae_index)(plagae[n].numerus + I)
                * magnitudo(StereometriaVector));
        si (!plagae[n].loci)
        {
            redde NIHIL;
        }
    }
    nova = (i32*)_allocare(piscina,
        (memoriae_index)(s->verticum + I) * magnitudo(i32));
    si (!r || !nova || indicum == ZEPHYRUM)
    {
        redde NIHIL;
    }
    r->nodi         = (StatuaNodus*)_allocare(piscina,
        magnitudo(StatuaNodus));
    r->retia        = (StatuaRete*)_allocare(piscina,
        magnitudo(StatuaRete));
    r->partes       = (StatuaPars*)_allocare(piscina,
        (memoriae_index)partium * magnitudo(StatuaPars));
    r->positiones   = (f32*)_allocare(piscina, (memoriae_index)indicum
        * III * magnitudo(f32));
    /* normales quietis manent: pictor eas ex facie ipsa computat */
    r->normales     = (f32*)_allocare(piscina, (memoriae_index)indicum
        * III * magnitudo(f32));
    r->coordinatae  = (f32*)_allocare(piscina, (memoriae_index)indicum
        * II * magnitudo(f32));
    r->indices      = (i32*)_allocare(piscina, (memoriae_index)indicum
        * magnitudo(i32));
    si (   !r->nodi || !r->retia || !r->partes || !r->positiones
        || !r->normales || !r->coordinatae || !r->indices)
    {
        redde NIHIL;
    }
    r->nodorum         = I;
    r->nodi->parens    = -1;
    r->nodi->rotatio   = stereometria_quaternio_identitas();
    r->nodi->scala     = stereometria_vector(1.0f, 1.0f, 1.0f);
    r->retium          = I;
    r->retia->partium  = partium;
    r->materiae        = s->materiae;
    r->materiarum      = s->materiarum;
    r->texturae        = s->texturae;
    r->texturarum      = s->texturarum;
    r->unitates_mundi  = VERUM;
    per (n = ZEPHYRUM; n < f->nodorum; n++)
    {
        constans StatuaRete* rete = &s->retia[s->nodi[f->nodi[n]].rete];
                        i32  lecti = ZEPHYRUM;

        /* vertex duobus nodis communis bis scribitur */
        memset(nova, ZEPHYRUM, (memoriae_index)s->verticum
            * magnitudo(i32));
        per (k = ZEPHYRUM; k < rete->partium; k++)
        {
            constans StatuaPars* pars = &s->partes[rete->pars_prima
                + k];
            StatuaPars* haec = &r->partes[r->partium++];

            haec->index_primus  = r->indicum;
            haec->indicum       = pars->indicum;
            haec->materia       = pars->materia;
            per (j = ZEPHYRUM; j < pars->indicum; j++)
            {
                i32 v = s->indices[pars->index_primus + j];
                StereometriaVector q =
                    stereometria_punctum_transformare(
                    quies[f->nodi[n]], stereometria_vector(
                        s->positiones[v * III],
                        s->positiones[v * III + I],
                        s->positiones[v * III + II]), NIHIL);

                si (!nova[v])
                {
                    f32* locus = r->positiones + r->verticum * III;

                    locus[ZEPHYRUM]  = q.x;
                    locus[I]         = q.y;
                    locus[II]        = q.z;
                    memcpy(r->normales + r->verticum * III,
                        s->normales + v * III, III * magnitudo(f32));
                    memcpy(r->coordinatae + r->verticum * II,
                        s->coordinatae + v * II, II * magnitudo(f32));
                    plagae_verticum[r->verticum]  = n;
                    nova[v]                       = ++r->verticum;
                }
                r->indices[r->indicum++]  = nova[v] - I;
                plagae[n].loci[lecti++]   = q;
            }
        }
    }
    redde statua_finire(r, piscina) ? r : NIHIL;
}

interior b32
_plagam_metiri (
    constans PannusStatuaForma* f,
                       Piscina* piscina,
                         Plaga* g)
{
    StereometriaVector medium = stereometria_vector(0.0f, 0.0f, 0.0f);
                   i32 k;

    g->imum = g->summum = g->numerus ? g->loci->y : 0.0f;
    per (k = ZEPHYRUM; k < g->numerus; k++)
    {
        f32 y = g->loci[k].y;

        medium     = stereometria_addere(medium, g->loci[k]);
        g->imum    = y < g->imum ? y : g->imum;
        g->summum  = y > g->summum ? y : g->summum;
    }
    si (g->numerus == ZEPHYRUM || g->summum - g->imum < MINIMUM)
    {
        redde FALSUM;
    }
    medium        = stereometria_scalare(medium, 1.0f
        / (f32)g->numerus);
    g->medium  = f->medium;
    g->tubus   = f->tubi;
    si (g->tubus)
    {
        StereometriaVector a = *g->loci;
        StereometriaVector b = a;

        per (k = ZEPHYRUM; k < g->numerus; k++)
        {
            StereometriaVector q = g->loci[k];

            a.x = q.x < a.x ? q.x : a.x;
            a.z = q.z < a.z ? q.z : a.z;
            b.x = q.x > b.x ? q.x : b.x;
            b.z = q.z > b.z ? q.z : b.z;
        }
        g->medium    = stereometria_miscere(a, b, 0.5f);
        /* commissura retro latet */
        g->angulus   = 0.0f;
        medium       = stereometria_addere(g->medium,
            stereometria_vector(0.0f, 0.0f, 1.0f));
    }
    g->angulus    = (f32)atan2((f64)(medium.x - g->medium.x),
        (f64)(medium.z - g->medium.z));
    g->sectiones  = (Sectio*)_allocare(piscina,
        (memoriae_index)f->ordines * magnitudo(Sectio));
    redde g->sectiones != NIHIL;
}

interior b32
_formam_probare (
               constans Statua* s,
    constans PannusStatuaForma* f)
{
    i32 k;

    si (   !s || !f || f->nodorum == ZEPHYRUM
        || f->nodorum > PANNUS_NODI_MAXIMI || f->sedes >= s->nodorum
        || f->ordines < II || f->columnae < II
        || f->membrorum > PANNUS_MEMBRA_MAXIMA)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < f->nodorum; k++)
    {
        si (f->nodi[k] >= s->nodorum || s->nodi[f->nodi[k]].rete < 0)
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < f->membrorum; k++)
    {
        si (   f->membra[k].nodus >= s->nodorum
            || f->membra[k].sola > f->nodorum)
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; f->tubi && k < f->nodorum; k++)
    {
        si (   f->superius[k] >= f->membrorum
            || f->inferius[k] >= f->membrorum)
        {
            redde FALSUM;
        }
    }
    redde f->innixum.limes <= 0.0f || f->innixum.nodus < s->nodorum;
}

/* quantum @q (spatium quietis) ultra faciem innixi foras exstet */
interior f32
_supra_innixum (
    constans PannusStatuaInnixum* i,
              StereometriaVector  q)
{
    redde stereometria_productum(stereometria_subtrahere(q, i->medium),
        i->foras);
}

/* puncta retis quae in quiete sub innixo iacent */
interior b32
_innixum_parare (
                          Piscina* piscina,
                     PannusStatua* p,
      constans StereometriaVector* puncta,
                              i32  numerus,
      constans StereometriaMatrix* quies)
{
    constans PannusStatuaInnixum* i = &p->forma.innixum;
                             i32  k;

    si (i->limes <= 0.0f)
    {
        redde VERUM;
    }
    p->inversa_innixi  = _inversa(quies[i->nodus]);
    p->sub_innixo      = (i32*)_allocare(piscina,
        (memoriae_index)numerus * magnitudo(i32));
    p->altitudines     = (f32*)_allocare(piscina,
        (memoriae_index)numerus * magnitudo(f32));
    si (!p->sub_innixo || !p->altitudines)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        StereometriaVector d = stereometria_subtrahere(puncta[k],
            i->medium);
                       f32 h     = stereometria_productum(d, i->foras);
                       f32 lata  = d.x * i->foras.z - d.z * i->foras.x;

        /* latus adversum corporis longe intus est */
        si (   d.y > i->dimidia_alta || d.y < -i->dimidia_alta
            || lata > i->dimidia_lata || lata < -i->dimidia_lata
            || h < -i->dimidia_lata)
        {
            perge;
        }
        p->altitudines[p->sub_innixo_numerus]   = h > 0.0f ? h : 0.0f;
        p->sub_innixo[p->sub_innixo_numerus++]  = k;
    }
    redde VERUM;
}

/* ordo quisque tubi quae ossa sequatur */
interior vacuum
_ductus_ponere (
    constans PannusStatuaForma* f,
                constans Plaga* plagae,
                  PannusDuctus* ductus)
{
    i32 g;
    i32 o;

    per (g = ZEPHYRUM; g < f->nodorum; g++)
    {
        per (o = ZEPHYRUM; o < f->ordines; o++, ductus++)
        {
            f32 y      = _altitudo_ordinis(&plagae[g], o, f->ordines);
            b32 supra  = y > 0.5f * (f->coxa + f->flexus);
            f32 u = 0.5f + ((supra ? f->coxa : f->flexus) - y)
                / (f->lenitas > MINIMUM ? f->lenitas : MINIMUM);

            u               = u < 0.0f ? 0.0f : u > 1.0f ? 1.0f : u;
            ductus->a       = supra ? f->membrorum : f->superius[g];
            ductus->b       = supra ? f->superius[g] : f->inferius[g];
            ductus->pondus  = u * u * (3.0f - 2.0f * u);
        }
    }
}

PannusStatua*
pannus_statua_creare (
                       Piscina* piscina,
               constans Statua* statua,
    constans PannusStatuaForma* forma)
{
                 Plaga  plagae[PANNUS_NODI_MAXIMI];
         PannusMembrum  membra[PANNUS_MEMBRA_MAXIMA];
    StereometriaVector  media[PANNUS_NODI_MAXIMI];
                   i32  solis[PANNUS_MEMBRA_MAXIMA];
                   f32  vagationes[PANNUS_NODI_MAXIMI];
                   f32  latissima  = 1.0f;
                   b32  laxior     = FALSUM;
          PannusDuctus* ductus     = NIHIL;
           PannusForma  f;
          PannusStatua* p;
    StereometriaMatrix* quies;
    StereometriaVector* puncta;
    StereometriaVector* pendentia = NIHIL;
                   i32* plagae_verticum;
                   i32  plaga;
                   i32  k;

    si (!piscina || !_formam_probare(statua, forma))
    {
        redde NIHIL;
    }
    memset(plagae, ZEPHYRUM, magnitudo(plagae));
    plaga  = forma->ordines * forma->columnae;
    p      = (PannusStatua*)_allocare(piscina, magnitudo(*p));
    quies   = (StereometriaMatrix*)_allocare(piscina,
        (memoriae_index)statua->nodorum
            * magnitudo(StereometriaMatrix));
    puncta  = (StereometriaVector*)_allocare(piscina,
        (memoriae_index)(plaga * forma->nodorum)
            * magnitudo(StereometriaVector));
    plagae_verticum = (i32*)_allocare(piscina,
        (memoriae_index)(statua->indicum + I) * magnitudo(i32));
    si (!p || !quies || !puncta || !plagae_verticum)
    {
        redde NIHIL;
    }
    statua_positura(statua, -1, 0.0f, quies);
    p->forma         = *forma;
    p->forma.membra  = NIHIL;
    per (k = ZEPHYRUM; k < forma->membrorum; k++)
    {
        p->loca_membrorum[k] = forma->membra[k];
    }
    p->statua        = _statuam_excerpere(piscina, statua, forma, quies,
        plagae, plagae_verticum);
    si (!p->statua)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < forma->nodorum; k++)
    {
        vagationes[k]  = forma->vagationes[k] > 0.0f
            ? forma->vagationes[k] : 1.0f;
        laxior         = laxior || forma->vagationes[k] > 0.0f;
        latissima      = vagationes[k] > latissima ? vagationes[k]
            : latissima;
        si (   !_plagam_metiri(forma, piscina, &plagae[k])
            || (!forma->retia[k] && !_plagam_secare(forma, &plagae[k],
                puncta + k * plaga)))
        {
            redde NIHIL;
        }
        si (forma->retia[k])
        {
            memcpy(puncta + k * plaga, forma->retia[k],
                (memoriae_index)plaga * magnitudo(StereometriaVector));
        }
        media[k]   = plagae[k].medium;
        p->pendet  = p->pendet || forma->pendentia[k];
        p->altitudo = plagae[k].summum - plagae[k].imum > p->altitudo
            ? plagae[k].summum - plagae[k].imum : p->altitudo;
    }
    si (p->pendet)
    {
        pendentia = (StereometriaVector*)_allocare(piscina,
            (memoriae_index)(plaga * forma->nodorum)
                * magnitudo(StereometriaVector));
        si (!pendentia)
        {
            redde NIHIL;
        }
        memcpy(pendentia, puncta, (memoriae_index)(plaga
            * forma->nodorum) * magnitudo(StereometriaVector));
        per (k = ZEPHYRUM; k < forma->nodorum; k++)
        {
            si (forma->pendentia[k])
            {
                memcpy(pendentia + k * plaga, forma->pendentia[k],
                    (memoriae_index)plaga
                        * magnitudo(StereometriaVector));
            }
        }
    }
    per (k = ZEPHYRUM; k < forma->membrorum; k++)
    {
        membra[k]       = forma->membra[k].forma;
        p->inversae[k]  = _inversa(quies[forma->membra[k].nodus]);
        solis[k]        = forma->membra[k].sola;
    }
    p->inversa_sedis = _inversa(quies[forma->sedes]);
    memset(&f, ZEPHYRUM, magnitudo(f));
    f.puncta      = puncta;
    f.plagae      = forma->nodorum;
    f.ordines     = forma->ordines;
    f.columnae    = forma->columnae;
    f.medium      = forma->medium;
    f.sutura      = forma->sutura;
    f.membra      = membra;
    f.membrorum   = forma->membrorum;
    f.mores       = forma->mores;
    f.solis       = solis;
    f.media       = media;
    f.vagationes  = laxior ? vagationes : NIHIL;
    f.iacentes    = forma->iacentes;
    f.pendentia   = pendentia;
    f.consuta     = forma->consuta;
    si (forma->tubi)
    {
        ductus = (PannusDuctus*)_allocare(piscina,
            (memoriae_index)(forma->nodorum * forma->ordines)
                * magnitudo(PannusDuctus));
        si (!ductus)
        {
            redde NIHIL;
        }
        _ductus_ponere(forma, plagae, ductus);
        f.tubi    = VERUM;
        f.ductus  = ductus;
    }
    p->pannus    = pannus_creare(piscina, &f);
    p->ligaturae = (Ligatura*)_allocare(piscina,
        (memoriae_index)p->statua->verticum * magnitudo(Ligatura));
    si (   !p->pannus || !p->ligaturae || !_innixum_parare(piscina, p,
        puncta, plaga * forma->nodorum, quies))
    {
        redde NIHIL;
    }
    {
        PannusStatuaMembrum* m = (PannusStatuaMembrum*)_allocare(
            piscina, (memoriae_index)(forma->membrorum + I)
                * magnitudo(PannusStatuaMembrum));

        si (!m)
        {
            redde NIHIL;
        }
        memcpy(m, forma->membra, (memoriae_index)forma->membrorum
            * magnitudo(PannusStatuaMembrum));
        p->forma.membra = m;
    }
    p->via = forma->mores.vagatio * 1.5f * latissima;
    per (k = ZEPHYRUM; k < p->statua->verticum; k++)
    {
        constans f32* q = p->statua->positiones + k * III;

        _ligare(p, &plagae[plagae_verticum[k]], plagae_verticum[k],
            stereometria_vector(q[ZEPHYRUM], q[I], q[II]),
            &p->ligaturae[k]);
    }
    /* vocantis erant */
    memset(p->forma.retia, ZEPHYRUM, magnitudo(p->forma.retia));
    memset(p->forma.pendentia, ZEPHYRUM,
        magnitudo(p->forma.pendentia));
    p->forma.iacentes  = NIHIL;
    p->centrum         = p->statua->centrum;
    p->radius          = p->statua->radius;
    p->sedes           = stereometria_identitas();
    p->identitas       = stereometria_identitas();
    redde p;
}


/* ==================================================
 * Quadrum
 * ================================================== */

/* figurae locus, aut planta infra eum pendens (in rupe, in aqua) */
interior f32
_solum (
    constans PannusStatua* p,
                      f32  locus)
{
     constans PannusStatuaMembrum* m = p->loca_membrorum;
                              i32  k;
                              i32  j;

    per (k = ZEPHYRUM; k < p->forma.membrorum; k++)
    {
        /* vestis ipsa pro membro plagae alterius: planta non est */
        si (m[k].sola)
        {
            perge;
        }
        per (j = ZEPHYRUM; j < II; j++)
        {
            f32 y = stereometria_punctum_transformare(p->membra[k], j
                ? m[k].forma.b : m[k].forma.a, NIHIL).y;

            locus = y < locus ? y : locus;
        }
    }
    redde locus;
}

vacuum
pannus_statua_gradi (
                   PannusStatua* p,
    constans StereometriaMatrix* matrices,
    constans StereometriaMatrix* locatio,
             StereometriaVector  ventus,
                            f32  dt)
{
    StereometriaVector c;
    StereometriaVector o;
                   f32 scala;
                   i32 k;

    si (!p || !matrices || !locatio)
    {
        redde;
    }
    p->sedes = stereometria_multiplicare(*locatio,
        stereometria_multiplicare(matrices[p->forma.sedes],
            p->inversa_sedis));
    per (k = ZEPHYRUM; k < p->forma.membrorum; k++)
    {
        p->membra[k] = stereometria_multiplicare(*locatio,
            stereometria_multiplicare(matrices[
                p->forma.membra[k].nodus], p->inversae[k]));
    }
    scala = stereometria_longitudo(stereometria_vector(p->sedes.e[IV],
        p->sedes.e[V], p->sedes.e[VI]));
    si (p->pendet && scala > MINIMUM && dt > 0.0f)
    {
        f32 meta = p->suspensa ? 1.0f : (ERECTUM - p->sedes.e[V]
            / scala) / (ERECTUM - PRONUM);
        f32 u    = dt * SUSPENDIUM;

        meta          = meta < 0.0f ? 0.0f : meta > 1.0f ? 1.0f : meta;
        u             = u > 1.0f ? 1.0f : u;
        p->suspensum  += (meta - p->suspensum) * u;
        pannus_suspendere(p->pannus, p->suspensum);
    }
    si (p->forma.humi)
    {
        pannus_solum_ponere(p->pannus, _solum(p, locatio->e[XIII])
            + scala * ((p->forma.margo_soli > 0.0f
                ? p->forma.margo_soli : SOLI_MARGO)
                    - (p->suspensa ? p->suspensum
                * INFRA_PLANTAS * p->altitudo : 0.0f)));
    }
    pannus_gradi(p->pannus, p->sedes, p->membra, ventus, dt);
    _vertices_ponere(p, scala);
    /* sphaera quadri: quies mota, et quantum pannus vagari potest */
    c = stereometria_punctum_transformare(p->sedes, p->centrum, NIHIL);
    o = pannus_origo(p->pannus);
    p->statua->centrum = stereometria_subtrahere(c, o);
    p->statua->radius = (p->radius + p->via) * scala;
}

vacuum
pannus_statua_suspendere (
    PannusStatua* p,
             b32  suspensa)
{
    si (p)
    {
        p->suspensa = suspensa;
    }
}

vacuum
pannus_statua_quiescere (
    PannusStatua* p)
{
    si (p)
    {
        pannus_quiescere(p->pannus);
    }
}

vacuum
pannus_statua_innixum_ponere (
            constans PannusStatua* p,
               StereometriaMatrix* matrices,
      constans StereometriaMatrix* locatio)
{
    constans PannusStatuaInnixum* i;
     constans StereometriaVector* puncta;
              StereometriaMatrix  m;
              StereometriaMatrix  inversa;
              StereometriaVector  d;
                             f32  summa = 0.0f;
                             i32  k;

    si (!p || !matrices || !locatio || !p->sub_innixo_numerus)
    {
        redde;
    }
    i       = &p->forma.innixum;
    puncta  = pannus_puncta(p->pannus);
    m = stereometria_multiplicare(matrices[i->nodus],
        p->inversa_innixi);
    /* puncta ab origine panni: translatio magna antea demitur */
    inversa          = stereometria_multiplicare(*locatio, m);
    d                = pannus_origo(p->pannus);
    inversa.e[XII]   -= d.x;
    inversa.e[XIII]  -= d.y;
    inversa.e[XIV]   -= d.z;
    inversa          = _inversa(inversa);
    per (k = ZEPHYRUM; k < p->sub_innixo_numerus; k++)
    {
        f32 h = _supra_innixum(i, stereometria_punctum_transformare(
            inversa, puncta[p->sub_innixo[k]], NIHIL))
            - p->altitudines[k];

        summa = h > summa ? h : summa;
    }
    summa  = summa > i->limes ? i->limes : summa;
    d      = stereometria_scalare(i->foras, summa);
    per (k = ZEPHYRUM; k < III; k++)
    {
        matrices[i->nodus].e[XII + k] += m.e[k] * d.x + m.e[IV + k]
            * d.y + m.e[VIII + k] * d.z;
    }
}

vacuum
pannus_statua_tingere (
       PannusStatua* p,
    constans Statua* tincta)
{
    si (p && tincta && tincta->materiarum == p->statua->materiarum)
    {
        p->statua->materiae = tincta->materiae;
    }
}

vacuum
pannus_statua_celare (
    constans PannusStatua* p,
       StereometriaMatrix* matrices)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; p && matrices && k < p->forma.nodorum; k++)
    {
        per (j = ZEPHYRUM; j < XII; j++)
        {
            matrices[p->forma.nodi[k]].e[j] = 0.0f;
        }
    }
}

vacuum
pannus_statua_locare (
    constans PannusStatua* p,
             StatuaLocata* locata)
{
    memset(locata, ZEPHYRUM, magnitudo(*locata));
    locata->statua    = p->statua;
    locata->matrices  = &p->identitas;
    locata->locatio   = stereometria_translatio(pannus_origo(
        p->pannus));
}

constans Pannus*
pannus_statua_pannus (
    constans PannusStatua* p)
{
    redde p->pannus;
}

f32
pannus_statua_penetratio (
    constans PannusStatua* p)
{
    redde pannus_penetratio(p->pannus, p->membra);
}
