/* probatio_orbis_insulae_loca.c - pinnae, iuga, cataractae, acus,
 * tholi, strues, circi: loca ex insula ipsa electa */

#include "latina.h"
#include "credo.h"
#include "orbis.h"
#include "orbis_insula.h"
#include "orbis_insulae_loca.h"
#include "piscina.h"
#include <math.h>
#include <string.h>

#define LATUS_INSULAE    DXII
#define LATUS_FENESTRAE  576

interior OrbisInsula*
_insulam_parare (
      Piscina*  piscina,
          s64   semen,
    OrbisAqua** aqua)
{
    OrbisMundus  m = orbis_mundus(semen);
    OrbisInsula* o;

    m.formula.insulae_latus  = LATUS_INSULAE;
    o                        = orbis_insulam_creare(piscina, &m,
        LATUS_FENESTRAE);
    si (!o)
    {
        redde NIHIL;
    }
    m.campus  = &o->campus;
    *aqua     = orbis_aquam_computare(piscina, &m, o->campus.x0,
        o->campus.z0, LATUS_FENESTRAE);
    redde *aqua ? o : NIHIL;
}

/* libra aquae in puncto a medio loci per 's' secundum cursum */
interior f32
_libra (
           constans OrbisAqua* a,
    constans OrbisInsulaLocus* l,
                          f32  s)
{
    s32 c_x = (s32)((l->x + l->cursus_x * s) / (f32)ORBIS_CELLA
        - (f32)a->x0);
    s32 c_z = (s32)((l->z + l->cursus_z * s) / (f32)ORBIS_CELLA
        - (f32)a->z0);

    redde (f32)a->aqua[c_z * a->latus + c_x] / (f32)FIXUS_UNUM;
}

interior vacuum
_insulam_scrutari (
    CredoContextus* c,
               s64  semen)
{
           OrbisAqua* a = NIHIL;
         OrbisInsula* o = _insulam_parare(c->piscina, semen, &a);
    OrbisInsulaLocus  loca[ORBIS_INSULAE_LOCA_MAXIMA];
                 s32  numeri[ORBIS_LOCORUM_GENERA];
                 s32  extra     = ZEPHYRUM;
                 s32  obliqui   = ZEPHYRUM;
                 s32  sursum    = ZEPHYRUM;
                 s32  conferti  = ZEPHYRUM;
                 s32  n;
                 s32  i;
                 s32  j;

    CREDO_NECESSE(o != NIHIL);
    memset(numeri, ZEPHYRUM, magnitudo(numeri));
    n = orbis_insulae_loca_schisti(o, a, loca,
        ORBIS_INSULAE_LOCA_MAXIMA);
    per (i = ZEPHYRUM; i < n; i++)
    {
        constans OrbisInsulaLocus* l = &loca[i];
                              f32  unitas = l->cursus_x * l->cursus_x
                                  + l->cursus_z * l->cursus_z;
                              f32 x;
                              f32 z;

        numeri[l->genus]++;
        extra += orbis_insulae_saxum_in(o, l->x, l->z)
            == ORBIS_SAXUM_SCHISTUS ? ZEPHYRUM : I;
        obliqui += unitas > 0.999f && unitas < 1.001f ? ZEPHYRUM : I;
        si (l->genus == ORBIS_LOCUS_CATARACTA)
        {
            /* aqua secundum cursum descendit, tanta altitudine */
            sursum += _libra(a, l, l->longitudo * -0.5f)
                > _libra(a, l, l->longitudo * 0.5f) ? ZEPHYRUM : I;
            sursum += l->altitudo >= 6.0f && l->area > ZEPHYRUM
                ? ZEPHYRUM : I;
        }
        alioquin
        {
            /* secundum strata, ut petra ipsa */
            obliqui += orbis_insulae_cursus_in(o, l->x, l->z, &x, &z)
                && x * l->cursus_x + z * l->cursus_z > 0.999f
                ? ZEPHYRUM : I;
        }
        per (j = ZEPHYRUM; j < i; j++)
        {
            f32 d_x = l->x - loca[j].x;
            f32 d_z = l->z - loca[j].z;

            conferti += d_x * d_x + d_z * d_z < 32.0f * 32.0f ? I
                : ZEPHYRUM;
        }
    }
    CREDO_MAIOR_AUT_AEQUALIS_S32(numeri[ORBIS_LOCUS_CATARACTA], II);
    CREDO_MAIOR_AUT_AEQUALIS_S32(numeri[ORBIS_LOCUS_PINNAE], XII);
    CREDO_MAIOR_AUT_AEQUALIS_S32(numeri[ORBIS_LOCUS_IUGUM], X);
    /* capacitas ampla: nulla forma tacite omittitur */
    CREDO_MINOR_S32(n, ORBIS_INSULAE_LOCA_MAXIMA);
    CREDO_AEQUALIS_S32(extra, ZEPHYRUM);
    CREDO_AEQUALIS_S32(obliqui, ZEPHYRUM);
    CREDO_AEQUALIS_S32(sursum, ZEPHYRUM);
    CREDO_AEQUALIS_S32(conferti, ZEPHYRUM);
}

interior vacuum
_sectio_loca (
    CredoContextus* c)
{
    CREDO_GRADUS("semen I");
    _insulam_scrutari(c, I);
    CREDO_GRADUS("semen II");
    _insulam_scrutari(c, II);
    CREDO_GRADUS("semen VII");
    _insulam_scrutari(c, VII);
}

/* saxum, siccitas, solum imum, crista et vallis cuiusque formae */
interior vacuum
_montes_scrutari (
    CredoContextus* c,
               s64  semen)
{
           OrbisAqua* a = NIHIL;
         OrbisInsula* o = _insulam_parare(c->piscina, semen, &a);
    OrbisInsulaLocus  loca[ORBIS_INSULAE_LOCA_MAXIMA];
                 s32  numeri[ORBIS_LOCORUM_GENERA];
                 s32  pravi     = ZEPHYRUM;
                 s32  humiles   = ZEPHYRUM;
                 s32  conferti  = ZEPHYRUM;
                 s32  aversi    = ZEPHYRUM;
                 s32  n;
                 s32  i;
                 s32  j;

    CREDO_NECESSE(o != NIHIL);
    memset(numeri, ZEPHYRUM, magnitudo(numeri));
    n = orbis_insulae_loca_graniti(o, a, loca, ZEPHYRUM,
        ORBIS_INSULAE_LOCA_MAXIMA);
    per (i = ZEPHYRUM; i < n; i++)
    {
        constans OrbisInsulaLocus* l = &loca[i];
                              s32  c_x = (s32)(l->x
                                  / (f32)ORBIS_CELLA - (f32)a->x0);
                              s32 c_z = (s32)(l->z
                                  / (f32)ORBIS_CELLA - (f32)a->z0);
                              s32 k   = c_z * a->latus + c_x;
                              f32 hic = (f32)a->altitudo[k]
                                  / (f32)FIXUS_UNUM;

        numeri[l->genus]++;
        pravi += (s32)o->saxum[k] == (l->genus == ORBIS_LOCUS_STRUES
                ? ORBIS_SAXUM_FUNDUS : ORBIS_SAXUM_GRANITUM)
            && a->lacus[k] == ZEPHYRUM ? ZEPHYRUM : I;
        /* forma supra solum medium eminet, etiam pede in imo stante */
        humiles += l->imum <= hic && l->imum + l->altitudo
            > hic + 9.0f ? ZEPHYRUM : I;
        si (l->genus == ORBIS_LOCUS_DIMIDIUS)
        {
            s32 s;
            b32 infra = FALSUM;

            /* planum ad vallem: secundum cursum terra alte descendit */
            per (s = I; s <= XI; s++)
            {
                infra = infra || _libra(a, l, (f32)(s * ORBIS_CELLA))
                    < hic - 60.0f;
            }
            aversi += infra ? ZEPHYRUM : I;
        }
        per (j = ZEPHYRUM; j < i; j++)
        {
            f32 d_x = l->x - loca[j].x;
            f32 d_z = l->z - loca[j].z;

            conferti += d_x * d_x + d_z * d_z < 190.0f * 190.0f ? I
                : ZEPHYRUM;
        }
    }
    CREDO_MAIOR_AUT_AEQUALIS_S32(numeri[ORBIS_LOCUS_ACUS], III);
    CREDO_MAIOR_AUT_AEQUALIS_S32(numeri[ORBIS_LOCUS_DIMIDIUS], III);
    CREDO_MAIOR_AUT_AEQUALIS_S32(numeri[ORBIS_LOCUS_THOLUS], III);
    CREDO_MAIOR_AUT_AEQUALIS_S32(numeri[ORBIS_LOCUS_STRUES], XV);
    CREDO_MINOR_S32(n, ORBIS_INSULAE_LOCA_MAXIMA);
    CREDO_AEQUALIS_S32(pravi, ZEPHYRUM);
    CREDO_AEQUALIS_S32(humiles, ZEPHYRUM);
    CREDO_AEQUALIS_S32(aversi, ZEPHYRUM);
    CREDO_AEQUALIS_S32(conferti, ZEPHYRUM);
}

interior vacuum
_sectio_montes (
    CredoContextus* c)
{
    CREDO_GRADUS("semen I");
    _montes_scrutari(c, I);
    CREDO_GRADUS("semen II");
    _montes_scrutari(c, II);
    CREDO_GRADUS("semen VII");
    _montes_scrutari(c, VII);
}

/* sinus: in crista, distans, et post fossam lacus ad libram dictam
 * stat, intra sinum totus, fundo sub aqua vadoso */
interior vacuum
_circos_scrutari (
    CredoContextus* c,
               s64  semen)
{
         OrbisMundus  mundus  = orbis_mundus(semen);
           OrbisAqua* a       = NIHIL;
           OrbisAqua* b;
         OrbisInsula* o = _insulam_parare(c->piscina, semen, &a);
    OrbisInsulaLocus  loca[ORBIS_INSULAE_LOCA_MAXIMA];
                 s32  pravi     = ZEPHYRUM;
                 s32  effusi    = ZEPHYRUM;
                 s32  depressi  = ZEPHYRUM;
                 s32  conferti  = ZEPHYRUM;
                 s32  n;
                 s32  summa;
                 s32  i;
                 s32  j;

    CREDO_NECESSE(o != NIHIL);
    n = orbis_insulae_loca_circorum(o, a, loca,
        ORBIS_INSULAE_LOCA_MAXIMA);
    CREDO_MAIOR_AUT_AEQUALIS_S32(n, II);
    orbis_insulae_circos_fodere(o, loca, n);
    mundus.formula.insulae_latus  = LATUS_INSULAE;
    mundus.campus                 = &o->campus;
    b = orbis_aquam_computare(c->piscina, &mundus, a->x0, a->z0,
        a->latus);
    CREDO_NECESSE(b != NIHIL);
    per (i = ZEPHYRUM; i < n; i++)
    {
        constans OrbisInsulaLocus* l   = &loca[i];
                              s32  c_x = (s32)floor((f64)l->x
                                  / (f64)ORBIS_CELLA) - a->x0;
                              s32 c_z = (s32)floor((f64)l->z
                                  / (f64)ORBIS_CELLA) - a->z0;
                              s32 k   = c_z * a->latus + c_x;
                              f32 d   = (f32)b->aqua[k]
                                  / (f32)FIXUS_UNUM - l->imum;

        pravi += l->genus == ORBIS_LOCUS_CIRCUS
            && (s32)o->saxum[k] == ORBIS_SAXUM_GRANITUM
            && b->lacus[k] > ZEPHYRUM && d > -0.05f && d < 0.05f
            && b->aqua[k] - b->altitudo[k] > VII * FIXUS_UNUM
            ? ZEPHYRUM : I;
        per (j = ZEPHYRUM; j < b->latus * b->latus; j++)
        {
            s32 d_x = j % b->latus - c_x;
            s32 d_z = j / b->latus - c_z;

            effusi += b->lacus[j] == b->lacus[k] && d_x * d_x + d_z
                * d_z > XLII ? I : ZEPHYRUM;
        }
        /* murus a tergo solum latum celat: crista supra id */
        depressi += _libra(b, l, -96.0f) < l->imum + l->altitudo * 0.6f
            ? ZEPHYRUM : I;
    }
    CREDO_AEQUALIS_S32(pravi, ZEPHYRUM);
    CREDO_AEQUALIS_S32(effusi, ZEPHYRUM);
    CREDO_AEQUALIS_S32(depressi, ZEPHYRUM);

    /* moles ceterae: circi primi manent, novae ab eis distant */
    summa = orbis_insulae_loca_graniti(o, b, loca, n,
        ORBIS_INSULAE_LOCA_MAXIMA);
    CREDO_MAIOR_S32(summa, n + XX);
    CREDO_MINOR_S32(summa, ORBIS_INSULAE_LOCA_MAXIMA);
    per (i = n; i < summa; i++)
    {
        per (j = ZEPHYRUM; j < n; j++)
        {
            f32 d_x = loca[i].x - loca[j].x;
            f32 d_z = loca[i].z - loca[j].z;

            conferti += d_x * d_x + d_z * d_z < 190.0f * 190.0f
                || loca[i].genus == ORBIS_LOCUS_CIRCUS ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_S32(conferti, ZEPHYRUM);
}

interior vacuum
_sectio_circi (
    CredoContextus* c)
{
    CREDO_GRADUS("semen I");
    _circos_scrutari(c, I);
    CREDO_GRADUS("semen II");
    _circos_scrutari(c, II);
    CREDO_GRADUS("semen VII");
    _circos_scrutari(c, VII);
}

interior vacuum
_sectio_constantia (
    CredoContextus* c)
{
           OrbisAqua* a = NIHIL;
         OrbisInsula* o = _insulam_parare(c->piscina, I, &a);
    OrbisInsulaLocus  prima[ORBIS_INSULAE_LOCA_MAXIMA];
    OrbisInsulaLocus  altera[ORBIS_INSULAE_LOCA_MAXIMA];
           OrbisAqua  aliena;
                 s32  n;

    CREDO_NECESSE(o != NIHIL);
    memset(prima, ZEPHYRUM, magnitudo(prima));
    memset(altera, ZEPHYRUM, magnitudo(altera));
    n = orbis_insulae_loca_schisti(o, a, prima,
        ORBIS_INSULAE_LOCA_MAXIMA);
    CREDO_AEQUALIS_S32(orbis_insulae_loca_schisti(o, a, altera,
        ORBIS_INSULAE_LOCA_MAXIMA), n);
    CREDO_VERUM(memcmp(prima, altera, magnitudo(prima)) == ZEPHYRUM);
    /* capacitas parva: initium idem, nihil ultra */
    memset(altera, ZEPHYRUM, magnitudo(altera));
    CREDO_AEQUALIS_S32(orbis_insulae_loca_schisti(o, a, altera, III),
        III);
    CREDO_VERUM(memcmp(prima, altera, III * magnitudo(prima[0]))
        == ZEPHYRUM);
    CREDO_AEQUALIS_I32(altera[III].semen, ZEPHYRUM);
    /* argumenta prava */
    CREDO_AEQUALIS_S32(orbis_insulae_loca_schisti(NIHIL, a, prima, X),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32(orbis_insulae_loca_schisti(o, NIHIL, prima, X),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32(orbis_insulae_loca_schisti(o, a, NIHIL, X),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32(orbis_insulae_loca_schisti(o, a, prima,
        ZEPHYRUM), ZEPHYRUM);
    aliena     = *a;
    aliena.x0  += I;
    CREDO_AEQUALIS_S32(orbis_insulae_loca_schisti(o, &aliena, prima, X),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32(orbis_insulae_loca_graniti(o, &aliena, prima,
        ZEPHYRUM, X), ZEPHYRUM);
    CREDO_AEQUALIS_S32(orbis_insulae_loca_graniti(NIHIL, a, prima,
        ZEPHYRUM, X),
        ZEPHYRUM);
    CREDO_VERUM(orbis_loci_titulus(ORBIS_LOCUS_IUGUM) != NIHIL);
    CREDO_VERUM(orbis_loci_titulus(ORBIS_LOCORUM_GENERA) == NIHIL);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "loca", _sectio_loca, NIHIL, NIHIL, NIHIL, NIHIL },
    { "montes", _sectio_montes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "circi", _sectio_circi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "constantia", _sectio_constantia, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("orbis_insulae_loca", SECTIONES);
}
