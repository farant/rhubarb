/* genitor_saxum.c - vide genitor_saxum.h */
#include "genitor_saxum.h"
#include "granitum.h"
#include "granitum_iuncturae.h"
#include "granitum_campus.h"
#include "superficies.h"
#include "polyhedrum.h"
#include "statua_structor.h"
#include "fixus.h"
#include <math.h>

#define PAR_MENSURA       (GRANITUM_PARAMETRA)
#define PAR_ROTUNDITAS    (GRANITUM_PARAMETRA + I)
#define PAR_FACIES        (GRANITUM_PARAMETRA + II)
#define PAR_SEPULTURA     (GRANITUM_PARAMETRA + III)
#define PAR_CELLA_PRIMA   (GRANITUM_PARAMETRA + IV)
#define PAR_CELLA_ALTERA  (GRANITUM_PARAMETRA + V)
#define PAR_OBLIQUITAS    (GRANITUM_PARAMETRA + VI)
#define PAR_FRACTURAE     (GRANITUM_PARAMETRA + VII)
#define PAR_FRAGMENTA     (GRANITUM_PARAMETRA + VIII)
#define PAR_NUTUS         (GRANITUM_PARAMETRA + IX)
#define PAR_TABULA        (GRANITUM_PARAMETRA + X)
#define PROPRIA           XI

/* ordines per marginem curvum (fascia lateris, tessella anguli) */
#define ORDINES_MARGINIS  IV
/* partes secundum latus: fascia (et flabellum divisum) totidem
 * habent ex utraque facie lateris, ne rimae fiant */
#define ORDINES_LATERIS   II
/* per angulum faciei: fascia, flabellum divisum, tessella anguli.
 * Solidum convexum F facierum minus quam VI * F angulos facierum
 * habet (Euler: latera non plus quam III * F - VI) */
#define TRIANGULA_MAXIMA  (POLYHEDRUM_PLANA_MAXIMA * VI \
    * (IV * ORDINES_LATERIS * ORDINES_MARGINIS \
        + II * ORDINES_MARGINIS * ORDINES_MARGINIS))

/* tabula saxi: insulae facierum cum margine texellorum, ne lenitio
 * colorem alienum trahat */
#define MARGO_TABULAE        II
#define PONDUS_TECTAE        0.35f
#define TABULA_MINIMA        LXIV
#define POLLICES_PER_UNITATEM  24.0f

/* obliquitas plena normalem circa XII gradus vertit */
#define OBLIQUITAS_MAXIMA   0.22f
/* radius rotundationis: pars radii inscripti solidi */
#define RADIUS_PARS         0.95f
#define ROTUNDITAS_MINIMA   0.02f
/* gradus proiectionis in solidum contractum */
#define PROIECTIONES        XL
/* gradus alternationis inter superficiem rotundam et planum durum */
#define ALTERNATIONES       XXIV
/* planum durum minus quam hanc partem radii in solidum rotundatum
 * intrans tollitur */
#define SECTIO_MINIMA       0.12f
#define GRADUS_IN_RADIANTES 0.01745329252f

/* rivi fortuitorum (argumentum alterum dispersionis) */
#define RIVUS_CELLAE     211u
#define RIVUS_FACIERUM   223u
#define RIVUS_OBLIQUI    C
#define RIVUS_SECTIONIS  CC
#define RIVUS_FRACTURAE  CCC
#define RIVUS_FRAGMENTI  CD
#define RIVUS_NUTUS      DC

hic_manens constans GenitorParametrum PARAMETRA_SAXI[PROPRIA] = {
    { "mensura", "9.2.1 size (share of joint cell)",
        0.1f, 1.0f, 1.0f, 0.05f },
    { "rotunditas", "9.2.3 roundness", 0.0f, 1.0f, 0.35f, 0.05f },
    { "facies", "9.2.4 face count (cuts beyond 6)",
        4.0f, 14.0f, 9.0f, 1.0f },
    { "sepultura", "9.2.7 burial depth", 0.0f, 0.8f, 0.15f, 0.05f },
    { "cella_prima", "neighbour cell along set A",
        -8.0f, 8.0f, 0.0f, 1.0f },
    { "cella_altera", "neighbour cell along set B",
        -8.0f, 8.0f, 0.0f, 1.0f },
    { "obliquitas", "skew of faces", 0.0f, 1.0f, 0.4f, 0.05f },
    { "fracturae", "late breaks (sharp, young)",
        0.0f, 2.0f, 1.0f, 1.0f },
    { "fragmenta", "edge chips", 0.0f, 8.0f, 3.0f, 1.0f },
    { "nutus", "tilt (deg)", 0.0f, 20.0f, 5.0f, 1.0f },
    { "tabula", "texture: 0 = 64 px .. 3 = 512 px",
        0.0f, 3.0f, 2.0f, 1.0f }
};

/* solidum: plana eius, et quantum quodque planum rotundatur (radius
 * 0: facies dura, costae eius acutae manent) */
nomen structura {
    StereometriaVector normales[GRANITUM_IUNCTURAE_ORDINES];
                   f32 dimidia[GRANITUM_IUNCTURAE_ORDINES];
      PolyhedrumPlanum plana[POLYHEDRUM_PLANA_MAXIMA];
                   f32 radii[POLYHEDRUM_PLANA_MAXIMA];
                   i32 planorum;
    StereometriaVector centrum;
    /* radius rotundationis (idem omnibus planis rotundis) */
                   f32 radius;
    /* quam prope planum punctum in eo iacere habetur */
                   f32 tolerantia;
} Forma;

nomen structura {
    StereometriaVector* anguli;        /* III per triangulum */
                   f32* coordinatae;   /* VI per triangulum */
                   i32  numerus;
    /* triangulum areae minoris (fascia marginis nullius) omittitur */
                   f32 area_minima;
} Triangula;

interior f32
_fortuitum (
    i32 a,
    i32 b,
    i32 semen)
{
    redde (f32)fixus_fortuitum(a, b, semen) / (f32)FIXUS_UNUM;
}

interior f32
_signum (
    i32 a,
    i32 b,
    i32 semen)
{
    redde (fixus_dispersio(a, b, semen) & I) ? 1.0f : -1.0f;
}

interior s32
_rotundare (
    f32 valor)
{
    redde valor < 0.0f ? -(s32)(0.5f - valor) : (s32)(valor + 0.5f);
}

/*
 * punctum rotundare secundum EXPOSITIONEM, planis ROTUNDIS solis.
 * Solidum rotundatum est solidum CONTRACTUM (quodque planum rotundum
 * radio intro motum) sphaera eiusdem radii auctum: superficies eius
 * levis et convexa est. Punctum ad punctum PROXIMUM solidi contracti
 * refertur (methodus Dykstra: proiectiones in plana singula cum
 * incrementis servatis, quae ad proximum verum convergunt - proiectio
 * nuda ad punctum aliquod solidi tantum, et superficies inde rugosa
 * fit) et inde radio redit. Punctum in media facie eodem redit; in
 * costa arcum sequitur; in angulo maxime cedit. Punctum iam intra
 * solidum rotundatum non movetur.
 */
/* punctum solidi contracti puncto dato proximum (Dykstra) */
interior StereometriaVector
_proximum (
        constans Forma* forma,
    StereometriaVector  punctum)
{
    StereometriaVector x = punctum;
                   f32 incrementa[POLYHEDRUM_PLANA_MAXIMA];
                   i32 gradus;
                   i32 k;

    per (k = ZEPHYRUM; k < forma->planorum; k++)
    {
        incrementa[k] = 0.0f;
    }
    per (gradus = ZEPHYRUM; gradus < PROIECTIONES; gradus++)
    {
        f32 motus = 0.0f;

        per (k = ZEPHYRUM; k < forma->planorum; k++)
        {
            StereometriaVector z;
                           f32 e;
                           f32 d;

            si (!(forma->radii[k] > 0.0f))
            {
                perge;
            }
            z = stereometria_addere(x, stereometria_scalare(
                forma->plana[k].normalis, incrementa[k]));
            e = stereometria_productum(forma->plana[k].normalis, z)
                - (forma->plana[k].distantia - forma->radii[k]);
            e = e > 0.0f ? e : 0.0f;
            x = stereometria_subtrahere(z, stereometria_scalare(
                forma->plana[k].normalis, e));
            d              = e - incrementa[k];
            motus          += d < 0.0f ? -d : d;
            incrementa[k]  = e;
        }
        si (motus < forma->tolerantia * 0.01f)
        {
            frange;
        }
    }
    redde x;
}

interior StereometriaVector
_mollire_rotunda (
        constans Forma* forma,
    StereometriaVector  punctum)
{
    StereometriaVector x;
    StereometriaVector v;
                   f32 longitudo;

    si (!(forma->radius > 0.0f))
    {
        redde punctum;
    }
    x          = _proximum(forma, punctum);
    v          = stereometria_subtrahere(punctum, x);
    longitudo  = stereometria_longitudo(v);
    si (!(longitudo > forma->radius))
    {
        redde punctum;
    }
    redde stereometria_addere(x, stereometria_scalare(v,
        forma->radius / longitudo));
}

/* punctum in plana dura data (nota: bit per planum) proicere */
interior StereometriaVector
_in_dura (
        constans Forma* forma,
    StereometriaVector  punctum,
                   i32  nota)
{
    i32 k;

    per (k = ZEPHYRUM; k < forma->planorum; k++)
    {
        si (nota & ((i32)I << k))
        {
            punctum = stereometria_subtrahere(punctum,
                stereometria_scalare(forma->plana[k].normalis,
                    stereometria_productum(forma->plana[k].normalis,
                        punctum) - forma->plana[k].distantia));
        }
    }
    redde punctum;
}

/*
 * punctum superficiei solidi rotundare. Solidum verum est solidum
 * ROTUNDATUM (ex planis rotundis) planis DURIS sectum: fractura sera
 * et assula saxum iam rotundatum secant, ergo facies eorum planae
 * sunt et margo earum in plano currit.
 *
 * Punctum quod in plano duro iacebat in eo manet: alternis in
 * superficiem rotundam et in planum proicitur, donec in utroque sit
 * (margo sectionis). Plana dura quae solidum rotundatum non secant
 * iam sublata sunt (_dura_evanida_tollere).
 */
interior StereometriaVector
_mollire (
        constans Forma* forma,
    StereometriaVector  punctum)
{
    StereometriaVector m     = _mollire_rotunda(forma, punctum);
                   i32 nota  = ZEPHYRUM;
                   i32 gradus;
                   i32 k;

    per (k = ZEPHYRUM; k < forma->planorum; k++)
    {
        si (!(forma->radii[k] > 0.0f))
        {
            f32 e = stereometria_productum(forma->plana[k].normalis,
                punctum) - forma->plana[k].distantia;

            si (e > -forma->tolerantia && e < forma->tolerantia)
            {
                nota |= (i32)I << k;
            }
        }
    }
    si (nota)
    {
        StereometriaVector x = punctum;

        per (gradus = ZEPHYRUM; gradus < ALTERNATIONES; gradus++)
        {
            x = _in_dura(forma, m, nota);
            m = _mollire_rotunda(forma, x);
        }
        m = _in_dura(forma, m, nota);
    }
    /* nihil extra planum durum manet */
    per (k = ZEPHYRUM; k < forma->planorum; k++)
    {
        si (!(forma->radii[k] > 0.0f))
        {
            f32 e = stereometria_productum(forma->plana[k].normalis,
                m) - forma->plana[k].distantia;

            si (e > 0.0f)
            {
                m = stereometria_subtrahere(m, stereometria_scalare(
                    forma->plana[k].normalis, e));
            }
        }
    }
    redde m;
}

interior vacuum
_triangulum (
             Triangula* t,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
          constans f32* loci)
{
    i32 k;

    si (   t->numerus >= TRIANGULA_MAXIMA
        || stereometria_longitudo(stereometria_crux(
            stereometria_subtrahere(b, a),
            stereometria_subtrahere(c, a))) < t->area_minima * 2.0f)
    {
        redde;
    }
    t->anguli[t->numerus * III]       = a;
    t->anguli[t->numerus * III + I]   = b;
    t->anguli[t->numerus * III + II]  = c;
    per (k = ZEPHYRUM; k < VI; k++)
    {
        t->coordinatae[t->numerus * VI + k] = loci[k];
    }
    t->numerus++;
}

/* punctum planum faciei rotundare; coordinatae eius ex loco PLANO
 * (ante rotundationem) */
interior StereometriaVector
_punctum (
        constans Forma* forma,
    StereometriaVector  p,
    StereometriaVector  prima,
    StereometriaVector  secunda,
                   f32  tegula,
          constans f32* initium,
                   f32* locus)
{
    locus[ZEPHYRUM]  = stereometria_productum(p, prima) / tegula
        + initium[ZEPHYRUM];
    locus[I]         = -stereometria_productum(p, secunda) / tegula
        + initium[I];
    redde _mollire(forma, p);
}

nomen structura {
    StereometriaVector prima;
    StereometriaVector secunda;
                   f32 tegula;
                   f32 initium[II];
} Involutio;

/* quadrilaterum (c00, c10, c11, c01) in craticulam @per_s x @per_t
 * divisum: puncta inter angulos bilineariter mixta, quodque
 * rotundatum */
interior vacuum
_tessellam (
             Triangula* t,
        constans Forma* forma,
    constans Involutio* inv,
    StereometriaVector  c00,
    StereometriaVector  c10,
    StereometriaVector  c11,
    StereometriaVector  c01,
                   i32  per_s,
                   i32  per_t)
{
    i32 i;
    i32 j;
    i32 k;

    per (i = ZEPHYRUM; i < per_s; i++)
    {
        per (j = ZEPHYRUM; j < per_t; j++)
        {
            StereometriaVector p[IV];
                           f32 loci[IV][II];
                           f32 sex[VI];

            per (k = ZEPHYRUM; k < IV; k++)
            {
                /* ordo: (i, j), (i+1, j), (i+1, j+1), (i, j+1) */
                f32 fs = (f32)(i + ((k == I || k == II) ? I : ZEPHYRUM))
                    / (f32)per_s;
                f32 ft = (f32)(j + (k >= II ? I : ZEPHYRUM))
                    / (f32)per_t;

                p[k] = _punctum(forma, stereometria_miscere(
                    stereometria_miscere(c00, c10, fs),
                    stereometria_miscere(c01, c11, fs), ft),
                    inv->prima, inv->secunda, inv->tegula,
                    inv->initium, loci[k]);
            }
            sex[ZEPHYRUM]  = loci[ZEPHYRUM][ZEPHYRUM];
            sex[I]         = loci[ZEPHYRUM][I];
            sex[II]        = loci[I][ZEPHYRUM];
            sex[III]       = loci[I][I];
            sex[IV]        = loci[II][ZEPHYRUM];
            sex[V]         = loci[II][I];
            _triangulum(t, p[ZEPHYRUM], p[I], p[II], sex);
            sex[II]   = loci[II][ZEPHYRUM];
            sex[III]  = loci[II][I];
            sex[IV]   = loci[III][ZEPHYRUM];
            sex[V]    = loci[III][I];
            _triangulum(t, p[ZEPHYRUM], p[II], p[III], sex);
        }
    }
}

/* estne punctum in plano k (intra tolerantiam) */
interior b32
_in_plano (
        constans Forma* forma,
                   i32  k,
    StereometriaVector  punctum)
{
    f32 e = stereometria_productum(forma->plana[k].normalis, punctum)
        - forma->plana[k].distantia;

    redde e > -forma->tolerantia * 4.0f && e < forma->tolerantia * 4.0f;
}

/* planum vicinum trans latus (a, b) faciei plani @planum: planum
 * aliud quod ambo puncta tenet; -1 si nullum */
interior s32
_vicinum (
        constans Forma* forma,
                   i32  planum,
    StereometriaVector  a,
    StereometriaVector  b)
{
    i32 k;

    per (k = ZEPHYRUM; k < forma->planorum; k++)
    {
        si (   k != planum && _in_plano(forma, k, a)
            && _in_plano(forma, k, b))
        {
            redde (s32)k;
        }
    }
    redde -I;
}

/* latitudo marginis curvi in facie plani @planum iuxta latus trans
 * quod planum @vicinum iacet: puncta faciei quae a plano vicino minus
 * quam radio eius absunt */
interior f32
_latitudo_marginis (
    constans Forma* forma,
               i32  planum,
               s32  vicinum)
{
    f32 sinus;

    si (vicinum < ZEPHYRUM || !(forma->radii[vicinum] > 0.0f))
    {
        redde 0.0f;
    }
    sinus = stereometria_longitudo(stereometria_crux(
        forma->plana[planum].normalis,
        forma->plana[vicinum].normalis));
    redde forma->radii[vicinum] / (sinus > 0.2f ? sinus : 0.2f);
}

/* quam longe ab angulo @angulus secundum latus (directio @axis)
 * plana TERTIA (praeter @planum et @vicinum) curvant. Ex utraque
 * facie lateris idem valor: divisiones lateris congruunt */
interior f32
_extensio_anguli (
        constans Forma* forma,
                   i32  planum,
                   s32  vicinum,
    StereometriaVector  angulus,
    StereometriaVector  axis,
                   f32  longitudo)
{
    f32 extensio = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < forma->planorum; k++)
    {
        f32 c;

        si (   k == planum || (s32)k == vicinum
            || !(forma->radii[k] > 0.0f)
            || !_in_plano(forma, k, angulus))
        {
            perge;
        }
        c = stereometria_productum(forma->plana[k].normalis, axis);
        c = c < 0.0f ? -c : c;
        c = forma->radii[k] / (c > 0.2f ? c : 0.2f);
        extensio = c > extensio ? c : extensio;
    }
    redde extensio > longitudo * 0.5f ? longitudo * 0.5f : extensio;
}

/*
 * anguli polygoni interioris: quodque latus k intro per f * w[k]
 * motum; p[k] sectio laterum motorum circa angulum k. Latus quod
 * inter vicina mota evanescit (latus breve inter duos margines
 * latos) OMITTITUR: anguli eius duo in punctum unum coeunt, et
 * polygonum interius latus minus habet.
 *
 * Redde: FALSUM si minus quam tria latera supersunt (margines totam
 * faciem tegunt) aut latera parallela secari non possunt.
 */
interior b32
_interiora (
    constans StereometriaVector* a,
    constans StereometriaVector* u,
    constans StereometriaVector* nu,
                   constans f32* w,
                            i32  n,
                            f32  f,
             StereometriaVector* p)
{
    b32 omissa[POLYHEDRUM_ANGULI_MAXIMI];
    i32 viva = n;
    i32 iteratio;
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        omissa[k] = FALSUM;
    }
    per (iteratio = ZEPHYRUM; iteratio <= n; iteratio++)
    {
        f32 pessimus = -0.00001f;
        i32 pessimum = n;

        si (viva < III)
        {
            redde FALSUM;
        }
        per (k = ZEPHYRUM; k < n; k++)
        {
            StereometriaVector basis;
                           f32 sinus;
                           i32 prior    = (k + n - I) % n;
                           i32 sequens  = k;

            dum (omissa[prior])
            {
                prior = (prior + n - I) % n;
            }
            dum (omissa[sequens])
            {
                sequens = (sequens + I) % n;
            }
            /* punctum lineae prioris motae, deinde secundum eam
             * usque ad lineam sequentem motam */
            basis = stereometria_addere(a[prior], stereometria_scalare(
                nu[prior], f * w[prior]));
            sinus = stereometria_productum(nu[sequens], u[prior]);
            si (sinus < 0.02f && sinus > -0.02f)
            {
                redde FALSUM;
            }
            p[k] = stereometria_addere(basis, stereometria_scalare(
                u[prior], (f * w[sequens] - stereometria_productum(
                    nu[sequens], stereometria_subtrahere(basis,
                        a[sequens]))) / sinus));
        }
        per (k = ZEPHYRUM; k < n; k++)
        {
            si (!omissa[k])
            {
                f32 d = stereometria_productum(stereometria_subtrahere(
                    p[(k + I) % n], p[k]), u[k]);

                si (d < pessimus)
                {
                    pessimus = d;
                    pessimum = k;
                }
            }
        }
        si (pessimum == n)
        {
            redde VERUM;
        }
        omissa[pessimum] = VERUM;
        viva--;
    }
    redde FALSUM;
}

/*
 * faciem in triangula dividere. Media facies (polygonum interius,
 * ubi nihil curvatur) flabellum planum est; iuxta quodque latus
 * fascia in ORDINES_MARGINIS ordines lateri parallelos divisa
 * (margo curvus); in quoque angulo tessella ORDINES_MARGINIS
 * quadrata. Ita facies plana una facies manet et curvatura sola
 * dividitur.
 */
interior vacuum
_faciem_addere (
                    Triangula* t,
               constans Forma* forma,
    constans PolyhedrumFacies* facies,
           constans Involutio* involutio)
{
    StereometriaVector a[POLYHEDRUM_ANGULI_MAXIMI];
    StereometriaVector u[POLYHEDRUM_ANGULI_MAXIMI];
    StereometriaVector nu[POLYHEDRUM_ANGULI_MAXIMI];
    StereometriaVector p[POLYHEDRUM_ANGULI_MAXIMI];
    StereometriaVector initia[POLYHEDRUM_ANGULI_MAXIMI];
    StereometriaVector fines[POLYHEDRUM_ANGULI_MAXIMI];
    StereometriaVector medium;
    StereometriaVector normalis = forma->plana[facies->planum].normalis;
             Involutio inv;
                   f32 w[POLYHEDRUM_ANGULI_MAXIMI];
                   f32 imus;
                   f32 summus;
                   f32 f;
                   i32 planum  = facies->planum;
                   i32 n       = ZEPHYRUM;
                   i32 k;
                   i32 gradus;

    /* anguli, sine geminis */
    per (k = ZEPHYRUM; k < facies->angulorum; k++)
    {
        StereometriaVector q = facies->anguli[k];

        si (   n == ZEPHYRUM || stereometria_longitudo(
            stereometria_subtrahere(q, a[n - I])) > forma->tolerantia)
        {
            a[n++] = q;
        }
    }
    si (   n > III && !(stereometria_longitudo(stereometria_subtrahere(
        a[n - I], a[ZEPHYRUM])) > forma->tolerantia))
    {
        n--;
    }
    si (n < III)
    {
        redde;
    }
    inv = *involutio;

    per (k = ZEPHYRUM; k < n; k++)
    {
        StereometriaVector b = a[(k + I) % n];
                       f32 longitudo = stereometria_longitudo(
                           stereometria_subtrahere(b, a[k]));
                       s32 vicinum = _vicinum(forma, planum, a[k], b);

        u[k]   = stereometria_scalare(stereometria_subtrahere(b, a[k]),
            1.0f / longitudo);
        nu[k]  = stereometria_crux(normalis, u[k]);
        w[k]   = _latitudo_marginis(forma, planum, vicinum);
        initia[k] = stereometria_addere(a[k], stereometria_scalare(
            u[k], _extensio_anguli(forma, planum, vicinum, a[k], u[k],
                longitudo)));
        fines[k] = stereometria_subtrahere(b, stereometria_scalare(
            u[k], _extensio_anguli(forma, planum, vicinum, b, u[k],
                longitudo)));
    }
    /* polygonum interius: latitudines plenae si capit, aliter pars
     * maxima quae capit */
    f = 1.0f;
    si (!_interiora(a, u, nu, w, n, f, p))
    {
        imus    = 0.0f;
        summus  = 1.0f;
        per (gradus = ZEPHYRUM; gradus < XII; gradus++)
        {
            f = (imus + summus) * 0.5f;
            si (_interiora(a, u, nu, w, n, f, p))
            {
                imus = f;
            }
            alioquin
            {
                summus = f;
            }
        }
        f = imus;
        (vacuum)_interiora(a, u, nu, w, n, f, p);
    }
    /* media facies: flabellum */
    medium = stereometria_vector(0.0f, 0.0f, 0.0f);
    per (k = ZEPHYRUM; k < n; k++)
    {
        medium = stereometria_addere(medium, p[k]);
    }
    medium = stereometria_scalare(medium, 1.0f / (f32)n);
    per (k = ZEPHYRUM; k < n; k++)
    {
        /* margines totam faciem tegunt (polygonum interius
         * contractum): media quoque curvatur, ergo dividitur.
         * Tessella cuius latus unum punctum est (medium) triangulum
         * divisum dat */
        _tessellam(t, forma, &inv, medium, p[k], p[(k + I) % n],
            medium, f < 1.0f ? ORDINES_MARGINIS : I,
            f < 1.0f ? ORDINES_LATERIS : I);
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        i32 prior    = (k + n - I) % n;
        i32 sequens  = (k + I) % n;

        /* fascia lateris k: a latere ad polygonum interius */
        _tessellam(t, forma, &inv, initia[k], fines[k], p[sequens],
            p[k], ORDINES_LATERIS, ORDINES_MARGINIS);
        /* tessella anguli k: inter finem lateris prioris et initium
         * huius */
        _tessellam(t, forma, &inv, a[k], initia[k], p[k],
            fines[prior], ORDINES_MARGINIS, ORDINES_MARGINIS);
    }
}

/* planum addere; nihil si plena */
interior vacuum
_planum (
                 Forma* forma,
    StereometriaVector  normalis,
                   f32  distantia,
                   f32  radius)
{
    si (forma->planorum >= POLYHEDRUM_PLANA_MAXIMA)
    {
        redde;
    }
    forma->plana[forma->planorum].normalis   = normalis;
    forma->plana[forma->planorum].distantia  = distantia;
    forma->radii[forma->planorum]            = radius;
    forma->planorum++;
}

/*
 * planum sectionis: in coordinatis cellulae (quaeque in [-1, 1])
 *
 *     s0 p0 a + s1 p1 b + s2 p2 c  <=  t (p0 + p1 + p2)
 *
 * ubi angulus (s0, s1, s2) valorem p0 + p1 + p2 habet: t prope I
 * angulum solum radit, t parvum alte secat. Pondus p prope 0 planum
 * axi parallelum reddit (costa, non angulus, absciditur).
 */
interior vacuum
_sectio (
           Forma* forma,
    constans f32* signa,
    constans f32* pondera,
             f32  t,
             f32  radius)
{
    StereometriaVector m      = stereometria_vector(0.0f, 0.0f, 0.0f);
                   f32 summa  = 0.0f;
                   f32 longitudo;
                   i32 o;

    per (o = ZEPHYRUM; o < GRANITUM_IUNCTURAE_ORDINES; o++)
    {
        summa += pondera[o];
        m = stereometria_addere(m, stereometria_scalare(
            forma->normales[o], signa[o] * pondera[o]
                / forma->dimidia[o]));
    }
    longitudo = stereometria_longitudo(m);
    si (!(longitudo > 0.0f))
    {
        redde;
    }
    _planum(forma, stereometria_scalare(m, 1.0f / longitudo),
        t * summa / longitudo, radius);
}

/* sectio fortuita. @altitudo: [t imum, t summum]. @fragmentum:
 * planum inter duas facies cum tertia paulum (assula costae), saepius
 * ad imum */
interior vacuum
_sectio_fortuita (
    Forma* forma,
      i32  index,
      i32  rivus,
      i32  semen,
      f32  t_imum,
      f32  t_summum,
      b32  fragmentum,
      f32  radius)
{
    f32 signa[GRANITUM_IUNCTURAE_ORDINES];
    f32 pondera[GRANITUM_IUNCTURAE_ORDINES];
    i32 debilis  = (i32)(_fortuitum(index, rivus + IV, semen) * 2.999f);
    b32 costa    = _fortuitum(index, rivus + V, semen) < 0.5f;
    i32 o;

    per (o = ZEPHYRUM; o < GRANITUM_IUNCTURAE_ORDINES; o++)
    {
        f32 f = _fortuitum(index, rivus + o, semen);

        signa[o] = _signum(index, rivus + X + o, semen);
        si (fragmentum)
        {
            pondera[o] = o == debilis ? 0.25f + 0.35f * f
                : 0.7f + 0.3f * f;
        }
        alioquin si (costa && o == debilis)
        {
            pondera[o] = 0.15f * f;
        }
        alioquin
        {
            pondera[o] = 0.4f + 0.6f * f;
        }
    }
    si (fragmentum && _fortuitum(index, rivus + VI, semen) < 0.7f)
    {
        /* assulae saepius ad basim (ordo II sursum spectat) */
        signa[II] = -1.0f;
    }
    _sectio(forma, signa, pondera, t_imum + (t_summum - t_imum)
        * _fortuitum(index, rivus + VII, semen), radius);
}

/* plana solidi ponere: cellula (obliquata), sectiones secundum
 * numerum facierum, fracturae serae, assulae. Radii adhuc I
 * (rotundum) aut 0 (durum): _radios_ponere eos metitur */
interior vacuum
_plana_ponere (
                        Forma* forma,
    constans PolyhedrumPlanum* cellula,
                          f32  obliquitas,
                          s32  facies,
                          s32  fracturae,
                          s32  fragmenta,
                          i32  semen)
{
    constans StereometriaVector* n = forma->normales;
                            f32  signa[GRANITUM_IUNCTURAE_ORDINES];
                            f32  pondera[GRANITUM_IUNCTURAE_ORDINES];
                            s32  k;
                            i32  o;

    forma->planorum = ZEPHYRUM;
    per (k = ZEPHYRUM; k < VI; k++)
    {
        /* facies cellulae paulum obliquata: normalis per vectorem
         * fortuitum in basi iuncturarum flectitur, distantia manet */
        StereometriaVector m = cellula[k].normalis;

        per (o = ZEPHYRUM; o < GRANITUM_IUNCTURAE_ORDINES; o++)
        {
            m = stereometria_addere(m, stereometria_scalare(n[o],
                (_fortuitum((i32)k, RIVUS_OBLIQUI + o, semen) * 2.0f
                    - 1.0f) * obliquitas * OBLIQUITAS_MAXIMA));
        }
        _planum(forma, stereometria_normalizare(m),
            cellula[k].distantia, 1.0f);
    }
    per (o = ZEPHYRUM; o < GRANITUM_IUNCTURAE_ORDINES; o++)
    {
        signa[o]    = _signum(o + I, ZEPHYRUM, semen);
        pondera[o]  = 1.0f;
    }
    si (facies == V)
    {
        /* cuneus: planum per duas costas oppositas cellulae (in
         * coordinatis cellulae a + b <= 0) duas facies tollit */
        pondera[II] = 0.0f;
        _sectio(forma, signa, pondera, 0.0f, 1.0f);
    }
    si (facies < V)
    {
        /* pyramis: planum per tres angulos cellulae (in coordinatis
         * cellulae +-a +- b + c <= -1) angulum imum unum relinquit:
         * basis in crusta inferiore, duo latera iuncturae, unum
         * obliquum */
        signa[II] = 1.0f;
        _sectio(forma, signa, pondera, -1.0f / 3.0f, 1.0f);
    }
    per (k = VI; k < facies; k++)
    {
        /* sectio prima alta (facies magna), ceterae minores: areae
         * facierum inaequales */
        si (k == VI)
        {
            _sectio_fortuita(forma, (i32)k, RIVUS_SECTIONIS, semen,
                0.42f, 0.60f, FALSUM, 1.0f);
        }
        alioquin
        {
            _sectio_fortuita(forma, (i32)k, RIVUS_SECTIONIS, semen,
                0.60f, 0.88f, FALSUM, 1.0f);
        }
    }
    per (k = ZEPHYRUM; k < fracturae; k++)
    {
        /* fractura sera: post rotundationem facta, ergo dura */
        _sectio_fortuita(forma, (i32)k, RIVUS_FRACTURAE, semen, 0.45f,
            0.70f, FALSUM, 0.0f);
    }
    per (k = ZEPHYRUM; k < fragmenta; k++)
    {
        _sectio_fortuita(forma, (i32)k, RIVUS_FRAGMENTI, semen, 0.86f,
            0.96f, VERUM, 0.0f);
    }
}

/* medium solidi ex faciebus datis */
interior StereometriaVector
_medium_facierum (
    constans PolyhedrumFacies* facies,
                          i32  facierum)
{
    StereometriaVector summa = stereometria_vector(0.0f, 0.0f, 0.0f);
                   i32 k;

    per (k = ZEPHYRUM; k < facierum; k++)
    {
        summa = stereometria_addere(summa,
            polyhedrum_faciei_centrum(&facies[k]));
    }
    redde stereometria_scalare(summa,
        1.0f / (f32)(facierum ? facierum : I));
}

/*
 * radius rotundationis: pars radii inscripti solidi ex planis
 * ROTUNDIS SOLIS (ita solidum contractum medium semper tenet, et
 * fracturae serae vel assulae rotundationem non mutant: saxum prius
 * rotundatum est, deinde fractum).
 *
 * @facies: locus laboris (POLYHEDRUM_PLANA_MAXIMA facies)
 */
interior vacuum
_radios_ponere (
               Forma* forma,
    PolyhedrumFacies* facies,
                 f32  ambitus,
                 f32  rotunditas)
{
      PolyhedrumPlanum rotunda[POLYHEDRUM_PLANA_MAXIMA];
    StereometriaVector medium;
                   f32 inscriptus = -1.0f;
                   i32 rotundorum = ZEPHYRUM;
                   i32 facierum;
                   i32 k;

    per (k = ZEPHYRUM; k < forma->planorum; k++)
    {
        si (forma->radii[k] > 0.0f)
        {
            rotunda[rotundorum++] = forma->plana[k];
        }
    }
    facierum  = polyhedrum_facies(rotunda, rotundorum, ambitus, facies);
    medium    = _medium_facierum(facies, facierum);
    per (k = ZEPHYRUM; k < rotundorum; k++)
    {
        f32 d = rotunda[k].distantia - stereometria_productum(
            rotunda[k].normalis, medium);

        si (inscriptus < 0.0f || d < inscriptus)
        {
            inscriptus = d;
        }
    }
    si (   rotunditas < ROTUNDITAS_MINIMA || facierum == ZEPHYRUM
        || !(inscriptus > 0.0f))
    {
        inscriptus = 0.0f;
    }
    forma->radius = inscriptus * rotunditas * RADIUS_PARS;
    per (k = ZEPHYRUM; k < forma->planorum; k++)
    {
        si (forma->radii[k] > 0.0f)
        {
            forma->radii[k] = forma->radius;
        }
    }
}

/*
 * plana dura tollere quae solidum rotundatum non secant, aut vix
 * secant (assula quam rotundatio iam abstulit): alternatio omnia
 * puncta faciei eorum in unum cogeret. Redde: numerus sublatorum.
 */
interior i32
_dura_evanida_tollere (
    Forma* forma)
{
    f32 amplitudo = forma->dimidia[ZEPHYRUM] + forma->dimidia[I]
        + forma->dimidia[II];
    i32 sublata  = ZEPHYRUM;
    i32 k        = ZEPHYRUM;
    i32 j;

    si (!(forma->radius > 0.0f))
    {
        redde ZEPHYRUM;
    }
    dum (k < forma->planorum)
    {
        StereometriaVector x;

        si (forma->radii[k] > 0.0f)
        {
            k++;
            perge;
        }
        /* punctum solidi contracti quod maxime secundum normalem
         * plani extat: proximum puncto longinquo */
        x = _proximum(forma, stereometria_addere(forma->centrum,
            stereometria_scalare(forma->plana[k].normalis,
                amplitudo * 16.0f)));
        si (stereometria_productum(forma->plana[k].normalis, x)
            + forma->radius - forma->plana[k].distantia
            > forma->radius * SECTIO_MINIMA)
        {
            k++;
            perge;
        }
        per (j = k; j + I < forma->planorum; j++)
        {
            forma->plana[j] = forma->plana[j + I];
            forma->radii[j] = forma->radii[j + I];
        }
        forma->planorum--;
        sublata++;
    }
    redde sublata;
}

/* punctum circa axem unitarium per centrum vertere (Rodrigues) */
interior StereometriaVector
_vertere (
    StereometriaVector punctum,
    StereometriaVector centrum,
    StereometriaVector axis,
                   f32 cosinus,
                   f32 sinus)
{
    StereometriaVector p = stereometria_subtrahere(punctum, centrum);
    StereometriaVector r = stereometria_addere(
        stereometria_scalare(p, cosinus),
        stereometria_addere(
            stereometria_scalare(stereometria_crux(axis, p), sinus),
            stereometria_scalare(axis, stereometria_productum(axis, p)
                * (1.0f - cosinus))));

    redde stereometria_addere(centrum, r);
}

/* insula faciei in tabula saxi: basis faciei, fines eius in basi (in
 * unitatibus mundi) et rectangulum texellorum (cum margine) */
nomen structura {
    StereometriaVector prima;
    StereometriaVector secunda;
                   f32 imum_primae;
                   f32 summum_secundae;
                   f32 latitudo;
                   f32 altitudo;
                   f32 pondus;   /* pars densitatis texellorum */
                   i32 x;
                   i32 y;
                   i32 lata;
                   i32 alta;
} Insula;

/* fines facierum in basibus suis metiri */
interior vacuum
_insulas_metiri (
               constans Forma* forma,
    constans PolyhedrumFacies* facies,
                          i32  facierum,
                          i32  tecta,
                       Insula* insulae)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < facierum; k++)
    {
        Insula* i              = &insulae[k];
           f32  summum_primae  = 0.0f;
           f32  imum_secundae  = 0.0f;

        polyhedrum_basis(forma->plana[facies[k].planum].normalis,
            &i->prima, &i->secunda);
        i->imum_primae      = 0.0f;
        i->summum_secundae  = 0.0f;
        /* facies cellulae vicino tecta: costae eius solae in sulco
         * videntur - texella pauciora */
        i->pondus = (facies[k].planum < VI
            && (tecta & ((i32)I << facies[k].planum)))
            ? PONDUS_TECTAE : 1.0f;
        per (j = ZEPHYRUM; j < facies[k].angulorum; j++)
        {
            f32 a = stereometria_productum(facies[k].anguli[j],
                i->prima);
            f32 b = stereometria_productum(facies[k].anguli[j],
                i->secunda);

            si (j == ZEPHYRUM || a < i->imum_primae)
            {
                i->imum_primae = a;
            }
            si (j == ZEPHYRUM || a > summum_primae)
            {
                summum_primae = a;
            }
            si (j == ZEPHYRUM || b < imum_secundae)
            {
                imum_secundae = b;
            }
            si (j == ZEPHYRUM || b > i->summum_secundae)
            {
                i->summum_secundae = b;
            }
        }
        i->latitudo = summum_primae - i->imum_primae;
        i->altitudo = i->summum_secundae - imum_secundae;
    }
}

/*
 * insulas in tabula lateris 'latus' ponere, gradu dato (texella per
 * unitatem mundi): ordines ab altissima, a sinistra ad dextram.
 *
 * Redde: FALSUM si non capiunt
 */
interior b32
_insulas_ordinare (
    Insula* insulae,
       i32  facierum,
       i32  latus,
       f32  gradus)
{
    i32 ordo[POLYHEDRUM_PLANA_MAXIMA];
    i32 x                 = ZEPHYRUM;
    i32 y                 = ZEPHYRUM;
    i32 altitudo_ordinis  = ZEPHYRUM;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < facierum; k++)
    {
        insulae[k].lata = (i32)(insulae[k].latitudo * gradus
            * insulae[k].pondus) + I
            + II * MARGO_TABULAE;
        insulae[k].alta = (i32)(insulae[k].altitudo * gradus
            * insulae[k].pondus) + I
            + II * MARGO_TABULAE;
        ordo[k] = k;
    }
    per (k = I; k < facierum; k++)
    {
        i32 hic = ordo[k];

        per (j = k; j > ZEPHYRUM
            && insulae[ordo[j - I]].alta < insulae[hic].alta; j--)
        {
            ordo[j] = ordo[j - I];
        }
        ordo[j] = hic;
    }
    per (k = ZEPHYRUM; k < facierum; k++)
    {
        Insula* i = &insulae[ordo[k]];

        si (i->lata > latus)
        {
            redde FALSUM;
        }
        si (x + i->lata > latus)
        {
            x                 = ZEPHYRUM;
            y                 += altitudo_ordinis;
            altitudo_ordinis  = ZEPHYRUM;
        }
        si (y + i->alta > latus)
        {
            redde FALSUM;
        }
        i->x  = x;
        i->y  = y;
        x     += i->lata;
        si (i->alta > altitudo_ordinis)
        {
            altitudo_ordinis = i->alta;
        }
    }
    redde VERUM;
}

/* gradus maximus quo insulae tabulam capiunt (texella per unitatem
 * mundi); ZEPHYRUM si nullae sunt */
interior f32
_insulas_ponere (
    Insula* insulae,
       i32  facierum,
       i32  latus)
{
    f32 area = 0.0f;
    f32 gradus;
    i32 k;

    per (k = ZEPHYRUM; k < facierum; k++)
    {
        area += insulae[k].latitudo * insulae[k].altitudo
            * insulae[k].pondus * insulae[k].pondus;
    }
    si (!(area > 0.0f))
    {
        redde 0.0f;
    }
    gradus = (f32)sqrt((duplex)((f32)latus * (f32)latus / area));
    per (k = ZEPHYRUM; k < CC; k++)
    {
        si (_insulas_ordinare(insulae, facierum, latus, gradus))
        {
            redde gradus;
        }
        gradus *= 0.95f;
    }
    redde 0.0f;
}

/* involutio faciei ex insula eius: coordinatae texturae loci plani */
interior vacuum
_involutionem_ponere (
    constans Insula* insula,
                f32  gradus,
                i32  latus,
          Involutio* inv)
{
    gradus        *= insula->pondus;
    inv->prima    = insula->prima;
    inv->secunda  = insula->secunda;
    inv->tegula   = (f32)latus / gradus;
    inv->initium[ZEPHYRUM] = ((f32)(MARGO_TABULAE + insula->x)
        - insula->imum_primae * gradus) / (f32)latus;
    inv->initium[I] = ((f32)(MARGO_TABULAE + insula->y)
        + insula->summum_secundae * gradus) / (f32)latus;
}

/* ut _mollire, sed punctum faciei longe a costis (duobus radiis)
 * statim redditur: rotundatio id non movet */
interior StereometriaVector
_mollire_celeriter (
        constans Forma* forma,
                   i32  planum,
    StereometriaVector  punctum)
{
    i32 k;

    per (k = ZEPHYRUM; k < forma->planorum; k++)
    {
        f32 e;

        si (k == planum)
        {
            perge;
        }
        e = forma->plana[k].distantia - stereometria_productum(
            forma->plana[k].normalis, punctum);
        si (e < (forma->radii[k] > 0.0f ? 2.0f * forma->radius
            : forma->tolerantia))
        {
            redde _mollire(forma, punctum);
        }
    }
    redde punctum;
}

/*
 * tabulam saxi coquere: quodque texellum insulae locum suum in
 * facie habet, rotundatio locum in superficie dat, et campus
 * mineralium (granitum_campus.h) ibi legitur - IN PETRA, id est
 * circa centrum cellulae: saxum vicinum granum continuat.
 */
interior b32
_tabulam_coquere (
               constans Forma* forma,
    constans PolyhedrumFacies* facies,
                          i32  facierum,
              constans Insula* insulae,
                          f32  gradus,
                          i32  latus,
                 constans f32* valores,
           StereometriaVector  origo,
                      Piscina* piscina,
                TexturaGenita* exitus)
{
         GranitumCampus  campus;
    GranitumCampusValor  valor;
            Superficies* s         = superficies_creare(piscina, latus);
                    f32  texellum  = POLLICES_PER_UNITATEM / gradus;
                    f32  vis;
                    i32  k;
                    i32  x;
                    i32  y;

    si (   !s || !granitum_campus_parare(valores, ZEPHYRUM, texellum,
        GRANITUM_CAMPUS_OMNIA, &campus))
    {
        redde FALSUM;
    }
    /* extra insulas: color medius petrae (gradus minores texturae
     * inde trahunt) */
    per (y = ZEPHYRUM; y < latus; y++)
    {
        per (x = ZEPHYRUM; x < latus; x++)
        {
            superficies_miscere(s, x, y, campus.medius,
                FIXUS_DIMIDIUM, campus.asperitas_media, FIXUS_UNUM,
                FIXUS_UNUM);
        }
    }
    per (k = ZEPHYRUM; k < facierum; k++)
    {
           constans Insula* i = &insulae[k];
                       f32  g = gradus * i->pondus;
        StereometriaVector  basis = stereometria_scalare(
            forma->plana[facies[k].planum].normalis,
            forma->plana[facies[k].planum].distantia);

        per (y = i->y; y < i->y + i->alta && y < latus; y++)
        {
            per (x = i->x; x < i->x + i->lata && x < latus; x++)
            {
                f32 a = ((f32)((s32)x - (s32)i->x - MARGO_TABULAE)
                    + 0.5f)
                    / g + i->imum_primae;
                f32 b = i->summum_secundae
                    - ((f32)((s32)y - (s32)i->y - MARGO_TABULAE) + 0.5f)
                    / g;
                StereometriaVector p = _mollire_celeriter(forma,
                    facies[k].planum, stereometria_addere(basis,
                        stereometria_addere(
                            stereometria_scalare(i->prima, a),
                            stereometria_scalare(i->secunda, b))));
                s32 summa[VI];
                s32 locus[III];
                i32 j;
                i32 n;

                /* quattuor lectiones per texellum (quadrantes eius),
                 * media earum: grana texello minora non serrantur */
                per (n = ZEPHYRUM; n < VI; n++)
                {
                    summa[n] = ZEPHYRUM;
                }
                per (j = ZEPHYRUM; j < IV; j++)
                {
                    StereometriaVector q = stereometria_addere(p,
                        stereometria_addere(
                            stereometria_scalare(i->prima,
                                ((j & I) ? 0.25f : -0.25f) / g),
                            stereometria_scalare(i->secunda,
                                ((j & II) ? 0.25f : -0.25f) / g)));

                    locus[ZEPHYRUM] = granitum_campus_partes((origo.x
                        + q.x) * POLLICES_PER_UNITATEM);
                    locus[I] = granitum_campus_partes((origo.y + q.y)
                        * POLLICES_PER_UNITATEM);
                    locus[II] = granitum_campus_partes((origo.z + q.z)
                        * POLLICES_PER_UNITATEM);
                    granitum_campus_legere(&campus, locus, &valor);
                    summa[ZEPHYRUM]  += valor.color[ZEPHYRUM] / IV;
                    summa[I]         += valor.color[I] / IV;
                    summa[II]        += valor.color[II] / IV;
                    summa[III]       += valor.altitudo / IV;
                    summa[IV]        += valor.asperitas / IV;
                    summa[V]         += valor.apertura / IV;
                }
                superficies_miscere(s, x, y, summa, summa[III],
                    summa[IV], summa[V], FIXUS_UNUM);
            }
        }
    }
    /* altitudo plena ut pars lateris tabulae */
    vis = campus.eminentia / ((f32)latus * texellum);
    redde superficies_finire(s, (s32)(vis * 65536.0f + 0.5f), piscina,
        exitus);
}

b32
genitor_saxum_cellulam (
                    StatuaStructor* s,
                           Piscina* piscina,
    constans GenitorSaxumCellula* c,
                  GenitorSaxumRete* rete)
{
                  constans f32* v;
                        Insula* insulae;
                 TexturaGenita  t;
             GranitumIuncturae  iuncturae;
              PolyhedrumPlanum  cellula[VI];
              PolyhedrumFacies* facies;
                         Forma* forma;
                     Triangula  triangula;
                           f32  gradus;
                           f32  ambitus;
                           i32  semen;
                           i32  latus;
                           i32  facierum;
                           i32  k;
                           i32  o;

    si (!s || !piscina || !c || !c->valores || !rete)
    {
        redde FALSUM;
    }
    v = c->valores;
    facies = (PolyhedrumFacies*)piscina_allocare(piscina,
        POLYHEDRUM_PLANA_MAXIMA * magnitudo(PolyhedrumFacies));
    insulae = (Insula*)piscina_allocare(piscina,
        POLYHEDRUM_PLANA_MAXIMA * magnitudo(Insula));
    forma = (Forma*)piscina_allocare(piscina, magnitudo(Forma));
    triangula.anguli = (StereometriaVector*)piscina_allocare(piscina,
        TRIANGULA_MAXIMA * III * magnitudo(StereometriaVector));
    triangula.coordinatae = (f32*)piscina_allocare(piscina,
        TRIANGULA_MAXIMA * VI * magnitudo(f32));
    triangula.numerus      = ZEPHYRUM;
    triangula.area_minima  = 0.0f;
    si (   !facies || !insulae || !forma || !triangula.anguli
        || !triangula.coordinatae
        || !granitum_iuncturae_parare(v, ZEPHYRUM, &iuncturae))
    {
        redde FALSUM;
    }
    granitum_iuncturae_plana(&iuncturae, c->indices, cellula);
    rete->centrum = granitum_iuncturae_centrum(&iuncturae, c->indices);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        /* cellula circa originem, mensura ducta */
        cellula[k].distantia = (cellula[k].distantia
            - stereometria_productum(cellula[k].normalis,
                rete->centrum)) * c->mensura;
    }
    per (o = ZEPHYRUM; o < GRANITUM_IUNCTURAE_ORDINES; o++)
    {
        forma->normales[o]  = iuncturae.normales[o];
        forma->dimidia[o]   = (cellula[II * o].distantia
            + cellula[II * o + I].distantia) * 0.5f;
    }
    forma->tolerantia = (forma->dimidia[ZEPHYRUM] + forma->dimidia[I]
        + forma->dimidia[II]) * 0.0005f;
    triangula.area_minima = forma->tolerantia * forma->tolerantia;
    /* semen formae ex cellula: saxum idem ubicumque ponitur */
    semen = fixus_dispersio((i32)c->indices[ZEPHYRUM],
        (i32)c->indices[I], (i32)c->indices[II] + RIVUS_FACIERUM);
    _plana_ponere(forma, cellula, c->obliquitas, c->facies,
        c->fracturae, c->fragmenta, semen);
    ambitus = (forma->dimidia[ZEPHYRUM] + forma->dimidia[I]
        + forma->dimidia[II]) * 8.0f;
    _radios_ponere(forma, facies, ambitus, c->rotunditas);
    forma->centrum = _medium_facierum(facies, polyhedrum_facies(
        forma->plana, forma->planorum, ambitus, facies));
    (vacuum)_dura_evanida_tollere(forma);
    facierum = polyhedrum_facies(forma->plana, forma->planorum,
        ambitus, facies);
    forma->centrum = _medium_facierum(facies, facierum);
    /* tabula saxi: insula per faciem, campus petrae in loco cellulae
     * lectus */
    latus = (i32)TABULA_MINIMA << (i32)fixus_coge(c->tabula, ZEPHYRUM,
        III);
    _insulas_metiri(forma, facies, facierum, c->tecta, insulae);
    gradus = _insulas_ponere(insulae, facierum, latus);
    si (   !(gradus > 0.0f)
        || !_tabulam_coquere(forma, facies, facierum, insulae, gradus,
            latus, v, rete->centrum, piscina, &t))
    {
        redde FALSUM;
    }
    rete->materia = statua_structor_materia_texturae(s, &t.color);
    si (   rete->materia < ZEPHYRUM
        || !statua_structor_tabulam_normalium(s, rete->materia,
            &t.normales, 1.0f)
        || !statua_structor_tabulam_physicam(s, rete->materia,
            &t.physica, 1.0f))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < facierum; k++)
    {
        Involutio inv;

        _involutionem_ponere(&insulae[k], gradus, latus, &inv);
        _faciem_addere(&triangula, forma, &facies[k], &inv);
    }
    si (triangula.numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    rete->anguli          = triangula.anguli;
    rete->coordinatae     = triangula.coordinatae;
    rete->numerus         = triangula.numerus;
    rete->medium          = forma->centrum;
    rete->axes[ZEPHYRUM]  = forma->normales[ZEPHYRUM];
    rete->axes[I]         = forma->normales[I];
    rete->semen           = semen;
    redde VERUM;
}

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
           constans f32* v = petitio->valores;
         StatuaStructor* s = statua_structor_creare(piscina);
    GenitorSaxumCellula  c;
       GenitorSaxumRete  rete;
     StereometriaVector  intus;
     StereometriaVector  axis;
                    f32  imum;
                    f32  summum;
                    f32  motus;
                    f32  nutus;
                    f32  angulus;
                    i32  semen = petitio->semen;
                    i32  k;

    si (!s)
    {
        redde NIHIL;
    }
    /* semen cellulam eligit; cella_prima et cella_altera vicinam */
    c.valores = v;
    c.indices[ZEPHYRUM] = (s32)(fixus_dispersio(semen, I, RIVUS_CELLAE)
        & 63u) - XXXII + _rotundare(v[PAR_CELLA_PRIMA]);
    c.indices[I] = (s32)(fixus_dispersio(semen, II, RIVUS_CELLAE)
        & 63u) - XXXII + _rotundare(v[PAR_CELLA_ALTERA]);
    c.indices[II] = (s32)(fixus_dispersio(semen, III, RIVUS_CELLAE)
        & 7u);
    c.mensura     = v[PAR_MENSURA];
    c.rotunditas  = v[PAR_ROTUNDITAS];
    c.obliquitas  = v[PAR_OBLIQUITAS];
    c.facies      = _rotundare(v[PAR_FACIES]);
    c.fracturae   = _rotundare(v[PAR_FRACTURAE]);
    c.fragmenta   = _rotundare(v[PAR_FRAGMENTA]);
    c.tabula      = _rotundare(v[PAR_TABULA]);
    c.tecta       = ZEPHYRUM;
    si (!genitor_saxum_cellulam(s, piscina, &c, &rete))
    {
        redde NIHIL;
    }
    semen = rete.semen;
    /* nutus: saxum circa axem iacentem (in basi iuncturarum, ergo
     * cum directione petrae versum) paulum inclinatur */
    nutus = v[PAR_NUTUS] * GRADUS_IN_RADIANTES
        * (0.5f + 0.5f * _fortuitum(I, RIVUS_NUTUS, semen));
    angulus = _fortuitum(II, RIVUS_NUTUS, semen) * 6.2831853f;
    axis = stereometria_addere(
        stereometria_scalare(rete.axes[ZEPHYRUM],
            (f32)cos((duplex)angulus)),
        stereometria_scalare(rete.axes[I],
            (f32)sin((duplex)angulus)));
    axis.y  = 0.0f;
    axis    = stereometria_normalizare(axis);
    si (nutus > 0.0f)
    {
        f32 cosinus  = (f32)cos((duplex)nutus);
        f32 sinus    = (f32)sin((duplex)nutus);

        per (k = ZEPHYRUM; k < rete.numerus * III; k++)
        {
            rete.anguli[k] = _vertere(rete.anguli[k], rete.medium,
                axis, cosinus, sinus);
        }
    }
    /* sepultura: pars altitudinis sub humo (humus y = 0) */
    imum    = rete.anguli[ZEPHYRUM].y;
    summum  = imum;
    per (k = ZEPHYRUM; k < rete.numerus * III; k++)
    {
        f32 y = rete.anguli[k].y;

        imum    = y < imum ? y : imum;
        summum  = y > summum ? y : summum;
    }
    motus = -imum - v[PAR_SEPULTURA] * (summum - imum);
    /* punctum intus: medium solidi (origo in facie cunei iacet) */
    intus    = rete.medium;
    intus.y  += motus;
    per (k = ZEPHYRUM; k < rete.numerus; k++)
    {
        StereometriaVector a = rete.anguli[k * III];
        StereometriaVector b = rete.anguli[k * III + I];
        StereometriaVector d = rete.anguli[k * III + II];

        a.y += motus;
        b.y += motus;
        d.y += motus;
        statua_structor_triangulum(s, rete.materia, a, b, d, intus,
            &rete.coordinatae[k * VI]);
    }
    redde statua_structor_finire(s);
}

constans Genitor*
genitor_saxum (vacuum)
{
    hic_manens constans Genitor SAXUM = {
        "saxum", "granite boulder (one joint-grid cell)",
        PARAMETRA_SAXI, PROPRIA, _gignere, &GRANITUM_FAMILIA,
        "9.2 boulder", VERUM
    };

    redde &SAXUM;
}
