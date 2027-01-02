/* motus_charta.c - vide motus_charta.h */

#include "postulata_posix.h"
#include "motus_charta.h"
#include "base64.h"
#include "imago_png.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define PLENUM        32767.0f
#define ABEST         (-32767 - I)
#define NUMERI        XII        /* per nodum: axes III, locus */
#define DENSUS        2.0f       /* longior: quadrum alterum */

interior vacuum
_textus (
            MotusCharta* c,
     constans character* t)
{
    c->fracta = !chorda_aedificator_appendere_literis(c->a, t)
        || c->fracta;
}

interior vacuum
_octeti (
         MotusCharta* c,
     constans vacuum* datum,
      memoriae_index  mensura)
{
    /* in piscina propria: textus codificatus semel copiatur */
    Piscina* p = piscina_generare_dynamicum("charta_b64", mensura * II
        + M);

    si (!p)
    {
        c->fracta = VERUM;
        redde;
    }
    _textus(c, "\"");
    c->fracta = (mensura && !chorda_aedificator_appendere_chorda(c->a,
        base64_codificare((constans i8*)datum, (i32)mensura, p)))
        || c->fracta;
    _textus(c, "\"");
    piscina_destruere(p);
}

interior vacuum
_literae (
            MotusCharta* c,
     constans character* t)
{
    _textus(c, "\"");
    c->fracta = !chorda_aedificator_appendere_literis_evasus_json(c->a,
        t) || c->fracta;
    _textus(c, "\"");
}

interior s16
_quantum (
    f32 v,
    f32 scala)
{
    f32 q = scala > 0.0f ? v * PLENUM / scala : 0.0f;

    q = q > PLENUM ? PLENUM : q < -PLENUM ? -PLENUM : q;
    redde (s16)(q < 0.0f ? q - 0.5f : q + 0.5f);
}

/* reticula: triangula sine indicibus, facilia paginae */
interior vacuum
_partem_scribere (
              MotusCharta* c,
      constans StatuaPars* pars,
                      i32  nodus,
                      b32  prima)
{
    constans Statua* s = c->sceletus->statua;
     memoriae_index  n = pars->indicum;
            Piscina* p = piscina_generare_dynamicum("charta_rete", n
                * XXXII + M);
                s16* loci;
                 s8* normales;
                f32* texturae;
                f32  scala = 0.0f;
     memoriae_index  k;
                i32  l;
          character  t[CXXVIII];

    loci = p ? (s16*)piscina_conari_allocare(p, n * IV
        * magnitudo(s16)) : NIHIL;
    normales = p ? (s8*)piscina_conari_allocare(p, n * IV) : NIHIL;
    texturae = p ? (f32*)piscina_conari_allocare(p, n * II
        * magnitudo(f32)) : NIHIL;
    si (!loci || !normales || !texturae)
    {
        c->fracta = VERUM;
        si (p)
        {
            piscina_destruere(p);
        }
        redde;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        memoriae_index v = s->indices[pars->index_primus + k];

        per (l = ZEPHYRUM; l < III; l++)
        {
            f32 x = (f32)fabs((f64)s->positiones[v * III + l]);

            scala = x > scala ? x : scala;
        }
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        memoriae_index v = s->indices[pars->index_primus + k];

        per (l = ZEPHYRUM; l < III; l++)
        {
            loci[k * IV + l] = _quantum(s->positiones[v * III + l],
                scala);
            normales[k * IV + l] = (s8)(_quantum(s->normales[v * III
                + l], 1.0f) / 258);
        }
        loci[k * IV + III]      = ZEPHYRUM;
        normales[k * IV + III]  = ZEPHYRUM;
        texturae[k * II]        = s->coordinatae[v * II];
        texturae[k * II + I]    = s->coordinatae[v * II + I];
    }
    snprintf(t, magnitudo(t), "%s{\"n\":%u,\"m\":%d,\"c\":%u,"
        "\"s\":%.7g,\"p\":", prima ? "" : ",", nodus, pars->materia
        < ZEPHYRUM ? (integer)s->materiarum : (integer)pars->materia,
        pars->indicum, (f64)scala);
    _textus(c, t);
    _octeti(c, loci, n * IV * magnitudo(s16));
    _textus(c, ",\"q\":");
    _octeti(c, normales, n * IV);
    _textus(c, ",\"u\":");
    _octeti(c, texturae, n * II * magnitudo(f32));
    _textus(c, "}");
    piscina_destruere(p);
}

interior vacuum
_materias_scribere (
    MotusCharta* c)
{
    constans Statua* s = c->sceletus->statua;
          character  t[CCLVI];
                i32  k;

    _textus(c, "],\"mats\":[");
    per (k = ZEPHYRUM; k < s->materiarum; k++)
    {
        constans StatuaMateria* m = &s->materiae[k];

        snprintf(t, magnitudo(t), "{\"c\":[%.4f,%.4f,%.4f],\"t\":%d,"
            "\"a\":%.3f,\"e\":%d,\"d\":%d},", (f64)m->color[ZEPHYRUM],
            (f64)m->color[I], (f64)m->color[II], m->textura,
            m->limen_alpha < 0.0f ? 0.0 : (f64)m->limen_alpha,
            m->emissiva ? I : ZEPHYRUM, m->bilateralis ? I : ZEPHYRUM);
        _textus(c, t);
    }
    _textus(c, "{\"c\":[1,1,1],\"t\":-1,\"a\":0,\"e\":0,\"d\":0}],"
        "\"tex\":[");
    per (k = ZEPHYRUM; k < s->texturarum; k++)
    {
           Piscina* p = piscina_generare_dynamicum("charta_png", M * M);
        PngFructus  f;

        si (!p)
        {
            c->fracta = VERUM;
            redde;
        }
        _textus(c, k ? "," : "");
        f = imago_png_codificare(&s->texturae[k], p);
        _octeti(c, f.datum, f.successus ? f.mensura : ZEPHYRUM);
        piscina_destruere(p);
    }
}

interior vacuum
_sceletum_scribere (
    MotusCharta* c)
{
    constans Sceletus* s = c->sceletus;
            character  t[CXXVIII];
                  b32  prima = VERUM;
                  i32  k;

    _textus(c, "],\"bones\":[");
    per (k = ZEPHYRUM; k < SCELETUS_IUNCTURAE; k++)
    {
        s32 a;
        s32 b;
        i32 latus;

        si (!sceletus_iuncturam_dare(s, k, &a, &b, &latus))
        {
            perge;
        }
        snprintf(t, magnitudo(t), "%s[%d,%d,%u]", prima ? "" : ",",
            c->index[a], c->index[b], latus);
        _textus(c, t);
        prima = FALSUM;
    }
    _textus(c, "],\"ends\":[");
    prima = VERUM;
    per (k = (i32)SCELETUS_MANUS; k <= (i32)SCELETUS_PES_DEXTER; k++)
    {
        si (   s->nodi[k] < ZEPHYRUM
            || (   k > (i32)SCELETUS_MANUS_DEXTRA
                && k < (i32)SCELETUS_PES))
        {
            perge;
        }
        snprintf(t, magnitudo(t), "%s[%d,%u]", prima ? "" : ",",
            c->index[s->nodi[k]], (k - (i32)SCELETUS_MANUS) % II);
        _textus(c, t);
        prima = FALSUM;
    }
    /* digiti: a talo in frontem pedis, in spatio nodi */
    _textus(c, "],\"toes\":[");
    prima = VERUM;
    per (k = ZEPHYRUM; k < SCELETUS_LATERA; k++)
    {
                       s32  n = s->nodi[SCELETUS_PES + k];
        StereometriaVector  f;
              constans f32* q;
                       f32  l;

        si (n < ZEPHYRUM)
        {
            perge;
        }
        q = s->quies[n].e;
        f = s->frontes[SCELETUS_PES + k];
        l = q[ZEPHYRUM] * q[ZEPHYRUM] + q[I] * q[I] + q[II] * q[II];
        l = l > 0.0f ? 0.1f * s->altitudo / l : 0.0f;
        snprintf(t, magnitudo(t), "%s[%d,%u,%.6g,%.6g,%.6g]", prima
            ? "" : ",", c->index[n], k, (f64)(f.x * l), (f64)(f.y * l),
            (f64)(f.z * l));
        _textus(c, t);
        prima = FALSUM;
    }
    /* positura mutanda: parens nodi quisque, axes ossis cuiusque */
    _textus(c, "],\"up\":[");
    prima = VERUM;
    per (k = ZEPHYRUM; k < s->statua->nodorum; k++)
    {
        s32 n;

        si (c->index[k] < ZEPHYRUM)
        {
            perge;
        }
        n = s->statua->nodi[k].parens;
        dum (n >= ZEPHYRUM && c->index[n] < ZEPHYRUM)
        {
            n = s->statua->nodi[n].parens;
        }
        snprintf(t, magnitudo(t), "%s%d", prima ? "" : ",",
            n < ZEPHYRUM ? -I : c->index[n]);
        _textus(c, t);
        prima = FALSUM;
    }
    _textus(c, "],\"axes\":[");
    per (k = ZEPHYRUM; k < (i32)SCELETI_OSSA; k++)
    {
        StereometriaVector f = s->frontes[k];
        StereometriaVector u = s->sursa[k];

        si (s->nodi[k] < ZEPHYRUM)
        {
            _textus(c, k ? ",null" : "null");
            perge;
        }
        snprintf(t, magnitudo(t),
            "%s[%d,%.5g,%.5g,%.5g,%.5g,%.5g,%.5g]",
            k ? "," : "", c->index[s->nodi[k]], (f64)f.x, (f64)f.y,
            (f64)f.z, (f64)u.x, (f64)u.y, (f64)u.z);
        _textus(c, t);
    }
    _textus(c, "],\"limits\":[");
    per (k = ZEPHYRUM; k < (i32)SCELETI_MENSURAE; k++)
    {
        constans SceletusFines* f = sceletus_fines(k);

        snprintf(t, magnitudo(t),
            "%s{\"n\":\"%s\",\"lo\":%.0f,\"hi\":%.0f,\"side\":%d}", k
            ? "," : "", f->titulus, (f64)f->minimum, (f64)f->maximum,
            f->lateris ? I : ZEPHYRUM);
        _textus(c, t);
    }
}

/* qui nodi in charta sint */
interior b32
_indicem_parare (
           MotusCharta* c,
    constans  Sceletus* sceletus,
               Piscina* piscina)
{
    constans Statua* s = sceletus->statua;
                i32  k;
                i32  j;

    memset(c, ZEPHYRUM, magnitudo(*c));
    c->piscina   = piscina;
    c->sceletus  = sceletus;
    c->a         = chorda_aedificator_creare(piscina,
        (memoriae_index)M * M);
    c->index = (s32*)piscina_conari_allocare(piscina,
        (memoriae_index)s->nodorum * magnitudo(s32));
    si (!c->a || !c->index)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < s->nodorum; k++)
    {
        b32 opus = s->nodi[k].rete >= ZEPHYRUM;

        per (j = ZEPHYRUM; j < (i32)SCELETI_OSSA; j++)
        {
            opus = opus || sceletus->nodi[j] == (s32)k;
        }
        c->index[k] = opus ? (s32)c->nodorum++ : -I;
    }
    redde VERUM;
}

b32
motus_chartam_incipere (
            MotusCharta* c,
      constans Sceletus* sceletus,
     constans character* titulus,
                Piscina* piscina)
{
    constans Statua* s = sceletus->statua;
          character  t[CXXVIII];
                b32  prima = VERUM;
                i32  k;
                i32  j;

    si (!_indicem_parare(c, sceletus, piscina))
    {
        redde FALSUM;
    }
    _textus(c, "{\"name\":");
    _literae(c, titulus);
    snprintf(t, magnitudo(t), ",\"height\":%.5g,\"nodes\":%u,"
        "\"meshes\":[", (f64)sceletus->altitudo, c->nodorum);
    _textus(c, t);
    per (k = ZEPHYRUM; k < s->nodorum; k++)
    {
        constans StatuaRete* r;

        si (s->nodi[k].rete < ZEPHYRUM)
        {
            perge;
        }
        r = &s->retia[s->nodi[k].rete];
        per (j = r->pars_prima; j < r->pars_prima + r->partium; j++)
        {
            si (s->partes[j].indicum)
            {
                _partem_scribere(c, &s->partes[j], (i32)c->index[k],
                    prima);
                prima = FALSUM;
            }
        }
    }
    _materias_scribere(c);
    _sceletum_scribere(c);
    _textus(c, "],\"moves\":[");
    redde !c->fracta;
}

vacuum
motus_chartae_addere (
             MotusCharta* c,
      constans MotusActa* acta,
    constans MotusVitium* vitia,
                     i32  vitiorum)
{
    constans Sceletus* s = c->sceletus;
                  i32  gradus = acta->intervallum * (f32)(acta->quadra
                      - I) > DENSUS ? II : I;
                  i32 quadra = (acta->quadra - I) / gradus + I;
       memoriae_index per_quadrum = (memoriae_index)c->nodorum
           * NUMERI;
              Piscina* p = piscina_generare_dynamicum("charta_motus",
                  (memoriae_index)quadra * (per_quadrum + C) * II + M);
                  s16* matrices;
                  s16* mensurae;
                  s16* pondera;
                  f32  rotationes  = 0.0f;
                  f32  loci        = s->altitudo;
            character  t[CCCLXXXIV];
                  i32  q;
                  i32  n;
                  i32  l;
                  i32  e;

    matrices = p ? (s16*)piscina_conari_allocare(p,
        (memoriae_index)quadra * per_quadrum * magnitudo(s16)) : NIHIL;
    mensurae = p ? (s16*)piscina_conari_allocare(p,
        (memoriae_index)quadra * II * SCELETI_MENSURAE
            * magnitudo(s16)) : NIHIL;
    pondera = p ? (s16*)piscina_conari_allocare(p,
        (memoriae_index)quadra * IX * magnitudo(s16)) : NIHIL;
    si (!matrices || !mensurae || !pondera)
    {
        c->fracta = VERUM;
        si (p)
        {
            piscina_destruere(p);
        }
        redde;
    }
    per (q = ZEPHYRUM; q < quadra; q++)
    {
        constans StereometriaMatrix* m = motus_acta_quadrum(acta, q
            * gradus);

        per (n = ZEPHYRUM; n < s->statua->nodorum; n++)
        {
            per (e = ZEPHYRUM; c->index[n] >= ZEPHYRUM && e < NUMERI;
                e++)
            {
                f32 v = (f32)fabs((f64)m[n].e[e / III * IV + e % III]);

                si (e < IX)
                {
                    rotationes = v > rotationes ? v : rotationes;
                }
                alioquin
                {
                    loci = v > loci ? v : loci;
                }
            }
        }
    }
    per (q = ZEPHYRUM; q < quadra; q++)
    {
        constans StereometriaMatrix* m = motus_acta_quadrum(acta, q
            * gradus);
        constans SceletusHabitus* h = &acta->habitus[q * gradus];
            constans MotusTactus* tactus = &acta->tactus[q * gradus];
                             s16* w = pondera + (memoriae_index)q * IX;

        per (n = ZEPHYRUM; n < s->statua->nodorum; n++)
        {
            per (e = ZEPHYRUM; c->index[n] >= ZEPHYRUM && e < NUMERI;
                e++)
            {
                matrices[(memoriae_index)q * per_quadrum
                    + (memoriae_index)c->index[n] * NUMERI + e]
                    = _quantum(m[n].e[e / III * IV + e % III], e < IX
                        ? rotationes : loci);
            }
        }
        per (l = ZEPHYRUM; l < SCELETUS_LATERA; l++)
        {
            per (n = ZEPHYRUM; n < (i32)SCELETI_MENSURAE; n++)
            {
                mensurae[(memoriae_index)(q * II + l)
                    * SCELETI_MENSURAE + n] = (s16)(h->valet[l][n]
                    ? (s32)(h->mensurae[l][n] * 10.0f) : ABEST);
            }
            w[III + l * III]        = _quantum(tactus->soleae[l].x,
                loci);
            w[III + l * III + I]    = _quantum(tactus->soleae[l].y,
                loci);
            w[III + l * III + II]   = _quantum(tactus->soleae[l].z,
                loci);
        }
        w[ZEPHYRUM]  = _quantum(h->gravitas.x, loci);
        w[I]         = _quantum(h->gravitas.y, loci);
        w[II]        = _quantum(h->gravitas.z, loci);
    }
    _textus(c, c->motuum++ ? ",{\"n\":" : "{\"n\":");
    _literae(c, acta->titulus);
    snprintf(t, magnitudo(t), ",\"dt\":%.7g,\"f\":%u,\"loop\":%d,"
        "\"ground\":%d,\"gx\":%.4f,\"gz\":%.4f,\"rs\":%.7g,"
        "\"ps\":%.7g,\"m\":", (f64)(acta->intervallum * (f32)gradus),
        quadra, acta->natura & MOTUS_CIRCULUS ? I : ZEPHYRUM,
        acta->natura & MOTUS_SOLUM ? I : ZEPHYRUM, (f64)acta->solum.x,
        (f64)acta->solum.z, (f64)rotationes, (f64)loci);
    _textus(c, t);
    _octeti(c, matrices, (memoriae_index)quadra * per_quadrum
        * magnitudo(s16));
    _textus(c, ",\"v\":");
    _octeti(c, mensurae, (memoriae_index)quadra * II * SCELETI_MENSURAE
        * magnitudo(s16));
    _textus(c, ",\"g\":");
    _octeti(c, pondera, (memoriae_index)quadra * IX * magnitudo(s16));
    _textus(c, ",\"foot\":[");
    per (l = ZEPHYRUM; l < SCELETUS_LATERA; l++)
    {
        _textus(c, l ? ",\"" : "\"");
        per (q = ZEPHYRUM; q < quadra; q++)
        {
            _textus(c, acta->tactus[q * gradus].tangit[l] ? "1" : "0");
        }
        _textus(c, "\"");
    }
    _textus(c, "],\"bad\":[");
    per (n = ZEPHYRUM; n < vitiorum; n++)
    {
        character sententia[CCLVI];

        snprintf(t, magnitudo(t),
            "%s{\"a\":%.4f,\"b\":%.4f,\"w\":%.4f,\"t\":", n ? "," : "",
            (f64)(acta->intervallum * (f32)vitia[n].ab),
            (f64)(acta->intervallum * (f32)vitia[n].ad),
            (f64)(acta->intervallum * (f32)vitia[n].pessimum));
        _textus(c, t);
        _literae(c, motus_vitium_describere(acta, &vitia[n], sententia,
            CCLVI));
        _textus(c, "}");
    }
    _textus(c, "]}");
    piscina_destruere(p);
}

chorda
motus_chartae_motus (
       constans Sceletus* sceletus,
      constans MotusActa* acta,
    constans MotusVitium* vitia,
                     i32  vitiorum,
                 Piscina* piscina)
{
    MotusCharta c;
         chorda nulla;

    memset(&nulla, ZEPHYRUM, magnitudo(nulla));
    si (!_indicem_parare(&c, sceletus, piscina))
    {
        redde nulla;
    }
    motus_chartae_addere(&c, acta, vitia, vitiorum);
    redde c.fracta ? nulla : chorda_aedificator_finire(c.a);
}

chorda
motus_chartam_finire (
    MotusCharta* c,
         chorda  exemplar)
{
                   chorda  nulla;
                   chorda  initium;
                   chorda  finis;
        ChordaAedificator* a;
           memoriae_index  l = strlen(MOTUS_CHARTAE_LOCUS);
           memoriae_index  k;

    memset(&nulla, ZEPHYRUM, magnitudo(nulla));
    _textus(c, "]}");
    per (k = ZEPHYRUM; k + l <= (memoriae_index)exemplar.mensura; k++)
    {
        si (memcmp(exemplar.datum + k, MOTUS_CHARTAE_LOCUS, l)
            == ZEPHYRUM)
        {
            frange;
        }
    }
    si (c->fracta || k + l > (memoriae_index)exemplar.mensura)
    {
        redde nulla;
    }
    initium          = exemplar;
    initium.mensura  = (i32)k;
    finis.datum      = exemplar.datum + k + l;
    finis.mensura    = exemplar.mensura - (i32)(k + l);
    a = chorda_aedificator_creare(c->piscina,
        chorda_aedificator_longitudo(c->a)
            + (memoriae_index)exemplar.mensura + I);
    si (   !a || !chorda_aedificator_appendere_chorda(a, initium)
        || !chorda_aedificator_appendere_chorda(a,
            chorda_aedificator_finire(c->a))
        || !chorda_aedificator_appendere_chorda(a, finis))
    {
        redde nulla;
    }
    redde chorda_aedificator_finire(a);
}
