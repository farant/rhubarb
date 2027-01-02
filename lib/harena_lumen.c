/* harena_lumen.c - vide harena_lumen.h */

#include "harena_lumen.h"
#include "focus_electio.h"
#include "lux_cellae.h"
#include "lux_memoria.h"
#include "lux_resultans.h"
#include "statua_lucens.h"
#include "statua_structor.h"
#include <math.h>
#include <string.h>

#define LATUS          HARENA_HYPOGEUM_LATUS
#define MARGO          3.0f      /* ultra cubiculum */
#define IMUM           (-1.6f)
#define TECTUM         3.0f
#define SUMMUM         3.2f
#define MURI_SUMMUM    1.5f      /* quod pingitur */
#define CELLA          0.25f
#define CELLAE_PLURIMAE 240000.0f
#define SPATIUM        0.75f
#define SPATIUM_PER_CELLAM 3.0f
#define LOCATAE        1024u
#define STATUAE        512u      /* potentia II */
#define CANDIDATI      96
#define CONIUNCTI      0.8f      /* fontes propiores unus sunt */
#define PROCUL         20.0f     /* fontes a persona */
#define ORA            3.0f
#define CONSPECTUS     13.0f
#define LUX_SUMMA      6.5f
#define FLAMMA         0.12f
#define INITIUM_CURSUS IV        /* lux nova statim plena */
#define PORTAE_FINIS   0.8f

/* quid cellas mutet */
nomen structura {
    i64 semen;
    s32 profunditas;
    i32 visa;
    b32 porta;
    b32 trochlea;
    f32 minimum[II];
    f32 maximum[II];
} Locus;

nomen structura {
    constans StatuaLocata* locatae;
                      i32  numerus;
                  LuxArca  arca;
} LumenIngressus;

nomen structura {
    constans Statua* statua;
         StatuaFons  fontes[STATUA_LUCENS_FONTES];
                i32  numerus;
} StatuaLecta;

structura HarenaLumen {
                 Piscina* propria;
                Opifices* opifices;
                 Pictrix* pictrix;
                Opifices* nostri;
            LuxResultans* machina;
         OpificisTessera  opus;
           StatuaLocatae* index;         /* cellarum struendarum */
          LumenIngressus  ingressus;
            LuxReticulum  petitum;       /* reticulum operis */
                   Locus  locus_petitus;
                   Locus  locus;         /* cuius lux valet */
                     b32  paratum;
                     b32  recens;
                  Statua* murus;         /* super murum, longitudo x */
                  Statua* tectum;
      StereometriaMatrix  quies;
             StatuaLecta  lectae[STATUAE];
                     b32  accensum;
                     f32  claritas;
     HarenaLuminisNumeri  numeri;
      StatuaPictrixFocus  priores[CANDIDATI];     /* quadri prioris */
                     b32  priores_integri[CANDIDATI];
                     i32  priorum;
};


/* ==================================================
 * Creatio
 * ================================================== */

interior Statua*
_capsam (
    Piscina* piscina,
        f32  y,
        f32  latitudo,
        f32  altitudo,
        f32  profunditas)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  m;

    si (!s)
    {
        redde NIHIL;
    }
    m = statua_structor_materia(s, 96.0f, 98.0f, 108.0f, FALSUM);
    statua_structor_capsa(s, m, stereometria_vector(0.0f, y, 0.0f),
        stereometria_vector(latitudo, altitudo, profunditas));
    redde statua_structor_finire(s);
}

HarenaLumen*
harena_lumen_creare (
    Piscina* piscina,
    Pictrix* pictrix,
   Opifices* opifices)
{
    HarenaLumen* l;

    si (!piscina || !pictrix)
    {
        redde NIHIL;
    }
    l = (HarenaLumen*)piscina_allocare_ordinatum(piscina,
        magnitudo(*l), VIII);
    si (!l)
    {
        redde NIHIL;
    }
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->claritas  = 0.25f;
    l->accensum  = VERUM;
    l->quies     = stereometria_identitas();
    l->propria   = piscina_generare_dynamicum("harena lumen", LXIV * M);
    si (!l->propria)
    {
        redde NIHIL;
    }
    l->nostri    = opifices ? NIHIL : opifices_creare(ZEPHYRUM,
        l->propria);
    l->opifices  = opifices ? opifices : l->nostri;
    l->pictrix   = pictrix;
    l->machina   = lux_resultantem_creare(l->propria, pictrix);
    l->index     = statua_locatae_creare(l->propria, LOCATAE);
    l->murus     = _capsam(l->propria, MURI_SUMMUM, LATUS + 1.0f,
        TECTUM - MURI_SUMMUM, HARENA_HYPOGEUM_MURUS);
    l->tectum    = _capsam(l->propria, TECTUM, 64.0f, 1.0f, 64.0f);
    si (   !l->opifices || !l->machina || !l->index || !l->murus
        || !l->tectum)
    {
        harena_lumen_destruere(l);
        redde NIHIL;
    }
    redde l;
}

vacuum
harena_lumen_restituere (
    HarenaLumen* l)
{
    si (!l || !l->pictrix)
    {
        redde;
    }
    (vacuum)lux_resultantem_restituere(l->machina);
    l->paratum = FALSUM;
    /* locus nullus: accendere eundem iterum petit */
    memset(&l->locus, 0xFF, magnitudo(l->locus));
}

vacuum
harena_lumen_destruere (
    HarenaLumen* l)
{
    si (!l || !l->propria)
    {
        redde;
    }
    si (l->opus)
    {
        (vacuum)opifices_exspectare(l->opifices, l->opus, ZEPHYRUM);
        opifices_abicere(l->opifices, l->opus);
        l->opus = ZEPHYRUM;
    }
    lux_resultantem_destruere(l->machina);
    opifices_destruere(l->nostri);
    piscina_destruere(l->propria);
    l->propria = NIHIL;
}

vacuum
harena_lumen_mores_ponere (
    HarenaLumen* l,
            b32  accensum,
            f32  claritas)
{
    l->accensum  = accensum;
    l->claritas  = claritas < 0.0f ? 0.0f : claritas > 1.0f ? 1.0f
        : claritas;
}

constans HarenaLuminisNumeri*
harena_lumen_numeri (
    constans HarenaLumen* l)
{
    redde &l->numeri;
}


/* ==================================================
 * Cellae
 * ================================================== */

/* cubicula muris absentibus coniuncta: aula una */
interior vacuum
_aulam_metiri (
    constans HarenaHypogeum* h,
                        s32  cubiculum,
                      Locus* locus)
{
    i32 nota    = (i32)I << cubiculum;
    b32 crevit  = VERUM;
    s32 k;
    i32 j;
    b32 primum  = VERUM;

    dum (crevit)
    {
        crevit = FALSUM;
        per (j = ZEPHYRUM; j < HARENA_HYPOGEUM_MURI; j++)
        {
            HarenaMurus m = harena_hypogeum_murus(h, j);
                    i32 a;
                    i32 b;

            si (   !m.adest || !m.amplum || m.a < ZEPHYRUM
                || m.b < ZEPHYRUM)
            {
                perge;
            }
            a = (nota >> m.a) & I;
            b = (nota >> m.b) & I;
            si (a != b)
            {
                nota    |= ((i32)I << m.a) | ((i32)I << m.b);
                crevit  = VERUM;
            }
        }
    }
    per (k = ZEPHYRUM; k < h->solum.cubiculorum; k++)
    {
        f32 medium[II];

        si (!((nota >> k) & I))
        {
            perge;
        }
        harena_hypogeum_medium(h, k, &medium[ZEPHYRUM], &medium[I]);
        per (j = ZEPHYRUM; j < II; j++)
        {
            f32 a = medium[j] - LATUS * 0.5f - MARGO;
            f32 b = medium[j] + LATUS * 0.5f + MARGO;

            locus->minimum[j]  = primum || a < locus->minimum[j] ? a
                : locus->minimum[j];
            locus->maximum[j]  = primum || b > locus->maximum[j] ? b
                : locus->maximum[j];
        }
        primum = FALSUM;
    }
}

interior vacuum
_locum_legere (
    constans HarenaHypogeum* h,
                      Locus* locus)
{
    s32 k;

    memset(locus, ZEPHYRUM, magnitudo(*locus));
    locus->semen        = h->semen;
    locus->profunditas  = h->solum.profunditas;
    locus->porta        = h->porta && h->portae_tempus > PORTAE_FINIS;
    locus->trochlea     = h->trochlea;
    per (k = ZEPHYRUM; k < h->solum.cubiculorum; k++)
    {
        locus->visa |= harena_hypogeum_patet(h, k) ? (i32)I << k
            : ZEPHYRUM;
    }
    _aulam_metiri(h, h->cubiculum, locus);
}

/* OPUS (opifices.h) */
interior vacuum*
_opus (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans LumenIngressus* q = (constans LumenIngressus*)ingressus;

    (vacuum)contextus;
    redde lux_cellas_struere(piscina, q->locatae, q->numerus, &q->arca);
}

interior vacuum
_locare (
                 HarenaLumen* l,
             constans Statua* statua,
                         f32  x,
                         f32  z,
                         b32  secundum_x)
{
    StatuaLocata q;

    memset(&q, ZEPHYRUM, magnitudo(q));
    q.statua    = statua;
    q.matrices  = &l->quies;
    q.locatio   = stereometria_multiplicare(stereometria_translatio(
        stereometria_vector(x, 0.0f, z)), stereometria_rotatio_y(
        secundum_x ? 0.0f : 1.5707963f));
    (vacuum)statua_locatae_addere(l->index, &q);
}

interior vacuum
_petere (
              HarenaLumen* l,
    HarenaHypogeumPictura* pictura,
  constans HarenaHypogeum* h,
           constans Locus* locus)
{
    LuxArca* arca = &l->ingressus.arca;
        f32  spatia[III];
        f32  minimum[III];
        f32  maximum[III];
        i32  k;

    statua_locatae_vacare(l->index);
    harena_hypogeum_fixa_locare(pictura, l->index);
    per (k = ZEPHYRUM; k < HARENA_HYPOGEUM_MURI; k++)
    {
        HarenaMurus m = harena_hypogeum_murus(h, k);

        si (m.adest && !m.amplum)
        {
            _locare(l, l->murus, m.x, m.z, m.secundum_x);
        }
    }
    _locare(l, l->tectum, 0.0f, 0.0f, VERUM);
    memset(arca, ZEPHYRUM, magnitudo(*arca));
    minimum[ZEPHYRUM]  = locus->minimum[ZEPHYRUM];
    minimum[I]         = IMUM;
    minimum[II]        = locus->minimum[I];
    maximum[ZEPHYRUM]  = locus->maximum[ZEPHYRUM];
    maximum[I]         = SUMMUM;
    maximum[II]        = locus->maximum[I];
    per (k = ZEPHYRUM; k < III; k++)
    {
        spatia[k]         = maximum[k] - minimum[k];
        arca->minimum[k]  = minimum[k];
        arca->maximum[k]  = maximum[k];
        arca->intimum[k]  = (minimum[k] + maximum[k]) * 0.5f;
        arca->cortex[k]   = 0.1f;
    }
    /* sub tecto supra omnia: ibi certe aer est */
    arca->intimum[ZEPHYRUM]  += 1.1f;
    arca->intimum[I]         = TECTUM - 0.4f;
    arca->intimum[II]        += 1.1f;
    arca->latus = (f32)pow((f64)(spatia[ZEPHYRUM] * spatia[I]
        * spatia[II] / CELLAE_PLURIMAE), 1.0 / 3.0);
    arca->latus  = arca->latus > CELLA ? arca->latus : CELLA;
    maximum[I]   = TECTUM;
    lux_reticulum_ponere(minimum, maximum, arca->latus
        * SPATIUM_PER_CELLAM > SPATIUM ? arca->latus
        * SPATIUM_PER_CELLAM : SPATIUM, &l->petitum);
    l->ingressus.locatae = statua_locatae_omnes(l->index,
        &l->ingressus.numerus);
    l->locus_petitus  = *locus;
    l->opus           = opifices_mittere(l->opifices, _opus,
        &l->ingressus, magnitudo(l->ingressus), M * M);
}

interior vacuum
_curare (
    HarenaLumen* l)
{
       vacuum* exitus   = NIHIL;
      Piscina* piscina  = NIHIL;
    LuxCellae* c;

    si (   !l->opus
        || !opifices_metere(l->opifices, l->opus, &exitus, &piscina))
    {
        redde;
    }
    l->opus   = ZEPHYRUM;
    l->locus  = l->locus_petitus;
    c         = (LuxCellae*)exitus;
    si (c)
    {
        l->recens = !(l->paratum && lux_resultantis_cellas_mutare(
            l->machina, c, &l->petitum));
        l->paratum = !l->recens || lux_resultantis_locum_ponere(
            l->machina, c, &l->petitum);
        l->numeri.cellarum      = c->numeri[ZEPHYRUM] * c->numeri[I]
            * c->numeri[II];
        l->numeri.cella         = c->latus;
        l->numeri.explorantium  = l->petitum.numeri[ZEPHYRUM]
            * l->petitum.numeri[I] * l->petitum.numeri[II];
        l->numeri.structurae++;
    }
    alioquin
    {
        l->paratum = FALSUM;
    }
    si (piscina)
    {
        piscina_destruere(piscina);
    }
}


/* ==================================================
 * Foci
 * ================================================== */

/* NIHIL: tabula plena */
interior constans StatuaLecta*
_lectam (
        HarenaLumen* l,
    constans Statua* statua)
{
    memoriae_index k = ((memoriae_index)statua >> IV) * 31u;
               i32 n;

    per (n = ZEPHYRUM; n < STATUAE; n++, k++)
    {
        StatuaLecta* s = &l->lectae[k & (STATUAE - I)];

        si (s->statua == statua)
        {
            redde s;
        }
        si (!s->statua)
        {
            s->statua   = statua;
            s->numerus  = statua_lucens_legere(statua, s->fontes);
            redde s;
        }
    }
    redde NIHIL;
}

/* fontes vicini iunguntur: flammae multae unus focus sunt */
interior i32
_colligere (
               HarenaLumen* l,
    constans StatuaLocatae* index,
              constans f32* locus,
        StatuaPictrixFocus* candidati)
{
                      i32  omnes  = ZEPHYRUM;
    constans StatuaLocata* q      = statua_locatae_omnes(index, &omnes);
                      i32  n      = ZEPHYRUM;
                      i32  k;
                      i32  j;
                      i32  i;

    l->numeri.fontes = ZEPHYRUM;
    per (k = ZEPHYRUM; k < omnes; k++)
    {
        constans StatuaLecta* s = q[k].statua ? _lectam(l, q[k].statua)
            : NIHIL;

        per (j = ZEPHYRUM; s && j < s->numerus; j++)
        {
            StatuaPictrixFocus f;
                           f32 x;
                           f32 z;
                           f32 via;

            si (!statua_lucens_focus(&s->fontes[j], &q[k], &f))
            {
                perge;
            }
            x = f.locus[ZEPHYRUM] - locus[ZEPHYRUM];
            z = f.locus[II] - locus[II];
            si (x * x + z * z > PROCUL * PROCUL)
            {
                perge;
            }
            /* procul, extra picturam, leniter accenditur */
            via = (PROCUL - (f32)sqrt((f64)(x * x + z * z))) / ORA;
            per (i = ZEPHYRUM; i < III && via < 1.0f; i++)
            {
                f.lux[i] *= via;
            }
            l->numeri.fontes++;
            per (i = ZEPHYRUM; i < n; i++)
            {
                f32 u = candidati[i].locus[ZEPHYRUM]
                    - f.locus[ZEPHYRUM];
                f32 v = candidati[i].locus[I] - f.locus[I];
                f32 w = candidati[i].locus[II] - f.locus[II];

                si (u * u + v * v + w * w < CONIUNCTI * CONIUNCTI)
                {
                    frange;
                }
            }
            si (i < n)
            {
                f32 maximus = 0.0f;
                i32 c;

                per (c = ZEPHYRUM; c < III; c++)
                {
                    candidati[i].lux[c] += f.lux[c];
                    maximus = candidati[i].lux[c] > maximus
                        ? candidati[i].lux[c] : maximus;
                }
                per (c = ZEPHYRUM; c < III && maximus > LUX_SUMMA; c++)
                {
                    candidati[i].lux[c] *= LUX_SUMMA / maximus;
                }
                candidati[i].radius = f.radius > candidati[i].radius
                    ? f.radius : candidati[i].radius;
            }
            alioquin si (n < CANDIDATI)
            {
                candidati[n++] = f;
            }
        }
    }
    redde n;
}

/* lucerna in conspectu quae integra lucebat et iam non, aut contra:
 * quod videtur ut umbrae salientes. ZEPHYRUM esse debet */
interior vacuum
_mutationes_numerare (
                     HarenaLumen* l,
     constans StatuaPictrixFocus* candidati,
                             i32  numerus,
     constans StatuaPictrixFocus* electi,
                    constans i32* indices,
                             i32  electorum,
                    constans f32* locus)
{
    b32 integri[CANDIDATI];
    i32 k;
    i32 j;

    memset(integri, ZEPHYRUM, magnitudo(integri));
    per (k = ZEPHYRUM; k < electorum; k++)
    {
        integri[indices[k]] = electi[k].lux[I]
            >= candidati[indices[k]].lux[I];
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 x = candidati[k].locus[ZEPHYRUM] - locus[ZEPHYRUM];
        f32 z = candidati[k].locus[II] - locus[II];

        si (x * x + z * z >= CONSPECTUS * CONSPECTUS)
        {
            perge;
        }
        per (j = ZEPHYRUM; j < l->priorum; j++)
        {
            si (memcmp(l->priores[j].locus, candidati[k].locus,
                magnitudo(candidati[k].locus)) == ZEPHYRUM)
            {
                l->numeri.mutationes += l->priores_integri[j]
                    != integri[k] ? I : ZEPHYRUM;
                frange;
            }
        }
    }
    memcpy(l->priores, candidati, numerus * magnitudo(*candidati));
    memcpy(l->priores_integri, integri, magnitudo(integri));
    l->priorum = numerus;
}

/* calida flamma est et micat; frigida (crystallus) quiescit. Focus
 * loco stat: umbrae rerum fixarum manent */
interior vacuum
_micare (
    StatuaPictrixFocus* f,
                   f32  mundi)
{
    f32 locus[III];
    i32 semen = (i32)(s32)floor((f64)(f->locus[ZEPHYRUM] / 3.0f)) * 31u
        + (i32)(s32)floor((f64)(f->locus[II] / 3.0f)) * 17u;

    f->semidiametrum = FLAMMA;
    si (f->lux[ZEPHYRUM] < 1.4f * f->lux[II])
    {
        redde;
    }
    memcpy(locus, f->locus, magnitudo(locus));
    focus_micare(f, FOCUS_TAEDA, semen, (f64)mundi);
    memcpy(f->locus, locus, magnitudo(locus));
}

b32
harena_lumen_accendere (
                  HarenaLumen* l,
        HarenaHypogeumPictura* pictura,
      constans HarenaHypogeum* h,
       constans StatuaLocatae* index,
                 constans f32* locus,
                          f32  mundi,
             StatuaPictrixLux* lux)
{
    StatuaPictrixFocus candidati[CANDIDATI];
                 Locus praesens;
            LuxPetitio petitio;
            LuxColores colores;
                   i32 indices[STATUA_PICTRIX_FOCI_MAXIMI];
                   i32 numerus;
                   i32 k;
                   i32 cursus;

    si (!l || !pictura || !h || !index || !locus || !lux)
    {
        redde FALSUM;
    }
    _curare(l);
    si (!l->accensum || h->cubiculum < ZEPHYRUM)
    {
        redde FALSUM;
    }
    _locum_legere(h, &praesens);
    si (   !l->opus && (l->numeri.structurae == ZEPHYRUM
        || memcmp(&praesens, &l->locus, magnitudo(praesens))
            != ZEPHYRUM))
    {
        _petere(l, pictura, h, &praesens);
        _curare(l);
    }
    numerus = _colligere(l, index, locus, candidati);
    lux->foci_numerus = focus_eligere(candidati, numerus, locus,
        STATUA_PICTRIX_FOCI_MAXIMI, lux->foci, indices);
    _mutationes_numerare(l, candidati, numerus, lux->foci, indices,
        lux->foci_numerus, locus);
    lux->foci_densi   = VERUM;
    l->numeri.electi  = lux->foci_numerus;
    memset(&petitio, ZEPHYRUM, magnitudo(petitio));
    memset(&colores, ZEPHYRUM, magnitudo(colores));
    per (k = ZEPHYRUM; k < lux->foci_numerus; k++)
    {
        _micare(&lux->foci[k], mundi);
        memcpy(petitio.foci[k].locus, lux->foci[k].locus,
            magnitudo(petitio.foci[k].locus));
        petitio.foci[k].radius = lux->foci[k].radius;
        memcpy(colores.foci[k], lux->foci[k].lux,
            magnitudo(colores.foci[k]));
    }
    petitio.focorum      = lux->foci_numerus;
    petitio.ad_solem[I]  = 1.0f;       /* sol nullus: tectum adest */
    per (k = ZEPHYRUM; k < III; k++)
    {
        lux->sol[k]     *= 0.18f + 0.5f * l->claritas;
        lux->caelum[k]  *= 0.3f + 0.65f * l->claritas;
        lux->humus[k]   *= 0.3f + 0.65f * l->claritas;
    }
    si (l->paratum)
    {
        cursus     = l->recens ? INITIUM_CURSUS : I;
        pictrix_horologium_incipere(l->pictrix, ZEPHYRUM);
        l->recens  = FALSUM;
        per (k = ZEPHYRUM; k < cursus && l->paratum; k++)
        {
            l->paratum = lux_resultantem_currere(l->machina, &petitio,
                &colores);
        }
        pictrix_horologium_finire(l->pictrix, ZEPHYRUM);
        si (l->paratum)
        {
            lux_resultantem_tradere(l->machina, 1.5f + 2.0f
                * l->claritas, lux);
        }
    }
    redde VERUM;
}
