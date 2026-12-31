/* probatio_conclave.c - conclavia: consilium sine vitiis in omni
 * mensura, omnia attinguntur, domus oppidi conclave idem semper dat */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "conclave.h"
#include "conclave_statua.h"
#include "conclave_visus.h"
#include "mundus.h"
#include "mundus_lusor.h"
#include "mundus_solum.h"
#include "oppidum.h"
#include "oppidum_clivus.h"
#include "oppidum_conclave.h"
#include "oppidum_munia.h"
#include "oppidum_munia_statua.h"
#include "oppidum_rete.h"
#include "statua_concursus.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define SEMINA     XVI
#define UNITAS     ((f32)CONCLAVE_UNITAS)

/* quot loca ante res (mensam, furnum, lectum ...) persona ab ianua
 * attingere NON possit; ianua ipsa quoque numeratur */
interior s32
_non_attacta (
              Piscina* piscina,
    constans Conclave* c)
{
           MundusSolum* s = conclave_solum_struere(piscina, c);
                    i8* visa;
                   s32  vitia = ZEPHYRUM;
                   s32  k;

    si (!s)
    {
        redde C;
    }
    visa = (i8*)piscina_allocare(piscina, s->latitudo * s->altitudo);
    si (mundus_solum_attingere(s, (f32)c->introitus_x / UNITAS,
        (f32)c->introitus_z / UNITAS, MUNDUS_CORPORIS_RADIUS, visa,
        piscina) == ZEPHYRUM)
    {
        redde C;
    }
    per (k = -I; k < c->rerum; k++)
    {
        /* longe ab ora rei manus porrigitur: 1.4 */
        f32 x      = (f32)c->petitio.ianua.x / UNITAS;
        f32 z      = 0.62f;
        f32 a      = 0.3f;
        f32 b      = 0.3f;
        b32 tacta  = FALSUM;
        i32 i;
        i32 j;

        si (k >= ZEPHYRUM)
        {
            s32 semi_x;
            s32 semi_z;

            si (!c->res[k].solida)
            {
                perge;
            }
            conclave_vestigium(&c->res[k], &semi_x, &semi_z);
            x = (f32)c->res[k].x / UNITAS;
            z = (f32)c->res[k].z / UNITAS;
            a = (f32)semi_x / UNITAS + 1.4f;
            b = (f32)semi_z / UNITAS + 1.4f;
        }
        per (j = ZEPHYRUM; j < s->altitudo && !tacta; j++)
        {
            per (i = ZEPHYRUM; i < s->latitudo && !tacta; i++)
            {
                f32 u = s->origo_x + ((f32)i + 0.5f)
                    / (f32)MUNDUS_CELLAE_PER_UNITATEM - x;
                f32 v = s->origo_z + ((f32)j + 0.5f)
                    / (f32)MUNDUS_CELLAE_PER_UNITATEM - z;

                tacta = visa[j * s->latitudo + i] && u > -a && u < a
                    && v > -b && v < b;
            }
        }
        si (!tacta)
        {
            imprimere("  res %d (genus %d) non attingitur: %d x %d, ianua"
                " %d\n", (integer)k, k < ZEPHYRUM ? -I
                : (integer)c->res[k].genus,
                (integer)c->petitio.latitudo,
                (integer)c->petitio.profunditas,
                (integer)c->petitio.ianua.x);
            vitia++;
        }
    }
    redde vitia;
}

interior vacuum
_sectio_argumenta (
    CredoContextus* c)
{
    ConclavePetitio p;
           Conclave q;

    (vacuum)c;
    conclave_petitio_ordinaria(&p);
    CREDO_FALSUM(conclave_disponere(NIHIL, &q));
    CREDO_FALSUM(conclave_disponere(&p, NIHIL));
    p.munus = CONCLAVE_MUNERUM;
    CREDO_FALSUM(conclave_disponere(&p, &q));
    CREDO_NIHIL(conclave_solum_struere(NIHIL, NIHIL));
    CREDO_AEQUALIS_S32(oppidum_conclavia_legere(NIHIL, NIHIL, NIHIL,
        NIHIL, I), ZEPHYRUM);
}

interior vacuum
_sectio_mensurae (
    CredoContextus* c)
{
    Piscina* piscina  = piscina_generare_dynamicum("conclave", I << XX);
        s32  numerus  = ZEPHYRUM;
        s32  vitia    = ZEPHYRUM;
        s32  clausa   = ZEPHYRUM;
        s32  lata;
        s32  longa;
        s32  ianua;

    (vacuum)c;
    per (lata = 440; lata <= 720; lata += XL)
    {
        per (longa = 500; longa <= 720; longa += LV)
        {
            per (ianua = 90; ianua < lata - 80; ianua += 50)
            {
                ConclavePetitio p;
                       Conclave q;
                       Conclave r;

                conclave_petitio_ordinaria(&p);
                p.semen        = (i32)numerus;
                p.latitudo     = lata;
                p.profunditas  = longa;
                p.ianua.x      = ianua;
                p.furnus_x     = ianua > lata / II ? 80 : lata - 80;
                p.taberna.semi =
                    numerus & I ? p.taberna.semi : ZEPHYRUM;
                p.taberna.x = lata - ianua;
                si (   p.taberna.x > ianua - 110 && p.taberna.x < ianua
                    + 110)
                {
                    p.taberna.semi = ZEPHYRUM;
                }
                si (   !conclave_disponere(&p, &q)
                    || !conclave_disponere(&p, &r))
                {
                    vitia++;
                    perge;
                }
                si (   conclave_iudicare(&q) > ZEPHYRUM
                    && numerus % XVII == ZEPHYRUM)
                {
                    imprimere("  vitia %d: %d x %d ianua %d taberna %d\n",
                        (integer)conclave_iudicare(&q), (integer)lata,
                        (integer)longa, (integer)q.petitio.ianua.x,
                        (integer)q.petitio.taberna.x);
                }
            vitia       += conclave_iudicare(&q);
                vitia   += memcmp(&q, &r, magnitudo(q)) ? I : ZEPHYRUM;
                clausa  += _non_attacta(piscina, &q);
                numerus++;
                piscina_vacare(piscina);
            }
        }
    }
    imprimere("  conclavia %d\n", (integer)numerus);
    CREDO_AEQUALIS_S32(vitia, ZEPHYRUM);
    CREDO_AEQUALIS_S32(clausa, ZEPHYRUM);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_domus (
    CredoContextus* c)
{
    Piscina* piscina  = piscina_generare_dynamicum("conclave", I << XX);
        s32  numerus  = ZEPHYRUM;
        s32  vitia    = ZEPHYRUM;
        s32  clausa   = ZEPHYRUM;
        s32  lata;
        s32  longa;
        s32  ianua;

    (vacuum)c;
    per (lata = 440; lata <= 720; lata += 56)
    {
        per (longa = 560; longa <= 720; longa += 48)
        {
            per (ianua = 40; ianua < lata; ianua += 32)
            {
                ConclavePetitio p;
                       Conclave q;
                            s32 v;

                conclave_petitio_ordinaria(&p);
                p.semen      = (i32)numerus * 7919u;
                p.habitator  = numerus % CONCLAVE_HABITATORUM;
                p.munus        = numerus % V == I ? CONCLAVE_FERRARIA
                    : numerus % V == II ? CONCLAVE_CAUPONA
                    : CONCLAVE_DOMUS;
                p.focus        = (numerus & II) != ZEPHYRUM;
                p.latitudo     = lata;
                p.profunditas  = longa;
                p.ianua.x      = ianua;
                numerus++;
                si (!conclave_disponere(&p, &q))
                {
                    vitia++;
                    perge;
                }
                v = conclave_iudicare(&q);
                si (v)
                {
                    imprimere("  domus vitia %d: munus %d %d, %d x %d,"
                        " ianua %d, latus %d\n", (integer)v,
                        (integer)p.munus,
                        (integer)p.habitator,
                        (integer)q.petitio.latitudo,
                        (integer)q.petitio.profunditas,
                        (integer)q.petitio.ianua.x, (integer)q.latus);
                }
                vitia   += v;
                clausa  += _non_attacta(piscina, &q);
                piscina_vacare(piscina);
            }
        }
    }
    imprimere("  domus %d\n", (integer)numerus);
    CREDO_AEQUALIS_S32(vitia, ZEPHYRUM);
    CREDO_AEQUALIS_S32(clausa, ZEPHYRUM);
    piscina_destruere(piscina);
}

#define MORA_EXITUS 300    /* quadra: V secundae */

/* qui "deorsum" premit prope ianuam exit, etiam iuxta eam stans */
interior vacuum
_exire (
              Piscina* piscina,
    constans Conclave* c,
                  s32* temptata,
                  s32* haesit)
{
    MundusSolum* solum   = conclave_solum_struere(piscina, c);
            f32  ostium  = (f32)c->petitio.ianua.x / UNITAS;
            s32  k;

    /* extremi longius a pariete et a latere incipiunt */
    per (k = -VII; solum && k <= VII; k++)
    {
        MundusLusor l;
                f32 x = ostium + 0.45f * (f32)k;
                f32 z = k < -III || k > III ? -2.4f : -1.1f;
                s32 passus;

        mundus_lusor_initiare(&l, NIHIL);
        mundus_lusor_solum_ponere(&l, solum);
        si (   !mundus_lusor_ponere(&l, x, z)
            || fabs((f64)(l.corpus.x - x)) > 0.3
            || fabs((f64)(l.corpus.z - z)) > 0.3)
        {
            perge;
        }
        l.oculus_liber  = VERUM;
        l.oculi_gyrus   = conclave_gyrus(c);
        per (passus = ZEPHYRUM; passus < MORA_EXITUS
            && !conclave_in_limine(c,
            l.corpus.x, l.corpus.z); passus++)
        {
            l.manus_dextrorsum  = 0.0f;
            l.manus_sursum      = -1.0f;
            conclave_lusorem_ducere(c, &l);
            mundus_lusor_gradi(&l, 1.0f / 60.0f);
        }
        (*temptata)++;
        si (passus == MORA_EXITUS)
        {
            (*haesit)++;
            imprimere("  haesit: ostium %.2f semi %.2f, ab %+.2f, locus"
                " %.2f %.2f\n", (duplex)ostium,
                (duplex)c->petitio.ianua.semi / 64.0,
                0.45 * (duplex)k, (duplex)l.corpus.x,
                (duplex)l.corpus.z);
        }
    }
}

/* qui exit baculo tento non statim redit; soluto baculo redit */
interior s32
_redire (
    constans OppidumConclave* q)
{
    f32 p[III]  = { 10.0f, 2.0f, -7.0f };
    f32 d_x     = (f32)q->d_x / (f32)OPPIDUM_RETIS_DIRECTIO;
    f32 d_z     = (f32)q->d_z / (f32)OPPIDUM_RETIS_DIRECTIO;
    f32 g = oppidum_conclave_gyrus_foris(q) * 3.14159265f
        / 180.0f;
    f32 c[III];
    b32 tacet = VERUM;
    s32 vitia = ZEPHYRUM;

    c[ZEPHYRUM]  = p[ZEPHYRUM] + d_x * 0.7f;
    c[I]         = p[I];
    c[II]        = p[II] + d_z * 0.7f;
    /* deorsum a domo ducit */
    vitia += -(f32)sin((f64)g) * d_x + (f32)cos((f64)g) * d_z > 0.99f
        ? ZEPHYRUM : I;
    /* in domum tentus: non redit, nec post multa quadra */
    vitia += oppidum_conclave_intratur(q, p, c, -d_x, -d_z, &tacet);
    vitia += oppidum_conclave_intratur(q, p, c, -d_x, -d_z, &tacet);
    /* solutus, deinde iterum in domum: redit */
    vitia += oppidum_conclave_intratur(q, p, c, 0.0f, 0.0f, &tacet);
    vitia += oppidum_conclave_intratur(q, p, c, -d_x, -d_z, &tacet)
        ? ZEPHYRUM : I;
    vitia += oppidum_conclave_intratur(q, p, c, d_x, d_z, &tacet);
    redde vitia;
}

interior vacuum
_sectio_oppida (
    CredoContextus* c)
{
    s32 domuum    = ZEPHYRUM;
    s32 vitia     = ZEPHYRUM;
    s32 clausa    = ZEPHYRUM;
    s32 alibi     = ZEPHYRUM;
    s32 temptata  = ZEPHYRUM;
    s32 haesit    = ZEPHYRUM;
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= SEMINA; semen++)
    {
             Piscina* piscina = piscina_generare_dynamicum("conclave", I
                 << XX);
      OppidumPraecepta  praecepta = oppidum_praecepta_ordinaria();
         OppidumClivus  clivus;
               Oppidum* o;
           OppidumRete* r;
          OppidumMunia* m;
       OppidumConclave  domus[OPPIDUM_AEDIFICIA_MAXIMA];
       OppidumConclave  iterum[OPPIDUM_AEDIFICIA_MAXIMA];
                   s32  n;
                   s32  k;

        praecepta.semen  = semen;
        clivus.semen     = semen;
        o = oppidum_struere(piscina, &praecepta, oppidum_clivi_altitudo,
            &clivus);
        r = oppidum_rete_nudum_struere(piscina, o);
        m = oppidum_munia_struere(piscina, o, r,
            oppidum_munia_formae());
        oppidum_munia_occupare(o, m);
        n       = oppidum_conclavia_legere(o, r, m, domus,
            OPPIDUM_AEDIFICIA_MAXIMA);
        vitia   += n == oppidum_conclavia_legere(o, r, m, iterum,
            OPPIDUM_AEDIFICIA_MAXIMA)
            && memcmp(domus, iterum, (memoriae_index)n
                * magnitudo(domus[ZEPHYRUM]))
                    == ZEPHYRUM ? ZEPHYRUM : I;
        domuum  += n;
        per (k = ZEPHYRUM; k < n; k++)
        {
            Conclave q;

            si (!conclave_disponere(&domus[k].petitio, &q))
            {
                vitia++;
                perge;
            }
            vitia += _redire(&domus[k]);
            _exire(piscina, &q, &temptata, &haesit);
            si (conclave_iudicare(&q) > ZEPHYRUM)
            {
                imprimere("  oppidum %d: vitia %d, %d x %d ianua %d"
                    " taberna %d\n", (integer)semen,
                    (integer)conclave_iudicare(&q),
                    (integer)q.petitio.latitudo,
                    (integer)q.petitio.profunditas,
                    (integer)q.petitio.ianua.x,
                    (integer)q.petitio.taberna.x);
            }
            vitia   += conclave_iudicare(&q);
            clausa  += _non_attacta(piscina, &q);
            /* furnus in latere eodem ac foris */
            alibi += domus[k].petitio.munus == CONCLAVE_PISTRINUM
                && (domus[k].petitio.furnus_x
                    > domus[k].petitio.ianua.x) != (q.latus > ZEPHYRUM)
                ? I : ZEPHYRUM;
        }
        piscina_destruere(piscina);
    }
    imprimere("  oppida %d, domus %d, furnus latere alio %d\n",
        (integer)SEMINA, (integer)domuum, (integer)alibi);
    CREDO_VERUM(domuum >= SEMINA);
    CREDO_AEQUALIS_S32(vitia, ZEPHYRUM);
    CREDO_AEQUALIS_S32(clausa, ZEPHYRUM);
    imprimere("  exitus temptati %d, haeserunt %d\n", (integer)temptata,
        (integer)haesit);
    CREDO_MAIOR_S32(temptata, C);
    CREDO_AEQUALIS_S32(haesit, ZEPHYRUM);
    CREDO_AEQUALIS_S32(alibi, ZEPHYRUM);
}

interior vacuum
_sectio_statuae (
    CredoContextus* c)
{
            Piscina* piscina = piscina_generare_dynamicum("conclave", I
                << XX);
    ConclavePetitio p;
           Conclave q;
    ConclaveStatuae s;
     ConclaveStatus status;
   StatuaPictrixLux lux;

    (vacuum)c;
    conclave_petitio_ordinaria(&p);
    CREDO_VERUM(conclave_disponere(&p, &q));
    CREDO_VERUM(conclave_statuas_struere(piscina, &q, NIHIL, &s));
    CREDO_NON_NIHIL(s.fixa);
    CREDO_NON_NIHIL(s.ignis);
    CREDO_NON_NIHIL(s.lucernae);
    CREDO_NON_NIHIL(s.perpetua);
    CREDO_VERUM(s.triangula > M && s.triangula < XV * M);
    memset(&status, ZEPHYRUM, magnitudo(status));
    status.foris  = statua_pictrix_lux_ordinaria();
    status.viget  = VERUM;
    lux           = conclave_lux(&q, &status);
    CREDO_VERUM(lux.foci_numerus > ZEPHYRUM);
    status.obscuritas = 1.0f;
    CREDO_VERUM(conclave_lux(&q, &status).foci_numerus
        > lux.foci_numerus);
    CREDO_VERUM(conclave_lux(&q, &status).foci_numerus
        <= STATUA_PICTRIX_FOCI);
    CREDO_VERUM(conclave_in_limine(&q, (f32)q.petitio.ianua.x / UNITAS,
        0.7f));
    CREDO_FALSUM(conclave_in_limine(&q, (f32)q.introitus_x / UNITAS,
        (f32)q.introitus_z / UNITAS));
    piscina_destruere(piscina);
}

#define CONCURSUS_DISTANTIA  0.003f
#define CONCURSUS_AREA       0.002f
#define CONCURSUS_CAPACITAS  4096
#define CONCURSUS_SEMINA     III

nomen structura {
    s32 materiae[II];
    s32 axis;
    b32 positiva;
} ConcursusVisus;

/* facies conclavis quae in eodem plano contendunt (vacillant dum oculus
 * movetur). Eadem materia, quae deorsum spectant et quae intra solidum
 * latent, non videntur. Redde: numerus */
interior s32
_contendentes (
              Piscina* piscina,
    constans Conclave* q,
                  s32  semen,
                  s32  domus)
{
    hic_manens ConcursusVisus  visi[C];
    hic_manens            s32  visorum = ZEPHYRUM;
              ConclaveStatuae  statuae;
              StatuaConcursus* c;
              constans Statua* omnes[IV];
                          b32  memoria;
                          i32  n;
                          i32  k;
                          i32  statuarum  = ZEPHYRUM;
                          s32  numerus    = ZEPHYRUM;

    si (!conclave_statuas_struere(piscina, q, NIHIL, &statuae))
    {
        redde I;
    }
    omnes[statuarum++] = statuae.fixa;
    c = (StatuaConcursus*)piscina_allocare(piscina, CONCURSUS_CAPACITAS
        * magnitudo(StatuaConcursus));
    n = statua_concursus_quaerere(piscina, omnes, statuarum,
        CONCURSUS_DISTANTIA, CONCURSUS_AREA, c, CONCURSUS_CAPACITAS,
        &memoria);
    si (!memoria || n > CONCURSUS_CAPACITAS)
    {
        redde I;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans StatuaMateria* a = &statuae.fixa->materiae[
            c[k].materiae[ZEPHYRUM]];
        constans StatuaMateria* b = &statuae.fixa->materiae[
            c[k].materiae[I]];
                           s32 j;

        si (   a == b
            || (c[k].axis == I && !c[k].positiva) || c[k].tectus
            || a->umbra_sola || b->umbra_sola)
        {
            perge;
        }
        numerus++;
        per (j = ZEPHYRUM; j < visorum; j++)
        {
            si (   visi[j].materiae[ZEPHYRUM]
                       == c[k].materiae[ZEPHYRUM]
                && visi[j].materiae[I] == c[k].materiae[I]
                && visi[j].axis        == c[k].axis
                && visi[j].positiva    == c[k].positiva)
            {
                frange;
            }
        }
        si (j < visorum || visorum >= C)
        {
            perge;
        }
        visi[visorum].materiae[ZEPHYRUM]  = c[k].materiae[ZEPHYRUM];
        visi[visorum].materiae[I]         = c[k].materiae[I];
        visi[visorum].axis                = c[k].axis;
        visi[visorum].positiva            = c[k].positiva;
        visorum++;
        imprimere("  oppidum %d domus %d munus %d: materiae %d %d axis"
            " %d%c ad %.2f %.2f %.2f area %.4f\n", (integer)semen,
            (integer)domus, (integer)q->petitio.munus,
            (integer)c[k].materiae[ZEPHYRUM],
            (integer)c[k].materiae[I], (integer)c[k].axis,
            c[k].positiva ? '+' : '-', (f64)c[k].locus.x,
            (f64)c[k].locus.y, (f64)c[k].locus.z, (f64)c[k].area);
    }
    redde numerus;
}

interior vacuum
_sectio_contendentes (
    CredoContextus* c)
{
    s32 numerus  = ZEPHYRUM;
    s32 domuum   = ZEPHYRUM;
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= CONCURSUS_SEMINA; semen++)
    {
             Piscina* piscina = piscina_generare_dynamicum("conclave", I
                 << XX);
      OppidumPraecepta  praecepta = oppidum_praecepta_ordinaria();
         OppidumClivus  clivus;
               Oppidum* o;
           OppidumRete* r;
          OppidumMunia* m;
       OppidumConclave  domus[OPPIDUM_AEDIFICIA_MAXIMA];
                   s32  n;
                   s32  k;

        praecepta.semen  = semen;
        clivus.semen     = semen;
        o = oppidum_struere(piscina, &praecepta, oppidum_clivi_altitudo,
            &clivus);
        r = oppidum_rete_nudum_struere(piscina, o);
        m = oppidum_munia_struere(piscina, o, r,
            oppidum_munia_formae());
        oppidum_munia_occupare(o, m);
        n = oppidum_conclavia_legere(o, r, m, domus,
            OPPIDUM_AEDIFICIA_MAXIMA);
        per (k = ZEPHYRUM; k < n; k++)
        {
             Piscina* intra = piscina_generare_dynamicum("domus", I
                 << XX);
            Conclave q;

            numerus += conclave_disponere(&domus[k].petitio, &q)
                ? _contendentes(intra, &q, (s32)semen, k) : I;
            domuum++;
            piscina_destruere(intra);
        }
        piscina_destruere(piscina);
    }
    imprimere("  domus %d, facies contendentes %d\n", (integer)domuum,
        (integer)numerus);
    CREDO_MAIOR_S32(domuum, XXX);
    CREDO_AEQUALIS_S32(numerus, ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "argumenta", _sectio_argumenta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mensurae", _sectio_mensurae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "domus", _sectio_domus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "oppida", _sectio_oppida, NIHIL, NIHIL, NIHIL, NIHIL },
    { "statuae", _sectio_statuae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "contendentes", _sectio_contendentes, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("conclave", SECTIONES);
}
