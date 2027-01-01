/* probatio_heros_descriptio.c - animalia ex plagulis: corpus, partes,
 * colores, recusationes */

#include "credo.h"
#include "filum.h"
#include "heros.h"
#include "heros_corpus.h"
#include "heros_cunicula.h"
#include "heros_descriptio.h"
#include "heros_fungus.h"
#include "heros_gestus.h"
#include "heros_mores.h"
#include "heros_motus.h"
#include "heros_officina.h"
#include "heros_pannus.h"
#include "heros_partes.h"
#include "heros_plagula.h"
#include "heros_procyon.h"
#include "heros_salamandra.h"
#include "heros_vestiarium.h"
#include "heros_vulpes.h"
#include "statua_glb.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

hic_manens Piscina* piscina_suitae;

interior HerosFigura
_legere (
    constans character* textus)
{
    character heroes[] = "heroes";

    redde heros_descriptionem_legere(chorda_ex_literis(textus,
        piscina_suitae), heros_fons_directorii, heroes, piscina_suitae);
}

interior b32
_prope (
    f32 a,
    f32 b,
    f32 limes)
{
    redde fabs((f64)(a - b)) < (f64)limes;
}

interior b32
_continet (
                chorda  c,
    constans character* quid)
{
    i32 n = (i32)strlen(quid);
    i32 k;

    per (k = ZEPHYRUM; k + n <= c.mensura; k++)
    {
        si (memcmp(c.datum + k, quid, (memoriae_index)n) == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior f32
_altitudo (
    constans HerosCorpus* c,
                     i32  articulus)
{
    redde c->loci[articulus].y;
}

interior vacuum
_sectio_corpus (
    CredoContextus* ctx)
{
    HerosProportiones  p;
          HerosCorpus  c;
          HerosCorpus  r;
               Statua* s;
                  i32  k;

    (vacuum)ctx;
    CREDO_GRADUS("ordinarium est corpus commune, exacte");
    heros_proportiones_ordinariae(&p);
    CREDO_VERUM(heros_corpus_computare(&c, &p));
    CREDO_VERUM(c.commune);
    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        StereometriaVector l = heros_articuli_locus(k);

        CREDO_VERUM(memcmp(&l, &c.loci[k], magnitudo(l)) == ZEPHYRUM);
    }
    CREDO_GRADUS("quattuor figurae corpus commune produnt");
    per (k = ZEPHYRUM; k < IV; k++)
    {
        s = k == ZEPHYRUM ? heros_vulpes(piscina_suitae)
            : k == I ? heros_procyon(piscina_suitae)
            : k == II ? heros_fungus(piscina_suitae)
            : heros_cunicula(piscina_suitae);
        CREDO_VERUM(heros_corpus_ex_statua(&r, s));
        CREDO_VERUM(r.commune);
        CREDO_VERUM(memcmp(&r, &c, magnitudo(r)) == ZEPHYRUM);
    }
    CREDO_GRADUS("crura brevia, cetera supra ea");
    p.crura = 0.6f;
    p.caput = 1.4f;
    p.cauda = 1.8f;
    CREDO_VERUM(heros_corpus_computare(&c, &p));
    CREDO_FALSUM(c.commune);
    CREDO_VERUM(_prope(_altitudo(&c, HEROIS_PES_SINISTER), 0.18f,
        0.0001f));
    CREDO_VERUM(_prope(_altitudo(&c, HEROIS_CRUS_SINISTRUM), 0.18f
        + 1.02f * 0.6f, 0.0001f));
    CREDO_VERUM(_prope(_altitudo(&c, HEROIS_CAPUT) - _altitudo(&c,
        HEROIS_CRUS_SINISTRUM), 1.32f, 0.0001f));
    CREDO_GRADUS("planta in humo manet");
    p.pedes = 1.7f;
    CREDO_VERUM(heros_corpus_computare(&c, &p));
    CREDO_VERUM(_prope(heros_corpus_punctum(&c,
        (s32)HEROIS_PES_DEXTER, stereometria_vector(-0.2f, 0.0f,
        0.1f)).y,
        0.0f, 0.0001f));
    CREDO_GRADUS("genu: femur et tibia ibidem conveniunt");
    {
        StereometriaVector g = stereometria_vector(0.3f, 0.70f, 0.05f);
        StereometriaVector a = heros_corpus_punctum(&c,
            (s32)HEROIS_CRUS_SINISTRUM, g);
        StereometriaVector b = heros_corpus_punctum(&c,
            (s32)HEROIS_TIBIA_SINISTRA, g);

        CREDO_VERUM(memcmp(&a, &b, magnitudo(a)) == ZEPHYRUM);
    }
    CREDO_GRADUS("proportio extra fines recusatur");
    p.crura = 9.0f;
    CREDO_FALSUM(heros_corpus_computare(&c, &p));
    CREDO_VERUM(c.commune);
}

interior vacuum
_sectio_iter (
    CredoContextus* ctx)
{
    HerosFigura f = _legere("<figura titulus=\"x\" ex=\"fox\">"
        "<corpus statura=\"0.9\" crura=\"0.6\" bracchia=\"0.8\""
        " truncus=\"1.1\" umeri=\"1.2\" coxae=\"1.3\" caput=\"1.25\""
        " manus=\"1.2\" pedes=\"1.4\" cauda=\"1.5\"/></figura>");
    HerosCorpus r;

    (vacuum)ctx;
    CREDO_NON_NIHIL(f.statua);
    CREDO_GRADUS("corpus ex nodis idem redit");
    CREDO_VERUM(heros_corpus_ex_statua(&r, f.statua));
    CREDO_VERUM(_prope(r.scala, f.corpus.scala, 0.0005f));
    CREDO_VERUM(_prope(r.p.crura, 0.6f, 0.002f));
    CREDO_VERUM(_prope(r.p.bracchia, 0.8f, 0.002f));
    CREDO_VERUM(_prope(r.p.truncus, 1.1f, 0.002f));
    CREDO_VERUM(_prope(r.p.umeri, 1.2f, 0.002f));
    CREDO_VERUM(_prope(r.p.coxae, 1.3f, 0.002f));
    CREDO_VERUM(_prope(r.p.caput, 1.25f, 0.002f));
    CREDO_VERUM(_prope(r.p.manus, 1.2f, 0.002f));
    CREDO_VERUM(_prope(r.p.pedes, 1.4f, 0.002f));
    CREDO_VERUM(_prope(r.p.cauda, 1.5f, 0.002f));
}

/* imum figurae ad tempus cycli; pictum solum */
interior f32
_imum (
                     Statua* s,
                        s32  cyclus,
                        f32  tempus)
{
    StereometriaMatrix m[HEROIS_ARTICULI];
                   f32 imum = 1000.0f;
                   f32 w;
                   i32 n;
                   i32 k;
                   i32 t;

    statua_positura(s, cyclus, tempus, m);
    per (n = ZEPHYRUM; n < II; n++)
    {
                        s32 pes  =
                            (s32)(HEROIS_PES_SINISTER + n);
        constans StatuaRete* r   = &s->retia[s->nodi[pes].rete];

        per (k = ZEPHYRUM; k < r->partium; k++)
        {
            constans StatuaPars* p = &s->partes[r->pars_prima + k];

            per (t = ZEPHYRUM; t < p->indicum; t++)
            {
                constans f32* v = s->positiones
                    + s->indices[p->index_primus + t] * III;
                         f32 y = stereometria_punctum_transformare(
                             m[pes], stereometria_vector(v[ZEPHYRUM],
                                 v[I], v[II]), &w).y;

                imum = y < imum ? y : imum;
            }
        }
    }
    redde imum;
}

interior vacuum
_sectio_motus (
    CredoContextus* ctx)
{
    hic_manens constans character* constans CORPORA[] = {
        "crura=\"0.5\" cauda=\"1.8\" caput=\"1.3\"",
        "crura=\"1.5\" bracchia=\"1.3\" truncus=\"0.9\"",
        "pedes=\"1.8\" coxae=\"1.5\" ambitus=\"1.3\"",
        "statura=\"0.7\" bracchia=\"0.6\" manus=\"1.5\""
    };
    i32 k;
    i32 j;

    (vacuum)ctx;
    CREDO_GRADUS("pes stans humum tangit, quaecumque crura");
    per (k = ZEPHYRUM; k < IV; k++)
    {
          character textus[CCLVI];
        HerosFigura f;

        strcpy(textus, "<figura titulus=\"x\" ex=\"fox\"><corpus ");
        strcat(textus, CORPORA[k]);
        strcat(textus, "/></figura>");
        f = _legere(textus);
        CREDO_NON_NIHIL(f.statua);
        per (j = ZEPHYRUM; j < XVI; j++)
        {
            /* 0: quies; 1: gressus */
            CREDO_VERUM(_prope(_imum(f.statua, 0, (f32)j * 0.2f), 0.0f,
                0.03f));
            CREDO_VERUM(_imum(f.statua, 1, (f32)j * 0.04f) > -0.06f);
        }
    }
}

interior s32
_cyclus (
             Statua* s,
 constans character* titulus)
{
    i32 k;

    per (k = ZEPHYRUM; k < s->cyclorum; k++)
    {
        si (chorda_aequalis_literis(s->cycli[k].titulus, titulus))
        {
            redde (s32)k;
        }
    }
    CREDO_VERUM(FALSUM);
    redde ZEPHYRUM;
}

/* locus articuli in mundo */
interior StereometriaVector
_sedes (
                Statua* s,
    constans character* cyclus,
                   f32  tempus,
                   i32  articulus)
{
    StereometriaMatrix m[HEROIS_ARTICULI];
                   f32 w;

    statua_positura(s, _cyclus(s, cyclus), tempus, m);
    redde stereometria_punctum_transformare(m[articulus],
        stereometria_vector(0.0f, 0.0f, 0.0f), &w);
}

/* quam celeriter pes stans retro currat: celeritas ambulantis */
interior f32
_celeritas (
                Statua* s,
    constans character* cyclus)
{
    f32 d = s->cycli[_cyclus(s, cyclus)].duratio;
    f32 a = _sedes(s, cyclus, d * 0.10f, HEROIS_PES_SINISTER).z;
    f32 b = _sedes(s, cyclus, d * 0.20f, HEROIS_PES_SINISTER).z;

    redde (a - b) / (d * 0.10f);
}

interior vacuum
_sectio_mundus (
    CredoContextus* ctx)
{
    HerosFigura a = _legere("<figura titulus=\"x\" ex=\"fox\"/>");
    HerosFigura b = _legere("<figura titulus=\"x\" ex=\"fox\">"
        "<corpus crura=\"0.55\" bracchia=\"0.8\" cauda=\"2\"/>"
        "</figura>");
    HerosFigura c = _legere("<figura titulus=\"x\" ex=\"fox\">"
        "<corpus statura=\"0.8\" crura=\"1.3\" bracchia=\"1.2\"/>"
        "</figura>");
            i32 k;
            i32 j;

    (vacuum)ctx;
    CREDO_NON_NIHIL(a.statua);
    per (k = ZEPHYRUM; k < II; k++)
    {
                Statua* s = k ? c.statua : b.statua;
    StereometriaVector  p;
    StereometriaVector  q;

        CREDO_NON_NIHIL(s);
        CREDO_GRADUS("pes stans non labitur: celeritas omnium eadem");
        CREDO_VERUM(_prope(_celeritas(s, "walk") / _celeritas(a.statua,
            "walk"), 1.0f, 0.08f));
        CREDO_GRADUS("manus marginem et murum mundi tenet");
        p = _sedes(a.statua, "wall_hang", 0.5f, HEROIS_MANUS_SINISTRA);
        q = _sedes(s, "wall_hang", 0.5f, HEROIS_MANUS_SINISTRA);
        CREDO_VERUM(_prope(p.y, q.y, 0.06f));
        CREDO_VERUM(_prope(p.z, q.z, 0.06f));
    }
    CREDO_GRADUS("cauda longa supra humum manet");
    per (j = ZEPHYRUM; j < X; j++)
    {
        CREDO_VERUM(_sedes(b.statua, "walk", (f32)j * 0.04f,
            HEROIS_CAUDA_APEX).y > 0.05f);
    }
}

interior vacuum
_sectio_mores (
    CredoContextus* ctx)
{
    HerosFigura a = _legere("<figura titulus=\"x\" ex=\"fox\"/>");
    HerosFigura b = _legere("<figura titulus=\"x\" ex=\"fox\">"
        "<mores furtum=\"1\" cauda=\"60\"/></figura>");
    HerosFigura c = _legere("<figura titulus=\"x\" ex=\"fox\">"
        "<gestus titulus=\"idle\"><nota tempus=\"0\" pars=\"pelvis\""
        " v=\"0 -0.4 0 0\"/></gestus></figura>");

    (vacuum)ctx;
    CREDO_NON_NIHIL(b.statua);
    CREDO_NON_NIHIL(c.statua);
    CREDO_GRADUS("furtivus humilior est, cauda sublata");
    CREDO_VERUM(_sedes(b.statua, "walk", 0.1f, HEROIS_CAPUT).y
        < _sedes(a.statua, "walk", 0.1f, HEROIS_CAPUT).y - 0.05f);
    CREDO_VERUM(_sedes(b.statua, "idle", 0.1f, HEROIS_CAUDA_APEX).z
        < _sedes(a.statua, "idle", 0.1f, HEROIS_CAUDA_APEX).z);
    CREDO_GRADUS("pugna eadem: ictus et durationes non mutantur");
    CREDO_VERUM(_prope(b.statua->cycli[_cyclus(b.statua, "attack_1")
        ].duratio, heros_motus_duratio("attack_1"), 0.0001f));
    CREDO_GRADUS("gestus partem suam solam mutat");
    CREDO_VERUM(_sedes(c.statua, "idle", 0.1f, HEROIS_CAPUT).y
        < _sedes(a.statua, "idle", 0.1f, HEROIS_CAPUT).y - 0.1f);
    CREDO_VERUM(_prope(_sedes(c.statua, "idle", 0.1f,
        HEROIS_PES_SINISTER).y, _sedes(a.statua, "idle", 0.1f,
            HEROIS_PES_SINISTER).y, 0.001f));
    CREDO_VERUM(_prope(_sedes(c.statua, "run", 0.1f, HEROIS_CAPUT).y,
        _sedes(a.statua, "run", 0.1f, HEROIS_CAPUT).y, 0.0001f));
}

interior vacuum
_sectio_partes (
    CredoContextus* ctx)
{
    hic_manens constans character* constans FIGURAE[] = {
        "fox", "raccoon", "mushroom", "rabbit", "salamander"
    };
               character  heroes[] = "heroes";
             HerosFigura  f;
                  Statua* s;
                     i32  k;
                     i32  j;

    (vacuum)ctx;
    CREDO_GRADUS("plagulae figuras notas reddunt");
    per (k = ZEPHYRUM; k < V; k++)
    {
        f = heros_descriptionem_legere(heros_fons_directorii(heroes,
            chorda_ex_literis(FIGURAE[k], piscina_suitae),
            piscina_suitae), heros_fons_directorii, heroes,
            piscina_suitae);
        CREDO_NON_NIHIL(f.statua);
        s = k == ZEPHYRUM ? heros_vulpes(piscina_suitae)
            : k == I ? heros_procyon(piscina_suitae)
            : k == II ? heros_fungus(piscina_suitae)
            : k == III ? heros_cunicula(piscina_suitae)
            : heros_salamandra(piscina_suitae);
        CREDO_AEQUALIS_I32(f.statua->verticum, s->verticum);
        per (j = ZEPHYRUM; j < (i32)HEROIS_ARTICULI; j++)
        {
            constans StatuaPars* a = &f.statua->partes[j];
            constans StatuaPars* b = &s->partes[j];

            CREDO_AEQUALIS_I32(a->indicum, b->indicum);
        }
        /* vertices iidem, ordine articulorum; textura alibi iacet */
        CREDO_VERUM(memcmp(f.statua->positiones, s->positiones,
            (memoriae_index)s->verticum * III * magnitudo(f32))
            == ZEPHYRUM);
    }
    CREDO_GRADUS("lucent quae lucere debent, in figura mixta quoque");
    f = _legere("<figura titulus=\"x\" ex=\"fox\">"
        "<corpus crura=\"0.8\" cauda=\"1.2\"/>"
        "<pars genus=\"salamandra.cauda\"/>"
        "<pars genus=\"cunicula.vestis\"/></figura>");
    CREDO_NON_NIHIL(f.statua);
    CREDO_AEQUALIS_I32(f.statua->materiarum, II);
    per (k = ZEPHYRUM; k < f.statua->nodorum; k++)
    {
        constans StatuaRete* rete = &f.statua->retia[
            f.statua->nodi[k].rete];
                         b32 caudae = k == (i32)HEROIS_CAUDA
                             || k == (i32)HEROIS_CAUDA_APEX
                             || k == (i32)HEROIS_CAUDA_CUSPIS;

        CREDO_AEQUALIS_I32(rete->partium, caudae ? II : I);
    }
    CREDO_GRADUS("partes aliunde sumptae, aliae expulsae");
    f = _legere("<figura titulus=\"x\" ex=\"fox\">"
        "<pars genus=\"cunicula.vestis\"/>"
        "<pars genus=\"procyon.cauda\"/>"
        "<sine pars=\"sarcina\"/></figura>");
    CREDO_NON_NIHIL(f.statua);
    CREDO_VERUM(f.statua->partes[HEROIS_STOLA_ANTERIOR].indicum
        > ZEPHYRUM);
    CREDO_AEQUALIS_I32(f.statua->partes[HEROIS_SARCINA].indicum,
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(f.statua->partes[
        HEROIS_LACINIA_SINISTRA].indicum,
        heros_cunicula(piscina_suitae)->partes[HEROIS_LACINIA_SINISTRA
            ].indicum);
    CREDO_VERUM(f.latus_vestis > 0.0f);
}

interior vacuum
_sectio_suricata (
    CredoContextus* ctx)
{
    /* quae pingi debent */
    hic_manens constans i32 PICTI[] = {
        HEROIS_CORPUS, HEROIS_CAPUT, HEROIS_AURIS_SINISTRA,
        HEROIS_AURIS_DEXTRA, HEROIS_MANUS_SINISTRA, HEROIS_MANUS_DEXTRA,
        HEROIS_LACINIA_SINISTRA, HEROIS_LACINIA_DEXTRA,
        HEROIS_TIBIA_DEXTRA, HEROIS_PES_SINISTER,
        HEROIS_CAUDA, HEROIS_CAUDA_APEX, HEROIS_CAUDA_CUSPIS,
        HEROIS_FOCALE, HEROIS_BACULUM, HEROIS_BACULUM_SARCINAE
    };
      character heroes[]   = "heroes";
      character titulus[]  = "meerkat";
    HerosFigura f;
    HerosFigura mixta;
            i32 k;

    (vacuum)ctx;
    f = heros_descriptionem_legere(heros_fons_directorii(heroes,
        chorda_ex_literis(titulus, piscina_suitae), piscina_suitae),
        heros_fons_directorii, heroes, piscina_suitae);
    CREDO_NON_NIHIL(f.statua);
    CREDO_GRADUS("omnia adsunt, nihil lucet, bracae manus foras tenent");
    per (k = ZEPHYRUM; k < (i32)(magnitudo(PICTI)
        / magnitudo(PICTI[ZEPHYRUM])); k++)
    {
        CREDO_VERUM(heros_nodus_pingitur(f.statua, PICTI[k]));
    }
    CREDO_AEQUALIS_I32(f.statua->materiarum, I);
    CREDO_VERUM(f.latus_vestis > 0.0f);
    CREDO_GRADUS("nihil sub solo iacet");
    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        StereometriaMatrix m[HEROIS_ARTICULI];

        statua_positura(f.statua, -1, 0.0f, m);
        CREDO_VERUM(m[k].e[XIII] > -0.001f);
    }
    CREDO_GRADUS("collare et sibilum vulpes quoque fert");
    mixta = _legere("<figura titulus=\"x\" ex=\"fox\">"
        "<sine pars=\"focale\"/><pars genus=\"suricata.collare\"/>"
        "<pars genus=\"suricata.sibilus\"/></figura>");
    CREDO_NON_NIHIL(mixta.statua);
    CREDO_VERUM(heros_nodus_pingitur(mixta.statua, HEROIS_FOCALE));
}

interior vacuum
_sectio_draco (
    CredoContextus* ctx)
{
    /* quae pingi debent */
    hic_manens constans i32 PICTI[] = {
        HEROIS_CORPUS, HEROIS_CAPUT, HEROIS_PILLEUS, HEROIS_PERSPICILLA,
        HEROIS_MANUS_SINISTRA, HEROIS_MANUS_DEXTRA,
        HEROIS_STOLA_ANTERIOR, HEROIS_STOLA_POSTERIOR,
        HEROIS_LACINIA_SINISTRA, HEROIS_LACINIA_DEXTRA,
        HEROIS_PES_SINISTER, HEROIS_PES_DEXTER, HEROIS_CAUDA,
        HEROIS_CAUDA_APEX, HEROIS_CAUDA_CUSPIS, HEROIS_BACULUM,
        HEROIS_BACULUM_SARCINAE
    };
      character heroes[]   = "heroes";
      character titulus[]  = "dragon_wizard";
    HerosFigura f;
    HerosFigura nuda;
            i32 k;

    (vacuum)ctx;
    f = heros_descriptionem_legere(heros_fons_directorii(heroes,
        chorda_ex_literis(titulus, piscina_suitae), piscina_suitae),
        heros_fons_directorii, heroes, piscina_suitae);
    CREDO_NON_NIHIL(f.statua);
    CREDO_GRADUS("omnia adsunt, lucerna lucet");
    per (k = ZEPHYRUM; k < (i32)(magnitudo(PICTI)
        / magnitudo(PICTI[ZEPHYRUM])); k++)
    {
        CREDO_VERUM(heros_nodus_pingitur(f.statua, PICTI[k]));
    }
    CREDO_AEQUALIS_I32(f.statua->materiarum, II);
    CREDO_GRADUS("iaccus exuitur, bracchia manent");
    nuda = _legere("<figura titulus=\"x\" ex=\"dragon_wizard\">"
        "<sine pars=\"vestis\"/><sine pars=\"manicae_latae\"/>"
        "</figura>");
    CREDO_NON_NIHIL(nuda.statua);
    CREDO_VERUM(nuda.statua->partes[HEROIS_CORPUS].indicum
        < f.statua->partes[HEROIS_CORPUS].indicum);
    CREDO_VERUM(heros_nodus_pingitur(nuda.statua,
        HEROIS_MANUS_SINISTRA));
}

interior vacuum
_sectio_unicornis (
    CredoContextus* ctx)
{
    hic_manens constans i32 PICTI[] = {
        HEROIS_CORPUS, HEROIS_CAPUT, HEROIS_PILLEUS,
        HEROIS_MANUS_SINISTRA, HEROIS_MANUS_DEXTRA,
        HEROIS_STOLA_ANTERIOR, HEROIS_STOLA_POSTERIOR,
        HEROIS_LACINIA_SINISTRA, HEROIS_LACINIA_DEXTRA,
        HEROIS_SINUS_SINISTER, HEROIS_SINUS_DEXTER, HEROIS_PALLIUM,
        HEROIS_PES_SINISTER, HEROIS_PES_DEXTER, HEROIS_CAUDA,
        HEROIS_CAUDA_APEX, HEROIS_CAUDA_CUSPIS, HEROIS_SCINTILLA
    };
      character heroes[]   = "heroes";
      character titulus[]  = "unicorn";
      character draco[]    = "dragon_wizard";
    HerosFigura f;
    HerosFigura d;
    HerosCorpus c;
            i32 k;

    (vacuum)ctx;
    f = heros_descriptionem_legere(heros_fons_directorii(heroes,
        chorda_ex_literis(titulus, piscina_suitae), piscina_suitae),
        heros_fons_directorii, heroes, piscina_suitae);
    d = heros_descriptionem_legere(heros_fons_directorii(heroes,
        chorda_ex_literis(draco, piscina_suitae), piscina_suitae),
        heros_fons_directorii, heroes, piscina_suitae);
    CREDO_NON_NIHIL(f.statua);
    CREDO_NON_NIHIL(d.statua);
    CREDO_GRADUS("omnia adsunt, otia duo");
    per (k = ZEPHYRUM; k < (i32)(magnitudo(PICTI)
        / magnitudo(PICTI[ZEPHYRUM])); k++)
    {
        CREDO_VERUM(heros_nodus_pingitur(f.statua, PICTI[k]));
    }
    CREDO_AEQUALIS_I32(f.otiorum, II);
    CREDO_GRADUS("trica non cauda est; cauda draconis non trica");
    CREDO_VERUM(heros_tricam_gerit(f.statua, HEROIS_CAUDA,
        HEROIS_CAUDA_CUSPIS, HEROIS_BRACCHIUM_SINISTRUM));
    CREDO_FALSUM(heros_tricam_gerit(d.statua, HEROIS_CAUDA,
        HEROIS_CAUDA_CUSPIS, HEROIS_BRACCHIUM_SINISTRUM));
    CREDO_GRADUS("ambitus corporis ex trica non legitur");
    CREDO_VERUM(heros_corpus_ex_statua(&c, f.statua));
    CREDO_VERUM(_prope(c.p.ambitus, 1.0f, 0.01f));
    CREDO_GRADUS("ictu cornu prorsum tendit, stella ante caput micat");
    CREDO_VERUM(_sedes(f.statua, "attack_1", 0.22f,
        HEROIS_SCINTILLA).z > _sedes(f.statua, "attack_1", 0.22f,
            HEROIS_CAPUT).z + 0.5f);
    CREDO_GRADUS("sine solo: scandit, non currit");
    CREDO_VERUM(heros_pannus_sine_solo(f.statua, (s32)_cyclus(f.statua,
        "climb")));
    CREDO_FALSUM(heros_pannus_sine_solo(f.statua, (s32)_cyclus(
        f.statua, "run")));
    CREDO_FALSUM(heros_pannus_sine_solo(f.statua, -1));
}

interior vacuum
_sectio_formae (
    CredoContextus* ctx)
{
    HerosFigura f = _legere("<figura titulus=\"x\" ex=\"fox\">"
        "<pictura titulus=\"cutis\" modus=\"maculae\" color=\"#222\""
        " alter=\"#f80\" magnitudo=\"8\"/>"
        "<forma pars=\"cauda\">"
        "<tubus articulus=\"cauda\" pictura=\"cutis\""
        " via=\"0 1.6 -0.3 0.2, 0 1.1 -0.6 0.15, 0 0.8 -0.9 0\"/>"
        "</forma>"
        "<forma pars=\"calcaria\">"
        "<globus articulus=\"pes_sin\" pictura=\"cutis\" par=\"verum\""
        " locus=\"0.2 0.2 -0.2\" radii=\"0.1 0.1 0.1\"/>"
        "<capsa articulus=\"pes_sin\" pictura=\"cutis\""
        " locus=\"0.2 0.2 -0.2\" dimidia=\"0.1 0.1 0.1\"/>"
        "</forma></figura>");
    Statua* v = heros_vulpes(piscina_suitae);
       i32  additi;

    (vacuum)ctx;
    CREDO_NON_NIHIL(f.statua);
    CREDO_VERUM(f.statua->partes[HEROIS_CAUDA].indicum > ZEPHYRUM);
    CREDO_AEQUALIS_I32(f.statua->partes[HEROIS_CAUDA_APEX].indicum,
        ZEPHYRUM);
    CREDO_GRADUS("par: in utroque latere; sine eo in uno");
    additi = f.statua->partes[HEROIS_PES_DEXTER].indicum
        - v->partes[HEROIS_PES_DEXTER].indicum;
    CREDO_VERUM(additi != ZEPHYRUM);
    CREDO_AEQUALIS_I32(f.statua->partes[HEROIS_PES_SINISTER].indicum
        - v->partes[HEROIS_PES_SINISTER].indicum, additi + XXXVI);
}

/* ambitus laciniarum figurae, ad corpus commune reductae */
interior f32
_latitudo_vestis (
    constans HerosFigura* f)
{
    HerosVestisForma v;

    heros_vestem_agnoscere(&v, f->statua, &f->corpus);
    redde v.adest ? v.latitudo : 0.0f;
}

interior vacuum
_sectio_vestiarium (
    CredoContextus* ctx)
{
    HerosFigura gracilis =
        _legere("<figura titulus=\"x\" ex=\"rabbit\">"
        "<pars genus=\"salamandra.vestis\"/></figura>");
    HerosFigura sua = _legere(
        "<figura titulus=\"x\" ex=\"salamander\"/>");
    HerosFigura lata = _legere("<figura titulus=\"x\" ex=\"mushroom\">"
        "<pars genus=\"salamandra.vestis\"/></figura>");
    HerosFigura manicata = _legere("<figura titulus=\"x\" ex=\"fox\">"
        "<pars genus=\"salamandra.truncus\"/>"
        "<pars genus=\"salamandra.manicae\"/></figura>");
    HerosFigura nuda = _legere("<figura titulus=\"x\" ex=\"fox\">"
        "<sine pars=\"bracchia\"/>"
        "<pars genus=\"vulpes.manus\"/></figura>");
     HerosVestisForma  forma;
               Statua* v = heros_vulpes(piscina_suitae);
               Statua* c = heros_cunicula(piscina_suitae);
          HerosCorpus  corpus;

    (vacuum)ctx;
    CREDO_NON_NIHIL(gracilis.statua);
    CREDO_NON_NIHIL(lata.statua);
    CREDO_GRADUS("vestis lati corporis latior est");
    CREDO_VERUM(_latitudo_vestis(&gracilis) > 0.1f);
    imprimere("  latitudines %.3f %.3f\n",
        (duplex)_latitudo_vestis(&sua),
        (duplex)_latitudo_vestis(&lata));
    CREDO_VERUM(_latitudo_vestis(&lata) > _latitudo_vestis(&sua)
        + 0.02f);
    CREDO_GRADUS("genus vestis ex laciniis: limus, stola, tunica");
    heros_vestem_agnoscere(&forma, gracilis.statua, &gracilis.corpus);
    CREDO_VERUM(forma.adest && forma.clausa && forma.longa);
    (vacuum)heros_corpus_ex_statua(&corpus, c);
    heros_vestem_agnoscere(&forma, c, &corpus);
    CREDO_VERUM(forma.adest && forma.stola);
    (vacuum)heros_corpus_ex_statua(&corpus, v);
    heros_vestem_agnoscere(&forma, v, &corpus);
    CREDO_VERUM(forma.adest && !forma.stola && !forma.clausa);
    CREDO_GRADUS("manicae alienae: a bracchio solum manus manet");
    CREDO_NON_NIHIL(manicata.statua);
    CREDO_NON_NIHIL(nuda.statua);
    CREDO_VERUM(nuda.statua->partes[HEROIS_BRACCHIUM_SINISTRUM].indicum
        < v->partes[HEROIS_BRACCHIUM_SINISTRUM].indicum);
    CREDO_VERUM(manicata.statua->partes[
        HEROIS_BRACCHIUM_SINISTRUM].indicum > ZEPHYRUM);
}

interior vacuum
_sectio_caput (
    CredoContextus* ctx)
{
           HerosVultus a;
           HerosVultus b;
          HerosAptatio t;
    StereometriaVector p;

    (vacuum)ctx;
    memset(&a, ZEPHYRUM, magnitudo(a));
    memset(&b, ZEPHYRUM, magnitudo(b));
    a.adest            = b.adest = VERUM;
    a.oculi_y          = 2.9f;
    b.oculi_y          = 3.0f;
    a.oculi_z          = 0.4f;
    b.oculi_z          = 0.5f;
    a.frons[ZEPHYRUM]  = 0.4f;
    b.frons[ZEPHYRUM]  = 0.44f;
    heros_pilleum_aptare(&t, &a, &b, NIHIL);
    p = heros_aptatio_deformator(&t, (s32)HEROIS_PERSPICILLA,
        stereometria_vector(0.2f, 2.9f, 0.5f));
    CREDO_GRADUS("perspicilla moventur, non laxantur");
    CREDO_VERUM(_prope(p.x, 0.2f, 1e-4f) && _prope(p.y, 3.0f, 1e-4f)
        && _prope(p.z, 0.6f, 1e-4f));
    p = heros_aptatio_deformator(&t, (s32)HEROIS_PILLEUS,
        stereometria_vector(0.5f, 3.2f, 0.0f));
    CREDO_GRADUS("pilleus ascendit et laxatur");
    CREDO_VERUM(_prope(p.x, 0.55f, 1e-3f) && _prope(p.y, 3.3f, 1e-4f));
    CREDO_GRADUS("caput angustius pilleum non stringit");
    b.frons[ZEPHYRUM] = 0.3f;
    heros_pilleum_aptare(&t, &a, &b, NIHIL);
    CREDO_VERUM(_prope(t.capitis, 1.0f, 1e-5f));
    CREDO_GRADUS("sine oculis nihil movetur");
    b.adest = FALSUM;
    heros_pilleum_aptare(&t, &a, &b, NIHIL);
    CREDO_VERUM(t.vultus_y == 0.0f && t.vultus_z == 0.0f);
}

/* pixela quorum color prope @c est */
interior i32
_pixela (
    constans Statua* s,
                 i8  r,
                 i8  g,
                 i8  b)
{
     constans Imago* m = s->texturae;
                i32  n = ZEPHYRUM;
                i32  k;

    per (k = ZEPHYRUM; k < m->latitudo * m->altitudo; k++)
    {
        constans i8* p   = m->pixela + k * IV;
                s32  dr  = (s32)p[ZEPHYRUM] - (s32)r;
                s32  dg  = (s32)p[I] - (s32)g;
                s32  db  = (s32)p[II] - (s32)b;

        n += dr * dr + dg * dg + db * db < 1600 ? I : ZEPHYRUM;
    }
    redde n;
}

interior vacuum
_sectio_tinctura (
    CredoContextus* ctx)
{
    HerosFigura a = _legere("<figura titulus=\"x\" ex=\"fox\"/>");
    HerosFigura b = _legere("<figura titulus=\"x\" ex=\"fox\">"
        "<tinctura ex=\"#c8601e\" ad=\"#3048c8\"/></figura>");

    (vacuum)ctx;
    CREDO_NON_NIHIL(a.statua);
    CREDO_NON_NIHIL(b.statua);
    CREDO_GRADUS("rufus caeruleus fit, vertices manent");
    CREDO_AEQUALIS_I32(a.statua->verticum, b.statua->verticum);
    CREDO_VERUM(_pixela(a.statua, 0x30, 0x48, 0xc8) < 200u);
    CREDO_VERUM(_pixela(b.statua, 0x30, 0x48, 0xc8) > 2000u);
}

interior vacuum
_sectio_otium (
    CredoContextus* ctx)
{
    HerosFigura a = _legere("<figura titulus=\"x\" ex=\"fox\">"
        "<otium titulus=\"salutat\" duratio=\"5\">"
        "<nota tempus=\"2\" pars=\"manus_sin\""
        " v=\"0.8 3 0.1 0\"/>"
        "<nota tempus=\"2\" pars=\"focale\" v=\"0 1 0 1\"/>"
        "</otium></figura>");
    s32 c;

    (vacuum)ctx;
    CREDO_NON_NIHIL(a.statua);
    CREDO_GRADUS("otium proprium; otia vulpis manent");
    c = _cyclus(a.statua, "otium_salutat");
    CREDO_MAIOR_AUT_AEQUALIS_S32(c, ZEPHYRUM);
    CREDO_MAIOR_AUT_AEQUALIS_S32(_cyclus(a.statua, "otium_prospicit"),
        ZEPHYRUM);
    CREDO_VERUM(_prope(a.statua->cycli[c].duratio, 5.0f, 0.0001f));
    CREDO_GRADUS("a quiete incipit, manum tollit, in quietem redit");
    CREDO_VERUM(_prope(_sedes(a.statua, "otium_salutat", 0.0f,
        HEROIS_MANUS_SINISTRA).y, _sedes(a.statua, "idle", 0.0f,
            HEROIS_MANUS_SINISTRA).y, 0.001f));
    CREDO_VERUM(_sedes(a.statua, "otium_salutat", 2.0f,
        HEROIS_MANUS_SINISTRA).y > 1.3f * _sedes(a.statua, "idle",
            0.0f, HEROIS_MANUS_SINISTRA).y);
    CREDO_VERUM(_prope(_sedes(a.statua, "otium_salutat", 4.99f,
        HEROIS_MANUS_SINISTRA).y, _sedes(a.statua, "idle", 0.0f,
            HEROIS_MANUS_SINISTRA).y, 0.01f));
}

interior vacuum
_sectio_recusat (
    CredoContextus* ctx)
{
    nomen structura {
        constans character* textus;
        constans character* causa;
                       i32  linea;
    } Mala;
    hic_manens constans Mala MALA[] = {
        { "<figura titulus=\"x\">\n<corpus crura=\"9\"/></figura>",
          "must be from 0.25 to 4", II },
        { "<figura titulus=\"x\">\n<corpus crura=\"longa\"/></figura>",
          "needs 1 number", II },
        { "<figura titulus=\"x\">\n\n<pars genus=\"vulpes.ala\"/>"
          "</figura>", "there is no part 'vulpes.ala'", III },
        { "<figura titulus=\"x\" ex=\"draco\"/>",
          "there is no character 'draco'", I },
        { "<figura titulus=\"x\" ex=\"../fox\"/>",
          "there is no character", I },
        { "<figura titulus=\"x\"><forma pars=\"a\"><globus"
          " articulus=\"ala\" pictura=\"p\" locus=\"0 0 0\""
          " radii=\"1 1 1\"/></forma></figura>",
          "there is no <pictura> 'p'", I },
        { "<figura titulus=\"x\"><pictura titulus=\"p\""
          " color=\"#123\"/><forma pars=\"a\"><globus"
          " articulus=\"ala\" pictura=\"p\" locus=\"0 0 0\""
          " radii=\"1 1 1\"/></forma></figura>",
          "there is no joint 'ala'", I },
        { "<figura titulus=\"x\"><pictura titulus=\"p\""
          " color=\"rubrum\"/></figura>", "needs a color", I },
        { "<figura titulus=\"x\"><ala/></figura>",
          "unknown element <ala>", I },
        { "<figura titulus=\"x\"/>", "no shapes", ZEPHYRUM },
        { "<figura titulus=\"x\"><mores saltus=\"2\"/></figura>",
          "must be from 0 to 1", I },
        { "<figura titulus=\"x\"><otium genus=\"vulpes.salit\"/>"
          "</figura>", "there is no idle move 'vulpes.salit'", I },
        { "<figura titulus=\"x\"><otium titulus=\"a\" duratio=\"1\"/>"
          "</figura>", "must be from 1.5 to 12 seconds", I },
        { "<figura titulus=\"x\"><otium duratio=\"4\"/></figura>",
          "needs 1 to 32 letters", I },
        { "<figura titulus=\"x\"><gestus titulus=\"salta\"/></figura>",
          "there is no move 'salta'", I },
        { "<figura titulus=\"x\"><gestus titulus=\"idle\">\n"
          "<nota tempus=\"9\" pars=\"caput\" v=\"0 0 0 0\"/></gestus>"
          "</figura>", "must be from 0 to 3.20", II },
        { "<figura titulus=\"x\"><gestus titulus=\"idle\">"
          "<nota tempus=\"1\" pars=\"nasus\" v=\"0 0 0 0\"/></gestus>"
          "</figura>", "there is no body part 'nasus'", I },
        { "<res titulus=\"x\"/>", "must be <figura>", I }
    };
    i32 k;

    (vacuum)ctx;
    per (k = ZEPHYRUM; k < (i32)(magnitudo(MALA)
        / magnitudo(MALA[ZEPHYRUM])); k++)
    {
        HerosFigura f = _legere(MALA[k].textus);

        CREDO_GRADUS(MALA[k].causa);
        CREDO_NIHIL(f.statua);
        CREDO_VERUM(_continet(f.causa, MALA[k].causa));
        CREDO_AEQUALIS_I32(f.linea, MALA[k].linea);
    }
}

interior vacuum
_scribe (
    constans character* via,
    constans character* textus)
{
    CREDO_VERUM(filum_scribere(via, chorda_ex_literis(textus,
        piscina_suitae)));
}

interior vacuum
_sectio_officina (
    CredoContextus* ctx)
{
    hic_manens constans character  VIA[]     = "officina-proba.stml";
    hic_manens constans character  PARENS[]  = "officina-parens.stml";
                    HerosOfficina* o;
                              i32  prior;

    (vacuum)ctx;
    (vacuum)filum_delere(PARENS);
    _scribe(VIA, "<figura titulus=\"p\" ex=\"officina-parens\"/>");
    CREDO_GRADUS("parens deest: causa nominata, figura nulla");
    o = heros_officina_creare(VIA, piscina_suitae);
    CREDO_NON_NIHIL(o);
    CREDO_NON_NIHIL(heros_officina_monitum(o));
    CREDO_AEQUALIS_I32(heros_officina_octeti(o).mensura, ZEPHYRUM);
    CREDO_NON_NIHIL(heros_officina_nuntium_sumere(o));
    CREDO_NIHIL(heros_officina_nuntium_sumere(o));
    CREDO_GRADUS("parens scriptus: figura sponte struitur");
    _scribe(PARENS, "<figura titulus=\"q\">"
        "<pars genus=\"vulpes.cauda\"/></figura>");
    CREDO_VERUM(heros_officina_curare(o, 1000u));
    prior = heros_officina_octeti(o).mensura;
    CREDO_VERUM(prior > ZEPHYRUM);
    CREDO_NIHIL(heros_officina_monitum(o));
    CREDO_GRADUS("nihil mutatum, aut nimis cito: nihil fit");
    CREDO_FALSUM(heros_officina_curare(o, 1100u));
    CREDO_FALSUM(heros_officina_curare(o, 2000u));
    CREDO_GRADUS("parens mutatus filium mutat");
    _scribe(PARENS, "<figura titulus=\"q\">"
        "<pars genus=\"vulpes.cauda\"/><pars genus=\"vulpes.caput\"/>"
        "</figura>");
    CREDO_VERUM(heros_officina_curare(o, 3000u));
    CREDO_VERUM(heros_officina_octeti(o).mensura > prior);
    prior = heros_officina_octeti(o).mensura;
    CREDO_GRADUS("plagula fracta: figura prior manet");
    _scribe(VIA, "<figura titulus=\"p\" ex=\"officina-par");
    CREDO_FALSUM(heros_officina_curare(o, 4000u));
    CREDO_NON_NIHIL(heros_officina_monitum(o));
    CREDO_AEQUALIS_I32(heros_officina_octeti(o).mensura, prior);
    heros_officina_destruere(o);
    (vacuum)filum_delere(VIA);
    (vacuum)filum_delere(PARENS);
}

interior b32
_idem (
                chorda  c,
    constans character* quid)
{
    redde c.mensura == (i32)strlen(quid) && memcmp(c.datum, quid,
        (memoriae_index)c.mensura) == ZEPHYRUM;
}

interior vacuum
_sectio_gestus (
    CredoContextus* ctx)
{
                        character heroes[] = "heroes";
    hic_manens constans HerosNota UNA[] = {
        { 0.0f, PARS_CAPUT, { 10.0f, 20.0f, 0.0f, 0.0f } },
        { 0.25f, PARS_CAPUT, { -5.0f, 0.0f, 0.0f, 0.0f } }
    };
    constans character* PRIUS = "<figura titulus=\"p\">\r\n"
        "  <!-- <gestus titulus=\"idle\"/> -->\r\n"
        "  <gestus titulus=\"talk\"></gestus>\r\n"
        "  <pars genus=\"vulpes.caput\"/>\r\n</figura>\r\n";
    constans character* POST = "<figura titulus=\"p\">\r\n"
        "  <!-- <gestus titulus=\"idle\"/> -->\r\n"
        "  <gestus titulus=\"talk\"></gestus>\r\n"
        "  <pars genus=\"vulpes.caput\"/>\r\n"
        "  <gestus titulus=\"idle\">\r\n"
        "    <nota pars=\"caput\" tempus=\"0\" v=\"10 20 0 0\"/>\r\n"
        "    <nota pars=\"caput\" tempus=\"0.25\" v=\"-5 0 0 0\"/>\r\n"
        "  </gestus>\r\n</figura>\r\n";
      HerosNota notae[XXXII];
    HerosFigura f;
         chorda prius = chorda_ex_literis(PRIUS, piscina_suitae);
         chorda c;
            i32 n;
            i32 k;

    (vacuum)ctx;
    CREDO_GRADUS("gestus novus additur, notae hominis manent");
    c = heros_gestum_scribere(prius, "idle", UNA, II, piscina_suitae);
    CREDO_VERUM(_idem(c, POST));
    CREDO_GRADUS("iterum idem: nihil crescit; sublatus: ut prius");
    c = heros_gestum_scribere(c, "idle", UNA, II, piscina_suitae);
    CREDO_VERUM(_idem(c, POST));
    c = heros_gestum_scribere(c, "idle", NIHIL, ZEPHYRUM,
        piscina_suitae);
    CREDO_VERUM(_idem(c, PRIUS));
    CREDO_GRADUS("figura sine liberis; textus alienus recusatur");
    c = heros_gestum_scribere(chorda_ex_literis(
        "<figura titulus=\"p\" ex=\"fox\"/>", piscina_suitae), "idle",
        UNA, I, piscina_suitae);
    CREDO_VERUM(_idem(c, "<figura titulus=\"p\" ex=\"fox\">\n"
        "  <gestus titulus=\"idle\">\n"
        "    <nota pars=\"caput\" tempus=\"0\" v=\"10 20 0 0\"/>\n"
        "  </gestus>\n</figura>"));
    f = heros_descriptionem_legere(c, heros_fons_directorii,
        heroes, piscina_suitae);
    CREDO_NON_NIHIL(f.statua);
    CREDO_AEQUALIS_I32(f.gestuum, I);
    c = heros_gestum_scribere(chorda_ex_literis("salve",
        piscina_suitae), "idle", UNA, I, piscina_suitae);
    CREDO_AEQUALIS_I32(c.mensura, ZEPHYRUM);

    CREDO_GRADUS("otium proprium post commune, durationem suam tenet");
    c = heros_otium_scribere(chorda_ex_literis(
        "<figura titulus=\"p\" ex=\"fox\">\n"
        "  <otium genus=\"vulpes.prospicit\"/>\n</figura>",
        piscina_suitae), "prospicit", 5.6f, UNA, I, piscina_suitae);
    CREDO_VERUM(_idem(c, "<figura titulus=\"p\" ex=\"fox\">\n"
        "  <otium genus=\"vulpes.prospicit\"/>\n"
        "  <otium titulus=\"prospicit\" duratio=\"5.6\">\n"
        "    <nota pars=\"caput\" tempus=\"0\" v=\"10 20 0 0\"/>\n"
        "  </otium>\n</figura>"));
    f = heros_descriptionem_legere(c, heros_fons_directorii,
        heroes, piscina_suitae);
    CREDO_NON_NIHIL(f.statua);
    CREDO_AEQUALIS_I32(f.otiorum, II);

    CREDO_GRADUS("notae communes cuique parti, tempore crescentes");
    n = heros_motus_notas_legere(NIHIL, "walk", (i32)PARS_PES_S, notae,
        XXXII);
    CREDO_AEQUALIS_I32(n, VIII);
    n = heros_motus_notas_legere(NIHIL, "attack_1", (i32)PARS_MANUS_D,
        notae, XXXII);
    CREDO_MAIOR_I32(n, I);
    per (k = I; k < n; k++)
    {
        CREDO_VERUM(notae[k].tempus > notae[k - I].tempus);
    }
    CREDO_AEQUALIS_I32(heros_motus_notas_legere(NIHIL, "nusquam",
        ZEPHYRUM, notae, XXXII), ZEPHYRUM);
    CREDO_VERUM(heros_motus_speculum("wall_shuffle_right")
        != heros_motus_speculum("wall_shuffle_left"));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "corpus", _sectio_corpus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iter", _sectio_iter, NIHIL, NIHIL, NIHIL, NIHIL },
    { "motus", _sectio_motus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mundus", _sectio_mundus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mores", _sectio_mores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "partes", _sectio_partes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "suricata", _sectio_suricata, NIHIL, NIHIL, NIHIL, NIHIL },
    { "draco", _sectio_draco, NIHIL, NIHIL, NIHIL, NIHIL },
    { "unicornis", _sectio_unicornis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "formae", _sectio_formae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vestiarium", _sectio_vestiarium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "caput", _sectio_caput, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gestus", _sectio_gestus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tinctura", _sectio_tinctura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "officina", _sectio_officina, NIHIL, NIHIL, NIHIL, NIHIL },
    { "otium", _sectio_otium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusat", _sectio_recusat, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    s32 exitus;

    piscina_suitae  = piscina_generare_dynamicum(
        "probatio_heros_descriptio", I << XXII);
    exitus          = credo_suitam_currere("heros_descriptio",
        SECTIONES);
    piscina_destruere(piscina_suitae);
    redde exitus;
}
