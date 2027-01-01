/* terrenum_moles.c - vide terrenum_moles.h */
#include "terrenum_moles.h"
#include "granitum.h"
#include "granitum_iuncturae.h"
#include "polyhedrum.h"
#include "solidum.h"
#include "fixus.h"
#include "mathematica.h"
#include <math.h>
#include <string.h>

#define RIVUS_PROMINENTIAE  401u
#define RIVUS_IUNCTURAE     409u
#define RIVUS_HIATUS        419u
#define RIVUS_CAMPI         421u
#define RIVUS_CURSUS        431u
#define RIVUS_CRUSTAE       433u
#define RIVUS_ORAE          439u

/* INCLINATIO: distantia ante parietem tantum per unitatem SUB ora
 * rupis augetur, non plus quam per INCLINATIO_ALTE unitates (facies
 * sursum recedit quia pes prominet: paries soli ipse rectus manet,
 * ergo summum recedere non potest quin nudetur). Ora et pes: solum
 * altissimum et infimum intra PEDIS_RADIUS */
#define INCLINATIO       0.05f
#define INCLINATIO_ALTE  10.0f
#define PEDIS_RADIUS     4.0f
/* ORA: cellula frontis cuius summum minus quam ORAE_ALTITUDO sub ora
 * rupis est hac probabilitate tollitur (ora summa attrita), in rupe
 * saltem ORAE_RUPES alta */
#define ORAE_ALTITUDO  1.0f
#define ORAE_PARS      0.35f
#define ORAE_RUPES     3.0f
/* LAMINA: cellula cuius pars supra solum (sub limite summi) tenuior
 * quam LAMINA_MINIMA est tollitur */
#define LAMINA_MINIMA  0.9f
#define LAMINA_SUB     0.2f

/* CURSUS: iuncturae erectae cuiusque crustae a crusta inferiore
 * demoventur (ut ordines lapidum in muro), ne linea erecta per totam
 * rupem currat. Crusta cum inferiore cursum communem habet hac
 * probabilitate (moles plures crustas altae), non plus quam quattuor.
 * Scamnum quoque cursus totius est */
#define CURSUS_COMMUNIS  0.55f
/* crustae rarius aperiuntur quam iuncturae erectae */
#define CRUSTAE_PARS  0.4f
/* crusta tota recedit aut prominet: distantia ante parietem per
 * numerum inter haec multiplicatur (scamna) */
#define SCAMNI_MINIMUM  0.3f
#define SCAMNI_MAXIMUM  1.3f

/* quantum cellula in vicinam servatam producitur (solidum.h: quae
 * unum corpus esse debent se invicem superent) */
#define EXTENSIO  0.75f
/* quam prope faciem praeruptam (in unitatibus) petra struitur:
 * cellula iuncturarum latissima et paulo plus */
#define PROPINQUITAS  V
/* a margine viae tritae (TerrenumRegio.via) rupes nuda manet */
#define VIAE_SPATIUM 1.5f
/* margo craticulae altitudinum ultra propinquitatem */
#define MARGO  (PROPINQUITAS + III)
/* petra numquam altior quam summum rupis vicinae MINUS tantum: in
 * plano summo sub solo latet, ante parietem ad oram eius aequatur */
#define SUMMI_DEPRESSIO  0.1f
/* cellula intra collem: summum eius non plus quam tantum supra
 * solum altissimum sub vestigio suo */
#define CELLULAE_EMINENTIA  0.5f
/* quam longe ante parietem centrum cellulae servatae iacere potest:
 * ubique tantum, et ubi campus prominentiae plenus est tantum plus */
#define ANTE_PARIETEM        0.6f
#define ANTE_PARIETEM_PLUS   1.8f
/* petra ultra hoc spatium ante parietem (supra distantiam centri)
 * praeciditur, ne crepidines tegantur */
#define PRAECISIO  0.9f
/* triangulum sub solo latet si omnes anguli tantum infra sunt */
#define SEPULTURA  0.2f
/* latus cellulae campi prominentiae, in unitatibus */
#define CAMPI_CELLA  14.0f

/* SCHISTUS: distantia ante parietem ubi centrum tabulae servatae
 * iacet; quantum caput laminae supra oram rupis exstare possit;
 * quantum margo liber recedat; cella craticulae in axibus petrae */
#define SCHISTI_ANTE       1.7f
#define SCHISTI_ANTE_PLUS  1.2f
#define SCHISTI_EMINENTIA  0.9f
/* discrimen altitudinum intra 2.5 unitates infra quod schistus nullus
 * emergit (circa 40 gradus) */
#define SCHISTI_RUPES      4.0f
#define SCHISTI_RECESSUS   0.35f
#define SCHISTI_CELLA      0.36f
#define SCHISTI_PARTES     III
/* quousque tabula ultra se triangula mutet (capsa III cellarum, cellae
 * vertex et normalis eius), in cellis; radius quo solum infimum supra
 * tabulam quaeritur: dimidia tabulae maxima et illud ipsum */
#define SCHISTI_VIS        6.0f
#define PROFUNDI_RADIUS    VII
/* cosinus supra quem facies planum laminae est */
#define PLANUM_LAMINAE     0.72f
/* utraque petra paulum trans confinium pergit: solida duo se
 * penetrant, nec hiatus inter ea est (iuncturae inter se non
 * congruunt, 9.2.4) */
#define CONFINII_LIMBUS    1.4f

/* ACERVUS tabularum delapsarum ad pedem rupis: cella craticulae,
 * ordines summi, quantum rupes supra pedem surgat, quam late a
 * pariete */
#define RUINAE_CELLA    1.7f
#define RUINAE_ORDINES  III
#define RUINAE_RUPES    4.5f
#define RUINAE_LATE     4.5f
#define RIVUS_RUINAE    443u
#define RUINAE_TRIANGULA  XII

/* latus trianguli prope venam, et quoties dividatur */
#define VENAE_LATUS     0.2f
#define VENAE_DIVISIO   III

#define PISCINA_LABORIS  ((memoriae_index)XXXII * MXXIV * MXXIV)

nomen structura {
    constans TerrenumRegio* regio;
                       f32* altitudines;  /* puncta: n x n */
                       f32* summa;        /* maximum intra
                                           * propinquitatem */
                       f32* infima;       /* minimum intra
                                           * PROFUNDI_RADIUS; NIHIL
                                           * donec schistus petit */
                       f32* suprema;      /* maximum, eodem radio */
                        i8* prope;        /* facies: (n - I)^2 */
                       s32  n;
                       s32  origo_x;      /* punctum (0, 0) in mundo */
                       s32  origo_z;
} Campus;

interior f32
_coge (
    f32 v,
    f32 infimus,
    f32 summus)
{
    redde !(v > infimus) ? infimus : v > summus ? summus : v;
}

interior f32
_fortuna (
    s32 a,
    s32 b,
    s32 l,
    i32 rivus,
    i32 semen)
{
    redde (f32)fixus_fortuitum(fixus_dispersio((i32)a, (i32)b,
        (i32)l), rivus, semen) / (f32)FIXUS_UNUM;
}

/* altitudo soli in loco (inter puncta craticulae interpolata; extra
 * eam ad marginem coacta) */
interior f32
_altitudo (
    constans Campus* c,
                f32  x,
                f32  z)
{
    f32 fx = _coge(x - (f32)c->origo_x, 0.0f, (f32)(c->n - I) - 0.001f);
    f32 f_z = _coge(z - (f32)c->origo_z, 0.0f, (f32)(c->n - I)
        - 0.001f);
    s32 ix   = (s32)fx;
    s32 i_z  = (s32)f_z;
    f32 u    = fx - (f32)ix;
    f32 v    = f_z - (f32)i_z;

    constans f32* a = c->altitudines + i_z * c->n + ix;

    redde terrenum_faciei_altitudo(a[ZEPHYRUM], a[I], a[c->n + I],
        a[c->n], u, v, NIHIL, NIHIL);
}

/* summum rupis vicinae in loco (punctum proximum) */
interior f32
_summum (
    constans Campus* c,
                f32  x,
                f32  z)
{
    s32 ix = (s32)_coge(x - (f32)c->origo_x + 0.5f, 0.0f,
        (f32)(c->n - I));
    s32 i_z = (s32)_coge(z - (f32)c->origo_z + 0.5f, 0.0f,
        (f32)(c->n - I));

    redde c->summa[i_z * c->n + ix];
}

/* solum altissimum (signum 1) aut infimum (signum -1) intra radium
 * circa locum (centrum et duo circuli octonorum punctorum): paries
 * radio dilatatus, leniter */
interior f32
_altitudo_circa (
    constans Campus* c,
                f32  x,
                f32  z,
                f32  radius,
                f32  signum)
{
    hic_manens constans f32 CIRCULUS[VIII][II] = {
        { 1.0f, 0.0f }, { 0.707f, 0.707f }, { 0.0f, 1.0f },
        { -0.707f, 0.707f }, { -1.0f, 0.0f }, { -0.707f, -0.707f },
        { 0.0f, -1.0f }, { 0.707f, -0.707f }
    };
    f32 maxima = signum * _altitudo(c, x, z);
    s32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f32 h = signum * _altitudo(c,
            x + CIRCULUS[k][ZEPHYRUM] * radius,
            z + CIRCULUS[k][I] * radius);

        maxima = h > maxima ? h : maxima;
        h = signum * _altitudo(c,
            x + CIRCULUS[k][ZEPHYRUM] * radius * 0.5f,
            z + CIRCULUS[k][I] * radius * 0.5f);
        maxima = h > maxima ? h : maxima;
    }
    redde signum * maxima;
}

/* locus prope faciem praeruptam est? */
interior b32
_prope (
    constans Campus* c,
                f32  x,
                f32  z)
{
    f32 fx   = x - (f32)c->origo_x;
    f32 f_z  = z - (f32)c->origo_z;

    si (   fx < 0.0f || f_z < 0.0f || fx >= (f32)(c->n - I)
        || f_z >= (f32)(c->n - I))
    {
        redde FALSUM;
    }
    redde c->prope[(s32)f_z * (c->n - I) + (s32)fx] != ZEPHYRUM;
}

/* campus prominentiae: strepitus valoris lentus, 0 .. 1 */
interior f32
_campus_prominentiae (
    f32 x,
    f32 z,
    i32 semen)
{
    f32 fx   = x / CAMPI_CELLA;
    f32 f_z  = z / CAMPI_CELLA;
    s32 ix   = (s32)floor((f64)fx);
    s32 i_z  = (s32)floor((f64)f_z);
    f32 u    = fx - (f32)ix;
    f32 v    = f_z - (f32)i_z;
    f32 a    = _fortuna(ix, i_z, ZEPHYRUM, RIVUS_CAMPI, semen);
    f32 b    = _fortuna(ix + I, i_z, ZEPHYRUM, RIVUS_CAMPI, semen);
    f32 d    = _fortuna(ix, i_z + I, ZEPHYRUM, RIVUS_CAMPI, semen);
    f32 e    = _fortuna(ix + I, i_z + I, ZEPHYRUM, RIVUS_CAMPI, semen);
    f32 valor;

    u = u * u * (3.0f - 2.0f * u);
    v = v * v * (3.0f - 2.0f * v);
    valor = (a + (b - a) * u) + ((d + (e - d) * u)
        - (a + (b - a) * u)) * v;
    /* partes latae planae, partes latae prominentes */
    valor = (valor - 0.40f) / 0.25f;
    redde _coge(valor, 0.0f, 1.0f);
}

/* altitudines, facies praeruptae, propinquitas, summa. Redde: FALSUM
 * si memoria deficit; *ulla = facies praerupta prope tesseram est */
interior b32
_campum_parare (
     Campus* c,
    Piscina* labor,
        f32  x0,
        f32  z0,
        f32  latus,
        b32* ulla)
{
     i8* praeruptae;
    s32  n       = (s32)ceil((f64)latus) + II * MARGO + I;
    s32  facies  = n - I;
    s32  i;
    s32  k;
    s32  di;
    s32  d_z;

    c->n        = n;
    c->origo_x  = (s32)floor((f64)x0) - MARGO;
    c->origo_z  = (s32)floor((f64)z0) - MARGO;
    c->altitudines = (f32*)piscina_allocare(labor,
        (memoriae_index)n * (memoriae_index)n * magnitudo(f32));
    c->summa = (f32*)piscina_allocare(labor,
        (memoriae_index)n * (memoriae_index)n * magnitudo(f32));
    c->prope = (i8*)piscina_allocare(labor,
        (memoriae_index)facies * (memoriae_index)facies);
    praeruptae = (i8*)piscina_allocare(labor,
        (memoriae_index)facies * (memoriae_index)facies);
    si (!c->altitudines || !c->summa || !c->prope || !praeruptae)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        per (i = ZEPHYRUM; i < n; i++)
        {
            c->altitudines[k * n + i] = terrenum_altitudo(c->regio,
                (f32)(c->origo_x + i), (f32)(c->origo_z + k));
        }
    }
    *ulla = FALSUM;
    per (k = ZEPHYRUM; k < facies; k++)
    {
        per (i = ZEPHYRUM; i < facies; i++)
        {
            constans f32* a = c->altitudines + k * n + i;
                     f32  g_x;
                     f32  g_z;
                     b32  praerupta;

            (vacuum)terrenum_faciei_altitudo(a[ZEPHYRUM], a[I],
                a[n + I], a[n], 0.75f, 0.25f, &g_x, &g_z);
            praerupta = g_x * g_x + g_z * g_z
                >= TERRENUM_RUPIS_CLIVUS * TERRENUM_RUPIS_CLIVUS;
            (vacuum)terrenum_faciei_altitudo(a[ZEPHYRUM], a[I],
                a[n + I], a[n], 0.25f, 0.75f, &g_x, &g_z);
            praerupta = praerupta || g_x * g_x + g_z * g_z
                >= TERRENUM_RUPIS_CLIVUS * TERRENUM_RUPIS_CLIVUS;
            /* in forma posita (castellum) rupes usque ad spatium
             * ab opere vestitur, non propius (castella-spec C23:
             * saxa vestitus murum et rudera ne penetrent) */
            si (praerupta)
            {
                               f32  p_x = (f32)(c->origo_x + i) + 0.5f;
                               f32  p_z = (f32)(c->origo_z + k) + 0.5f;
                constans TerrenumForma* posita = terrenum_forma_loci(
                    c->regio, p_x, p_z, NIHIL);

                si (   posita && posita->spatium
                    && posita->spatium(posita->datum, p_x - posita->x,
                        p_z - posita->z) < posita->spatium_rupis)
                {
                    praerupta = FALSUM;
                }
                /* nec saxa vestitus in viam tritam prominent */
                si (terrenum_viae_spatium(c->regio, p_x, p_z)
                    < VIAE_SPATIUM)
                {
                    praerupta = FALSUM;
                }
                si (   !posita && c->regio->nudum
                    && c->regio->nudum(c->regio->nudi_datum, p_x, p_z)
                        < TERRENUM_NUDUM_RUPIS)
                {
                    praerupta = FALSUM;
                }
            }
            praeruptae[k * facies + i] = (i8)praerupta;
        }
    }
    per (k = ZEPHYRUM; k < facies; k++)
    {
        per (i = ZEPHYRUM; i < facies; i++)
        {
            b32 prope = FALSUM;

            per (d_z = -PROPINQUITAS; d_z <= PROPINQUITAS
                && !prope; d_z++)
            {
                per (di = -PROPINQUITAS; di <= PROPINQUITAS; di++)
                {
                    si (   k + d_z >= ZEPHYRUM && k + d_z < facies
                        && i + di  >= ZEPHYRUM && i + di < facies
                        && praeruptae[(k + d_z) * facies + (i + di)])
                    {
                        prope = VERUM;
                        frange;
                    }
                }
            }
            c->prope[k * facies + i] = (i8)prope;
            /* intra tesseram ipsam (sine margine)? */
            si (   prope && i >= MARGO - I && i <= facies - MARGO
                && k >= MARGO - I && k <= facies - MARGO)
            {
                *ulla = VERUM;
            }
        }
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        per (i = ZEPHYRUM; i < n; i++)
        {
            f32 maxima = c->altitudines[k * n + i];

            per (d_z = -PROPINQUITAS; d_z <= PROPINQUITAS; d_z++)
            {
                per (di = -PROPINQUITAS; di <= PROPINQUITAS; di++)
                {
                    si (   k + d_z >= ZEPHYRUM && k + d_z < n
                        && i + di  >= ZEPHYRUM && i + di < n
                        && c->altitudines[(k + d_z) * n + (i + di)]
                            > maxima)
                    {
                        maxima = c->altitudines[(k + d_z) * n
                            + (i + di)];
                    }
                }
            }
            c->summa[k * n + i] = maxima;
        }
    }
    redde VERUM;
}

/* crusta ima cursus in quo crusta data est */
interior s32
_cursus_basis (
    s32 crusta,
    i32 semen)
{
    s32 k       = crusta;
    s32 gradus  = ZEPHYRUM;

    dum (   gradus < III
         && _fortuna(k, VII, ZEPHYRUM, RIVUS_CURSUS, semen)
                < CURSUS_COMMUNIS)
    {
        k--;
        gradus++;
    }
    redde k;
}

/* quantum iuncturae ordinis erecti in crusta data demoventur */
interior f32
_cursus (
    constans GranitumIuncturae* iuncturae,
                           s32  ordo,
                           s32  crusta,
                           f32  vis,
                           i32  semen)
{
    redde vis * _fortuna(_cursus_basis(crusta, semen), ordo, I,
        RIVUS_CURSUS, semen) * iuncturae->spatia[ordo];
}

/* scamnum: multiplicator distantiae ante parietem crustae datae */
interior f32
_scamnum (
    s32 crusta,
    f32 vis,
    i32 semen)
{
    redde 1.0f + vis * (SCAMNI_MINIMUM - 1.0f
        + (SCAMNI_MAXIMUM - SCAMNI_MINIMUM)
        * _fortuna(_cursus_basis(crusta, semen), III, II,
            RIVUS_CURSUS, semen));
}

/* cellula cum cursu: plana et centrum eius */
interior StereometriaVector
_cellula (
    constans GranitumIuncturae* iuncturae,
                  constans s32  indices[GRANITUM_IUNCTURAE_ORDINES],
                           f32  vis,
                           i32  semen,
              PolyhedrumPlanum  plana[VI])
{
    StereometriaVector centrum = granitum_iuncturae_centrum(iuncturae,
        indices);
                   s32 o;

    granitum_iuncturae_plana(iuncturae, indices, plana);
    per (o = ZEPHYRUM; o < II; o++)
    {
        f32 motus = _cursus(iuncturae, o, indices[II], vis, semen);

        plana[II * o].distantia      -= motus;
        plana[II * o + I].distantia  += motus;
        centrum = stereometria_addere(centrum, stereometria_scalare(
            iuncturae->normales[o], motus));
    }
    redde centrum;
}

/* status cellulae in tabula indicum */
#define CELLULA_NULLA      ZEPHYRUM
#define CELLULA_INTUS      I      /* intra collem */
#define CELLULA_PROMINENS  II     /* ante faciem servata */
#define TABULA_SCULPENDA   III    /* schistus: videri potest */

nomen structura {
     i8* status;
    s32  initium[GRANITUM_IUNCTURAE_ORDINES];
    s32  numeri[GRANITUM_IUNCTURAE_ORDINES];
} Tabula;

interior i8
_status (
    constans Tabula* t,
                s32  a,
                s32  b,
                s32  l)
{
    si (   a < ZEPHYRUM || b < ZEPHYRUM || l < ZEPHYRUM
        || a >= t->numeri[ZEPHYRUM] || b >= t->numeri[I]
        || l >= t->numeri[II])
    {
        redde CELLULA_NULLA;
    }
    redde t->status[(l * t->numeri[I] + b) * t->numeri[ZEPHYRUM] + a];
}

/* status cellulae crustae inferioris quae punctum sub centro
 * cellulae datae tenet (cursus crustae inferioris alius esse potest,
 * ergo non eadem a et b) */
interior i8
_status_infra (
               constans Tabula* t,
    constans GranitumIuncturae* iuncturae,
            StereometriaVector  centrum,
                           s32  crusta,
                           f32  vis,
                           i32  semen)
{
    StereometriaVector p = centrum;
                   s32 indices[GRANITUM_IUNCTURAE_ORDINES];
                   s32 o;

    p.y -= iuncturae->spatia[II];
    per (o = ZEPHYRUM; o < II; o++)
    {
        p = stereometria_subtrahere(p, stereometria_scalare(
            iuncturae->normales[o], _cursus(iuncturae, o, crusta - I,
                vis, semen)));
    }
    granitum_iuncturae_cellula(iuncturae, p, indices);
    redde _status(t, indices[ZEPHYRUM] - t->initium[ZEPHYRUM],
        indices[I] - t->initium[I], crusta - I - t->initium[II]);
}

/* capsa cellulae: octo anguli (terna plana, unum ex quoque pari
 * oppositorum) et margo; numquam ultra cubum radii circa centrum.
 * FALSUM: plana fere parallela (anguli incerti) - vocans cubum
 * radii adhibet */
interior b32
_capsa_cellulae (
    constans PolyhedrumPlanum  plana[VI],
           StereometriaVector  centrum,
                          f32  radius,
                          f32  margo,
           StereometriaVector* imum,
           StereometriaVector* summum)
{
    s32 n;

    *imum    = stereometria_vector(1.0e30f, 1.0e30f, 1.0e30f);
    *summum  = stereometria_vector(-1.0e30f, -1.0e30f, -1.0e30f);
    per (n = ZEPHYRUM; n < VIII; n++)
    {
        constans PolyhedrumPlanum* a = &plana[n & I];
        constans PolyhedrumPlanum* b = &plana[II + ((n >> I) & I)];
        constans PolyhedrumPlanum* c = &plana[IV + ((n >> II) & I)];
               StereometriaVector  bc = stereometria_crux(b->normalis,
                   c->normalis);
        StereometriaVector ca = stereometria_crux(c->normalis,
            a->normalis);
        StereometriaVector ab = stereometria_crux(a->normalis,
            b->normalis);
        f32 d = stereometria_productum(a->normalis, bc);
        f32 x;
        f32 y;
        f32 z;

        si (d < 0.05f && d > -0.05f)
        {
            redde FALSUM;
        }
        x = (a->distantia * bc.x + b->distantia * ca.x
            + c->distantia * ab.x) / d;
        y = (a->distantia * bc.y + b->distantia * ca.y
            + c->distantia * ab.y) / d;
        z = (a->distantia * bc.z + b->distantia * ca.z
            + c->distantia * ab.z) / d;
        imum->x    = x < imum->x ? x : imum->x;
        imum->y    = y < imum->y ? y : imum->y;
        imum->z    = z < imum->z ? z : imum->z;
        summum->x  = x > summum->x ? x : summum->x;
        summum->y  = y > summum->y ? y : summum->y;
        summum->z  = z > summum->z ? z : summum->z;
    }
    imum->x = _coge(imum->x - margo, centrum.x - radius, centrum.x);
    imum->y = _coge(imum->y - margo, centrum.y - radius, centrum.y);
    imum->z = _coge(imum->z - margo, centrum.z - radius, centrum.z);
    summum->x  = _coge(summum->x + margo, centrum.x,
        centrum.x + radius);
    summum->y  = _coge(summum->y + margo, centrum.y,
        centrum.y + radius);
    summum->z  = _coge(summum->z + margo, centrum.z,
        centrum.z + radius);
    redde VERUM;
}

/* quam alte locus in apertura proxima iacet; negativum: extra omnes */
interior f32
_apertum (
    constans TerrenumMolesForma* f,
                            f32  x,
                            f32  z)
{
    redde terrenum_aperturarum_altitudo(f->aperturae, f->aperturarum,
        x, z);
}

/* centrum in granito (aut nullae petrae datae sunt) */
interior b32
_granitum_est (
    constans TerrenumMolesForma* f,
             StereometriaVector  centrum)
{
    si (   f->tofus && terrenum_tofus_confinium(f->tofus, centrum)
        > CONFINII_LIMBUS)
    {
        redde FALSUM;
    }
    redde !f->petrae || terrenum_petrae_confinium(f->petrae, centrum)
        < CONFINII_LIMBUS;
}

/* GRADUS I: cellula servatur? Numeri cellularum ob oram aut
 * tenuitatem sublatarum in exitu augentur */
interior i8
_iudicare (
                 constans Campus* c,
      constans GranitumIuncturae* iuncturae,
              StereometriaVector  centrum,
                    constans s32  indices[GRANITUM_IUNCTURAE_ORDINES],
     constans TerrenumMolesForma* f,
                             i32  semen,
          TerrenumMolesReticulum* exitus)
{
    f32 summum = centrum.y + 0.5f * iuncturae->spatia[II];
    f32 solum;
    f32 pes;
    f32 ante;
    f32 ora;
    f32 pars;

    si (   !_prope(c, centrum.x, centrum.z)
        || !_granitum_est(f, centrum))
    {
        redde CELLULA_NULLA;
    }
    solum  = _altitudo(c, centrum.x, centrum.z);
    pes    = _altitudo_circa(c, centrum.x, centrum.z, PEDIS_RADIUS,
        -1.0f);
    ante   = (ANTE_PARIETEM + ANTE_PARIETEM_PLUS
        * _campus_prominentiae(centrum.x, centrum.z, semen))
        * _scamnum(indices[II], f->cursus, semen);
    /* facies sursum recedit: quo inferior, eo magis prominet */
    ante += f->inclinatio * INCLINATIO * _coge(_altitudo_circa(c,
        centrum.x, centrum.z, PEDIS_RADIUS, 1.0f) - centrum.y, 0.0f,
        INCLINATIO_ALTE);
    ora = _altitudo_circa(c, centrum.x, centrum.z, ante, 1.0f);
    si (!(summum < ora + CELLULAE_EMINENTIA))
    {
        redde CELLULA_NULLA;
    }
    /* cellula tota sub solo suo: intus */
    si (summum < solum - LAMINA_SUB)
    {
        redde CELLULA_INTUS;
    }
    /* in via ostii nihil stat: moles tota tollitur, ne truncus
     * tenuis eius maneat */
    si (_apertum(f, centrum.x, centrum.z) > 0.0f)
    {
        redde CELLULA_NULLA;
    }
    /* ora summa attrita */
    si (   summum > ora - ORAE_ALTITUDO && ora > pes + ORAE_RUPES
        && _fortuna(indices[ZEPHYRUM], indices[I], indices[II],
               RIVUS_ORAE, semen) < f->ora * ORAE_PARS)
    {
        exitus->remotae++;
        redde CELLULA_NULLA;
    }
    /* lamina tenuis: quod supra solum et sub limite summi manet */
    pars = _altitudo_circa(c, centrum.x, centrum.z, ANTE_PARIETEM
        + PRAECISIO + ANTE_PARIETEM_PLUS * _campus_prominentiae(
            centrum.x, centrum.z, semen), 1.0f) - SUMMI_DEPRESSIO;
    pars = (summum < pars ? summum : pars) - solum;
    si (f->laminae && pars > -LAMINA_SUB && pars < LAMINA_MINIMA)
    {
        exitus->tenues++;
        redde CELLULA_NULLA;
    }
    redde CELLULA_INTUS;
}

/* punctum axium petrae (ascensus, normalis, directio) in mundum */
interior StereometriaVector
_ex_petra (
    constans GranitumIuncturae* iuncturae,
            StereometriaVector  p)
{
    redde stereometria_addere(
        stereometria_scalare(iuncturae->normales[I], p.x),
        stereometria_addere(
            stereometria_scalare(iuncturae->normales[II], p.y),
            stereometria_scalare(iuncturae->normales[ZEPHYRUM], p.z)));
}

/* tabula schisti: ordines in Tabula iidem ac iuncturarum (0 directio,
 * I ascensus, II normalis). Iuncturae cuiusque fasciculi suae sunt */
interior vacuum
_tabulae_fines (
    constans GranitumIuncturae* iuncturae,
                  constans s32  indices[GRANITUM_IUNCTURAE_ORDINES],
            StereometriaVector* imum,
            StereometriaVector* summum)
{
    f32 fines[GRANITUM_IUNCTURAE_ORDINES][II];
    s32 o;
    s32 k;

    per (o = ZEPHYRUM; o < GRANITUM_IUNCTURAE_ORDINES; o++)
    {
        f32 motus = o < II ? _cursus(iuncturae, o, indices[II], 1.0f,
            iuncturae->semen) : 0.0f;

        per (k = ZEPHYRUM; k < II; k++)
        {
            fines[o][k] = granitum_iuncturae_locus(iuncturae, (i32)o,
                indices[o] + k) + motus;
        }
    }
    *imum = stereometria_vector(fines[I][ZEPHYRUM], fines[II][ZEPHYRUM],
        fines[ZEPHYRUM][ZEPHYRUM]);
    *summum = stereometria_vector(fines[I][I], fines[II][I],
        fines[ZEPHYRUM][I]);
}

/* solum INFIMUM (aut supremum) intra PROFUNDI_RADIUS cuiusque puncti,
 * duobus transitibus: secundum x, deinde z */
interior f32*
_extrema_computare (
    constans Campus* c,
            Piscina* labor,
                b32  suprema)
{
    memoriae_index  numerus  = (memoriae_index)(c->n * c->n);
      constans f32* fons     = c->altitudines;
               f32* exitus   = NIHIL;
               s32  transitus;
               s32  i;
               s32  k;
               s32  d;

    per (transitus = ZEPHYRUM; transitus < II; transitus++)
    {
        exitus = (f32*)piscina_allocare(labor,
            numerus * magnitudo(f32));
        si (!exitus)
        {
            redde NIHIL;
        }
        per (k = ZEPHYRUM; k < c->n * c->n; k++)
        {
            s32 passus  = transitus ? c->n : I;
            s32 locus   = transitus ? k / c->n : k % c->n;
            f32 h       = fons[k];

            i = -PROFUNDI_RADIUS;
            i = locus + i < ZEPHYRUM ? -locus : i;
            per (d = i; d <= PROFUNDI_RADIUS && locus + d < c->n; d++)
            {
                f32 g = fons[k + d * passus];

                h = (suprema ? g > h : g < h) ? g : h;
            }
            exitus[k] = h;
        }
        fons = exitus;
    }
    redde exitus;
}

interior b32
_infima_parare (
     Campus* c,
    Piscina* labor)
{
    c->infima   = _extrema_computare(c, labor, FALSUM);
    c->suprema  = _extrema_computare(c, labor, VERUM);
    redde c->infima && c->suprema;
}

interior f32
_extremum (
    constans Campus* c,
       constans f32* extrema,
                f32  x,
                f32  z)
{
    s32 i = (s32)_coge(x - (f32)c->origo_x + 0.5f, 0.0f,
        (f32)(c->n - I));
    s32 k = (s32)_coge(z - (f32)c->origo_z + 0.5f, 0.0f,
        (f32)(c->n - I));

    redde extrema[k * c->n + i];
}

/* tabula servatur si medium eius sub TERRA DILATATA iacet (solum
 * altissimum intra distantiam datam); quod supra @limes exstat
 * praeciditur. Terra dilatata campus altitudinum est: quod sub ea
 * iacet fulcitur, ergo nullum iudicium fulcri. Distantia per
 * fasciculum mutatur: alii crepidinem faciunt, alii recedunt */
interior b32
_tabula_servatur (
                 constans Campus* c,
      constans GranitumIuncturae* iuncturae,
              StereometriaVector  medium,
                    constans s32  indices[GRANITUM_IUNCTURAE_ORDINES],
     constans TerrenumMolesForma* f,
                             f32* limes)
{
    f32 fortuna;
    f32 ante;
    f32 ora;
    f32 rupes;

    /* supra omne solum vicinum: ante strepitus caros reicitur */
    si (   !_prope(c, medium.x, medium.z)
        || medium.y > _extremum(c, c->suprema, medium.x, medium.z)
               + SCHISTI_EMINENTIA
        || terrenum_petrae_confinium(f->petrae, medium)
               < -CONFINII_LIMBUS * 0.5f
        || _apertum(f, medium.x, medium.z) > 0.0f)
    {
        redde FALSUM;
    }
    fortuna = _fortuna(indices[ZEPHYRUM], indices[I], indices[II],
        RIVUS_ORAE, iuncturae->semen);
    ante = (SCHISTI_ANTE + SCHISTI_ANTE_PLUS * _campus_prominentiae(
        medium.x, medium.z, iuncturae->semen))
        * (0.6f + 0.45f * _scamnum(indices[II], f->cursus,
            iuncturae->semen)) + 0.8f * (fortuna - 0.5f);
    ora    = _altitudo_circa(c, medium.x, medium.z, ante, 1.0f);
    rupes  = _altitudo_circa(c, medium.x, medium.z, 2.5f, 1.0f)
        - _altitudo_circa(c, medium.x, medium.z, 2.5f, -1.0f);
    /* in terra plana nihil exstat; ad oram rupis capita laminarum */
    /* clivus lenis caespitem suum servat */
    si (rupes < SCHISTI_RUPES)
    {
        redde FALSUM;
    }
    *limes = ora - SUMMI_DEPRESSIO + (SCHISTI_EMINENTIA
        * _fortuna(indices[ZEPHYRUM], indices[II], I, RIVUS_ORAE,
            iuncturae->semen) + SUMMI_DEPRESSIO) * _coge((rupes
            - SCHISTI_RUPES) / 2.0f, 0.0f, 1.0f);
    redde medium.y < *limes - 0.3f;
}

/* triangula schisti dum crescunt: tessera novem partes habet et numerus
 * triangulorum ante sectionem venarum ignotus est. Semel in fine in
 * piscinam vocantis transcribuntur */
nomen structura {
               Piscina* piscina;
    StereometriaVector* anguli;
                    i8* genera;
                   i32  triangula;
                   i32  capacitas;
} ExitusSchisti;

/* triangulum unum in tot partes ad summum secatur: IV^VENAE_DIVISIO
 * minora, quodque in III */
#define SECTIONES_MAXIMAE CXCII
#define CAPACITAS_PRIMA   16384

interior b32
_exitum_augere (
    ExitusSchisti* e,
              i32  plura)
{
    StereometriaVector* anguli;
                    i8* genera;
                   i32  capacitas = e->capacitas;

    si (e->triangula + plura <= capacitas)
    {
        redde VERUM;
    }
    capacitas = capacitas ? capacitas : CAPACITAS_PRIMA;
    dum (e->triangula + plura > capacitas)
    {
        capacitas *= II;
    }
    anguli = (StereometriaVector*)piscina_allocare(e->piscina,
        (memoriae_index)capacitas * III
            * magnitudo(StereometriaVector));
    genera = (i8*)piscina_allocare(e->piscina,
        (memoriae_index)capacitas);
    si (!anguli || !genera)
    {
        redde FALSUM;
    }
    si (e->triangula)
    {
        memcpy(anguli, e->anguli, (memoriae_index)e->triangula * III
            * magnitudo(StereometriaVector));
        memcpy(genera, e->genera, (memoriae_index)e->triangula);
    }
    e->anguli     = anguli;
    e->genera     = genera;
    e->capacitas  = capacitas;
    redde VERUM;
}

/* TRIANGULUM IN VENA SECTUM: linea inter petras acuta est, ergo
 * triangulum quod eam transit in partes dividitur (non plus quam
 * III). Redde: numerus partium */
interior i32
_triangulum_secare (
                               i8  schistus,
      constans StereometriaVector* t,
                     constans f32* v,
               StereometriaVector* partes,
                               i8* genera)
{
    s32 supra = ZEPHYRUM;
    s32 solus = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        /* ultra confinium schistus manet: solida ipsa ibi se secant */
        supra += v[k] > 0.0f ? I : ZEPHYRUM;
    }
    si (supra == ZEPHYRUM || supra == III)
    {
        memcpy(partes, t, III * magnitudo(StereometriaVector));
        genera[ZEPHYRUM] = supra ? schistus : TERRENUM_MOLES_VENA;
        redde I;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        si ((v[k] > 0.0f) == (supra == I))
        {
            solus = k;
        }
    }
    {
                       s32 altera  = (solus + I) % III;
                       s32 tertia  = (solus + II) % III;
        StereometriaVector a       = t[solus];
        StereometriaVector e = stereometria_addere(a,
            stereometria_scalare(stereometria_subtrahere(t[altera], a),
                v[solus] / (v[solus] - v[altera])));
        StereometriaVector g = stereometria_addere(a,
            stereometria_scalare(stereometria_subtrahere(t[tertia], a),
                v[solus] / (v[solus] - v[tertia])));

        partes[ZEPHYRUM]  = a;
        partes[I]         = e;
        partes[II]        = g;
        partes[III]       = e;
        partes[IV]        = t[altera];
        partes[V]         = t[tertia];
        partes[VI]        = e;
        partes[VII]       = t[tertia];
        partes[VIII]      = g;
        genera[ZEPHYRUM]  = supra == I ? schistus
            : TERRENUM_MOLES_VENA;
        genera[I]   = supra == I ? TERRENUM_MOLES_VENA : schistus;
        genera[II]  = genera[I];
    }
    redde III;
}

/* idem, sed prope venam triangulum prius in quattuor dividitur donec
 * latera vena angustiora sint: aliter vena inter angulos lateret.
 * @partes NIHIL: numeratur solum */
interior i32
_venam_secare (
           constans TerrenumPetrae* petrae,
                                i8  schistus,
       constans StereometriaVector* t,
                      constans f32* v,
                               s32  altitudo,
                StereometriaVector* partes,
                                i8* genera)
{
    StereometriaVector m[III];
    StereometriaVector quarta[III];
    StereometriaVector minora[IX];
                    i8 minorum[III];
                   f32 mediae[III];
                   f32 quartae[III];
                   f32 maximum  = 0.0f;
                   f32 minima   = 1.0e9f;
                   i32 numerus  = ZEPHYRUM;
                   i32 n;
                   s32 k;
                   s32 i;

    per (k = ZEPHYRUM; k < III; k++)
    {
        StereometriaVector latus = stereometria_subtrahere(
            t[(k + I) % III], t[k]);
        f32 q = stereometria_productum(latus, latus);

        maximum  = q > maximum ? q : maximum;
        minima   = v[k] < minima ? v[k] : minima;
        m[k]     = stereometria_addere(t[k], stereometria_scalare(
            latus, 0.5f));
    }
    si (   altitudo > ZEPHYRUM && maximum > VENAE_LATUS * VENAE_LATUS
        && (minima < 0.0f || minima * minima < maximum))
    {
        per (k = ZEPHYRUM; k < III; k++)
        {
            mediae[k] = terrenum_petrae_venae(petrae, m[k]);
        }
        per (k = ZEPHYRUM; k < IV; k++)
        {
            per (i = ZEPHYRUM; i < III; i++)
            {
                quarta[i] = k == III ? m[i] : i == k ? t[k]
                    : i == (k + I) % III ? m[k] : m[(k + II) % III];
                quartae[i] = k == III ? mediae[i] : i == k ? v[k]
                    : i == (k + I) % III ? mediae[k]
                    : mediae[(k + II) % III];
            }
            numerus += _venam_secare(petrae, schistus, quarta,
                quartae, altitudo - I, partes + numerus * III,
                genera + numerus);
        }
        redde numerus;
    }
    n = _triangulum_secare(schistus, t, v, minora, minorum);
    memcpy(partes, minora, (memoriae_index)n * III
            * magnitudo(StereometriaVector));
    memcpy(genera, minorum, (memoriae_index)n);
    redde n;
}

/* triangula graniti iam in exitu; schistus additur. Capacitas nova */
interior b32
_schistum_addere (
                 constans Campus* c,
     constans TerrenumMolesForma* f,
      constans GranitumIuncturae* iuncturae,
     constans StereometriaVector* anguli,
                             i32  triangula,
                             f32  x0,
                             f32  z0,
                             f32  latus,
                   ExitusSchisti* e)
{
    i32 k;
    i32 i;

    per (k = ZEPHYRUM; k < triangula; k++)
    {
        StereometriaVector t[III];
        StereometriaVector n = stereometria_crux(
            stereometria_subtrahere(anguli[k * III + I],
                anguli[k * III]),
            stereometria_subtrahere(anguli[k * III + II],
                anguli[k * III]));
                       f32 mx;
                       f32 m_z;
                       f32 venae[III];
                       b32 sepultum = VERUM;

        per (i = ZEPHYRUM; i < III; i++)
        {
            /* axes petrae sinistri sunt: ordo angulorum vertitur, ne
             * facies introrsum spectent */
            t[i] = _ex_petra(iuncturae,
                anguli[k * III + (i ? III - i : ZEPHYRUM)]);
        }
        mx   = (t[ZEPHYRUM].x + t[I].x + t[II].x) / 3.0f;
        m_z  = (t[ZEPHYRUM].z + t[I].z + t[II].z) / 3.0f;
        si (   mx < x0 || m_z < z0 || !(mx < x0 + latus)
            || !(m_z < z0 + latus))
        {
            perge;
        }
        per (i = ZEPHYRUM; i < III && sepultum; i++)
        {
            sepultum = t[i].y < _altitudo(c, t[i].x, t[i].z)
                - SEPULTURA;
        }
        si (sepultum)
        {
            perge;
        }
        si (!_exitum_augere(e, SECTIONES_MAXIMAE))
        {
            redde FALSUM;
        }
        per (i = ZEPHYRUM; i < III; i++)
        {
            venae[i] = terrenum_petrae_venae(f->petrae, t[i]);
        }
        e->triangula += _venam_secare(f->petrae,
            n.y * n.y > PLANUM_LAMINAE * PLANUM_LAMINAE
                * stereometria_productum(n, n)
                ? TERRENUM_MOLES_LAMINA : TERRENUM_MOLES_FRACTURA, t,
            venae, VENAE_DIVISIO, e->anguli + e->triangula * III,
            e->genera + e->triangula);
    }
    redde VERUM;
}

/* dimidium capsae obliquae secundum axem mundi */
interior f32
_extensum (
    f32 a,
    f32 dimidium_a,
    f32 b,
    f32 dimidium_b,
    f32 d,
    f32 dimidium_d)
{
    redde (a < 0.0f ? -a : a) * dimidium_a + (b
        < 0.0f ? -b : b) * dimidium_b
        + (d < 0.0f ? -d : d) * dimidium_d;
}

/* viae ostiorum e solido schisti: tabula cuius medium extra viam iacet
 * in eam tamen longe porrigitur, ergo ad marginem praeciditur */
interior vacuum
_vias_aperire (
     constans TerrenumMolesForma* f,
      constans GranitumIuncturae* iuncturae,
                         Solidum* s)
{
    s32 i;
    s32 j;
    s32 k;

    si (!f->aperturae || f->aperturarum == ZEPHYRUM)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < s->longa; k++)
    {
        per (j = ZEPHYRUM; j < s->alta; j++)
        {
            f32* ordo = s->valores + ((memoriae_index)k
                * (memoriae_index)s->alta + (memoriae_index)j)
                * (memoriae_index)s->lata;

            per (i = ZEPHYRUM; i < s->lata; i++)
            {
                StereometriaVector p = _ex_petra(iuncturae,
                    stereometria_vector(
                        s->origo.x + (f32)i * SCHISTI_CELLA,
                        s->origo.y + (f32)j * SCHISTI_CELLA,
                        s->origo.z + (f32)k * SCHISTI_CELLA));
                               f32 apertum = _apertum(f, p.x, p.z)
                                   + TERRENUM_APERTURAE_LAXITAS;

                ordo[i] = apertum > ordo[i] ? apertum : ordo[i];
            }
        }
    }
}

/* SCHISTUS tesserae: solidum proprium in axibus PETRAE (tabulae
 * craticulam sequuntur, ergo margines acuti sunt); craticula in
 * multiplis cellae, eadem omnibus tesseris */
interior b32
_schistum_struere (
                 constans Campus* c,
     constans TerrenumMolesForma* f,
              StereometriaVector  imum,
              StereometriaVector  summum,
                             f32  x0,
                             f32  z0,
                             f32  latus,
                         Piscina* labor,
                   ExitusSchisti* e,
          TerrenumMolesReticulum* exitus)
{
     GranitumIuncturae  iuncturae;
    StereometriaVector  minima;
    StereometriaVector  maxima;
    StereometriaVector* anguli;
               Solidum* solidum;
                Tabula  tabula;
                   i32  triangula;
                   f32  cella  = SCHISTI_CELLA;
                   f32  vis    = SCHISTI_VIS * SCHISTI_CELLA;
                   f32  dimidia_alta;
                   s32  indices[GRANITUM_IUNCTURAE_ORDINES];
                   s32  a;
                   s32  b;
                   s32  l;
                   s32  o;
                   s32  k;
                   b32  ulla = FALSUM;

    terrenum_petrae_iuncturae(f->petrae, &iuncturae);
    dimidia_alta = 0.5f * (iuncturae.normales[I].y * iuncturae.spatia[I]
        + iuncturae.normales[II].y * iuncturae.spatia[II]);
    minima = stereometria_vector(1.0e9f, 1.0e9f, 1.0e9f);
    maxima = stereometria_vector(-1.0e9f, -1.0e9f, -1.0e9f);
    /* capsa tesserae ipsius (margo tabulae unius ultra eam) */
    imum.x = imum.x > x0 - 2.0f ? imum.x : x0 - 2.0f;
    imum.z = imum.z > z0 - 2.0f ? imum.z : z0 - 2.0f;
    summum.x  = summum.x < x0 + latus + 2.0f ? summum.x
        : x0 + latus + 2.0f;
    summum.z = summum.z < z0 + latus + 2.0f ? summum.z
        : z0 + latus + 2.0f;
    si (!(summum.x > imum.x) || !(summum.z > imum.z))
    {
        redde VERUM;
    }
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        StereometriaVector p = stereometria_vector(
            k & I ? summum.x : imum.x, k & II ? summum.y : imum.y,
            k & IV ? summum.z : imum.z);
        f32 x = stereometria_productum(p, iuncturae.normales[I]);
        f32 y = stereometria_productum(p, iuncturae.normales[II]);
        f32 z = stereometria_productum(p, iuncturae.normales[ZEPHYRUM]);

        minima.x = x < minima.x ? x : minima.x;
        minima.y = y < minima.y ? y : minima.y;
        minima.z = z < minima.z ? z : minima.z;
        maxima.x = x > maxima.x ? x : maxima.x;
        maxima.y = y > maxima.y ? y : maxima.y;
        maxima.z = z > maxima.z ? z : maxima.z;
    }
    per (o = ZEPHYRUM; o < GRANITUM_IUNCTURAE_ORDINES; o++)
    {
        f32 infra = o == ZEPHYRUM ? minima.z : o == I ? minima.x
            : minima.y;
        f32 supra = o == ZEPHYRUM ? maxima.z : o == I ? maxima.x
            : maxima.y;

        tabula.initium[o] = (s32)floor((f64)(infra
            / iuncturae.spatia[o])) - II;
        tabula.numeri[o] = (s32)floor((f64)(supra
            / iuncturae.spatia[o])) + III - tabula.initium[o];
    }
    tabula.status = (i8*)piscina_allocare(labor,
        (memoriae_index)tabula.numeri[ZEPHYRUM]
        * (memoriae_index)tabula.numeri[I]
        * (memoriae_index)tabula.numeri[II]);
    si (!tabula.status)
    {
        redde FALSUM;
    }
    minima = stereometria_vector(1.0e9f, 1.0e9f, 1.0e9f);
    maxima = stereometria_vector(-1.0e9f, -1.0e9f, -1.0e9f);
    per (l = ZEPHYRUM; l < tabula.numeri[II]; l++)
    {
        per (b = ZEPHYRUM; b < tabula.numeri[I]; b++)
        {
            per (a = ZEPHYRUM; a < tabula.numeri[ZEPHYRUM]; a++)
            {
                StereometriaVector p;
                StereometriaVector q;
                StereometriaVector medium;
                               f32 limes;
                StereometriaVector dimidia;
                               f32 latum_x;
                               f32 latum_z;
                               f32 alta;
                                i8 status = CELLULA_NULLA;
                               b32 longe;

                indices[ZEPHYRUM]  = tabula.initium[ZEPHYRUM] + a;
                indices[I]         = tabula.initium[I] + b;
                indices[II]        = tabula.initium[II] + l;
                _tabulae_fines(&iuncturae, indices, &p, &q);
                medium = _ex_petra(&iuncturae, stereometria_scalare(
                    stereometria_addere(p, q), 0.5f));
                dimidia = stereometria_scalare(
                    stereometria_subtrahere(q, p), 0.5f);
                /* capsa tabulae in mundo, cum motu marginum */
                dimidia.x += EXTENSIO;
                dimidia.y += EXTENSIO;
                dimidia.z += EXTENSIO;
                latum_x  = _extensum(iuncturae.normales[I].x, dimidia.x,
                    iuncturae.normales[II].x, dimidia.y,
                    iuncturae.normales[ZEPHYRUM].x, dimidia.z) + vis;
                latum_z  = _extensum(iuncturae.normales[I].z, dimidia.x,
                    iuncturae.normales[II].z, dimidia.y,
                    iuncturae.normales[ZEPHYRUM].z, dimidia.z) + vis;
                longe = medium.x + latum_x < x0
                    || medium.x - latum_x > x0 + latus
                    || medium.z + latum_z < z0
                    || medium.z - latum_z > z0 + latus;
                /* tabula longe a parte vicina esse potest: status eius
                 * margines tabularum partis regit. Ultra duplum
                 * nihil */
                si (   !(medium.x + latum_x * 2.5f < x0)
                    && !(medium.x - latum_x * 2.5f > x0 + latus)
                    && !(medium.z + latum_z * 2.5f < z0)
                    && !(medium.z - latum_z * 2.5f > z0 + latus)
                    && _tabula_servatur(c, &iuncturae, medium, indices,
                        f, &limes))
                {
                    status = CELLULA_INTUS;
                    alta = _extensum(iuncturae.normales[I].y, dimidia.x,
                        iuncturae.normales[II].y, dimidia.y,
                        iuncturae.normales[ZEPHYRUM].y, dimidia.z)
                        + vis;
                    /* tota sub solo: status valet, sed nihil eius
                     * videtur, ergo non sculpitur */
                    si (   !longe && medium.y + alta > _extremum(c,
                        c->infima, medium.x, medium.z) - SEPULTURA)
                    {
                        status = TABULA_SCULPENDA;
                    }
                }
                tabula.status[(l * tabula.numeri[I] + b)
                    * tabula.numeri[ZEPHYRUM] + a] = status;
                si (status == TABULA_SCULPENDA)
                {
                    ulla      = VERUM;
                    minima.x  = p.x < minima.x ? p.x : minima.x;
                    minima.y  = p.y < minima.y ? p.y : minima.y;
                    minima.z  = p.z < minima.z ? p.z : minima.z;
                    maxima.x  = q.x > maxima.x ? q.x : maxima.x;
                    maxima.y  = q.y > maxima.y ? q.y : maxima.y;
                    maxima.z  = q.z > maxima.z ? q.z : maxima.z;
                }
            }
        }
    }
    si (!ulla)
    {
        redde VERUM;
    }
    minima = stereometria_vector(
        ((f32)floor((f64)(minima.x / cella)) - 3.0f) * cella,
        ((f32)floor((f64)(minima.y / cella)) - 3.0f) * cella,
        ((f32)floor((f64)(minima.z / cella)) - 3.0f) * cella);
    solidum = solidum_creare(labor,
        (s32)((maxima.x - minima.x) / cella) + V,
        (s32)((maxima.y - minima.y) / cella) + V,
        (s32)((maxima.z - minima.z) / cella) + V, cella, minima);
    si (!solidum)
    {
        redde FALSUM;
    }
    per (l = ZEPHYRUM; l < tabula.numeri[II]; l++)
    {
        per (b = ZEPHYRUM; b < tabula.numeri[I]; b++)
        {
            per (a = ZEPHYRUM; a < tabula.numeri[ZEPHYRUM]; a++)
            {
                /* latera: -a +a (directio), -b +b (ascensus) */
                  PolyhedrumPlanum plana[VII];
                               f32 limes;
                               s32 planorum = VI;
                StereometriaVector p;
                StereometriaVector q;
                StereometriaVector capsa_imum;
                StereometriaVector capsa_summum;
                               f32 motus[IV];

                si (_status(&tabula, a, b, l) != TABULA_SCULPENDA)
                {
                    perge;
                }
                indices[ZEPHYRUM]  = tabula.initium[ZEPHYRUM] + a;
                indices[I]         = tabula.initium[I] + b;
                indices[II]        = tabula.initium[II] + l;
                _tabulae_fines(&iuncturae, indices, &p, &q);
                capsa_imum = _ex_petra(&iuncturae, stereometria_scalare(
                    stereometria_addere(p, q), 0.5f));
                (vacuum)_tabula_servatur(c, &iuncturae, capsa_imum,
                    indices, f, &limes);
                si (capsa_imum.y + dimidia_alta > limes)
                {
                    /* planum iacens in axibus petrae */
                    plana[VI].normalis = stereometria_vector(
                        iuncturae.normales[I].y,
                        iuncturae.normales[II].y,
                        iuncturae.normales[ZEPHYRUM].y);
                    plana[VI].distantia  = limes;
                    planorum             = VII;
                }
                per (k = ZEPHYRUM; k < IV; k++)
                {
                    s32 signum = k & I ? I : -I;

                    motus[k] = _status(&tabula,
                        a + (k < II ? signum : ZEPHYRUM),
                        b + (k < II ? ZEPHYRUM : signum), l)
                        != CELLULA_NULLA ? EXTENSIO
                        : -SCHISTI_RECESSUS * _fortuna(indices[
                            ZEPHYRUM] * IV + k, indices[I],
                            indices[II], RIVUS_HIATUS,
                            iuncturae.semen);
                }
                p.z -= motus[ZEPHYRUM];
                q.z += motus[I];
                p.x -= motus[II];
                q.x += motus[III];
                /* deorsum semper in fasciculum inferiorem */
                p.y -= EXTENSIO;
                plana[ZEPHYRUM].normalis = stereometria_vector(-1.0f,
                    0.0f, 0.0f);
                plana[ZEPHYRUM].distantia = -p.x;
                plana[I].normalis = stereometria_vector(1.0f, 0.0f,
                    0.0f);
                plana[I].distantia = q.x;
                plana[II].normalis = stereometria_vector(0.0f, -1.0f,
                    0.0f);
                plana[II].distantia = -p.y;
                plana[III].normalis = stereometria_vector(0.0f, 1.0f,
                    0.0f);
                plana[III].distantia = q.y;
                plana[IV].normalis = stereometria_vector(0.0f, 0.0f,
                    -1.0f);
                plana[IV].distantia = -p.z;
                plana[V].normalis = stereometria_vector(0.0f, 0.0f,
                    1.0f);
                plana[V].distantia = q.z;
                capsa_imum = stereometria_vector(p.x - cella * III,
                    p.y - cella * III, p.z - cella * III);
                capsa_summum = stereometria_vector(q.x + cella * III,
                    q.y + cella * III, q.z + cella * III);
                solidum_addere_in_capsa(solidum, plana, (i32)planorum,
                    capsa_imum, capsa_summum);
                exitus->cellulae++;
            }
        }
    }
    _vias_aperire(f, &iuncturae, solidum);
    si (!solidum_reticulum_acutum(solidum, labor, 1.0f, &anguli,
        &triangula))
    {
        redde FALSUM;
    }
    exitus->puncta += (i32)(solidum->lata * solidum->alta
        * solidum->longa);
    redde _schistum_addere(c, f, &iuncturae, anguli, triangula, x0, z0,
        latus, e);
}

/* tabula delapsa: prisma quattuor angulorum fere iacens. @nutus:
 * pendor secundum utrumque axem suum */
interior vacuum
_tabulam_delapsam (
        StereometriaVector  medium,
                       f32  gyrus,
                       f32  dimidia_longa,
                       f32  dimidia_lata,
                       f32  crassa,
              constans f32* fortunae,
             ExitusSchisti* exitus)
{
    hic_manens constans i8 FACIES[RUINAE_TRIANGULA][III] = {
        { 4, 6, 5 }, { 4, 7, 6 }, { 0, 1, 2 }, { 0, 2, 3 },
        { 0, 5, 1 }, { 0, 4, 5 }, { 1, 6, 2 }, { 1, 5, 6 },
        { 2, 7, 3 }, { 2, 6, 7 }, { 3, 4, 0 }, { 3, 7, 4 }
    };
    hic_manens constans f32 SIGNA[IV][II] = {
        { -1.0f, -1.0f }, { 1.0f, -1.0f }, { 1.0f, 1.0f },
        { -1.0f, 1.0f }
    };
    StereometriaVector p[VIII];
                   f64 si_g;
                   f64 co_g;
                   f32 nutus_u = (fortunae[ZEPHYRUM] - 0.5f) * 0.7f;
                   f32 nutus_v = (fortunae[I] - 0.5f) * 0.5f;
                   s32 k;
                   s32 i;

    mathematica_sinus_cosinus((f64)gyrus, &si_g, &co_g);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        /* anguli inaequales: fractura quadrata numquam est */
        f32 u = SIGNA[k][ZEPHYRUM] * dimidia_longa * (0.65f + 0.5f
            * fortunae[II + k]);
        f32 v = SIGNA[k][I] * dimidia_lata * (0.65f + 0.5f
            * fortunae[II + III - k]);

        p[k] = stereometria_vector(
            medium.x + u * (f32)co_g - v * (f32)si_g,
            medium.y + u * nutus_u + v * nutus_v,
            medium.z + u * (f32)si_g + v * (f32)co_g);
        p[k + IV] = stereometria_vector(p[k].x - nutus_u * crassa
            * (f32)co_g, p[k].y + crassa, p[k].z - nutus_u * crassa
            * (f32)si_g);
    }
    per (k = ZEPHYRUM; k < RUINAE_TRIANGULA; k++)
    {
        per (i = ZEPHYRUM; i < III; i++)
        {
            exitus->anguli[exitus->triangula * III + (i32)i]
                = p[FACIES[k][i]];
        }
        exitus->genera[exitus->triangula++] = k < IV
            ? TERRENUM_MOLES_LAMINA : TERRENUM_MOLES_CASUS;
    }
}

/* ACERVUS ad pedem rupium schisti: tabulae planae iacentes, altior
 * prope parietem. Cella craticulae mundi tesserae suae est */
interior b32
_ruinam_struere (
                 constans Campus* c,
     constans TerrenumMolesForma* f,
                             f32  x0,
                             f32  z0,
                             f32  latus,
                   ExitusSchisti* e)
{
                   s32 a0     = (s32)floor((f64)(x0 / RUINAE_CELLA));
                   s32 b0     = (s32)floor((f64)(z0 / RUINAE_CELLA));
                   s32 n      = (s32)(latus / RUINAE_CELLA) + II;
                   i32 semen  = f->petrae->semen;
                   s32 i;

    per (i = ZEPHYRUM; i < n * n; i++)
    {
        s32 a = a0 + i % n;
        s32 b = b0 + i / n;
        f32 x      = ((f32)a + _fortuna(a, b, I, RIVUS_RUINAE, semen))
            * RUINAE_CELLA;
        f32 z      = ((f32)b + _fortuna(a, b, II, RIVUS_RUINAE, semen))
            * RUINAE_CELLA;
        f32 solum  = _altitudo(c, x, z);
        f32 prope;
        f32 vis;
        s32 ordines;
        s32 k;

        si (   x < x0 || z < z0 || !(x < x0 + latus)
            || !(z < z0 + latus) || _apertum(f, x, z) > 0.0f
            || _altitudo_circa(c, x, z, RUINAE_LATE, 1.0f) - solum
                   < RUINAE_RUPES
            || solum - _altitudo_circa(c, x, z, 1.0f, -1.0f) > 1.2f
            || terrenum_petrae_confinium(f->petrae,
                   stereometria_vector(x, solum, z)) < 0.0f)
        {
            perge;
        }
        /* aliquae rupes acervum magnum habent, aliae fere nullum */
        vis = _campus_prominentiae(x + 61.0f, z - 37.0f, semen);
        prope = _coge((_altitudo_circa(c, x, z, RUINAE_LATE * 0.5f,
            1.0f) - solum) / RUINAE_RUPES, 0.0f, 1.0f);
        si (_fortuna(a, b, III, RIVUS_RUINAE, semen)
            > 0.25f + 0.45f * vis + 0.35f * prope)
        {
            perge;
        }
        ordines = I + (s32)(prope * (0.4f + vis)
            * ((f32)RUINAE_ORDINES - 0.6f));
        ordines = ordines > RUINAE_ORDINES ? RUINAE_ORDINES : ordines;
        si (!_exitum_augere(e, RUINAE_ORDINES * RUINAE_TRIANGULA))
        {
            redde FALSUM;
        }
        per (k = ZEPHYRUM; k < ordines; k++)
        {
            f32 fortunae[VI];
            f32 crassa;
            f32 dimidia_longa;
            f32 gyrus;
            s32 j;

            per (j = ZEPHYRUM; j < VI; j++)
            {
                fortunae[j] = _fortuna(a, b, XVI + k * XVI + j,
                    RIVUS_RUINAE, semen);
            }
            crassa = 0.22f + 0.4f * _fortuna(a, b, XXIV + k * XVI,
                RIVUS_RUINAE, semen);
            dimidia_longa = 0.75f + 1.15f * _fortuna(a, b,
                XXV + k * XVI, RIVUS_RUINAE, semen);
            gyrus = 6.2831853f * _fortuna(a, b, XXVI + k * XVI,
                RIVUS_RUINAE, semen);
            /* tabula iuxta viam ostii iacens in eam porrigeretur */
            si (_apertum(f, x, z) > -dimidia_longa)
            {
                perge;
            }
            _tabulam_delapsam(stereometria_vector(x, solum - 0.12f
                + 0.42f * (f32)k, z), gyrus, dimidia_longa,
                dimidia_longa * 0.62f, crassa, fortunae, e);
        }
    }
    redde VERUM;
}

TerrenumMolesForma
terrenum_moles_forma_ordinaria (vacuum)
{
    TerrenumMolesForma f;

    f.cella        = 0.5f;
    f.prominentia  = 0.6f;
    f.iuncturae    = 0.6f;
    f.hiatus       = 0.5f;
    f.cursus       = 1.0f;
    f.inclinatio   = 1.0f;
    f.ora          = 1.0f;
    f.laminae      = VERUM;
    f.aperturae    = NIHIL;
    f.aperturarum  = ZEPHYRUM;
    f.petrae       = NIHIL;
    f.tofus        = NIHIL;
    /* infra dimidium cellae attritio nihil facit (solidum.h): in
     * gradu I nulla, facies iuncturarum acutae manent */
    f.rotunditas   = 0.0f;
    redde f;
}

/* schistus tesserae totius: per quadratos parvos (capsa in axibus
 * petrae obliqua est, et quadratus parvus multo minorem habet), deinde
 * acervus; granito iam sculpto adduntur */
interior b32
_schistum_vestire (
                       Campus* c,
     constans TerrenumMolesForma* f,
              StereometriaVector  imum,
              StereometriaVector  summum,
                             f32  x0,
                             f32  z0,
                             f32  latus,
                         Piscina* labor,
                         Piscina* piscina,
          TerrenumMolesReticulum* exitus)
{
         ExitusSchisti  e;
    StereometriaVector* anguli;
                    i8* genera;
                   f32  pars   = latus / (f32)SCHISTI_PARTES;
                   b32  sanum  = VERUM;
                   i32  omnia;
                   i32  k;

    memset(&e, ZEPHYRUM, magnitudo(e));
    e.piscina = piscina_generare_dynamicum("terrenum_schistus",
        PISCINA_LABORIS);
    si (!e.piscina)
    {
        redde FALSUM;
    }
    sanum = _infima_parare(c, labor);
    per (k = ZEPHYRUM; sanum && k < SCHISTI_PARTES * SCHISTI_PARTES;
        k++)
    {
        PiscinaNotatio notatio = piscina_notare(labor);

        sanum = _schistum_struere(c, f, imum, summum,
            x0 + pars * (f32)(k % SCHISTI_PARTES),
            z0 + pars * (f32)(k / SCHISTI_PARTES), pars, labor, &e,
            exitus);
        piscina_reficere(labor, notatio);
    }
    sanum = sanum && _ruinam_struere(c, f, x0, z0, latus, &e);
    si (sanum)
    {
        omnia   = exitus->triangula + e.triangula;
        anguli  = (StereometriaVector*)piscina_allocare(piscina,
            ((memoriae_index)omnia + I) * III
                * magnitudo(StereometriaVector));
        genera  = (i8*)piscina_allocare(piscina,
            (memoriae_index)omnia + I);
        sanum   = anguli && genera;
        si (sanum)
        {
            si (exitus->triangula)
            {
                memcpy(anguli, exitus->anguli,
                    (memoriae_index)exitus->triangula * III
                        * magnitudo(StereometriaVector));
            }
            memset(genera, TERRENUM_MOLES_GRANITUM,
                (memoriae_index)omnia + I);
            si (e.triangula)
            {
                memcpy(anguli + exitus->triangula * III, e.anguli,
                    (memoriae_index)e.triangula * III
                        * magnitudo(StereometriaVector));
                memcpy(genera + exitus->triangula, e.genera,
                    (memoriae_index)e.triangula);
            }
            exitus->anguli     = anguli;
            exitus->genera     = genera;
            exitus->triangula  = omnia;
        }
    }
    piscina_destruere(e.piscina);
    redde sanum;
}


/* ubi formae tofum vetant. Redde: NIHIL si nusquam */
interior constans f32*
_tofum_vetare (
    constans Campus* c,
            Piscina* labor)
{
    f32* vetita = NIHIL;
    s32  puncta = c->n * c->n;
    s32  k;

    per (k = ZEPHYRUM; k < puncta; k++)
    {
                           f32  p_x = (f32)(c->origo_x + k % c->n);
                           f32  p_z = (f32)(c->origo_z + k / c->n);
        constans TerrenumForma* posita = terrenum_forma_loci(c->regio,
            p_x, p_z, NIHIL);

        si (   !posita || !posita->tofus_vetatur || !posita->spatium
            || !(posita->spatium(posita->datum, p_x - posita->x,
                p_z - posita->z) < posita->spatium_rupis))
        {
            perge;
        }
        si (!vetita)
        {
            vetita = (f32*)piscina_allocare(labor,
                (memoriae_index)puncta * magnitudo(f32));
            si (!vetita)
            {
                redde NIHIL;
            }
            memset(vetita, ZEPHYRUM, (memoriae_index)puncta
                * magnitudo(f32));
        }
        vetita[k] = 1.0f;
    }
    redde vetita;
}

/* tofus tesserae: triangula post cetera adduntur */
interior b32
_tofum_vestire (
                 constans Campus* c,
     constans TerrenumMolesForma* f,
                             f32  x0,
                             f32  z0,
                             f32  latus,
                         Piscina* labor,
                         Piscina* piscina,
          TerrenumMolesReticulum* exitus)
{
     TerrenumTofiCampus  campus;
  TerrenumTofiReticulum  tofi;
     StereometriaVector* anguli;
                    f32* pondera;
                     i8* genera;
                    i32  omnia;
                    i32  k;

    campus.altitudines  = c->altitudines;
    campus.n            = c->n;
    campus.origo_x      = c->origo_x;
    campus.origo_z      = c->origo_z;
    campus.vetita       = _tofum_vetare(c, labor);
    si (!terrenum_tofum_struere(f->tofus, &campus, x0, z0, latus,
        f->aperturae, f->aperturarum, labor, labor, &tofi))
    {
        redde FALSUM;
    }
    si (tofi.triangula == ZEPHYRUM)
    {
        redde VERUM;
    }
    omnia   = exitus->triangula + tofi.triangula;
    anguli  = (StereometriaVector*)piscina_allocare(piscina,
        (memoriae_index)omnia * III * magnitudo(StereometriaVector));
    genera   = (i8*)piscina_allocare(piscina, (memoriae_index)omnia);
    pondera  = (f32*)piscina_allocare(piscina, (memoriae_index)omnia
        * VI * magnitudo(f32));
    si (!anguli || !genera || !pondera)
    {
        redde FALSUM;
    }
    memset(pondera, ZEPHYRUM, (memoriae_index)omnia * VI
        * magnitudo(f32));
    memset(genera, TERRENUM_MOLES_GRANITUM, (memoriae_index)omnia);
    si (exitus->triangula)
    {
        memcpy(anguli, exitus->anguli, (memoriae_index)exitus->triangula
            * III * magnitudo(StereometriaVector));
        si (exitus->genera)
        {
            memcpy(genera, exitus->genera,
                (memoriae_index)exitus->triangula);
        }
    }
    memcpy(anguli + exitus->triangula * III, tofi.anguli,
        (memoriae_index)tofi.triangula * III
            * magnitudo(StereometriaVector));
    memcpy(pondera + exitus->triangula * VI, tofi.pondera,
        (memoriae_index)tofi.triangula * VI * magnitudo(f32));
    per (k = ZEPHYRUM; k < tofi.triangula; k++)
    {
        genera[exitus->triangula + k] = (i8)(TERRENUM_MOLES_TOFUS
            + tofi.genera[k]);
    }
    exitus->anguli     = anguli;
    exitus->genera     = genera;
    exitus->pondera    = pondera;
    exitus->triangula  = omnia;
    redde VERUM;
}

b32
terrenum_molem_struere (
        constans TerrenumRegio* regio,
                           f32  x0,
                           f32  z0,
                           f32  latus,
    constans TerrenumMolesForma* forma,
                       Piscina* piscina,
        TerrenumMolesReticulum* exitus)
{
     TerrenumMolesForma f = forma ? *forma
         : terrenum_moles_forma_ordinaria();
      GranitumIuncturae  iuncturae;
                 Campus  campus;
                 Tabula  tabula;
                Piscina* labor;
                Solidum* solidum;
       PolyhedrumPlanum  plana[VI];
     StereometriaVector  imum;
     StereometriaVector  summum;
     StereometriaVector* anguli;
                    f32  valores[GRANITUM_PARAMETRA];
                    s32  indices[GRANITUM_IUNCTURAE_ORDINES];
                    b32  ulla       = FALSUM;
                    i32  triangula  = ZEPHYRUM;
                    i32  servata    = ZEPHYRUM;
                    s32  lata;
                    s32  alta;
                    s32  longa;
                    s32  a;
                    s32  b;
                    s32  l;
                    s32  o;
                    s32  i;
                    s32  j;
                    s32  k;

    si (   !regio || !piscina || !exitus || !(latus >= 1.0f)
        || !(f.cella >= 0.1f))
    {
        redde FALSUM;
    }
    memset(exitus, ZEPHYRUM, magnitudo(*exitus));
    labor = piscina_generare_dynamicum("terrenum_moles",
        PISCINA_LABORIS);
    si (!labor)
    {
        redde FALSUM;
    }
    campus.regio    = regio;
    campus.infima   = NIHIL;
    campus.suprema  = NIHIL;
    si (!_campum_parare(&campus, labor, x0, z0, latus, &ulla))
    {
        piscina_destruere(labor);
        redde FALSUM;
    }
    si (!ulla)
    {
        piscina_destruere(labor);
        redde VERUM;
    }
    per (k = ZEPHYRUM; k < GRANITUM_PARAMETRA; k++)
    {
        valores[k] = GRANITUM_FAMILIA.parametra[k].initialis;
    }
    si (!granitum_iuncturae_parare(valores, regio->semen, &iuncturae))
    {
        piscina_destruere(labor);
        redde FALSUM;
    }

    /* fines craticulae: facies propinquae, in craticula mundi */
    imum    = stereometria_vector(1.0e9f, 1.0e9f, 1.0e9f);
    summum  = stereometria_vector(-1.0e9f, -1.0e9f, -1.0e9f);
    per (k = ZEPHYRUM; k < campus.n - I; k++)
    {
        per (i = ZEPHYRUM; i < campus.n - I; i++)
        {
            f32 x;
            f32 z;
            f32 h;

            si (!campus.prope[k * (campus.n - I) + i])
            {
                perge;
            }
            x         = (f32)(campus.origo_x + i);
            z         = (f32)(campus.origo_z + k);
            h         = campus.altitudines[k * campus.n + i];
            imum.x    = x < imum.x ? x : imum.x;
            imum.z    = z < imum.z ? z : imum.z;
            imum.y    = h < imum.y ? h : imum.y;
            summum.x  = x + 1.0f > summum.x ? x + 1.0f : summum.x;
            summum.z  = z + 1.0f > summum.z ? z + 1.0f : summum.z;
            h         = campus.summa[k * campus.n + i];
            summum.y  = h > summum.y ? h : summum.y;
        }
    }
    imum.y    = (f32)floor((f64)imum.y) - 2.0f;
    summum.y  = (f32)ceil((f64)summum.y) + 1.0f;
    lata      = (s32)((summum.x - imum.x) / f.cella) + I;
    alta      = (s32)((summum.y - imum.y) / f.cella) + I;
    longa     = (s32)((summum.z - imum.z) / f.cella) + I;
    solidum   = solidum_creare(labor, lata, alta, longa, f.cella, imum);
    si (!solidum)
    {
        piscina_destruere(labor);
        redde FALSUM;
    }
    exitus->puncta = (i32)(lata * alta * longa);

    /* fines indicum cellularum: octo anguli arcae in quamque
     * normalem proiecti */
    per (o = ZEPHYRUM; o < GRANITUM_IUNCTURAE_ORDINES; o++)
    {
        f32 minima = 1.0e9f;
        f32 maxima = -1.0e9f;

        per (k = ZEPHYRUM; k < VIII; k++)
        {
            f32 d = stereometria_productum(iuncturae.normales[o],
                stereometria_vector((k & I) ? summum.x : imum.x,
                    (k & II) ? summum.y : imum.y,
                    (k & IV) ? summum.z : imum.z));

            minima = d < minima ? d : minima;
            maxima = d > maxima ? d : maxima;
        }
        tabula.initium[o] = (s32)floor((f64)(minima
            / iuncturae.spatia[o])) - II;
        tabula.numeri[o] = (s32)floor((f64)(maxima
            / iuncturae.spatia[o])) + III - tabula.initium[o];
    }
    tabula.status = (i8*)piscina_allocare(labor,
        (memoriae_index)tabula.numeri[ZEPHYRUM]
        * (memoriae_index)tabula.numeri[I]
        * (memoriae_index)tabula.numeri[II]);
    si (!tabula.status)
    {
        piscina_destruere(labor);
        redde FALSUM;
    }

    /* GRADUS I: quae cellulae servantur. Primum quae intra collem
     * iacent aut non plus quam distantia data ante parietem (per
     * scamnum crustae mutata); deinde, ab imo sursum, quae ante
     * faciem prominent: cellula prominens vicinam servatam in eadem
     * crusta habet et in servata stat */
    per (l = ZEPHYRUM; l < tabula.numeri[II]; l++)
    {
        per (b = ZEPHYRUM; b < tabula.numeri[I]; b++)
        {
            per (a = ZEPHYRUM; a < tabula.numeri[ZEPHYRUM]; a++)
            {
                StereometriaVector centrum;

                indices[ZEPHYRUM]  = tabula.initium[ZEPHYRUM] + a;
                indices[I]         = tabula.initium[I] + b;
                indices[II]        = tabula.initium[II] + l;
                centrum = _cellula(&iuncturae, indices, f.cursus,
                    regio->semen, plana);
                tabula.status[(l * tabula.numeri[I] + b)
                    * tabula.numeri[ZEPHYRUM] + a]
                    = _iudicare(&campus, &iuncturae, centrum,
                        indices, &f, regio->semen, exitus);
            }
        }
    }
    /* FULCRUM: ab imo sursum, cellula sub cuius centro nec solum
     * nec cellula servata est tollitur (cursus crustarum differt:
     * sine hoc moles in aere penderent) */
    per (l = I; l < tabula.numeri[II]; l++)
    {
        per (b = ZEPHYRUM; b < tabula.numeri[I]; b++)
        {
            per (a = ZEPHYRUM; a < tabula.numeri[ZEPHYRUM]; a++)
            {
                StereometriaVector centrum;

                si (_status(&tabula, a, b, l) == CELLULA_NULLA)
                {
                    perge;
                }
                indices[ZEPHYRUM]  = tabula.initium[ZEPHYRUM] + a;
                indices[I]         = tabula.initium[I] + b;
                indices[II]        = tabula.initium[II] + l;
                centrum = _cellula(&iuncturae, indices, f.cursus,
                    regio->semen, plana);
                si (   centrum.y - iuncturae.spatia[II]
                           >= _altitudo(&campus, centrum.x, centrum.z)
                    && _status_infra(&tabula, &iuncturae, centrum,
                           indices[II], f.cursus, regio->semen)
                        == CELLULA_NULLA)
                {
                    tabula.status[(l * tabula.numeri[I] + b)
                        * tabula.numeri[ZEPHYRUM] + a]
                        = CELLULA_NULLA;
                    exitus->pendentes++;
                }
            }
        }
    }
    per (l = ZEPHYRUM; l < tabula.numeri[II]; l++)
    {
        per (b = ZEPHYRUM; b < tabula.numeri[I]; b++)
        {
            per (a = ZEPHYRUM; a < tabula.numeri[ZEPHYRUM]; a++)
            {
                StereometriaVector centrum;

                si (   _status(&tabula, a, b, l) != CELLULA_NULLA
                    || (   _status(&tabula, a - I, b, l)
                               != CELLULA_INTUS
                        && _status(&tabula, a + I, b, l)
                               != CELLULA_INTUS
                        && _status(&tabula, a, b - I, l)
                               != CELLULA_INTUS
                        && _status(&tabula, a, b + I, l)
                               != CELLULA_INTUS))
                {
                    perge;
                }
                indices[ZEPHYRUM]  = tabula.initium[ZEPHYRUM] + a;
                indices[I]         = tabula.initium[I] + b;
                indices[II]        = tabula.initium[II] + l;
                centrum = _cellula(&iuncturae, indices, f.cursus,
                    regio->semen, plana);
                si (   _prope(&campus, centrum.x, centrum.z)
                    && _granitum_est(&f, centrum)
                    && !(_apertum(&f, centrum.x, centrum.z) > 0.0f)
                    && _status_infra(&tabula, &iuncturae, centrum,
                           indices[II], f.cursus, regio->semen)
                        != CELLULA_NULLA
                    && centrum.y < _summum(&campus, centrum.x,
                           centrum.z)
                    && _fortuna(indices[ZEPHYRUM], indices[I],
                           indices[II], RIVUS_PROMINENTIAE,
                           regio->semen)
                        < f.prominentia * _campus_prominentiae(
                            centrum.x, centrum.z, regio->semen))
                {
                    tabula.status[(l * tabula.numeri[I] + b)
                        * tabula.numeri[ZEPHYRUM] + a]
                        = CELLULA_PROMINENS;
                    exitus->prominentes++;
                }
            }
        }
    }

    /* GRADUS II: corpus ex cellulis servatis. Facies inter duas
     * servatas aut CLAUSA est (cellula in vicinam producitur: una
     * moles, nulla linea) aut APERTA (cellula recedit: rima). Rimae
     * solum inter cellulas frontis (quae vicinam non servatam in
     * crusta sua habent): intus petra solida manet */
    {
        hic_manens constans s32 VICINAE[IV][II] = {
            { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 }
        };
        f32 pars    = _coge(f.iuncturae, 0.0f, 1.0f);
        f32 minima  = f.cella * 1.5f;

        per (l = ZEPHYRUM; l < tabula.numeri[II]; l++)
        {
            per (b = ZEPHYRUM; b < tabula.numeri[I]; b++)
            {
                per (a = ZEPHYRUM; a < tabula.numeri[ZEPHYRUM]; a++)
                {
                    StereometriaVector centrum;
                    StereometriaVector capsa_imum;
                    StereometriaVector capsa_summum;
                                   b32 vicinae[VI];
                                   b32 frons[V];
                                   f32 radius  = 0.0f;
                                   f32 prior   = 0.0f;

                    si (_status(&tabula, a, b, l) == CELLULA_NULLA)
                    {
                        perge;
                    }
                    indices[ZEPHYRUM]  = tabula.initium[ZEPHYRUM] + a;
                    indices[I]         = tabula.initium[I] + b;
                    indices[II]        = tabula.initium[II] + l;
                    centrum = _cellula(&iuncturae, indices, f.cursus,
                        regio->semen, plana);
                    /* frons[IV]: cellula ipsa; frons[k]: vicina k */
                    per (k = ZEPHYRUM; k < V; k++)
                    {
                        s32 ca = a + (k < IV ? VICINAE[k][ZEPHYRUM]
                            : ZEPHYRUM);
                        s32 cb = b + (k < IV ? VICINAE[k][I]
                            : ZEPHYRUM);

                        frons[k] = FALSUM;
                        per (o = ZEPHYRUM; o < IV; o++)
                        {
                            si (_status(&tabula,
                                ca + VICINAE[o][ZEPHYRUM],
                                cb + VICINAE[o][I], l)
                                == CELLULA_NULLA)
                            {
                                frons[k] = VERUM;
                            }
                        }
                    }
                    per (k = ZEPHYRUM; k < IV; k++)
                    {
                        vicinae[k] = _status(&tabula,
                            a + VICINAE[k][ZEPHYRUM],
                            b + VICINAE[k][I], l) != CELLULA_NULLA;
                    }
                    vicinae[IV]  = _status_infra(&tabula, &iuncturae,
                        centrum, indices[II], f.cursus, regio->semen)
                        != CELLULA_NULLA;
                    vicinae[V]   = _status(&tabula, a, b, l + I)
                        != CELLULA_NULLA;
                    per (k = ZEPHYRUM; k < VI; k++)
                    {
                        f32 ad_centrum = plana[k].distantia
                            - stereometria_productum(
                                plana[k].normalis, centrum);
                        f32 motus = 0.0f;

                        si (vicinae[k] && k < IV)
                        {
                            /* iunctura erecta: planum (ordo, index),
                             * in hac crusta, per binas cellulas
                             * secundum longum - utraque cellula
                             * idem videt */
                            s32 ordo    = k / II;
                            s32 planum  = indices[ordo] + (k & I);
                            i32 clavis = (i32)(indices[II] * CXXXI
                                + (indices[I - ordo] >> I));
                            f32 latitudo = f.hiatus * (0.6f + 0.8f
                                * _fortuna(ordo, planum, (s32)clavis,
                                    RIVUS_HIATUS, regio->semen));

                            si (latitudo < minima)
                            {
                                latitudo = minima;
                            }
                            motus = (frons[IV] || frons[k])
                                && _fortuna(ordo, planum, (s32)clavis,
                                       RIVUS_IUNCTURAE, regio->semen)
                                    < pars
                                ? -0.5f * latitudo : EXTENSIO;
                        }
                        alioquin si (vicinae[k] && k == IV)
                        {
                            /* crusta: cellula superior sola iudicat
                             * (inferior sursum numquam producitur) */
                            motus = frons[IV]
                                && _fortuna(indices[ZEPHYRUM],
                                       indices[I], indices[II],
                                       RIVUS_CRUSTAE, regio->semen)
                                    < pars * CRUSTAE_PARS
                                ? -minima : EXTENSIO;
                        }
                        plana[k].distantia  += motus;
                        ad_centrum          += motus;
                        /* plana bina opposita: maius cuiusque paris */
                        si (k & I)
                        {
                            f32 maius = ad_centrum > prior ? ad_centrum
                                : prior;

                            radius += maius * maius;
                        }
                        prior = ad_centrum;
                    }
                    /* radius anguli remotissimi (ordines fere
                     * perpendiculares; paulo plus pro obliquis) et
                     * duae cellae craticulae */
                    radius = (f32)sqrt((f64)radius) * 1.1f
                        + f.cella * 2.0f;
                    si (_capsa_cellulae(plana, centrum, radius,
                        f.cella * 3.0f, &capsa_imum, &capsa_summum))
                    {
                        solidum_addere_in_capsa(solidum, plana, VI,
                            capsa_imum, capsa_summum);
                    }
                    alioquin
                    {
                        solidum_addere(solidum, plana, VI, centrum,
                            radius);
                    }
                    servata++;
                }
            }
        }
    }
    exitus->cellulae = servata;

    /* GRADUS III: petra numquam altior quam summum rupis vicinae */
    per (k = ZEPHYRUM; k < longa; k++)
    {
        per (i = ZEPHYRUM; i < lata; i++)
        {
            f32 x = imum.x + (f32)i * f.cella;
            f32 z = imum.z + (f32)k * f.cella;
            f32 limes = _altitudo_circa(&campus, x, z, ANTE_PARIETEM
                + PRAECISIO + ANTE_PARIETEM_PLUS
                * _campus_prominentiae(x, z, regio->semen), 1.0f)
                - SUMMI_DEPRESSIO;
            f32 apertum = _apertum(&f, x, z);

            per (j = ZEPHYRUM; j < alta; j++)
            {
                f32* valor = solidum->valores
                    + ((memoriae_index)k * (memoriae_index)alta
                        + (memoriae_index)j) * (memoriae_index)lata
                    + (memoriae_index)i;
                f32 supra = imum.y + (f32)j * f.cella - limes;

                /* via ostii: columna tota vacua */
                supra = apertum > supra ? apertum : supra;
                si (supra > *valor)
                {
                    *valor = supra;
                }
            }
        }
    }

    /* GRADUS IV: attritio (radius idem imo et summo: fines craticulae
     * secundum y inter tesseras differunt) */
    si (!solidum_atterere(solidum, f.rotunditas, f.rotunditas))
    {
        piscina_destruere(labor);
        redde FALSUM;
    }
    (vacuum)solidum_purgare(solidum, imum.y + 3.0f);
    si (!solidum_reticulum_acutum(solidum, labor, 1.0f, &anguli,
        &triangula))
    {
        piscina_destruere(labor);
        redde FALSUM;
    }

    /* GRADUS V: triangula tesserae, non sepulta */
    exitus->anguli = (StereometriaVector*)piscina_allocare(piscina,
        (memoriae_index)(triangula > ZEPHYRUM ? triangula : I) * III
        * magnitudo(StereometriaVector));
    si (!exitus->anguli)
    {
        piscina_destruere(labor);
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < (s32)triangula; k++)
    {
        constans StereometriaVector* t = anguli + k * III;
                                f32  mx = (t[ZEPHYRUM].x + t[I].x
                                    + t[II].x) / 3.0f;
                                f32 m_z = (t[ZEPHYRUM].z + t[I].z
                                    + t[II].z) / 3.0f;
                                b32 sepultum = VERUM;

        si (   mx < x0 || m_z < z0 || !(mx < x0 + latus)
            || !(m_z < z0 + latus))
        {
            perge;
        }
        per (i = ZEPHYRUM; i < III && sepultum; i++)
        {
            sepultum = t[i].y < _altitudo(&campus, t[i].x, t[i].z)
                - SEPULTURA;
        }
        si (sepultum)
        {
            perge;
        }
        memcpy(exitus->anguli + exitus->triangula * III, t,
            III * magnitudo(StereometriaVector));
        exitus->triangula++;
    }
    si (   f.petrae && !_schistum_vestire(&campus, &f, imum, summum, x0,
        z0, latus, labor, piscina, exitus))
    {
        piscina_destruere(labor);
        redde FALSUM;
    }
    si (   f.tofus && !_tofum_vestire(&campus, &f, x0, z0, latus, labor,
        piscina, exitus))
    {
        piscina_destruere(labor);
        redde FALSUM;
    }
    piscina_destruere(labor);
    redde VERUM;
}
