/* pampinus.c - vide pampinus.h */

#include "pampinus.h"
#include "mathematica.h"
#include "sors.h"
#include <math.h>
#include <string.h>

#define PI              3.14159265358979323846
#define PARTES_CURVAE   VIII     /* lineae per limitem */
#define PARTES_FOLII    XVIII    /* per latus */
#define PARTES_PETALI   IX
#define PUNCTA_CORDIS   XII
#define PETALA_MAXIMA   XII
#define FLEXUS_RAMI     2.4      /* ramus acrius flecti licet */
#define VICINI_MAXIMI   XVI

/* caulis: anguli retis, deinde curva */
nomen structura {
    i32* anguli;
    i32  numerus;
    s32  parens;             /* ramus: caulis unde exit */
    i32  locus;              /* ibi: index anguli in parente */
    i32  gradus;
    s32  flos;               /* areola in fine aut -1 */
    f64  signum;             /* inclinationis */
    f64* puncta;             /* curva, x y alterna */
    i32  punctorum;
    i32  liberum;            /* ab hoc puncto intra areolam 'flos' */
} Caulis;

nomen structura {
    f64 ax;
    f64 ay;
    f64 bx;
    f64 by;
    f64 semis;               /* crassitudo dimidia */
} Obex;

nomen structura {
                 Piscina* piscina;
        constans Areolae* rete;
  constans PampinusMores* mores;
                Pampinus* p;
                     i32  capacitas;
                  Caulis* caules;
                     i32  caulium;
                     s32* sedes;       /* per angulum: caulis aut -1 */
                     i32* ordo;        /* per angulum: index in caule */
                     b32* occupata;    /* per areolam */
                     i32* primus;      /* vicini anguli: initia */
                     i32* vicini;      /* limites */
                     s32* limes_caulis;    /* per limitem */
                     i32* limes_ordo;
                    Sors  sors;
                     f64  spatium;
                     b32  bene;
} Opus;

PampinusMores
pampinus_mores_ordinarii (
    i64 semen)
{
    PampinusMores m;

    m.semen           = semen;
    m.crassitudo      = 0.085;
    m.intervallum     = 0.05;
    m.flexus_maximus  = 1.75;
    m.inclinatio      = 0.35;
    m.petala          = VI;
    redde m;
}

interior vacuum*
_allocare (
              Opus* o,
    memoriae_index  mensura)
{
    vacuum* locus = piscina_allocare_ordinatum(o->piscina, mensura + I,
        VIII);

    si (locus)
    {
        memset(locus, ZEPHYRUM, mensura);
    }
    alioquin
    {
        o->bene = FALSUM;
    }
    redde locus;
}

/* linea nova ordine; puncta a vocante implentur. NIHIL: memoria */
interior PampinusLinea*
_lineam (
             Opus* o,
    PampinusGenus  genus,
              i32  capax,
              s32  areola)
{
    PampinusLinea* l;

    si (o->p->numerus >= o->capacitas)
    {
                  i32  capacitas = o->capacitas * II + MXXIV;
        PampinusLinea* novae     = (PampinusLinea*)_allocare(o,
            capacitas * magnitudo(PampinusLinea));

        si (!novae)
        {
            redde NIHIL;
        }
        si (o->p->numerus > ZEPHYRUM)
        {
            memcpy(novae, o->p->lineae, o->p->numerus
                * magnitudo(PampinusLinea));
        }
        o->p->lineae = novae;
        o->capacitas = capacitas;
    }
    l          = &o->p->lineae[o->p->numerus];
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->puncta  = (f64*)_allocare(o, capax * II * magnitudo(f64));
    si (!l->puncta)
    {
        redde NIHIL;
    }
    l->genus   = genus;
    l->areola  = areola;
    l->clausa  = genus != PAMPINUS_CAULIS && genus != PAMPINUS_PEDICULUS
        && genus != PAMPINUS_NERVUS;
    o->p->numerus++;
    redde l;
}

interior vacuum
_punctum (
    PampinusLinea* l,
              f64  x,
              f64  y)
{
    l->puncta[l->numerus * II]      = x;
    l->puncta[l->numerus * II + I]  = y;
    l->numerus++;
}


/* ==================================================
 * Caules: silva viarum per limites
 * ================================================== */

/* limes caulem portat si utrimque areola est et neuter finis in ora */
interior b32
_limes_aptus (
        constans Areolae* rete,
    constans AreolaeLimes* l)
{
    redde l->sinistra != AREOLAE_EXTRA && l->dextra != AREOLAE_EXTRA
        && !rete->anguli[l->a].in_ora && !rete->anguli[l->b].in_ora;
}

interior vacuum
_vicinos_facere (
    Opus* o)
{
    constans Areolae* r = o->rete;
                 i32  k;

    o->primus  = (i32*)_allocare(o, (r->angulorum + II)
        * magnitudo(i32));
    o->vicini  = (i32*)_allocare(o, r->limitum * II * magnitudo(i32));
    si (!o->bene)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < r->limitum; k++)
    {
        si (_limes_aptus(r, &r->limites[k]))
        {
            o->primus[r->limites[k].a + II]++;
            o->primus[r->limites[k].b + II]++;
        }
    }
    per (k = II; k < r->angulorum + II; k++)
    {
        o->primus[k] += o->primus[k - I];
    }
    per (k = ZEPHYRUM; k < r->limitum; k++)
    {
        si (_limes_aptus(r, &r->limites[k]))
        {
            o->vicini[o->primus[r->limites[k].a + I]++] = k;
            o->vicini[o->primus[r->limites[k].b + I]++] = k;
        }
    }
}

/* angulus signatus a (dx, dy) ad (ex, ey) */
interior f64
_flexus (
    f64 dx,
    f64 dy,
    f64 ex,
    f64 ey)
{
    redde mathematica_arcus_tangens(dx * ey - dy * ex,
        dx * ex + dy * ey);
}

/* Limes ab angulo @a ad angulum nondum captum, quo minime flectitur.
 * Redde angulum novum aut -1 */
interior s32
_pergere (
    constans Opus* o,
              i32  a,
              f64  dx,
              f64  dy,
              f64  inclinatio,
              f64  maximus,
              i32* limes)
{
    AreolaePunctum p        = o->rete->anguli[a].locus;
               s32 optimus  = -I;
               f64 minimus  = 0.0;
               i32 k;

    per (k = o->primus[a]; k < o->primus[a + I]; k++)
    {
        constans AreolaeLimes* l = &o->rete->limites[o->vicini[k]];
                          i32  b = l->a == a ? l->b : l->a;
               AreolaePunctum  q = o->rete->anguli[b].locus;
                          f64  f;

        si (o->sedes[b] >= ZEPHYRUM)
        {
            perge;
        }
        f = _flexus(dx, dy, q.x - p.x, q.y - p.y);
        si (fabs(f) > maximus)
        {
            perge;
        }
        f = fabs(f - inclinatio);
        si (optimus < ZEPHYRUM || f < minimus)
        {
            optimus  = (s32)b;
            minimus  = f;
            *limes   = o->vicini[k];
        }
    }
    redde optimus;
}

/* areola gravis nondum capta, cuius angulus @a est et quae a fronte
 * caulis iacet; aut -1 */
interior s32
_gravem_quaerere (
    constans Opus* o,
              i32  a,
              f64  dx,
              f64  dy)
{
    AreolaePunctum p = o->rete->anguli[a].locus;
               i32 k;
               i32 j;

    per (k = o->primus[a]; k < o->primus[a + I]; k++)
    {
        constans AreolaeLimes* l = &o->rete->limites[o->vicini[k]];

        per (j = ZEPHYRUM; j < II; j++)
        {
                        s32 c = j
                            == ZEPHYRUM ? l->sinistra : l->dextra;
            constans Areola* r = &o->rete->areolae[c];

            si (   r->gravis && !o->occupata[c] && fabs(_flexus(dx, dy,
                r->centrum.x - p.x, r->centrum.y - p.y)) < 1.1)
            {
                redde c;
            }
        }
    }
    redde -I;
}

/* ad finem: areola optima circa angulum @a: ampla et a fronte */
interior s32
_ultimam_quaerere (
    constans Opus* o,
              i32  a,
              f64  dx,
              f64  dy)
{
    AreolaePunctum p        = o->rete->anguli[a].locus;
               s32 optima   = -I;
               f64 maximum  = 0.0;
               i32 k;
               i32 j;

    per (k = o->primus[a]; k < o->primus[a + I]; k++)
    {
        constans AreolaeLimes* l = &o->rete->limites[o->vicini[k]];

        per (j = ZEPHYRUM; j < II; j++)
        {
                        s32 c = j
                            == ZEPHYRUM ? l->sinistra : l->dextra;
            constans Areola* r = &o->rete->areolae[c];
                        f64  f = fabs(_flexus(dx, dy, r->centrum.x
                            - p.x,
                            r->centrum.y - p.y));
                        f64 v = r->area / (o->spatium * o->spatium)
                            + (r->gravis ? 2.0 : 0.0) - f * 0.8;

            si (   !o->occupata[c] && f < o->mores->flexus_maximus
                && (optima < ZEPHYRUM || v > maximum))
            {
                optima   = c;
                maximum  = v;
            }
        }
    }
    redde optima;
}

/* caulem ab angulo @a (iam in vestigio primo) usque ad finem ducere.
 * (dx, dy): directio in qua exit */
interior vacuum
_caulem_ducere (
      Opus* o,
       i32  a,
       f64  dx,
       f64  dy,
       f64  maximus,
       s32  parens)
{
          i32  hic_index  = o->caulium;
       Caulis* c          = &o->caules[hic_index];
          i32* via       = (i32*)_allocare(o, (o->rete->angulorum + I)
              * magnitudo(i32));
          b32 gravis    = FALSUM;

    si (!via)
    {
        redde;
    }
    c->anguli   = via;
    c->numerus  = I;
    c->parens   = parens;
    c->flos     = -I;
    c->signum   = sors_casu(&o->sors, I, II) ? 1.0 : -1.0;
    c->gradus    = parens < ZEPHYRUM ? ZEPHYRUM
        : o->caules[parens].gradus + I;
    c->locus  = parens < ZEPHYRUM ? ZEPHYRUM : o->ordo[a];
    via[0]    = a;
    si (parens < ZEPHYRUM)
    {
        o->sedes[a]  = (s32)hic_index;
        o->ordo[a]   = ZEPHYRUM;
    }
    dum (!gravis)
    {
                   i32 limes = ZEPHYRUM;
                   s32 b     = _pergere(o, a, dx, dy, c->numerus > I
                       ? o->mores->inclinatio * c->signum : 0.0,
                       maximus, &limes);
        AreolaePunctum p     = o->rete->anguli[a].locus;
        AreolaePunctum q;

        si (b < ZEPHYRUM)
        {
            frange;
        }
        q                       = o->rete->anguli[b].locus;
        o->sedes[b]             = (s32)hic_index;
        o->ordo[b]              = c->numerus;
        o->limes_caulis[limes]  = (s32)hic_index;
        o->limes_ordo[limes]    = c->numerus - I;
        via[c->numerus++]       = (i32)b;
        dx                      = q.x - p.x;
        dy                      = q.y - p.y;
        a                       = (i32)b;
        maximus                 = o->mores->flexus_maximus;
        si (c->numerus > III)
        {
            c->flos  = _gravem_quaerere(o, a, dx, dy);
            gravis   = c->flos >= ZEPHYRUM;
        }
    }
    si (c->numerus < II)
    {
        redde;                         /* angulus solus: nullus caulis */
    }
    si (c->flos < ZEPHYRUM)
    {
        c->flos = _ultimam_quaerere(o, a, dx, dy);
    }
    si (c->flos >= ZEPHYRUM)
    {
        o->occupata[c->flos] = VERUM;
    }
    o->caulium++;
}

/* directio caulis per angulum suum @k transeuntis */
interior vacuum
_directio (
      constans Opus* o,
    constans Caulis* c,
                i32  k,
                f64* dx,
                f64* dy)
{
    AreolaePunctum p = o->rete->anguli[c->anguli[k > ZEPHYRUM ? k - I
        : k]].locus;
    AreolaePunctum q = o->rete->anguli[c->anguli[k + I < c->numerus
        ? k + I : k]].locus;

    *dx = q.x - p.x;
    *dy = q.y - p.y;
}

/* ramus ex caulibus factis, vetustissimo primo: trunci ramosi fiunt.
 * FALSUM: nullus */
interior b32
_ramum_ducere (
     Opus* o,
      i32* inspecti,
      f64  maximus)
{
    i32 k;

    per (k = *inspecti; k < o->caulium; k++)
    {
        constans Caulis* c = &o->caules[k];
                    i32  j;

        per (j = ZEPHYRUM; j < c->numerus; j++)
        {
            i32 limes;
            i32 ante = o->caulium;
            f64 dx;
            f64 dy;

            /* angulus primus rami parentis est */
            si (j == ZEPHYRUM && c->parens >= ZEPHYRUM)
            {
                perge;
            }
            _directio(o, c, j, &dx, &dy);
            si (_pergere(o, c->anguli[j], dx, dy, 0.0, maximus, &limes)
                < ZEPHYRUM)
            {
                perge;
            }
            _caulem_ducere(o, c->anguli[j], dx, dy, maximus, (s32)k);
            redde o->bene && o->caulium > ante;
        }
        /* hic caulis ramos omnes emisit */
        *inspecti = k + I;
    }
    redde FALSUM;
}

interior vacuum
_silvam_facere (
    Opus* o)
{
    constans Areolae* r = o->rete;
                 i32  initium;
                 i32  k;

    si (r->angulorum == ZEPHYRUM)
    {
        redde;
    }
    initium = sors_intra(&o->sors, r->angulorum);
    per (k = ZEPHYRUM; k < r->angulorum && o->bene; k++)
    {
                   i32  a = (initium + k) % r->angulorum;
                   i32  inspecti;
                   i32  ante;
 constans AreolaeLimes* l;
                   i32  b;

        si (o->sedes[a] >= ZEPHYRUM || o->primus[a] == o->primus[a + I])
        {
            perge;
        }
        l = &r->limites[o->vicini[o->primus[a] + sors_intra(&o->sors,
            o->primus[a + I] - o->primus[a])]];
        b         = l->a == a ? l->b : l->a;
        ante      = o->caulium;
        inspecti  = o->caulium;
        _caulem_ducere(o, a, r->anguli[b].locus.x
            - r->anguli[a].locus.x,
            r->anguli[b].locus.y - r->anguli[a].locus.y,
            o->mores->flexus_maximus, -I);
        si (o->caulium == ante)
        {
            perge;
        }
        dum (_ramum_ducere(o, &inspecti, o->mores->flexus_maximus))
        {
        }
        inspecti = ante;
        dum (_ramum_ducere(o, &inspecti, FLEXUS_RAMI))
        {
        }
    }
}


/* ==================================================
 * Curvae: quadraticae per media limitum
 * ================================================== */

interior vacuum
_curvam_addere (
            Caulis* c,
    AreolaePunctum  a,
    AreolaePunctum  m,
    AreolaePunctum  b)
{
    i32 k;

    per (k = I; k <= PARTES_CURVAE; k++)
    {
        f64 t = (f64)k / (f64)PARTES_CURVAE;
        f64 u = 1.0 - t;

        c->puncta[c->punctorum * II]      = a.x * u * u
            + m.x * II * u * t + b.x * t * t;
        c->puncta[c->punctorum * II + I]  = a.y * u * u
            + m.y * II * u * t + b.y * t * t;
        c->punctorum++;
    }
}

interior AreolaePunctum
_medium (
    AreolaePunctum a,
    AreolaePunctum b)
{
    a.x = (a.x + b.x) * 0.5;
    a.y = (a.y + b.y) * 0.5;
    redde a;
}

/* Curva inter media limitum per angulum ut moderatorem: angulum numquam
 * superat, intra triangulum eius manet. Ramus ex curva parentis exit,
 * directione eius */
interior vacuum
_curvam_facere (
      Opus* o,
    Caulis* c)
{
    AreolaePunctum* n;
    AreolaePunctum  hic_punctum;
               i32  numerus = c->numerus;
               i32  k;

    n          = (AreolaePunctum*)_allocare(o, (c->numerus + II)
        * magnitudo(AreolaePunctum));
    c->puncta  = (f64*)_allocare(o, (c->numerus + III) * II
        * PARTES_CURVAE * magnitudo(f64));
    si (!n || !c->puncta)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < c->numerus; k++)
    {
        n[k] = o->rete->anguli[c->anguli[k]].locus;
    }
    si (c->flos >= ZEPHYRUM)
    {
        n[numerus++] = o->rete->areolae[c->flos].centrum;
    }
    hic_punctum = n[0];
    si (c->parens >= ZEPHYRUM)
    {
        constans Caulis* p     = &o->caules[c->parens];
                    b32  medius = c->locus > ZEPHYRUM
                        && (c->locus + I < p->numerus
                        || p->flos >= ZEPHYRUM);

        si (medius)
        {
            AreolaePunctum ante = o->rete->anguli[p->anguli[c->locus
                - I]].locus;
            AreolaePunctum post = c->locus + I < p->numerus
                ? o->rete->anguli[p->anguli[c->locus + I]].locus
                : o->rete->areolae[p->flos].centrum;

            hic_punctum.x = (ante.x + 6.0 * n[0].x + post.x) * 0.125;
            hic_punctum.y = (ante.y + 6.0 * n[0].y + post.y) * 0.125;
        }
    }
    c->puncta[0]  = hic_punctum.x;
    c->puncta[1]  = hic_punctum.y;
    c->punctorum  = I;
    c->liberum    = ZEPHYRUM;
    {
        AreolaePunctum a = hic_punctum;

        per (k = ZEPHYRUM; k + I < numerus; k++)
        {
            AreolaePunctum b = _medium(n[k], n[k + I]);

            si (c->flos >= ZEPHYRUM && k + II == numerus)
            {
                c->liberum = c->punctorum - I;
            }
            _curvam_addere(c, a, k == ZEPHYRUM ? _medium(a, b) : n[k],
                b);
            a = b;
        }
        _curvam_addere(c, a, _medium(a, n[numerus - I]),
            n[numerus - I]);
    }
    si (c->flos < ZEPHYRUM)
    {
        c->liberum = c->punctorum;
    }
}

/* crassitudo in puncto k: rami graciliores, omnes versus finem; caulis
 * sine flore in acumen exit */
interior f64
_crassitudo (
      constans Opus* o,
    constans Caulis* c,
                i32  k)
{
    f64 prima  = o->spatium * o->mores->crassitudo;
    f64 pars   = (f64)k / (f64)(c->punctorum - I);
    i32 g;

    per (g = ZEPHYRUM; g < c->gradus && g < III; g++)
    {
        prima *= 0.84;
    }
    redde prima * (1.0 - (c->flos < ZEPHYRUM ? 0.88 : 0.45) * pars);
}

interior vacuum
_caules_scribere (
    Opus* o)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < o->caulium && o->bene; k++)
    {
               Caulis* c = &o->caules[k];
        PampinusLinea* l = _lineam(o, PAMPINUS_CAULIS, c->punctorum,
            AREOLAE_EXTRA);

        si (!l)
        {
            redde;
        }
        per (j = ZEPHYRUM; j < c->punctorum; j++)
        {
            _punctum(l, c->puncta[j * II], c->puncta[j * II + I]);
        }
        l->prima   = _crassitudo(o, c, ZEPHYRUM);
        l->ultima  = _crassitudo(o, c, c->punctorum - I);
        o->p->caules++;
    }
}


/* ==================================================
 * Obices: quid circa areolam stet
 * ================================================== */

nomen structura {
    Obex* obices;
     i32  numerus;
     i32  capacitas;
     f64  intervallum;
} Saeptum;

interior vacuum
_obicem (
    Saeptum* s,
        f64  ax,
        f64  ay,
        f64  bx,
        f64  by,
        f64  semis)
{
    si (s->numerus < s->capacitas)
    {
        Obex* o = &s->obices[s->numerus++];

        o->ax     = ax;
        o->ay     = ay;
        o->bx     = bx;
        o->by     = by;
        o->semis  = semis;
    }
}

/* latera areolae et caulium partes prope eam; finis caulis proprii in
 * areola liber est */
interior vacuum
_saepire (
       Opus* o,
        i32  areola,
    Saeptum* s)
{
    constans Areola* r = &o->rete->areolae[areola];
                f64  x0;
                f64  y0;
                f64  x1;
                f64  y1;
                f64  margo = o->spatium * 0.2;
                i32  k;
                i32  j;

    s->numerus      = ZEPHYRUM;
    s->intervallum  = o->spatium * o->mores->intervallum;
    x0              = x1 = r->centrum.x;
    y0              = y1 = r->centrum.y;
    per (k = ZEPHYRUM; k < r->angulorum; k++)
    {
        AreolaePunctum p = areolae_angulus(o->rete, areola, k);
        AreolaePunctum q = areolae_angulus(o->rete, areola, k + I);

        _obicem(s, p.x, p.y, q.x, q.y, 0.0);
        x0 = p.x < x0 ? p.x : x0;
        y0 = p.y < y0 ? p.y : y0;
        x1 = p.x > x1 ? p.x : x1;
        y1 = p.y > y1 ? p.y : y1;
    }
    x0 -= margo;
    y0 -= margo;
    x1 += margo;
    y1 += margo;
    per (k = ZEPHYRUM; k < o->caulium; k++)
    {
        constans Caulis* c     = &o->caules[k];
                    i32  finis = c->flos == (s32)areola ? c->liberum
                        : c->punctorum - I;

        per (j = ZEPHYRUM; j < finis; j++)
        {
            constans f64* p = c->puncta + j * II;

            si (   (p[0] < x0 && p[2] < x0) || (p[0] > x1 && p[2] > x1)
                || (p[1] < y0 && p[3] < y0) || (p[1] > y1 && p[3] > y1))
            {
                perge;
            }
            _obicem(s, p[0], p[1], p[2], p[3], _crassitudo(o, c, j)
                * 0.5);
        }
    }
}

/* quam longe radius (dx, dy unitarius) ab (x, y) libere eat */
interior f64
_patet (
    constans Saeptum* s,
                 f64  x,
                 f64  y,
                 f64  dx,
                 f64  dy)
{
    f64 minimum = 1.0e300;
    i32 k;

    per (k = ZEPHYRUM; k < s->numerus; k++)
    {
        constans Obex* o      = &s->obices[k];
                  f64  a      = dx * (o->ay - y) - dy * (o->ax - x);
                  f64  b      = dx * (o->by - y) - dy * (o->bx - x);
                  f64  ex     = o->bx - o->ax;
                  f64  ey     = o->by - o->ay;
                  f64  longa  = sqrt(ex * ex + ey * ey);
                  f64  t;
                  f64  sinus;

        si ((a > 0.0) == (b > 0.0) || longa <= 0.0)
        {
            perge;
        }
        t = a / (a - b);
        t = (o->ax + ex * t - x) * dx + (o->ay + ey * t - y) * dy;
        si (t < 0.0)
        {
            perge;
        }
        /* obliquus obex crassior videtur */
        sinus    = fabs(dx * ey - dy * ex) / longa;
        sinus    = sinus < 0.35 ? 0.35 : sinus;
        t        -= (o->semis + s->intervallum) / sinus;
        minimum  = t < minimum ? t : minimum;
    }
    redde minimum < 0.0 ? 0.0 : minimum;
}

/* patet per sectorem: minimum trium radiorum */
interior f64
_sector_patet (
    constans Saeptum* s,
                 f64  x,
                 f64  y,
                 f64  angulus,
                 f64  semis)
{
    f64 minimum = 1.0e300;
    s32 k;

    per (k = -II; k <= II; k++)
    {
        f64 sinus;
        f64 cosinus;
        f64 t;

        mathematica_sinus_cosinus(angulus + semis * (f64)k * 0.5,
            &sinus,
            &cosinus);
        t        = _patet(s, x, y, cosinus, sinus);
        minimum  = t < minimum ? t : minimum;
    }
    redde minimum;
}


/* ==================================================
 * Res areolarum
 * ================================================== */

/* petala circa medium, quodque usque ad saeptum suum */
interior vacuum
_florem_scribere (
                  Opus* o,
      constans Saeptum* s,
                   i32  areola)
{
    AreolaePunctum  c       = o->rete->areolae[areola].centrum;
               i32  petala  = o->mores->petala;
               f64  initium;
               f64  semis;
               f64  cor;
               f64  longa[PETALA_MAXIMA];
               f64  media   = 0.0;
               i32  k;
     PampinusLinea* l;

    petala   = petala < III ? III : petala > PETALA_MAXIMA
        ? PETALA_MAXIMA : petala;
    initium  = sors_f64(&o->sors) * II * PI;
    semis    = PI / (f64)petala;
    per (k = ZEPHYRUM; k < petala; k++)
    {
        longa[k]  = _sector_patet(s, c.x, c.y, initium + (f64)k * II
            * semis, semis * 0.6);
        media    += longa[k] / (f64)petala;
    }
    cor = media * 0.24;
    per (k = ZEPHYRUM; k < petala; k++)
    {
        f64 axis = initium + (f64)k * II * semis;
        s32 j;

        /* flos fere rotundus manet */
        longa[k] = longa[k] > media * 1.25 ? media * 1.25 : longa[k];
        si (longa[k] < cor * 1.3)
        {
            perge;
        }
        l = _lineam(o, PAMPINUS_PETALUM, PARTES_PETALI * II + III,
            (s32)areola);
        si (!l)
        {
            redde;
        }
        per (j = -PARTES_PETALI; j <= PARTES_PETALI; j++)
        {
            f64 u = (f64)j / (f64)PARTES_PETALI;
            f64 v = fabs(u);
            f64 sinus;
            f64 cosinus;
            f64 r;
            f64 patens;

            mathematica_sinus_cosinus(axis + u * semis * 0.93, &sinus,
                &cosinus);
            /* ora rotunda, medio paulum incisa */
            r       = cor + (longa[k] - cor) * sqrt(1.0 - v * v * v * v)
                * (0.90 + 0.10 * (v > 0.4 ? 1.0 : v * 2.5));
            patens  = _patet(s, c.x, c.y, cosinus, sinus);
            r       = r > patens ? patens : r;
            _punctum(l, c.x + cosinus * r, c.y + sinus * r);
        }
        l->prima = l->ultima = o->spatium * 0.03;
        /* venula media */
        l = _lineam(o, PAMPINUS_NERVUS, II, (s32)areola);
        si (l)
        {
            f64 sinus;
            f64 cosinus;

            mathematica_sinus_cosinus(axis, &sinus, &cosinus);
            _punctum(l, c.x + cosinus * cor * 1.25, c.y + sinus * cor
                * 1.25);
            _punctum(l, c.x + cosinus * longa[k] * 0.62, c.y + sinus
                * longa[k] * 0.62);
            l->prima   = o->spatium * 0.025;
            l->ultima  = o->spatium * 0.012;
        }
    }
    l = _lineam(o, PAMPINUS_COR, PUNCTA_CORDIS, (s32)areola);
    si (l)
    {
        per (k = ZEPHYRUM; k < PUNCTA_CORDIS; k++)
        {
            f64 sinus;
            f64 cosinus;

            mathematica_sinus_cosinus((f64)k * II * PI
                / (f64)PUNCTA_CORDIS, &sinus, &cosinus);
            _punctum(l, c.x + cosinus * cor, c.y + sinus * cor);
        }
        l->prima = l->ultima = o->spatium * 0.03;
    }
    o->p->flores++;
}

interior vacuum
_acinum_scribere (
    Opus* o,
     i32  areola,
     f64  x,
     f64  y,
     f64  radius)
{
    PampinusLinea* l = _lineam(o, PAMPINUS_ACINUS, PUNCTA_CORDIS,
        (s32)areola);
              i32 k;

    per (k = ZEPHYRUM; l && k < PUNCTA_CORDIS; k++)
    {
        f64 sinus;
        f64 cosinus;

        mathematica_sinus_cosinus((f64)k * II * PI / (f64)PUNCTA_CORDIS,
            &sinus, &cosinus);
        _punctum(l, x + cosinus * radius, y + sinus * radius);
        l->prima = l->ultima = o->spatium * 0.025;
    }
}

/* racemus: acini in cratem triangulam, a pede ad apicem angustior */
interior vacuum
_racemum_scribere (
                Opus* o,
    constans Saeptum* s,
                 i32  areola,
                 f64  dx,
                 f64  dy)
{
    hic_manens constans i32 VERSUS[IV] = { III, IV, III, II };
             AreolaePunctum c = o->rete->areolae[areola].centrum;
                        f64 longa = sqrt(dx * dx + dy * dy);
                        f64 angulus;
                        f64 patens = 1.0e300;
                        f64 radius;
                        i32 k;
                        i32 j;

    dx       /= longa;
    dy       /= longa;
    angulus  = 0.0;
    per (k = ZEPHYRUM; k < XII; k++)
    {
        f64 r = _sector_patet(s, c.x, c.y, angulus + (f64)k * PI / 6.0,
            PI / 12.0);

        patens = r < patens ? r : patens;
    }
    /* crates tota intra circulum radii IV acinorum et dimidii */
    radius = patens / 4.6;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f64 a = ((f64)k - 1.5) * 1.78 * radius;

        per (j = ZEPHYRUM; j < VERSUS[k]; j++)
        {
            f64 b = ((f64)j - ((f64)VERSUS[k] - 1.0) * 0.5) * 2.02
                * radius;

            _acinum_scribere(o, areola, c.x + dx * a - dy * b,
                c.y + dy * a + dx * b, radius * 0.98);
        }
    }
    o->p->racemi++;
}

/* limes caulem portans a quo areola longissime patet. FALSUM: nullus */
interior b32
_pedem_quaerere (
     constans Opus* o,
               i32  areola,
    AreolaePunctum* pes,
    AreolaePunctum* apex,
    AreolaePunctum* cursus)
{
    constans Areola* r         = &o->rete->areolae[areola];
                f64  maximum   = 0.0;
                b32  inventus  = FALSUM;
                i32  k;
                i32  j;

    per (k = ZEPHYRUM; k < r->angulorum; k++)
    {
        i32 a = o->rete->ambitus[r->primus + k];
        i32 b = o->rete->ambitus[r->primus + (k + I) % r->angulorum];
        i32 q;

        per (q = o->primus[a]; q < o->primus[a + I]; q++)
        {
                              i32  limes  = o->vicini[q];
            constans AreolaeLimes* l      = &o->rete->limites[limes];
                  constans Caulis* c;
                   AreolaePunctum  m;
                   AreolaePunctum  prior;
                   AreolaePunctum  proximus;

            si (   (l->a == a ? l->b : l->a) != b
                || o->limes_caulis[limes] < ZEPHYRUM)
            {
                perge;
            }
            c         = &o->caules[o->limes_caulis[limes]];
            prior     = o->rete->anguli[c->anguli[
                o->limes_ordo[limes]]].locus;
            proximus  = o->rete->anguli[c->anguli[
                o->limes_ordo[limes] + I]].locus;
            m         = _medium(prior, proximus);
            per (j = ZEPHYRUM; j < r->angulorum; j++)
            {
                AreolaePunctum p = areolae_angulus(o->rete, areola, j);
                           f64 d = (p.x - m.x) * (p.x - m.x)
                               + (p.y - m.y) * (p.y - m.y);

                si (d > maximum)
                {
                    maximum    = d;
                    inventus   = VERUM;
                    *pes       = m;
                    *apex      = p;
                    cursus->x  = proximus.x - prior.x;
                    cursus->y  = proximus.y - prior.y;
                }
            }
        }
    }
    redde inventus;
}

/* pediculus: a caule directione eius exit, ad (x, y) flectitur */
interior vacuum
_pediculum_scribere (
              Opus* o,
               i32  areola,
    AreolaePunctum  pes,
    AreolaePunctum  cursus,
               f64  x,
               f64  y)
{
    PampinusLinea* l     = _lineam(o, PAMPINUS_PEDICULUS, IX,
        (s32)areola);
              f64 longa = sqrt(cursus.x * cursus.x + cursus.y
                  * cursus.y);
              f64 dx   = x - pes.x;
              f64 dy   = y - pes.y;
              f64 via  = sqrt(dx * dx + dy * dy) * 0.45;
              f64 mx;
              f64 my;
              i32 k;

    si (!l || longa <= 0.0)
    {
        redde;
    }
    mx = pes.x + cursus.x / longa * via * 0.6 + dx * 0.25;
    my = pes.y + cursus.y / longa * via * 0.6 + dy * 0.25;
    per (k = ZEPHYRUM; k < IX; k++)
    {
        f64 t = (f64)k / 8.0;
        f64 u = 1.0 - t;

        _punctum(l, pes.x * u * u + mx * II * u * t + x * t * t,
            pes.y * u * u + my * II * u * t + y * t * t);
    }
    l->prima   = o->spatium * o->mores->crassitudo * 0.55;
    l->ultima  = l->prima * 0.8;
}

/* latitudo folii in parte t axis (0 pes, 1 apex), lobis tribus versus
 * apicem spectantibus: 0 .. 1 */
interior f64
_lobus (
    f64 t)
{
    f64 moles = sqrt(t < 0.34 ? t / 0.34 : 1.0)
        * (t < 0.34 ? 1.0 : 1.0 - (t - 0.34) / 0.66
        * (t - 0.34) / 0.66 * 0.35 - (t - 0.34) / 0.66 * 0.65);
    f64 s     = t * 3.2;

    s = s - floor(s);
    s = s < 0.62 ? s / 0.62 : (1.0 - s) / 0.38;
    s = s * s * (3.0 - 2.0 * s);
    redde moles * (0.58 + 0.42 * s);
}

interior vacuum
_folium_scribere (
                Opus* o,
    constans Saeptum* s,
                 i32  areola,
      AreolaePunctum  pes,
      AreolaePunctum  apex,
      AreolaePunctum  cursus)
{
    AreolaePunctum  c     = o->rete->areolae[areola].centrum;
     PampinusLinea* l;
               f64  dx     = apex.x * 0.45 + c.x * 0.55 - pes.x;
               f64  dy     = apex.y * 0.45 + c.y * 0.55 - pes.y;
               f64  longa  = sqrt(dx * dx + dy * dy);
               f64  initium;
               f64  totum;
               f64  curvatura;
               f64  latus[II][PARTES_FOLII + I];
    AreolaePunctum  axis[PARTES_FOLII + I];
               i32  k;
               i32  j;

    si (longa <= 0.0)
    {
        redde;
    }
    dx /= longa;
    dy /= longa;
    /* ultra caulem ipsum incipimus */
    initium   = o->spatium * (o->mores->crassitudo * 0.5
        + o->mores->intervallum + 0.09);
    totum     = _patet(s, pes.x + dx * initium, pes.y + dy * initium,
        dx,
        dy) * 0.97;
    si (totum < o->spatium * 0.12)
    {
        redde;
    }
    curvatura = (dx * cursus.y - dy * cursus.x > 0.0 ? -1.0 : 1.0)
        * totum * 0.07;
    per (k = ZEPHYRUM; k <= PARTES_FOLII; k++)
    {
        f64 t      = (f64)k / (f64)PARTES_FOLII;
        f64 b      = curvatura * 4.0 * t * (1.0 - t);
        f64 plena  = _lobus(t) * totum * 0.46;

        axis[k].x = pes.x + dx * (initium + totum * t) - dy * b;
        axis[k].y = pes.y + dy * (initium + totum * t) + dx * b;
        per (j = ZEPHYRUM; j < II; j++)
        {
            f64 signum = j == ZEPHYRUM ? 1.0 : -1.0;
            f64 patens = _patet(s, axis[k].x, axis[k].y, -dy * signum,
                dx * signum) * (0.55 + 0.45 * _lobus(t));

            latus[j][k] = plena < patens ? plena : patens;
        }
    }
    _pediculum_scribere(o, areola, pes, cursus, axis[0].x + dx * totum
        * 0.05, axis[0].y + dy * totum * 0.05);
    l = _lineam(o, PAMPINUS_FOLIUM, PARTES_FOLII * II + II,
        (s32)areola);
    si (!l)
    {
        redde;
    }
    per (k = ZEPHYRUM; k <= PARTES_FOLII; k++)
    {
        _punctum(l, axis[k].x - dy * latus[0][k], axis[k].y + dx
            * latus[0][k]);
    }
    per (k = PARTES_FOLII; k-- > I; )
    {
        _punctum(l, axis[k].x + dy * latus[1][k], axis[k].y - dx
            * latus[1][k]);
    }
    l->prima = l->ultima = o->spatium * 0.03;
    /* nervus medius et laterales ad lobos */
    l = _lineam(o, PAMPINUS_NERVUS, PARTES_FOLII + I, (s32)areola);
    per (k = ZEPHYRUM; l && k <= PARTES_FOLII * IX / X; k++)
    {
        _punctum(l, axis[k].x, axis[k].y);
        l->prima   = o->spatium * 0.03;
        l->ultima  = o->spatium * 0.012;
    }
    per (k = III; k + V < PARTES_FOLII; k += V)
    {
        per (j = ZEPHYRUM; j < II; j++)
        {
            f64 signum  = j == ZEPHYRUM ? 1.0 : -1.0;
            i32 f       = k + III;
            f64 w       = latus[j][f] * 0.72 * signum;

            l = _lineam(o, PAMPINUS_NERVUS, II, (s32)areola);
            si (l)
            {
                _punctum(l, axis[k].x, axis[k].y);
                _punctum(l, axis[f].x - dy * w, axis[f].y + dx * w);
                l->prima   = o->spatium * 0.02;
                l->ultima  = o->spatium * 0.01;
            }
        }
    }
    o->p->folia++;
}

/* gutta: petalum quod cecidit */
interior vacuum
_lapsum_scribere (
                Opus* o,
    constans Saeptum* s,
                 i32  areola)
{
    AreolaePunctum  c       = o->rete->areolae[areola].centrum;
               f64  patens  = 1.0e300;
               f64  axis    = sors_f64(&o->sors) * II * PI;
               f64  sinus;
               f64  cosinus;
               i32  k;
     PampinusLinea* l;

    per (k = ZEPHYRUM; k < XII; k++)
    {
        f64 r = _sector_patet(s, c.x, c.y, (f64)k * PI / 6.0, PI
            / 12.0);

        patens = r < patens ? r : patens;
    }
    patens  = patens > o->spatium * 0.2 ? o->spatium * 0.2 : patens;
    l       = _lineam(o, PAMPINUS_LAPSUM, XVI, (s32)areola);
    si (!l)
    {
        redde;
    }
    mathematica_sinus_cosinus(axis, &sinus, &cosinus);
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        f64 y;
        f64 x;

        mathematica_sinus_cosinus((f64)k * PI / 8.0, &y, &x);
        /* ad pedem acuta */
        y *= 0.62 * (0.55 + 0.45 * x);
        _punctum(l, c.x + (cosinus * x - sinus * y) * patens,
            c.y + (sinus * x + cosinus * y) * patens);
    }
    l->prima = l->ultima = o->spatium * 0.025;
    o->p->lapsa++;
}

interior vacuum
_res_scribere (
    Opus* o)
{
    constans Areolae* r = o->rete;
             Saeptum  s;
                 s32* caulis_floris;
                 i32  k;

    s.capacitas    = MMXLVIII;
    s.obices       = (Obex*)_allocare(o, s.capacitas * magnitudo(Obex));
    caulis_floris  = (s32*)_allocare(o, r->numerus * magnitudo(s32));
    si (!o->bene)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < o->caulium; k++)
    {
        si (o->caules[k].flos >= ZEPHYRUM)
        {
            caulis_floris[o->caules[k].flos] = (s32)k + I;
        }
    }
    per (k = ZEPHYRUM; k < r->numerus && o->bene; k++)
    {
        AreolaePunctum pes;
        AreolaePunctum apex;
        AreolaePunctum cursus;

        _saepire(o, k, &s);
        si (caulis_floris[k] > ZEPHYRUM && !r->areolae[k].gravis)
        {
            constans Caulis* c = &o->caules[caulis_floris[k] - I];
            constans    f64* q = c->puncta + (c->punctorum - V) * II;

            _racemum_scribere(o, &s, k, q[VIII] - q[0], q[IX] - q[1]);
        }
        alioquin si (r->areolae[k].gravis)
        {
            si (   caulis_floris[k] == ZEPHYRUM && _pedem_quaerere(o, k,
                &pes, &apex, &cursus))
            {
                _pediculum_scribere(o, k, pes, cursus,
                    r->areolae[k].centrum.x, r->areolae[k].centrum.y);
            }
            _florem_scribere(o, &s, k);
        }
        alioquin si (_pedem_quaerere(o, k, &pes, &apex, &cursus))
        {
            _folium_scribere(o, &s, k, pes, apex, cursus);
        }
        alioquin
        {
            _lapsum_scribere(o, &s, k);
        }
    }
}

Pampinus*
pampinus_facere (
                  Piscina* piscina,
         constans Areolae* rete,
   constans PampinusMores* mores)
{
    Opus o;
     i32 k;

    si (!rete || !mores)
    {
        redde NIHIL;
    }
    memset(&o, ZEPHYRUM, magnitudo(o));
    o.piscina  = piscina;
    o.rete     = rete;
    o.mores    = mores;
    o.spatium  = rete->spatium;
    o.bene     = VERUM;
    sors_seminare(&o.sors, mores->semen, I);
    o.p             = (Pampinus*)_allocare(&o, magnitudo(Pampinus));
    o.caules        = (Caulis*)_allocare(&o, (rete->angulorum + I)
        * magnitudo(Caulis));
    o.sedes         = (s32*)_allocare(&o, rete->angulorum
        * magnitudo(s32));
    o.ordo          = (i32*)_allocare(&o, rete->angulorum
        * magnitudo(i32));
    o.occupata      = (b32*)_allocare(&o, rete->numerus
        * magnitudo(b32));
    o.limes_caulis  = (s32*)_allocare(&o, rete->limitum
        * magnitudo(s32));
    o.limes_ordo    = (i32*)_allocare(&o, rete->limitum
        * magnitudo(i32));
    si (!o.bene)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < rete->angulorum; k++)
    {
        o.sedes[k] = -I;
    }
    per (k = ZEPHYRUM; k < rete->limitum; k++)
    {
        o.limes_caulis[k] = -I;
    }
    _vicinos_facere(&o);
    si (o.bene)
    {
        _silvam_facere(&o);
    }
    per (k = ZEPHYRUM; k < o.caulium && o.bene; k++)
    {
        _curvam_facere(&o, &o.caules[k]);
    }
    si (o.bene)
    {
        _caules_scribere(&o);
        _res_scribere(&o);
    }
    redde o.bene ? o.p : NIHIL;
}
