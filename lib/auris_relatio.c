/* auris_relatio.c - relatio, JSON, collatio (vide
 * include/auris_relatio.h; worklog lib/auris.worklog.md)
 *
 * Relatio et collatio piscinam brevem suam habent (auris_nota piscinam
 * petit, functiones publicae non) - in fine destruitur. Limites
 * verborum collationis in tabula UNA infra (arcus gradus IV eam
 * substituet). */
#include "auris_relatio.h"
#include "json.h"
#include <math.h>
#include <stdio.h>


/* ==================================================
 * LIMITES COLLATIONIS (B ad A)
 * ================================================== */

nomen enumeratio {
    LIMES_GRADUS = ZEPHYRUM,   /* dB rms: fortior / lenior */
    LIMES_CENTRUM,             /* ratio centri: acutior / obscurior */
    LIMES_PLANITIES,           /* differentia: strepentior / purior */
    LIMES_IMPETUS_RATIO,       /* ratio impetus: mollior / acrior */
    LIMES_IMPETUS_S,           /* et differentia minima (s) */
    LIMES_LONGITUDO_RATIO,     /* ratio longitudinis: longior/brevior */
    LIMES_LONGITUDO_S,         /* et differentia minima (s) */
    LIMES_ALTITUDO_CENTESIMAE,      /* centesimae: altior / humilior */
    LIMES_VOCALIA,             /* pars vocalium minima utrimque */
    LIMES_NUMERUS
} LimesCollationis;

hic_manens constans f64 AURIS_LIMITES[LIMES_NUMERUS] = {
    1.0,     /* dB */
    1.1,     /* x1.1 */
    0.1,
    1.5,
    0.002,
    1.1,
    0.01,
    10.0,
    0.5
};


/* ==================================================
 * AUXILIA SCRIBENDI
 * ================================================== */

interior vacuum
_l (
     ChordaAedificator* t,
    constans character* literae)
{
    chorda_aedificator_appendere_literis(t, literae);
}

interior vacuum
_n (
    ChordaAedificator* t,
                  f64  v,
                  i32  decimales)
{
    si (v != v || v > 1e30 || v < -1e30)
    {
        _l(t, "-");
        redde;
    }
    chorda_aedificator_appendere_f64(t, v, decimales);
}

interior vacuum
_db (
    ChordaAedificator* t,
                  f32  v)
{
    si (v == AURIS_ABSENS)
    {
        _l(t, "absens");
        redde;
    }
    _n(t, (f64)v, I);
}

/* s -> "N ms"; < 0 = non attingitur -> "-" */
interior vacuum
_ms (
    ChordaAedificator* t,
                  f32  s)
{
    si (s < 0.0f)
    {
        _l(t, "-");
        redde;
    }
    _n(t, (f64)s * 1000.0, ZEPHYRUM);
    _l(t, " ms");
}

interior vacuum
_nota (
    ChordaAedificator* t,
                  f32  frequentia,
              Piscina* piscina)
{
    chorda n = auris_nota(frequentia, piscina);

    chorda_aedificator_appendere_chorda(t, n);
}

interior vacuum
_columna (
    ChordaAedificator* t,
                  i32  longitudo_ante,
                  i32  latitudo)
{
    i32 nunc = (i32)chorda_aedificator_longitudo(t) - longitudo_ante;

    dum (nunc < latitudo)
    {
        chorda_aedificator_appendere_character(t, ' ');
        nunc++;
    }
}

/* fenestra mensurae (CD ms BS.1770, III s EBU 3342) sono longior:
 * sonoritas -120 ("silentium") falso legeretur - nulla est (recensio
 * finalis I6) */
interior b32
_brevior (
    constans AurisAnalysis* a,
                       f64  secundae)
{
    redde (f64)a->quadra < secundae * (f64)a->frequentia;
}

/* sonoritas valida? ABSENS si fenestra sono longior */
interior f32
_sonoritas (
    constans AurisAnalysis* a,
                       f32  v,
                       f64  fenestra)
{
    redde _brevior(a, fenestra) ? AURIS_ABSENS : v;
}

/* gradus bandarum toti sono: media energiae per tabulas, ABSENS supra
 * Nyquist, fundus -120 */
interior vacuum
_bandae_summarium (
    constans AurisAnalysis* a,
                       f32* bandae)
{
    i32 k;

    per (k = ZEPHYRUM; k < AURIS_BANDAE; k++)
    {
        f32 v = AURIS_FUNDUS_DBFS;
        f64 p = 0.0;
        i32 m = ZEPHYRUM;
        i32 j;

        per (j = ZEPHYRUM; j < a->tabularum_numerus; j++)
        {
            si (a->tabulae[j].bandae[k] == AURIS_ABSENS)
            {
                v = AURIS_ABSENS;
                frange;
            }
            p += pow(10.0, (f64)a->tabulae[j].bandae[k] / 10.0);
            m++;
        }
        si (v != AURIS_ABSENS && m > ZEPHYRUM && p > 0.0)
        {
            v = (f32)(10.0 * log10(p / (f64)m));
            si (v < AURIS_FUNDUS_DBFS)
            {
                v = AURIS_FUNDUS_DBFS;
            }
        }
        bandae[k] = v;
    }
}


/* ==================================================
 * RELATIO
 * ================================================== */

interior vacuum
_caput (
    constans AurisAnalysis* a,
                    chorda  fons,
         ChordaAedificator* t)
{
    _l(t, "auris: ");
    chorda_aedificator_appendere_chorda(t, fons);
    _l(t, "\n  duratio ");
    _n(t, (f64)a->duratio, III);
    _l(t, " s · ");
    chorda_aedificator_appendere_i32(t, a->frequentia);
    _l(t, a->canales
        == II ? " Hz · stereo · tabulae " : " Hz · mono · "
                                                         "tabulae ");
    chorda_aedificator_appendere_i32(t, a->tabularum_numerus);
    _l(t, " (passus ");
    _n(t, (f64)a->passus * 1000.0 / (f64)a->frequentia, I);
    _l(t, " ms)");
    si (a->silentium)
    {
        _l(t, " · SILENTIUM");
    }
    _l(t, "\n");
}

interior vacuum
_summarium (
    constans AurisAnalysis* a,
         ChordaAedificator* t,
                  Piscina* piscina)
{
    i32 k;
    i32 ordo[AURIS_CHROMA];
    i32 n = ZEPHYRUM;
    f32 bandae[AURIS_BANDAE];

    _l(t, "summarium\n  gradus      apex ");
    _db(t, a->apex_dbfs);
    _l(t, " dBFS · rms ");
    _db(t, a->rms_dbfs);
    _l(t, " dBFS · crista ");
    _n(t, (f64)a->crista_db, I);
    _l(t, " dB");
    si (a->tonsa > ZEPHYRUM)
    {
        _l(t, " · tonsa ");
        chorda_aedificator_appendere_i32(t, a->tonsa);
    }
    si (_brevior(a, 0.4))
    {
        _l(t, "\n  sonoritas   nimis brevis (< 400 ms: BS.1770 nulla)");
    }
    alioquin
    {
        _l(t, "\n  sonoritas   integrata ");
        _n(t, (f64)a->sonoritas.integrata, I);
        _l(t, " LUFS · ambitus ");
        _db(t, _sonoritas(a, a->sonoritas.ambitus, 3.0));
        _l(t, " LU · momentanea max ");
        _n(t, (f64)a->sonoritas.momentanea_maxima, I);
        _l(t, " · brevis max ");
        _db(t, _sonoritas(a, a->sonoritas.brevis_maxima, 3.0));
    }
    _l(t, "\n  involucrum  impetus ");
    _ms(t, a->impetus);
    _l(t, " · apex ad ");
    _ms(t, a->tempus_apicis);
    _l(t, " · -20 dB post ");
    _ms(t, a->lapsus_viginti);
    _l(t, " · -60 dB post ");
    _ms(t, a->lapsus_sexaginta);
    _l(t, " · sonans ");
    _n(t, (f64)a->longitudo_sonans, III);
    _l(t, " s\n  bandae     ");
    _bandae_summarium(a, bandae);
    per (k = ZEPHYRUM; k < AURIS_BANDAE; k++)
    {
        _l(t, k == ZEPHYRUM ? " " : " · ");
        _l(t, auris_bandae_titulus(k));
        _l(t, " ");
        _db(t, bandae[k]);
    }
    _l(t, " (dominans: ");
    _l(t, auris_bandae_titulus(a->banda_dominans));
    _l(t, ")\n  forma       centrum ");
    _n(t, (f64)a->centrum_medium, ZEPHYRUM);
    _l(t, " Hz · declinatio ");
    _n(t, (f64)a->declinatio_media, ZEPHYRUM);
    _l(t, " Hz · planities ");
    _n(t, (f64)a->planities_media, II);
    _l(t, "\n  altitudo    ");
    si (a->altitudo_media > 0.0f)
    {
        _nota(t, a->altitudo_media, piscina);
        _l(t, " (");
        _n(t, (f64)a->altitudo_media, I);
        _l(t, " Hz) · fiducia ");
        _n(t, (f64)a->fiducia_media, II);
    }
    alioquin
    {
        _l(t, "nulla");
    }
    _l(t, " · vocales ");
    _n(t, (f64)a->vocalium_pars * 100.0, ZEPHYRUM);
    _l(t, "%\n");
    si (a->stereo)
    {
        _l(t, "  stereo      correlatio ");
        _n(t, (f64)a->correlatio, II);
        _l(t, " · latitudo ");
        _n(t, (f64)a->latitudo, II);
        _l(t, " · aequilibrium ");
        _n(t, (f64)a->aequilibrium_db, I);
        _l(t, " dB · iactura mono ");
        _n(t, (f64)a->iactura_mono_db, I);
        _l(t, " dB\n");
    }
    si (a->sutura != AURIS_ABSENS)
    {
        _l(t, "  sutura      saltus ");
        _n(t, (f64)a->sutura, IV);
        _l(t, " · limes ");
        _n(t, (f64)a->sutura_limes, IV);
        _l(t, a->sutura
            > a->sutura_limes ? " · VITIUM\n" : " · sana\n");
    }
    /* chroma: classes >= 0.2, descendens */
    per (k = ZEPHYRUM; k < AURIS_CHROMA; k++)
    {
        si (a->chroma[k] >= 0.2f)
        {
            i32 j = n;

            dum (j > ZEPHYRUM && a->chroma[ordo[j - I]] < a->chroma[k])
            {
                ordo[j] = ordo[j - I];
                j--;
            }
            ordo[j] = k;
            n++;
        }
    }
    _l(t, "  chroma     ");
    si (n == ZEPHYRUM)
    {
        _l(t, " -");
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        chorda titulus_notae = auris_nota(440.0f * (f32)pow(2.0,
                                 ((f64)ordo[k] - 9.0) / 12.0), piscina);
        i32 j = ZEPHYRUM;

        _l(t, k == ZEPHYRUM ? " " : " · ");
        /* nomen classis sine octava: litterae ante cifram */
        dum (j < titulus_notae.mensura && (titulus_notae.datum[j] < '0'
                                         || titulus_notae.datum[j]
                                             > '9'))
        {
            chorda_aedificator_appendere_character(t,
                (character)titulus_notae.datum[j]);
            j++;
        }
        _l(t, " ");
        _n(t, (f64)a->chroma[ordo[k]], II);
    }
    _l(t, "\n");
}

interior vacuum
_vitia_scribere (
    constans AurisAnalysis* a,
         ChordaAedificator* t)
{
    i32 k;

    si (a->vitiorum_numerus == ZEPHYRUM)
    {
        _l(t, "vitia: nulla\n");
        redde;
    }
    _l(t, "vitia:\n");
    per (k = ZEPHYRUM; k < a->vitiorum_numerus; k++)
    {
        constans AurisVitium* v = &a->vitia[k];

        _l(t, "  ");
        _l(t, auris_vitii_titulus(v->genus));
        _l(t, " ad ");
        _n(t, (f64)v->tempus, III);
        _l(t, " s");
        commutatio (v->genus)
        {
            casus AURIS_VITIUM_CONTINUUM:
                _l(t, " (media ");
                _n(t, (f64)v->valor, IV);
                _l(t, ")");
                frange;
            casus AURIS_VITIUM_SILENTIUM_PRAEVIUM:
            casus AURIS_VITIUM_SILENTIUM_CAUDAE:
                _l(t, " (");
                _n(t, (f64)v->valor, III);
                _l(t, " s)");
                frange;
            casus AURIS_VITIUM_SUTURA:
                _l(t, " (saltus ");
                _n(t, (f64)v->valor, IV);
                _l(t, ")");
                frange;
            ordinarius:
                _l(t, " (numerus ");
                chorda_aedificator_appendere_i32(t, v->numerus);
                _l(t, ")");
                frange;
        }
        _l(t, "\n");
    }
}

interior vacuum
_initia_scribere (
    constans AurisAnalysis* a,
         ChordaAedificator* t)
{
    i32 k;

    si (a->initiorum_numerus == ZEPHYRUM)
    {
        _l(t, "initia: nulla\n");
        redde;
    }
    _l(t, "initia:");
    per (k = ZEPHYRUM; k < a->initiorum_numerus && k < XVI; k++)
    {
        _l(t, " ");
        _n(t, (f64)a->initia[k], III);
    }
    si (a->initiorum_numerus > XVI)
    {
        _l(t, " ... (");
        chorda_aedificator_appendere_i32(t, a->initiorum_numerus);
        _l(t, " omnia)");
    }
    _l(t, "\n");
}

interior vacuum
_partialia_scribere (
    constans AurisAnalysis* a,
         ChordaAedificator* t)
{
    i32 k;

    si (a->partialium_numerus == ZEPHYRUM)
    {
        _l(t, "partialia: nulla\n");
        redde;
    }
    _l(t, "partialia\n  Hz        dBFS    ratio\n");
    per (k = ZEPHYRUM; k < a->partialium_numerus; k++)
    {
        i32 ante;

        _l(t, "  ");
        ante = (i32)chorda_aedificator_longitudo(t);
        _n(t, (f64)a->partialia[k].frequentia, I);
        _columna(t, ante, X);
        ante = (i32)chorda_aedificator_longitudo(t);
        _n(t, (f64)a->partialia[k].dbfs, I);
        _columna(t, ante, VIII);
        _n(t, (f64)a->partialia[k].ratio, II);
        _l(t, "\n");
    }
}

/* tabula temporis crassa: ad XL ordines, aggregata */
interior vacuum
_tempus_scribere (
    constans AurisAnalysis* a,
         ChordaAedificator* t,
                  Piscina* piscina)
{
    i32 n = a->tabularum_numerus;
    i32 ordines = n < AURIS_RELATIO_ORDINES_MAXIMI
                  ? n : AURIS_RELATIO_ORDINES_MAXIMI;
    i32 r;

    si (n == ZEPHYRUM)
    {
        _l(t, "tempus: nullae tabulae\n");
        redde;
    }
    _l(t, "tempus (ordo ");
    _n(t, (f64)n / (f64)ordines * (f64)a->passus / (f64)a->frequentia,
        III);
    _l(t, " s)\n  t (s)   rms     centrum  planities  banda           "
          "altitudo  initium\n");
    per (r = ZEPHYRUM; r < ordines; r++)
    {
        i32 ab         = r * n / ordines;
        i32 ad         = (r + I) * n / ordines;
        f64 potentia   = 0.0;
        f64 centrum    = 0.0;
        f64 planities  = 0.0;
        f64 altitudo   = 0.0;
        i32 vocales    = ZEPHYRUM;
        b32 initium    = FALSUM;
        f64 bandae[AURIS_BANDAE];
        i32 optima = ZEPHYRUM;
        i32 j;
        i32 k;
        i32 ante;

        per (k = ZEPHYRUM; k < AURIS_BANDAE; k++)
        {
            bandae[k] = 0.0;
        }
        per (j = ab; j < ad; j++)
        {
            constans AurisTabula* b = &a->tabulae[j];

            potentia   += pow(10.0, (f64)b->rms_dbfs / 10.0);
            centrum    += (f64)b->centrum;
            planities  += (f64)b->planities;
            si (b->vocalis)
            {
                altitudo += (f64)b->altitudo;
                vocales++;
            }
            si (b->initium)
            {
                initium = VERUM;
            }
            per (k = ZEPHYRUM; k < AURIS_BANDAE; k++)
            {
                si (b->bandae[k] != AURIS_ABSENS)
                {
                    bandae[k] += pow(10.0, (f64)b->bandae[k] / 10.0);
                }
            }
        }
        per (k = I; k < AURIS_BANDAE; k++)
        {
            si (bandae[k] > bandae[optima])
            {
                optima = k;
            }
        }
        _l(t, "  ");
        ante = (i32)chorda_aedificator_longitudo(t);
        _n(t, (f64)a->tabulae[ab].tempus, III);
        _columna(t, ante, VIII);
        ante = (i32)chorda_aedificator_longitudo(t);
        _n(t, potentia > 0.0
              ? 10.0 * log10(potentia / (f64)(ad - ab))
              : (f64)AURIS_FUNDUS_DBFS, I);
        _columna(t, ante, VIII);
        ante = (i32)chorda_aedificator_longitudo(t);
        _n(t, centrum / (f64)(ad - ab), ZEPHYRUM);
        _columna(t, ante, IX);
        ante = (i32)chorda_aedificator_longitudo(t);
        _n(t, planities / (f64)(ad - ab), II);
        _columna(t, ante, XI);
        ante = (i32)chorda_aedificator_longitudo(t);
        _l(t, bandae[optima]
            > 0.0 ? auris_bandae_titulus(optima) : "-");
        _columna(t, ante, XVI);
        ante = (i32)chorda_aedificator_longitudo(t);
        si (vocales > ZEPHYRUM)
        {
            _nota(t, (f32)(altitudo / (f64)vocales), piscina);
        }
        alioquin
        {
            _l(t, "-");
        }
        _columna(t, ante, X);
        _l(t, initium ? "*" : "");
        _l(t, "\n");
    }
}

vacuum
auris_relationem_scribere (
     constans AurisAnalysis* analysis,
                     chorda  fons,
          ChordaAedificator* exitus)
{
    Piscina* p = piscina_generare_dynamicum("auris_relatio", MMXLVIII);

    _caput(analysis, fons, exitus);
    _summarium(analysis, exitus, p);
    _vitia_scribere(analysis, exitus);
    _initia_scribere(analysis, exitus);
    _partialia_scribere(analysis, exitus);
    _tempus_scribere(analysis, exitus, p);
    piscina_destruere(p);
}


/* ==================================================
 * JSON
 * ================================================== */

interior JsonValor*
_fluitans (
    Piscina* p,
        f32  v)
{
    si (v == AURIS_ABSENS || v != v)
    {
        redde json_nullum_creare(p);
    }
    redde json_fluitans_creare(p, (f64)v);
}

interior vacuum
_ponere (
             JsonValor* o,
    constans character* clavis,
               Piscina* p,
                   f32  v)
{
    json_objectum_ponere(o, clavis, _fluitans(p, v));
}

interior JsonValor*
_series (
         Piscina* p,
    constans f32* v,
             i32  n)
{
    JsonValor* s = json_tabulatum_creare(p);
          i32  k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        json_tabulatum_addere(s, _fluitans(p, v[k]));
    }
    redde s;
}

b32
auris_json_scribere (
     constans AurisAnalysis* analysis,
                     chorda  fons,
          ChordaAedificator* exitus,
                    Piscina* piscina)
{
    constans AurisAnalysis* a          = analysis;
                 JsonValor* radix      = json_objectum_creare(piscina);
                 JsonValor* s          = json_objectum_creare(piscina);
                 JsonValor* so         = json_objectum_creare(piscina);
                 JsonValor* vitia      = json_tabulatum_creare(piscina);
                 JsonValor* partialia  = json_tabulatum_creare(piscina);
                 JsonValor* tabulae    = json_tabulatum_creare(piscina);
                       i32  k;

    si (   radix == NIHIL || s == NIHIL || so == NIHIL || vitia == NIHIL
        || partialia == NIHIL || tabulae == NIHIL)
    {
        redde FALSUM;
    }
    json_objectum_ponere(radix, "fons", json_chorda_creare(piscina,
        fons));
    json_objectum_ponere(s, "quadra",
                         json_integer_creare(piscina, (s64)a->quadra));
    json_objectum_ponere(s, "canales",
                         json_integer_creare(piscina, (s64)a->canales));
    json_objectum_ponere(s, "frequentia",
                         json_integer_creare(piscina,
                         (s64)a->frequentia));
    _ponere(s, "duratio", piscina, a->duratio);
    json_objectum_ponere(s, "silentium",
                         json_boolean_creare(piscina, a->silentium));
    json_objectum_ponere(s, "longitudo_tabulae", json_integer_creare(
                             piscina, (s64)a->longitudo_tabulae));
    json_objectum_ponere(s, "passus",
                         json_integer_creare(piscina, (s64)a->passus));
    _ponere(s, "apex_dbfs", piscina, a->apex_dbfs);
    json_objectum_ponere(s, "tonsa",
                         json_integer_creare(piscina, (s64)a->tonsa));
    _ponere(s, "rms_dbfs", piscina, a->rms_dbfs);
    _ponere(s, "crista_db", piscina, a->crista_db);
    _ponere(so, "integrata", piscina,
            _sonoritas(a, a->sonoritas.integrata, 0.4));
    _ponere(so, "ambitus", piscina,
            _sonoritas(a, a->sonoritas.ambitus, 3.0));
    _ponere(so, "momentanea_maxima", piscina,
            _sonoritas(a, a->sonoritas.momentanea_maxima, 0.4));
    _ponere(so, "brevis_maxima", piscina,
            _sonoritas(a, a->sonoritas.brevis_maxima, 3.0));
    json_objectum_ponere(s, "sonoritas", so);
    _ponere(s, "impetus", piscina, a->impetus);
    _ponere(s, "tempus_apicis", piscina, a->tempus_apicis);
    _ponere(s, "lapsus_viginti", piscina, a->lapsus_viginti);
    _ponere(s, "lapsus_sexaginta", piscina, a->lapsus_sexaginta);
    _ponere(s, "longitudo_sonans", piscina, a->longitudo_sonans);
    _ponere(s, "centrum_medium", piscina, a->centrum_medium);
    _ponere(s, "declinatio_media", piscina, a->declinatio_media);
    _ponere(s, "planities_media", piscina, a->planities_media);
    json_objectum_ponere(s, "banda_dominans",
                         json_chorda_creare_literis(piscina,
                             auris_bandae_titulus(a->banda_dominans)));
    _ponere(s, "altitudo_media", piscina, a->altitudo_media);
    _ponere(s, "fiducia_media", piscina, a->fiducia_media);
    _ponere(s, "vocalium_pars", piscina, a->vocalium_pars);
    json_objectum_ponere(s, "chroma",
                         _series(piscina, a->chroma, AURIS_CHROMA));
    _ponere(s, "continuum", piscina, a->continuum);
    si (a->stereo)
    {
        JsonValor* st = json_objectum_creare(piscina);

        _ponere(st, "correlatio", piscina, a->correlatio);
        _ponere(st, "latitudo", piscina, a->latitudo);
        _ponere(st, "aequilibrium_db", piscina, a->aequilibrium_db);
        _ponere(st, "iactura_mono_db", piscina, a->iactura_mono_db);
        json_objectum_ponere(s, "stereo", st);
    }
    alioquin
    {
        json_objectum_ponere(s, "stereo", json_nullum_creare(piscina));
    }
    _ponere(s, "sutura", piscina, a->sutura);
    _ponere(s, "sutura_limes", piscina, a->sutura_limes);
    json_objectum_ponere(radix, "summarium", s);
    per (k = ZEPHYRUM; k < a->vitiorum_numerus; k++)
    {
                 JsonValor* v = json_objectum_creare(piscina);
        constans character* genus;

        genus = auris_vitii_titulus(a->vitia[k].genus);
        json_objectum_ponere(v, "genus",
                             json_chorda_creare_literis(piscina,
                             genus));
        _ponere(v, "tempus", piscina, a->vitia[k].tempus);
        _ponere(v, "valor", piscina, a->vitia[k].valor);
        json_objectum_ponere(v, "numerus", json_integer_creare(
                                 piscina, (s64)a->vitia[k].numerus));
        json_tabulatum_addere(vitia, v);
    }
    json_objectum_ponere(radix, "vitia", vitia);
    json_objectum_ponere(radix, "initia",
                         _series(piscina, a->initia,
                                 a->initiorum_numerus));
    per (k = ZEPHYRUM; k < a->partialium_numerus; k++)
    {
        JsonValor* v = json_objectum_creare(piscina);

        _ponere(v, "frequentia", piscina, a->partialia[k].frequentia);
        _ponere(v, "dbfs", piscina, a->partialia[k].dbfs);
        _ponere(v, "ratio", piscina, a->partialia[k].ratio);
        json_tabulatum_addere(partialia, v);
    }
    json_objectum_ponere(radix, "partialia", partialia);
    per (k = ZEPHYRUM; k < a->tabularum_numerus; k++)
    {
        constans AurisTabula* b = &a->tabulae[k];
                   JsonValor* v = json_objectum_creare(piscina);

        si (v == NIHIL)
        {
            redde FALSUM;
        }
        _ponere(v, "tempus", piscina, b->tempus);
        _ponere(v, "rms_dbfs", piscina, b->rms_dbfs);
        _ponere(v, "apex_dbfs", piscina, b->apex_dbfs);
        json_objectum_ponere(v, "bandae",
                             _series(piscina, b->bandae, AURIS_BANDAE));
        _ponere(v, "centrum", piscina, b->centrum);
        _ponere(v, "declinatio", piscina, b->declinatio);
        _ponere(v, "planities", piscina, b->planities);
        _ponere(v, "fluxus", piscina, b->fluxus);
        json_objectum_ponere(v, "initium",
                             json_boolean_creare(piscina, b->initium));
        _ponere(v, "altitudo", piscina, b->altitudo);
        _ponere(v, "fiducia", piscina, b->fiducia);
        json_objectum_ponere(v, "vocalis",
                             json_boolean_creare(piscina, b->vocalis));
        json_objectum_ponere(v, "chroma",
                             _series(piscina, b->chroma, AURIS_CHROMA));
        _ponere(v, "sonoritas_momentanea", piscina,
                b->sonoritas_momentanea);
        _ponere(v, "sonoritas_brevis", piscina, b->sonoritas_brevis);
        json_tabulatum_addere(tabulae, v);
    }
    json_objectum_ponere(radix, "tabulae", tabulae);
    json_scribere_ad_aedificator(radix, exitus);
    redde VERUM;
}


/* ==================================================
 * COLLATIO
 * ================================================== */

interior vacuum
_verbum (
     ChordaAedificator* verba,
                   b32* ullum,
    constans character* verbum)
{
    _l(verba, *ullum ? ", " : "");
    _l(verba, verbum);
    *ullum = VERUM;
}

/* " (+d)" rotunda ad decimales; -0 numquam */
interior vacuum
_differentia (
    ChordaAedificator* t,
                  f64  d,
                  i32  decimales)
{
    f64 unitas = pow(10.0, -(f64)decimales);

    si (d != d || d > 1e30 || d < -1e30)
    {
        redde;
    }
    d = floor(d / unitas + 0.5) * unitas;
    si (d == 0.0)
    {
        d = 0.0;
    }
    _l(t, d < 0.0 ? " (" : " (+");
    _n(t, d, decimales);
    _l(t, ")");
}

/* "a / b (+d)"; latus invalidum -> 'absens', differentia nulla
 * (spec IV.5: valores ambo et differentia per gregem) */
interior vacuum
_par_si (
     ChordaAedificator* t,
                   f64  a,
                   b32  a_valet,
                   f64  b,
                   b32  b_valet,
                   i32  decimales,
    constans character* absens)
{
    si (a_valet)
    {
        _n(t, a, decimales);
    }
    alioquin
    {
        _l(t, absens);
    }
    _l(t, " / ");
    si (b_valet)
    {
        _n(t, b, decimales);
    }
    alioquin
    {
        _l(t, absens);
    }
    si (a_valet && b_valet)
    {
        _differentia(t, b - a, decimales);
    }
}

interior vacuum
_par (
    ChordaAedificator* t,
                  f64  a,
                  f64  b,
                  i32  decimales)
{
    _par_si(t, a, VERUM, b, VERUM, decimales, "-");
}

/* par ABSENS sciens (bandae, sonoritas) */
interior vacuum
_par_db (
    ChordaAedificator* t,
                  f32  a,
                  f32  b)
{
    _par_si(t, (f64)a, a != AURIS_ABSENS, (f64)b, b != AURIS_ABSENS, I,
            "-");
}

vacuum
auris_conferre (
     constans AurisAnalysis* a,
                     chorda  fons_a,
     constans AurisAnalysis* b,
                     chorda  fons_b,
          ChordaAedificator* exitus)
{
              Piscina* p = piscina_generare_dynamicum("auris_collatio",
                                                       MMXLVIII);
    ChordaAedificator* verba  = chorda_aedificator_creare(p, CCLVI);
    ChordaAedificator* t      = exitus;
                  b32  ullum  = FALSUM;
                  b32  forma_diversa;
                  f64  d;
                  i32  k;
                  f32  bandae_a[AURIS_BANDAE];
                  f32  bandae_b[AURIS_BANDAE];

    _l(t, "collatio: A = ");
    chorda_aedificator_appendere_chorda(t, fons_a);
    _l(t, " · B = ");
    chorda_aedificator_appendere_chorda(t, fons_b);
    _l(t, "\n");
    forma_diversa = a->canales != b->canales
                    || a->frequentia != b->frequentia
                    || a->quadra != b->quadra;
    si (forma_diversa)
    {
        _l(t, "  forma: A ");
        _l(t, a->canales == II ? "stereo " : "mono ");
        chorda_aedificator_appendere_i32(t, a->frequentia);
        _l(t, " Hz ");
        _n(t, (f64)a->duratio, III);
        _l(t, " s · B ");
        _l(t, b->canales == II ? "stereo " : "mono ");
        chorda_aedificator_appendere_i32(t, b->frequentia);
        _l(t, " Hz ");
        _n(t, (f64)b->duratio, III);
        _l(t, " s\n");
    }
    /* gradus */
    _l(t, "  gradus      rms ");
    _par(t, (f64)a->rms_dbfs, (f64)b->rms_dbfs, I);
    _l(t, " dBFS · apex ");
    _par(t, (f64)a->apex_dbfs, (f64)b->apex_dbfs, I);
    _l(t, " dBFS\n");
    /* sonoritas: latus brevius fenestra '-' */
    si (_brevior(a, 0.4) && _brevior(b, 0.4))
    {
        _l(t, "  sonoritas   nimis brevis (< 400 ms)\n");
    }
    alioquin
    {
        _l(t, "  sonoritas   integrata ");
        _par_db(t, _sonoritas(a, a->sonoritas.integrata, 0.4),
                _sonoritas(b, b->sonoritas.integrata, 0.4));
        _l(t, " LUFS · ambitus ");
        _par_db(t, _sonoritas(a, a->sonoritas.ambitus, 3.0),
                _sonoritas(b, b->sonoritas.ambitus, 3.0));
        _l(t, " LU\n");
    }
    d = (f64)b->rms_dbfs - (f64)a->rms_dbfs;
    si (d >= AURIS_LIMITES[LIMES_GRADUS])
    {
        _verbum(verba, &ullum, "fortior");
    }
    alioquin si (d <= -AURIS_LIMITES[LIMES_GRADUS])
    {
        _verbum(verba, &ullum, "lenior");
    }
    /* involucrum */
    _l(t, "  involucrum  impetus ");
    _par_si(t, (f64)a->impetus * 1000.0, a->impetus >= 0.0f,
            (f64)b->impetus * 1000.0, b->impetus >= 0.0f, ZEPHYRUM,
            "-");
    _l(t, " ms · sonans ");
    _par(t, (f64)a->longitudo_sonans, (f64)b->longitudo_sonans, III);
    _l(t, " s\n");
    si (a->impetus >= 0.0f && b->impetus >= 0.0f)
    {
        f64 ia = (f64)a->impetus > 1e-4 ? (f64)a->impetus : 1e-4;
        f64 ib = (f64)b->impetus > 1e-4 ? (f64)b->impetus : 1e-4;

        si (   ib / ia >= AURIS_LIMITES[LIMES_IMPETUS_RATIO]
            && ib - ia >= AURIS_LIMITES[LIMES_IMPETUS_S])
        {
            _verbum(verba, &ullum, "impetus mollior");
        }
        alioquin si (   ia / ib >= AURIS_LIMITES[LIMES_IMPETUS_RATIO]
                     && ia - ib >= AURIS_LIMITES[LIMES_IMPETUS_S])
        {
            _verbum(verba, &ullum, "impetus acrior");
        }
    }
    {
        f64 la = (f64)a->longitudo_sonans;
        f64 lb = (f64)b->longitudo_sonans;

        si (   lb > la * AURIS_LIMITES[LIMES_LONGITUDO_RATIO]
            && lb - la >= AURIS_LIMITES[LIMES_LONGITUDO_S])
        {
            _verbum(verba, &ullum, "longior");
        }
        alioquin si (   la > lb * AURIS_LIMITES[LIMES_LONGITUDO_RATIO]
                     && la - lb >= AURIS_LIMITES[LIMES_LONGITUDO_S])
        {
            _verbum(verba, &ullum, "brevior");
        }
    }
    /* bandae */
    _bandae_summarium(a, bandae_a);
    _bandae_summarium(b, bandae_b);
    _l(t, "  bandae     ");
    per (k = ZEPHYRUM; k < AURIS_BANDAE; k++)
    {
        _l(t, k == ZEPHYRUM ? " " : " · ");
        _l(t, auris_bandae_titulus(k));
        _l(t, " ");
        _par_db(t, bandae_a[k], bandae_b[k]);
    }
    _l(t, " dB · dominans ");
    _l(t, a->silentium ? "-" : auris_bandae_titulus(a->banda_dominans));
    _l(t, " / ");
    _l(t, b->silentium ? "-" : auris_bandae_titulus(b->banda_dominans));
    _l(t, "\n");
    /* forma */
    _l(t, "  forma       centrum ");
    _par_si(t, (f64)a->centrum_medium, a->centrum_medium > 0.0f,
            (f64)b->centrum_medium, b->centrum_medium > 0.0f, ZEPHYRUM,
            "-");
    _l(t, " Hz · planities ");
    _par(t, (f64)a->planities_media, (f64)b->planities_media, II);
    _l(t, "\n");
    si (a->centrum_medium > 0.0f && b->centrum_medium > 0.0f)
    {
        d = (f64)b->centrum_medium / (f64)a->centrum_medium;
        si (d >= AURIS_LIMITES[LIMES_CENTRUM])
        {
            _verbum(verba, &ullum, "acutior");
        }
        alioquin si (d <= 1.0 / AURIS_LIMITES[LIMES_CENTRUM])
        {
            _verbum(verba, &ullum, "obscurior");
        }
    }
    d = (f64)b->planities_media - (f64)a->planities_media;
    si (d >= AURIS_LIMITES[LIMES_PLANITIES])
    {
        _verbum(verba, &ullum, "strepentior");
    }
    alioquin si (d <= -AURIS_LIMITES[LIMES_PLANITIES])
    {
        _verbum(verba, &ullum, "purior");
    }
    /* altitudo */
    _l(t, "  altitudo    ");
    _nota(t, a->altitudo_media, p);
    _l(t, " / ");
    _nota(t, b->altitudo_media, p);
    si (a->altitudo_media > 0.0f && b->altitudo_media > 0.0f)
    {
        _differentia(t, 1200.0 * log((f64)b->altitudo_media
                                     / (f64)a->altitudo_media)
                        / log(2.0), ZEPHYRUM);
        _l(t, " cents");
    }
    _l(t, "\n");
    /* stereo */
    si (a->stereo || b->stereo)
    {
        _l(t, "  stereo      correlatio ");
        _par_si(t, (f64)a->correlatio, a->stereo, (f64)b->correlatio,
                b->stereo, II, "mono");
        _l(t, " · latitudo ");
        _par_si(t, (f64)a->latitudo, a->stereo, (f64)b->latitudo,
                b->stereo, II, "mono");
        _l(t, " · aequilibrium ");
        _par_si(t, (f64)a->aequilibrium_db, a->stereo,
                (f64)b->aequilibrium_db, b->stereo, I, "mono");
        _l(t, " dB\n");
    }
    si (   a->altitudo_media > 0.0f && b->altitudo_media > 0.0f
        && (f64)a->vocalium_pars >= AURIS_LIMITES[LIMES_VOCALIA]
        && (f64)b->vocalium_pars >= AURIS_LIMITES[LIMES_VOCALIA])
    {
        f64 centesimae = 1200.0 * log((f64)b->altitudo_media
                                      / (f64)a->altitudo_media)
                         / log(2.0);
        f64 rotundae = floor(fabs(centesimae) + 0.5);

        si (rotundae >= AURIS_LIMITES[LIMES_ALTITUDO_CENTESIMAE])
        {
            character textus[LXIV];

            sprintf(textus, "%s %.0f cents",
                    centesimae > 0.0 ? "altior" : "humilior", rotundae);
            _verbum(verba, &ullum, textus);
        }
    }
    /* vitia */
    per (k = ZEPHYRUM; k <= (i32)AURIS_VITIUM_NON_FINITA; k++)
    {
        b32 in_a = FALSUM;
        b32 in_b = FALSUM;
        i32 j;

        per (j = ZEPHYRUM; j < a->vitiorum_numerus; j++)
        {
            si ((i32)a->vitia[j].genus == k)
            {
                in_a = VERUM;
            }
        }
        per (j = ZEPHYRUM; j < b->vitiorum_numerus; j++)
        {
            si ((i32)b->vitia[j].genus == k)
            {
                in_b = VERUM;
            }
        }
        si (in_b && !in_a)
        {
            character textus[LXIV];

            sprintf(textus, "vitium novum: %s",
                    auris_vitii_titulus((AurisVitiumGenus)k));
            _verbum(verba, &ullum, textus);
        }
        alioquin si (in_a && !in_b)
        {
            character textus[LXIV];

            sprintf(textus, "vitium sublatum: %s",
                    auris_vitii_titulus((AurisVitiumGenus)k));
            _verbum(verba, &ullum, textus);
        }
    }
    si (ullum)
    {
        _l(t, "verba: ");
        chorda_aedificator_appendere_chorda(t,
            chorda_aedificator_spectare(verba));
        _l(t, "\n");
    }
    alioquin si (!forma_diversa)
    {
        _l(t, "nullae differentiae\n");
    }
    alioquin
    {
        _l(t, "verba: nulla (forma sola diversa)\n");
    }
    piscina_destruere(p);
}
