/* ambulator_schisti.c - vide ambulator_schisti.h */

#include "ambulator_schisti.h"
#include "genitor.h"
#include "genitor_iugum_schisti.h"
#include "genitor_pinnae_schisti.h"
#include "mathematica.h"
#include "schistus.h"
#include "statua_copia.h"
#include "statua_textus.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define GRADUS_IN_RADIANTES  0.017453292519943295

/* genitorum fines (unitates) */
#define ALTITUDO_SUMMA     30.0f
#define PINNAE_BREVISSIMAE  8.0f
#define IUGUM_BREVISSIMUM  15.0f

/* pinnae arduae sunt: ubi insula planius iacet, plica stricta */
#define PINNARUM_INCLINATIO  75.0f
#define PINNARUM_MINIMA      55.0f
#define IUGI_MINIMA          15.0f
#define IUGI_MAXIMA          50.0f
/* a pinna ad pinnam, unitates (genitor: 3 + 7 pedes) */
#define PINNARUM_PASSUS       5.0f
#define IUGI_FRONS           68.0

#define SEPULTUM       0.8f    /* pes sub solo infimo */
#define ORA_VESTIGII   1.0f
#define PUNCTA_LONGA   VIII    /* dimidium lateris exploratum */
#define PUNCTA_LATA    V
#define TEMPTAMINA     VII
#define SUTURAE_LONGA  2.5f    /* pars sequens sub priore incipit */
#define PISCINA_OPERIS ((memoriae_index)MXXIV * MXXIV)
/* exitus MANET quamdiu forma adest: statua una allocatione venit, et
 * alveus magnus circa eam otiosus esset */
#define PISCINA_EXITUS ((memoriae_index)XXXII * MXXIV)

nomen structura {
       AmbulatorSchistiLocus locus;
                       Imago texturae[AMBULATOR_SCHISTI_TEXTURAE];
                         i32 texturarum;
                         b32 procul;
    AmbulatorSchistiStructor structor;
} Ingressus;

nomen structura {
                Statua* statua;
    StereometriaMatrix* matrices;
         StatuaSphaera* sphaerae;
         StatuaMateria* materiae;   /* integrae; aut NIHIL */
} Exitus;

interior f32
_cotangens (
    f64 gradus)
{
    f64 sinus;
    f64 cosinus;

    mathematica_sinus_cosinus(gradus * GRADUS_IN_RADIANTES, &sinus,
        &cosinus);
    redde (f32)(cosinus / sinus);
}

/* fines formae ad dextram, in altitudine 'y' supra pedem. Genitores
 * easdem formulas habent (_iugum_parare, _pinnas_parare) */
interior vacuum
_fines (
    constans AmbulatorSchistiLocus* q,
                               f32  y,
                               f32* sinistra,
                               f32* dextra)
{
    f32 cotangens = _cotangens((f64)q->inclinatio);

    si (q->genus == ORBIS_LOCUS_IUGUM)
    {
        f32 recessus  = _cotangens(IUGI_FRONS);
        f32 crista    = q->altitudo * (recessus - cotangens) * 0.5f;

        *sinistra  = crista - (q->altitudo - y) * recessus;
        *dextra    = crista + (q->altitudo - y) * cotangens;
    }
    alioquin
    {
        f32 lata = PINNARUM_PASSUS * (f32)q->pinnae * 0.5f * 1.15f;

        *sinistra  = -lata - q->altitudo * cotangens;
        *dextra    = lata - y * cotangens;
    }
}

/* solum sub vestigio: infimum et summum */
interior vacuum
_solum_explorare (
    constans AmbulatorSchistiLocus* q,
            constans TerrenumRegio* regio,
                               f32* imum,
                               f32* summum)
{
    f32 sinistra;
    f32 dextra;
    s32 i;
    s32 k;

    _fines(q, 0.0f, &sinistra, &dextra);
    *imum    = q->solum;
    *summum  = q->solum;
    per (k = -PUNCTA_LONGA; k <= PUNCTA_LONGA; k++)
    {
        per (i = ZEPHYRUM; i <= II * PUNCTA_LATA; i++)
        {
            f32 u = (f32)k / (f32)PUNCTA_LONGA * q->longitudo * 0.5f;
            f32 v = sinistra + (dextra - sinistra) * (f32)i
                / (f32)(II * PUNCTA_LATA);
            f32 h = terrenum_altitudo(regio,
                q->x + q->cursus_x * u - q->cursus_z * v,
                q->z + q->cursus_z * u + q->cursus_x * v);

            si (h < *imum)
            {
                *imum = h;
            }
            si (h > *summum)
            {
                *summum = h;
            }
        }
    }
}

b32
ambulator_schisti_locum_ponere (
    constans OrbisInsulaLocus* locus,
       constans TerrenumRegio* regio,
                          f32  cadunt,
                          f32  inclinatio,
        AmbulatorSchistiLocus* exitus)
{
    AmbulatorSchistiLocus q;
                      f64 sinus;
                      f64 cosinus;
                      f32 brevissima;
                      i32 k;

    si (   !locus || !regio || !exitus
        || (locus->genus != ORBIS_LOCUS_PINNAE
            && locus->genus != ORBIS_LOCUS_IUGUM))
    {
        redde FALSUM;
    }
    memset(&q, ZEPHYRUM, magnitudo(q));
    q.genus      = locus->genus;
    q.semen      = locus->semen;
    q.x          = locus->x;
    q.z          = locus->z;
    q.cursus_x   = locus->cursus_x;
    q.cursus_z   = locus->cursus_z;
    q.longitudo  = locus->longitudo;
    q.pinnae     = III + locus->semen % III;
    /* dextra casum laminarum insulae sequatur */
    mathematica_sinus_cosinus((f64)cadunt * GRADUS_IN_RADIANTES, &sinus,
        &cosinus);
    si (-q.cursus_z * (f32)cosinus + q.cursus_x * (f32)sinus < 0.0f)
    {
        q.cursus_x = -q.cursus_x;
        q.cursus_z = -q.cursus_z;
    }
    si (q.genus == ORBIS_LOCUS_IUGUM)
    {
        q.inclinatio = inclinatio < IUGI_MINIMA ? IUGI_MINIMA
            : inclinatio > IUGI_MAXIMA ? IUGI_MAXIMA : inclinatio;
        brevissima = IUGUM_BREVISSIMUM;
    }
    alioquin
    {
        q.inclinatio = inclinatio < PINNARUM_MINIMA
            ? PINNARUM_INCLINATIO : inclinatio;
        brevissima = PINNAE_BREVISSIMAE;
    }
    q.solum = terrenum_altitudo(regio, q.x, q.z);
    per (k = ZEPHYRUM; k < TEMPTAMINA; k++)
    {
        f32 imum    = q.solum;
        f32 summum  = q.solum;
        i32 j;

        /* vestigium cum altitudine crescit: iterum exploratur */
        q.altitudo = locus->altitudo + SEPULTUM;
        per (j = ZEPHYRUM; j < IV; j++)
        {
            f32 prior = q.altitudo;

            _solum_explorare(&q, regio, &imum, &summum);
            q.altitudo = locus->altitudo + q.solum - imum + SEPULTUM;
            si (   q.altitudo - prior < 0.25f
                || q.altitudo > ALTITUDO_SUMMA)
            {
                frange;
            }
        }
        si (   q.altitudo       <= ALTITUDO_SUMMA
            && summum - q.solum <= locus->altitudo)
        {
            q.pes = q.solum + locus->altitudo - q.altitudo;
            _fines(&q, q.solum - q.pes, &q.sinistra, &q.dextra);
            q.sinistra   -= ORA_VESTIGII;
            q.dextra     += ORA_VESTIGII;
            q.semilonga  = q.longitudo * 0.5f + ORA_VESTIGII;
            q.valet      = VERUM;
            *exitus      = q;
            redde VERUM;
        }
        si (q.longitudo * 0.8f < brevissima)
        {
            frange;
        }
        q.longitudo *= 0.8f;
        si (q.pinnae > II)
        {
            q.pinnae--;
        }
    }
    redde FALSUM;
}

/* pars cataractae ab @initium ad @finis; labra ultra @sutura. FALSUM si
 * memoria deficit */
interior b32
_partem_ponere (
     constans OrbisCataracta* c,
      constans TerrenumRegio* regio,
                         f32  sutura,
                         f32  initium,
                         f32  finis,
                         b32  pergit,
                     Piscina* piscina,
       AmbulatorSchistiLocus* q)
{
    CataractaeFlumen* r = (CataractaeFlumen*)piscina_allocare_ordinatum(
        piscina, magnitudo(CataractaeFlumen), VIII);
    f32* solum;
    f32  prior = 0.0f;
    s32  i;
    s32  j;
    s32  k;

    si (!r)
    {
        redde FALSUM;
    }
    memset(r, ZEPHYRUM, magnitudo(*r));
    r->cursus_x   = c->cursus_x;
    r->cursus_z   = c->cursus_z;
    r->initium    = initium;
    r->finis      = finis;
    r->sutura     = sutura;
    r->pergit     = pergit;
    r->sectiones  = (s32)(finis - initium) + II;
    per (k = ZEPHYRUM; k < c->numerus
        && r->puncta < CATARACTAE_PUNCTA_MAXIMA; k++)
    {
        constans OrbisFluminisPunctum* p = &c->puncta[k];
                                  f32  w;
                                  f32  l;

        orbis_cataractae_axes(c, (f32)p->x / (f32)ORBIS_FLUMINIS_UNITAS,
            (f32)p->z / (f32)ORBIS_FLUMINIS_UNITAS, &w, &l);
        r->via[r->puncta]     = w;
        r->medium[r->puncta]  = l;
        r->dimidium[r->puncta]  = (f32)p->latitudo / (f32)FIXUS_UNUM
            * 0.5f;
        r->aqua[r->puncta]      = (f32)p->libra / (f32)FIXUS_UNUM
            - q->pes;
        si (   p->lapsus > ZEPHYRUM && k + I < c->numerus && w > sutura
            && w <= finis && r->gradus < CATARACTAE_GRADUS_MAXIMI)
        {
            r->labra[r->gradus] = w;
            r->altae[r->gradus] = r->aqua[r->puncta];
            r->gradus++;
            prior = (f32)c->puncta[k + I].libra / (f32)FIXUS_UNUM
                - q->pes;
            r->altae[r->gradus] = prior;
        }
        r->puncta++;
    }
    solum = (f32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)r->sectiones * CATARACTAE_LATERA
            * magnitudo(f32), VIII);
    si (!solum || r->gradus < I)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < r->sectiones; i++)
    {
        per (j = ZEPHYRUM; j < CATARACTAE_LATERA; j++)
        {
            f32 w = initium + (f32)i;
            f32 l = (f32)(j - CATARACTAE_SEMILATA);

            solum[i * CATARACTAE_LATERA + j] = terrenum_altitudo(regio,
                c->x + c->cursus_x * w - c->cursus_z * l,
                c->z + c->cursus_z * w + c->cursus_x * l) - q->pes;
        }
    }
    r->fundus = 1.0e9f;
    per (i = -II; i < r->sectiones + II; i++)
    {
        per (j = -CATARACTAE_SEMILATA; j <= CATARACTAE_SEMILATA; j++)
        {
            f32 w = initium + (f32)i;
            f32 h = terrenum_altitudo(regio, c->x + c->cursus_x * w
                - c->cursus_z * (f32)j, c->z + c->cursus_z * w
                + c->cursus_x * (f32)j) - q->pes - SEPULTUM;

            r->fundus = h < r->fundus ? h : r->fundus;
        }
    }
    r->fundus     = r->fundus > 0.0f ? r->fundus : 0.0f;
    r->solum      = solum;
    q->flumen     = r;
    q->semilonga  = (finis - initium) * 0.5f;
    q->longitudo  = finis - initium;
    q->x          = c->x + c->cursus_x * (initium + finis) * 0.5f;
    q->z          = c->z + c->cursus_z * (initium + finis) * 0.5f;
    /* vestigium: medium fluminis ab axe paulum recedit */
    per (k = ZEPHYRUM; k < r->puncta; k++)
    {
        f32 a = r->medium[k] < 0.0f ? -r->medium[k] : r->medium[k];

        a += r->dimidium[k] + CATARACTAE_RIPA;
        si (   r->via[k] >= initium - 8.0f && r->via[k] <= finis + 8.0f
            && a > q->dextra)
        {
            q->dextra    = a;
            q->sinistra  = -a;
        }
    }
    q->solum      = q->pes + solum[(r->sectiones / II)
        * CATARACTAE_LATERA + CATARACTAE_SEMILATA];
    redde VERUM;
}

i32
ambulator_schisti_cataractam_ponere (
     constans OrbisCataracta* c,
      constans TerrenumRegio* regio,
                         f32  cadunt,
                         f32  inclinatio,
                     Piscina* piscina,
       AmbulatorSchistiLocus* exitus)
{
    AmbulatorSchistiLocus forma;
                      f32 lata;
                      f32 initium  = 0.0f;
                      f32 sutura   = 0.0f;
                      f32 imum     = 1.0e9f;
                      f32 summum   = -1.0e9f;
                      i32 partes   = ZEPHYRUM;
                      s32 i;
                      s32 k;

    si (!c || !regio || !piscina || !exitus)
    {
        redde ZEPHYRUM;
    }
    lata = c->dimidium + CATARACTAE_RIPA;
    lata = lata < (f32)CATARACTAE_SEMILATA ? lata
        : (f32)CATARACTAE_SEMILATA;
    per (i = ZEPHYRUM; (f32)i <= c->longa; i++)
    {
        per (k = -CATARACTAE_SEMILATA; k <= CATARACTAE_SEMILATA; k++)
        {
            f32 h = terrenum_altitudo(regio,
                c->x + c->cursus_x * (f32)i - c->cursus_z * (f32)k,
                c->z + c->cursus_z * (f32)i + c->cursus_x * (f32)k);

            imum    = h < imum ? h : imum;
            summum  = h > summum ? h : summum;
        }
    }
    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.genus       = ORBIS_LOCUS_CATARACTA;
    forma.semen       = c->semen;
    forma.cursus_x    = c->cursus_x;
    forma.cursus_z    = c->cursus_z;
    forma.inclinatio  = inclinatio;
    forma.cadunt      = cadunt;
    forma.pes         = imum - SEPULTUM;
    forma.altitudo    = summum - forma.pes;
    forma.origo_x     = c->x;
    forma.origo_z     = c->z;
    forma.sinistra    = -lata;
    forma.dextra      = lata;
    dum (partes < AMBULATOR_SCHISTI_PARTES)
    {
        f32 finis   = c->longa;
        b32 pergit  = VERUM;

        /* labrum ultimum quod adhuc in partem cadit partem finit */
        per (k = ZEPHYRUM; c->longa - initium > AMBULATOR_SCHISTI_PARS
            && partes + I < AMBULATOR_SCHISTI_PARTES
            && k + I < c->numerus; k++)
        {
            f32 w;
            f32 l;

            orbis_cataractae_axes(c,
                (f32)c->puncta[k].x / (f32)ORBIS_FLUMINIS_UNITAS,
                (f32)c->puncta[k].z / (f32)ORBIS_FLUMINIS_UNITAS, &w,
                &l);
            si (   c->puncta[k].lapsus > ZEPHYRUM && w > sutura + 1.0f
                && (pergit || w <= initium + AMBULATOR_SCHISTI_PARS))
            {
                finis   = w;
                pergit  = FALSUM;
            }
        }
        exitus[partes] = forma;
        /* post labrum ultimum ora nulla: forma ibi abrupta est */
        si (!_partem_ponere(c, regio, sutura, initium, finis, pergit,
                piscina, &exitus[partes]))
        {
            redde ZEPHYRUM;
        }
        exitus[partes].valet = VERUM;
        partes++;
        si (pergit)
        {
            redde partes;
        }
        sutura   = finis - 0.6f;
        initium  = finis - SUTURAE_LONGA;
    }
    redde ZEPHYRUM;
}

interior vacuum
_valorem_ponere (
      constans Genitor* g,
        GenitorPetitio* petitio,
    constans character* titulus,
                   f32  valor)
{
    (vacuum)genitor_valorem_ponere(g, petitio,
        genitor_parametrum_invenire(g, titulus), valor);
}

interior Statua*
_struere (
    constans AmbulatorSchistiLocus* locus,
                    constans Imago* texturae,
                               i32  texturarum,
                               b32  procul,
                           Piscina* piscina)
{
         constans i8* communia[AMBULATOR_SCHISTI_TEXTURAE];
    constans Genitor* g;
      GenitorPetitio  petitio;
             Piscina* labor;
              Statua* statua;
                 i32  communium = ZEPHYRUM;
                 i32  k;

    si (!locus || !piscina)
    {
        redde NIHIL;
    }
    g = locus->flumen ? genitor_cataracta_schisti()
        : locus->genus == ORBIS_LOCUS_IUGUM ? genitor_iugum_schisti()
        : genitor_pinnae_schisti();
    genitor_petitio_ordinaria(g, &petitio);
    petitio.semen = locus->semen;
    _valorem_ponere(g, &petitio, "directio", locus->flumen
        ? locus->cadunt : 0.0f);
    _valorem_ponere(g, &petitio, "inclinatio", locus->inclinatio);
    si (!locus->flumen)
    {
        _valorem_ponere(g, &petitio, "longitudo",
            locus->longitudo * SCHISTUS_PEDES_PER_UNITATEM);
        _valorem_ponere(g, &petitio, "altitudo",
            locus->altitudo * SCHISTUS_PEDES_PER_UNITATEM);
    }
    si (locus->genus == ORBIS_LOCUS_PINNAE)
    {
        _valorem_ponere(g, &petitio, "numerus", (f32)locus->pinnae);
    }
    si (procul)
    {
        _valorem_ponere(g, &petitio, "folia", 0.0f);
        si (!locus->flumen)
        {
            _valorem_ponere(g, &petitio, "ruina", 0.0f);
        }
        _valorem_ponere(g, &petitio, "cella", 0.0f);
    }
    labor = piscina_generare_dynamicum("ambulator_schisti labor",
        PISCINA_OPERIS);
    si (!labor)
    {
        redde NIHIL;
    }
    statua = locus->flumen ? genitor_cataracta_schisti_in_flumine(
        &petitio, locus->flumen, labor)
        : genitor_gignere(g, &petitio, labor);
    /* pixela communia: figura eadem, imago semel in memoria */
    per (k = ZEPHYRUM; statua && texturae && k < texturarum
        && k < statua->texturarum && k < AMBULATOR_SCHISTI_TEXTURAE;
        k++)
    {
        si (   statua->texturae[k].latitudo == texturae[k].latitudo
            && statua->texturae[k].altitudo == texturae[k].altitudo)
        {
            statua->texturae[k].pixela  = texturae[k].pixela;
            communia[communium++]       = texturae[k].pixela;
        }
    }
    statua = statua ? statua_copiare(statua, communia, communium,
        piscina) : NIHIL;
    piscina_destruere(labor);
    per (k = ZEPHYRUM; procul && statua && k < statua->materiarum; k++)
    {
        statua->materiae[k].longinqua = VERUM;
    }
    redde statua;
}

Statua*
ambulator_schisti_struere (
    constans AmbulatorSchistiLocus* locus,
                    constans Imago* texturae,
                               i32  texturarum,
                           Piscina* piscina)
{
    redde _struere(locus, texturae, texturarum, FALSUM, piscina);
}

Statua*
ambulator_schisti_procul_struere (
    constans AmbulatorSchistiLocus* locus,
                    constans Imago* texturae,
                               i32  texturarum,
                           Piscina* piscina)
{
    redde _struere(locus, texturae, texturarum, VERUM, piscina);
}

StereometriaMatrix
ambulator_schisti_locatio (
    constans AmbulatorSchistiLocus* locus)
{
    /* statuae -z cursus fit, +x dextra */
                      f64 angulus = atan2((f64)-locus->cursus_x,
                          (f64)-locus->cursus_z);
    StereometriaQuaternio rotatio;

    si (locus->flumen)
    {
        redde stereometria_translatio(stereometria_vector(
            locus->origo_x, locus->pes, locus->origo_z));
    }
    rotatio.x = 0.0f;
    rotatio.y = (f32)sin(angulus * 0.5);
    rotatio.z = 0.0f;
    rotatio.w = (f32)cos(angulus * 0.5);
    redde stereometria_ex_trs(stereometria_vector(locus->x, locus->pes,
        locus->z), rotatio, stereometria_vector(1.0f, 1.0f, 1.0f));
}

interior vacuum*
_opus (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans Ingressus* i = (constans Ingressus*)ingressus;
                Exitus* e;

    (vacuum)contextus;
    e = (Exitus*)piscina_allocare(piscina, magnitudo(Exitus));
    si (!e)
    {
        redde NIHIL;
    }
    e->statua = i->structor(&i->locus, i->texturae, i->texturarum,
        i->procul, piscina);
    si (!e->statua)
    {
        redde NIHIL;
    }
    e->matrices = (StereometriaMatrix*)piscina_allocare(piscina,
        (memoriae_index)e->statua->nodorum
            * magnitudo(StereometriaMatrix));
    e->sphaerae = statua_sphaerae_partium(e->statua, piscina);
    si (!e->matrices || !e->sphaerae)
    {
        redde NIHIL;
    }
    e->materiae = NIHIL;
    /* color earum distantia mutatur, ergo integrae quoque serventur */
    si (   i->procul || (e->statua->materiarum > ZEPHYRUM
        && e->statua->materiae[ZEPHYRUM].ubique))
    {
        memoriae_index m = (memoriae_index)e->statua->materiarum
            * magnitudo(StatuaMateria);

        e->materiae = (StatuaMateria*)piscina_allocare(piscina, m);
        si (!e->materiae)
        {
            redde NIHIL;
        }
        memcpy(e->materiae, e->statua->materiae, m);
    }
    statua_positura(e->statua, -I, 0.0f, e->matrices);
    (vacuum)statua_texere(e->statua, piscina);
    redde e;
}

/* sRGB (0 .. 255) in lucem, ut statua_structor */
interior f64
_lucem (
    f64 v)
{
    redde pow(v / 255.0, 2.2);
}

nomen structura {
        AmbulatorSchistiLocus minima;
                        Imago texturae[AMBULATOR_SCHISTI_TEXTURAE];
                          i32 texturarum;
     AmbulatorSchistiStructor structor;
} IngressusTexturarum;

nomen structura {
    Statua* statua;
       f64  medius[III];    /* color linearis; 0: nullus */
} ExitusTexturarum;

/* media omnium materiarum @statua ex texturis suis */
interior vacuum
_medium_mensurare (
    constans Statua* statua,
                f64* medius)
{
    f64 summa[III];
    f64 pondus = 0.0;
    f64 lux[CCLVI];
    i32 k;
    i32 j;

    summa[ZEPHYRUM] = summa[I] = summa[II] = 0.0;
    per (k = ZEPHYRUM; k < CCLVI; k++)
    {
        lux[k] = _lucem((f64)k);
    }
    per (k = ZEPHYRUM; k < statua->materiarum; k++)
    {
        constans StatuaMateria* m = &statua->materiae[k];
                constans Imago* t;
                           i32  pixela;

        si (   m->textura < ZEPHYRUM
            || (i32)m->textura >= statua->texturarum)
        {
            perge;
        }
        t       = &statua->texturae[m->textura];
        pixela  = t->latitudo * t->altitudo;
        per (j = ZEPHYRUM; j < pixela; j++)
        {
            constans i8* p = t->pixela + j * IV;

            summa[ZEPHYRUM] += lux[p[ZEPHYRUM]]
                * (f64)m->color[ZEPHYRUM];
            summa[I]   += lux[p[I]] * (f64)m->color[I];
            summa[II]  += lux[p[II]] * (f64)m->color[II];
        }
        pondus += (f64)pixela;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        medius[k] = summa[k] > 0.0 ? summa[k] / pondus : 0.0;
    }
}

/* forma minima gignitur: imagines eius ceterae omnes habent */
interior vacuum*
_opus_texturarum (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans IngressusTexturarum* i
        = (constans IngressusTexturarum*)ingressus;
    ExitusTexturarum* e = (ExitusTexturarum*)piscina_allocare(piscina,
        magnitudo(ExitusTexturarum));

    (vacuum)contextus;
    si (!e)
    {
        redde NIHIL;
    }
    e->statua = i->structor(&i->minima, i->texturarum ? i->texturae
        : NIHIL, i->texturarum, FALSUM, piscina);
    si (   !e->statua || e->statua->texturarum
        > AMBULATOR_SCHISTI_TEXTURAE)
    {
        redde NIHIL;
    }
    _medium_mensurare(e->statua, e->medius);
    redde e;
}

interior b32
_texturas_petere (
    AmbulatorSchisti* s)
{
    IngressusTexturarum ingressus;

    memset(&ingressus, ZEPHYRUM, magnitudo(ingressus));
    ingressus.minima      = s->minima;
    ingressus.structor    = s->structor;
    ingressus.texturarum  = s->texturarum;
    memcpy(ingressus.texturae, s->texturae, magnitudo(s->texturae));
    s->texturae_petitae   = opifices_mittere(s->opifices,
        _opus_texturarum, &ingressus, magnitudo(ingressus),
        PISCINA_EXITUS);
    redde s->texturae_petitae != ZEPHYRUM;
}

/* imagines in piscinam nostram (vivunt quamdiu ludus), et color saxi
 * terrae, 'saxum' iam linearis, per colorem medium earum */
interior b32
_texturas_metere (
    AmbulatorSchisti* s)
{
                       vacuum* exitus   = NIHIL;
                      Piscina* piscina  = NIHIL;
    constans ExitusTexturarum* e;
                          b32  bene;
                          i32  k;

    (vacuum)opifices_exspectare(s->opifices, s->texturae_petitae,
        ZEPHYRUM);
    bene = opifices_metere(s->opifices, s->texturae_petitae, &exitus,
        &piscina) && exitus;
    s->texturae_petitae  = ZEPHYRUM;
    e                    = (constans ExitusTexturarum*)exitus;
    per (k = ZEPHYRUM; bene && k < III; k++)
    {
        s->saxum[k] = e->medius[k] > 0.0
            ? (f32)((f64)s->saxum[k] / e->medius[k]) : 1.0f;
    }
    per (k = s->texturarum; bene && k < e->statua->texturarum; k++)
    {
         constans Imago* t = &e->statua->texturae[k];
         memoriae_index  n = (memoriae_index)t->latitudo
             * (memoriae_index)t->altitudo * IV;

        s->texturae[k]         = *t;
        s->texturae[k].pixela  = (i8*)piscina_allocare(s->piscina, n);
        bene                   = s->texturae[k].pixela != NIHIL;
        si (bene)
        {
            memcpy(s->texturae[k].pixela, t->pixela, n);
        }
    }
    si (bene)
    {
        s->texturarum = e->statua->texturarum;
    }
    si (piscina)
    {
        piscina_destruere(piscina);
    }
    redde bene;
}

/* ante opus primum. FALSUM: imagines desunt, copia valere desinit */
interior b32
_texturas_accipere (
    AmbulatorSchisti* s)
{
    si (!s->texturae_desunt)
    {
        redde VERUM;
    }
    s->texturae_desunt = FALSUM;
    si (s->texturae_ab && _texturas_accipere(s->texturae_ab))
    {
        s->texturarum = s->texturae_ab->texturarum;
        memcpy(s->texturae, s->texturae_ab->texturae,
            magnitudo(s->texturae));
    }
    si (   (!s->texturae_petitae && !_texturas_petere(s))
        || !_texturas_metere(s))
    {
        s->valet = FALSUM;
    }
    redde s->valet;
}

b32
ambulator_schisti_inchoare (
                  AmbulatorSchisti* s,
                           Piscina* piscina,
    constans AmbulatorSchistiLocus* minima,
          AmbulatorSchistiStructor  structor,
            constans TerrenumRegio* regio,
                               f32  radius,
                               s32  operarii,
          AmbulatorSchistiDimissio  dimissio,
                            vacuum* contextus)
{
    TerrenumColores colores;
     OpificesNumeri numeri;
                i32 k;

    s->structor  = structor;
    s->minima    = *minima;
    s->piscina   = piscina;
    si (s->locorum == ZEPHYRUM)
    {
        redde FALSUM;
    }
    terrenum_colores(regio, s->loca[ZEPHYRUM].x, s->loca[ZEPHYRUM].z,
        &colores);
    per (k = ZEPHYRUM; k < III; k++)
    {
        s->saxum[k] = (f32)_lucem((f64)colores.saxum[k]);
    }
    per (k = ZEPHYRUM; k < s->locorum; k++)
    {
        constans AmbulatorSchistiLocus* q = &s->loca[k];
                                   f32  a = q->semilonga + (q->dextra
                                       > -q->sinistra ? q->dextra
                                       : -q->sinistra);

        s->latissima = a > s->latissima ? a : s->latissima;
    }
    s->vicinae = s->vicinae ? s->vicinae : AMBULATOR_SCHISTI_VICINAE;
    s->ante = s->ante > 0.0f ? s->ante : AMBULATOR_SCHISTI_ANTE;
    s->opifices = opifices_creare(operarii, piscina);
    s->radius = radius;
    s->dimissio = dimissio;
    s->contextus = contextus;
    s->valet = s->opifices != NIHIL;
    s->texturae_desunt = VERUM;
    si (!s->valet || (!s->texturae_ab && !_texturas_petere(s)))
    {
        s->valet = FALSUM;
        redde FALSUM;
    }
    /* sine filis opus iam factum est */
    opifices_numeri(s->opifices, &numeri);
    redde numeri.operarii > ZEPHYRUM || _texturas_accipere(s);
}

b32
ambulator_schisti_incipere (
             AmbulatorSchisti* s,
                      Piscina* piscina,
    constans OrbisInsulaLocus* loca,
                          s32  locorum,
     constans OrbisCataractae* cataractae,
       constans TerrenumRegio* regio,
                          f32  cadunt,
                          f32  inclinatio,
                          f32  radius,
                          s32  operarii,
     AmbulatorSchistiDimissio  dimissio,
                       vacuum* contextus)
{
    i32 capacitas = (i32)(locorum > ZEPHYRUM ? locorum : ZEPHYRUM)
        + (cataractae ? (i32)cataractae->numerus
            * AMBULATOR_SCHISTI_PARTES : ZEPHYRUM);
    AmbulatorSchistiLocus minima;
                      s32 k;

    si (!s)
    {
        redde FALSUM;
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
    si (!piscina || !loca || !regio || locorum < I)
    {
        redde FALSUM;
    }
    s->loca = (AmbulatorSchistiLocus*)piscina_allocare(piscina,
        (memoriae_index)capacitas * magnitudo(AmbulatorSchistiLocus));
    s->procul = (AmbulatorSchistiLoculus*)piscina_allocare(piscina,
        (memoriae_index)capacitas * magnitudo(AmbulatorSchistiLoculus));
    si (!s->loca || !s->procul)
    {
        redde FALSUM;
    }
    memset(s->procul, ZEPHYRUM,
        (memoriae_index)capacitas * magnitudo(AmbulatorSchistiLoculus));
    per (k = ZEPHYRUM; k < locorum; k++)
    {
        si (ambulator_schisti_locum_ponere(&loca[k], regio, cadunt,
                inclinatio, &s->loca[s->locorum]))
        {
            s->locorum++;
        }
    }
    per (k = ZEPHYRUM; cataractae && k < cataractae->numerus; k++)
    {
        s->locorum += ambulator_schisti_cataractam_ponere(
            &cataractae->cataractae[k], regio, cadunt, inclinatio,
            piscina, &s->loca[s->locorum]);
    }
    memset(&minima, ZEPHYRUM, magnitudo(minima));
    minima.genus       = ORBIS_LOCUS_PINNAE;
    minima.semen       = I;
    minima.inclinatio  = PINNARUM_INCLINATIO;
    minima.longitudo   = PINNAE_BREVISSIMAE;
    minima.altitudo    = III;
    minima.pinnae      = I;
    redde ambulator_schisti_inchoare(s, piscina, &minima, _struere,
        regio, radius, operarii, dimissio, contextus);
}

interior vacuum
_loculum_delere (
           AmbulatorSchisti* s,
    AmbulatorSchistiLoculus* l)
{
    si (l->status == AMBULATOR_SCHISTI_LABORAT)
    {
        opifices_abicere(s->opifices, l->tessera);
    }
    si (l->pictura.statua && s->dimissio)
    {
        s->dimissio(s->contextus, l->pictura.statua);
    }
    si (l->piscina)
    {
        piscina_destruere(l->piscina);
    }
    memset(l, ZEPHYRUM, magnitudo(*l));
}

vacuum
ambulator_schisti_finire (
    AmbulatorSchisti* s)
{
    i32 k;

    si (!s || !s->opifices)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < AMBULATOR_SCHISTI_LOCULI; k++)
    {
        _loculum_delere(s, &s->loculi[k]);
    }
    per (k = ZEPHYRUM; k < s->locorum; k++)
    {
        _loculum_delere(s, &s->procul[k]);
    }
    opifices_destruere(s->opifices);
    s->opifices  = NIHIL;
    s->valet     = FALSUM;
    s->numerus   = ZEPHYRUM;
}

/* a vestigio loci, infra 0 intra */
interior f32
_spatium_loci (
    constans AmbulatorSchistiLocus* q,
                               f32  x,
                               f32  z)
{
    f32 d_x    = x - q->x;
    f32 d_z    = z - q->z;
    f32 u      = d_x * q->cursus_x + d_z * q->cursus_z;
    f32 v      = -d_x * q->cursus_z + d_z * q->cursus_x;
    f32 longa  = (u < 0.0f ? -u : u) - q->semilonga;
    f32 a      = q->sinistra - v;
    f32 b      = v - q->dextra;
    f32 lata   = a > b ? a : b;

    si (q->ovatus)
    {
        f32 p     = u / q->semilonga;
        f32 r     = v / q->dextra;
        f32 pars  = (f32)sqrt((f64)(p * p + r * r));

        si (q->ora && pars > 0.01f)
        {
            f32 a = (f32)(mathematica_arcus_tangens((f64)p, (f64)r)
                / 6.283185307179586) * (f32)AMBULATOR_SCHISTI_ORAE;
            s32 k;

            a = a < 0.0f ? a + (f32)AMBULATOR_SCHISTI_ORAE : a;
            k = (s32)a % AMBULATOR_SCHISTI_ORAE;
            a -= (f32)floor((f64)a);
            pars /= q->ora[k] * (1.0f - a)
                + q->ora[(k + I) % AMBULATOR_SCHISTI_ORAE] * a;
        }

        /* secundum radium: supra veram distantiam paulum */
        redde pars > 0.01f ? (f32)sqrt((f64)(u * u + v * v))
            * (1.0f - 1.0f / pars) : -q->semilonga;
    }
    si (longa > 0.0f && lata > 0.0f)
    {
        redde (f32)sqrt((f64)(longa * longa + lata * lata));
    }
    redde longa > lata ? longa : lata;
}

f32
ambulator_schisti_spatium (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans AmbulatorSchisti* s = (constans AmbulatorSchisti*)datum;
                          f32  proximum = 1.0e9f;
                          /* cautes schisti intra LXXX unitates */
                          f32 longe = s->latissima > 48.0f
                              ? s->latissima + 32.0f : 80.0f;
                          i32 k;

    per (k = ZEPHYRUM; k < s->locorum; k++)
    {
        constans AmbulatorSchistiLocus* q    = &s->loca[k];
                                   f32  d_x  = x - q->x;
                                   f32  d_z  = z - q->z;
                                   f32  d;

        /* plerumque longe */
        si (   d_x > longe || d_x < -longe || d_z > longe
            || d_z < -longe)
        {
            perge;
        }
        d         = _spatium_loci(q, x, z);
        proximum  = d < proximum ? d : proximum;
    }
    redde proximum;
}

vacuum
ambulator_schisti_regioni_dare (
    constans AmbulatorSchisti* s,
                TerrenumRegio* regio)
{
    regio->nudum       = ambulator_schisti_spatium;
    regio->nudi_datum  = s;
}

/* castella vicina: locus quem forma castelli tangit omittitur.
 * FALSUM: nondum notum (castellum unum per vocatum struitur) */
interior b32
_locum_probare (
         AmbulatorSchisti* s,
    AmbulatorSchistiLocus* q)
{
    constans TerrenumRegio* regio;
                       f32  latus = q->semilonga > q->dextra
                           ? q->semilonga : q->dextra;
                       s32 i;
                       s32 k;

    si (q->probatus || !s->sedes)
    {
        q->probatus = VERUM;
        redde VERUM;
    }
    latus = latus > -q->sinistra ? latus : -q->sinistra;
    regio = castella_loca_regio(s->sedes, q->x - latus, q->z - latus,
        q->x + latus, q->z + latus);
    si (!regio)
    {
        redde FALSUM;
    }
    q->probatus = VERUM;
    per (k = -II; k <= II; k++)
    {
        per (i = -II; i <= II; i++)
        {
            si (terrenum_formae_pondus(regio,
                    q->x + (f32)k * 0.5f * latus,
                    q->z + (f32)i * 0.5f * latus) > 0.0f)
            {
                q->valet = FALSUM;
            }
        }
    }
    redde VERUM;
}

interior AmbulatorSchistiLoculus*
_loculus_loci (
    AmbulatorSchisti* s,
                 i32  locus)
{
    i32 k;

    per (k = ZEPHYRUM; k < AMBULATOR_SCHISTI_LOCULI; k++)
    {
        si (   s->loculi[k].status != AMBULATOR_SCHISTI_VACUUS
            && s->loculi[k].locus  == locus)
        {
            redde &s->loculi[k];
        }
    }
    redde NIHIL;
}

interior b32
_opus_mittere (
           AmbulatorSchisti* s,
    AmbulatorSchistiLoculus* l,
                        i32  locus,
                        b32  procul)
{
    Ingressus ingressus;

    memset(&ingressus, ZEPHYRUM, magnitudo(ingressus));
    ingressus.locus       = s->loca[locus];
    ingressus.texturarum  = s->texturarum;
    ingressus.procul      = procul;
    ingressus.structor    = s->structor;
    memcpy(ingressus.texturae, s->texturae, magnitudo(s->texturae));
    l->tessera = opifices_mittere(s->opifices, _opus, &ingressus,
        magnitudo(ingressus), PISCINA_EXITUS);
    si (!l->tessera)
    {
        redde FALSUM;
    }
    l->status  = AMBULATOR_SCHISTI_LABORAT;
    l->locus   = locus;
    redde VERUM;
}

interior b32
_locum_mittere (
    AmbulatorSchisti* s,
                 i32  locus)
{
    i32 k;

    per (k = ZEPHYRUM; k < AMBULATOR_SCHISTI_LOCULI; k++)
    {
        si (s->loculi[k].status == AMBULATOR_SCHISTI_VACUUS)
        {
            frange;
        }
    }
    si (k == AMBULATOR_SCHISTI_LOCULI)
    {
        redde FALSUM;
    }
    redde _opus_mittere(s, &s->loculi[k], locus, FALSUM);
}

/* opus finitum accipere. VERUM: forma nova parata */
interior b32
_loculum_metere (
           AmbulatorSchisti* s,
    AmbulatorSchistiLoculus* l)
{
     vacuum* exitus   = NIHIL;
    Piscina* piscina  = NIHIL;

    si (   l->status != AMBULATOR_SCHISTI_LABORAT
        || !opifices_metere(s->opifices, l->tessera, &exitus, &piscina))
    {
        redde FALSUM;
    }
    l->tessera = ZEPHYRUM;
    l->piscina = piscina;
    si (!exitus)
    {
        /* memoria defuit: locus vacuus manet, non iterum temptatur */
        s->loca[l->locus].valet  = FALSUM;
        l->status                = AMBULATOR_SCHISTI_VACUUS;
        _loculum_delere(s, l);
        redde FALSUM;
    }
    l->pictura.statua    = ((Exitus*)exitus)->statua;
    l->pictura.matrices  = ((Exitus*)exitus)->matrices;
    l->pictura.sphaerae  = ((Exitus*)exitus)->sphaerae;
    l->materiae          = ((Exitus*)exitus)->materiae;
    l->pictura.locatio   = ambulator_schisti_locatio(
        &s->loca[l->locus]);
    l->status = AMBULATOR_SCHISTI_PARATUS;
    redde VERUM;
}

interior vacuum
_colligere (
    AmbulatorSchisti* s)
{
    i32 k;

    s->numerus = ZEPHYRUM;
    per (k = ZEPHYRUM; k < AMBULATOR_SCHISTI_LOCULI
        && s->numerus < AMBULATOR_SCHISTI_VICINAE; k++)
    {
        si (s->loculi[k].status == AMBULATOR_SCHISTI_PARATUS)
        {
            s->picturae[s->numerus]  = s->loculi[k].pictura;
            s->gressus[s->numerus]   = s->loculi[k].pictura.statua;
            s->numerus++;
        }
    }
}

/* proxima quaeque ad AMBULATOR_SCHISTI_VICINAE. 'mora' eis datur quae
 * iam adsunt. Redde: numerus electorum */
interior i32
_eligere (
    AmbulatorSchisti* s,
                 f32  x,
                 f32  z,
                 i32* electa,
                 f32* spatia,
                 b32* perfecta)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    *perfecta   = VERUM;
    s->omissae  = ZEPHYRUM;
    per (k = ZEPHYRUM; k < s->locorum; k++)
    {
        AmbulatorSchistiLocus* q = &s->loca[k];
                          f32  spatium;
                          f32  limes = s->radius + s->ante;
                          i32  i;

        si (!q->valet)
        {
            perge;
        }
        spatium = _spatium_loci(q, x, z);
        si (spatium > limes)
        {
            AmbulatorSchistiLoculus* l
                = spatium > limes + AMBULATOR_SCHISTI_MORA ? NIHIL
                : _loculus_loci(s, k);

            si (!l || l->status == AMBULATOR_SCHISTI_RELICTUS)
            {
                perge;
            }
        }
        si (!_locum_probare(s, q))
        {
            *perfecta = FALSUM;
            perge;
        }
        si (!q->valet)
        {
            perge;
        }
        si (numerus == s->vicinae)
        {
            s->omissae++;
            si (spatium >= spatia[numerus - I])
            {
                perge;
            }
            numerus--;
        }
        per (i = numerus; i > ZEPHYRUM && spatia[i - I] > spatium; i--)
        {
            spatia[i] = spatia[i - I];
            electa[i] = electa[i - I];
        }
        spatia[i] = spatium;
        electa[i] = k;
        numerus++;
    }
    redde numerus;
}

/* VERUM: copia formarum paratarum mutata est */
interior b32
_curare (
    AmbulatorSchisti* s,
                 f32  x,
                 f32  z,
                 b32  omnes,
                 b32* perfecta)
{
    i32 electa[AMBULATOR_SCHISTI_VICINAE];
    f32 spatia[AMBULATOR_SCHISTI_VICINAE];
    b32 mutata   = FALSUM;
    i32 numerus  = _eligere(s, x, z, electa, spatia, perfecta);
    i32 i;
    i32 k;

    per (k = ZEPHYRUM; k < AMBULATOR_SCHISTI_LOCULI; k++)
    {
        AmbulatorSchistiLoculus* l        = &s->loculi[k];
                            b32  electus  = FALSUM;

        si (   l->status != AMBULATOR_SCHISTI_LABORAT
            && l->status != AMBULATOR_SCHISTI_PARATUS)
        {
            perge;
        }
        per (i = ZEPHYRUM; i < numerus; i++)
        {
            electus = electus || electa[i] == l->locus;
        }
        si (electus)
        {
            perge;
        }
        si (l->status == AMBULATOR_SCHISTI_LABORAT)
        {
            _loculum_delere(s, l);
        }
        alioquin
        {
            l->status  = AMBULATOR_SCHISTI_RELICTUS;
            mutata     = VERUM;
        }
    }
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        AmbulatorSchistiLoculus* l = _loculus_loci(s, electa[i]);

        si (l && l->status == AMBULATOR_SCHISTI_RELICTUS)
        {
            /* rediit antequam deleretur */
            l->status  = AMBULATOR_SCHISTI_PARATUS;
            mutata     = VERUM;
        }
        si (!l && _locum_mittere(s, electa[i]))
        {
            l = _loculus_loci(s, electa[i]);
        }
    }
    /* omnes missae antequam ulla exspectatur: operarii simul struunt */
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        AmbulatorSchistiLoculus* l = _loculus_loci(s, electa[i]);

        si (   l && l->status == AMBULATOR_SCHISTI_LABORAT
            && (omnes || spatia[i] < s->radius))
        {
            /* tesserae eius iam struuntur: forma prior adsit */
            (vacuum)opifices_exspectare(s->opifices, l->tessera,
                ZEPHYRUM);
        }
        si (l)
        {
            mutata = _loculum_metere(s, l) || mutata;
        }
    }
    si (mutata)
    {
        _colligere(s);
    }
    redde mutata;
}

/* donec de loco quoque prope iudicatum est; formae intra radium tum
 * adsunt, ulteriores ab operario struuntur */
interior b32
_prope_perficere (
    AmbulatorSchisti* s,
                 f32  x,
                 f32  z)
{
    b32 perfecta  = FALSUM;
    b32 mutata    = FALSUM;
    i32 k;

    /* castellum unum per vocatum notum fit */
    per (k = ZEPHYRUM; !perfecta && k < CCLVI; k++)
    {
        mutata = _curare(s, x, z, FALSUM, &perfecta) || mutata;
    }
    redde mutata;
}

/* locum curae notare. VERUM: nihil circa eum adhuc structum est */
interior b32
_saltus_est (
    AmbulatorSchisti* s,
                 f32  x,
                 f32  z)
{
    f32 d_x = x - s->locus_x;
    f32 d_z = z - s->locus_z;
    b32 longe = !s->locus_notus
        || d_x * d_x + d_z * d_z > s->radius * s->radius * 0.25f;

    s->locus_notus  = VERUM;
    s->locus_x      = x;
    s->locus_z      = z;
    redde longe;
}

/* nullum opus in ordine: ordo mutari potest */
interior b32
_otiosa (
    constans AmbulatorSchisti* s)
{
    OpificesNumeri numeri;
               i32 k;

    per (k = ZEPHYRUM; k < AMBULATOR_SCHISTI_LOCULI; k++)
    {
        si (s->loculi[k].status == AMBULATOR_SCHISTI_LABORAT)
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < s->locorum; k++)
    {
        si (s->procul[k].status == AMBULATOR_SCHISTI_LABORAT)
        {
            redde FALSUM;
        }
    }
    opifices_numeri(s->opifices, &numeri);
    redde numeri.operarii > ZEPHYRUM;
}

vacuum
ambulator_schisti_omnia (
    AmbulatorSchisti* s,
                 f32  x,
                 f32  z)
{
    Opifices* proprii;
     Piscina* piscina;
         b32  perfecta;

    si (!s || !s->valet || !_texturas_accipere(s))
    {
        redde;
    }
    (vacuum)_saltus_est(s, x, z);
    /* lusor exspectat: operarii plures, in ludo pauci */
    proprii  = s->opifices;
    piscina  = _otiosa(s) ? piscina_generare_dynamicum(
        "ambulator_schisti_omnia", PISCINA_EXITUS) : NIHIL;
    si (piscina)
    {
        Opifices* multi = opifices_creare(AMBULATOR_SCHISTI_INITIO,
            piscina);

        s->opifices = multi ? multi : proprii;
    }
    (vacuum)_prope_perficere(s, x, z);
    (vacuum)_curare(s, x, z, VERUM, &perfecta);
    si (s->opifices != proprii)
    {
        opifices_destruere(s->opifices);
        s->opifices = proprii;
    }
    si (piscina)
    {
        piscina_destruere(piscina);
    }
}

b32
ambulator_schisti_curare (
    AmbulatorSchisti* s,
                 f32  x,
                 f32  z,
                 b32  quieta)
{
    b32 perfecta;
    i32 k;

    si (!s || !s->valet || !_texturas_accipere(s))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; quieta && k < AMBULATOR_SCHISTI_LOCULI; k++)
    {
        si (s->loculi[k].status == AMBULATOR_SCHISTI_RELICTUS)
        {
            _loculum_delere(s, &s->loculi[k]);
        }
    }
    /* post saltum (servatum apertum, antrum relictum) corpus in tesseras
     * primas ponitur: forma nondum iudicata deesset, et postea circa
     * corpus nasceretur */
    si (_saltus_est(s, x, z))
    {
        redde _prope_perficere(s, x, z);
    }
    redde _curare(s, x, z, FALSUM, &perfecta);
}

/* locus proximus intra radium cuius figura procul deest; numerus
 * locorum si nullus */
interior i32
_procul_eligere (
    constans AmbulatorSchisti* s,
                          f32  x,
                          f32  z,
                          f32  radius)
{
    i32 optimus = s->locorum;
    f32 minimum = radius;
    i32 k;

    per (k = ZEPHYRUM; k < s->locorum; k++)
    {
        f32 spatium;

        si (   !s->loca[k].valet
            || s->procul[k].status != AMBULATOR_SCHISTI_VACUUS)
        {
            perge;
        }
        spatium = _spatium_loci(&s->loca[k], x, z);
        si (spatium < minimum)
        {
            minimum = spatium;
            optimus = k;
        }
    }
    redde optimus;
}

/* vestigium totum extra quadratum terrae longinquae? */
interior b32
_in_horizonte (
    constans AmbulatorSchistiLocus* q,
                      constans f32* horizon)
{
    f32 latum;

    si (!horizon || !(horizon[II] > horizon[ZEPHYRUM]))
    {
        redde FALSUM;
    }
    latum = q->semilonga + (q->sinistra > q->dextra ? q->sinistra
        : q->dextra);
    redde q->x + latum < horizon[ZEPHYRUM]
        || q->x - latum > horizon[II]
        || q->z + latum < horizon[I]
        || q->z - latum > horizon[III];
}

/* color figurae procul in @distantia: prope schistus ipse, longe saxum
 * terrae. Statua loculi propria est (piscina operis), ergo materiae
 * eius hic scribi possunt; pictor eas quoque quadro legit */
interior vacuum
_colorem_ponere (
           constans AmbulatorSchisti* s,
    constans AmbulatorSchistiLoculus* l,
                                 f32  distantia,
                                 b32  horizontis)
{
    StatuaMateria* materiae = l->pictura.statua->materiae;
              f32  t = (distantia - AMBULATOR_SCHISTI_COLOR_PROPE)
                  / (AMBULATOR_SCHISTI_COLOR_LONGE
                  - AMBULATOR_SCHISTI_COLOR_PROPE);
    i32 k;
    i32 j;

    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    per (k = ZEPHYRUM; k < l->pictura.statua->materiarum; k++)
    {
        per (j = ZEPHYRUM; j < III; j++)
        {
            materiae[k].color[j] = l->materiae[k].color[j]
                * (1.0f + (s->saxum[j] - 1.0f) * t);
        }
        /* rimae imaginis procul non videntur: ne lucem minuant */
        materiae[k].obscuratio = l->materiae[k].obscuratio
            * (1.0f - t);
        materiae[k].horizontis  = horizontis;
        materiae[k].longinqua   = !horizontis && !materiae[k].ubique;
    }
}

vacuum
ambulator_schisti_procul_curare (
    AmbulatorSchisti* s,
                 f32  x,
                 f32  z,
                 f32  radius,
        constans f32* horizon)
{
    i32 k;

    si (!s || !s->valet || !_texturas_accipere(s))
    {
        redde;
    }
    s->procul_numerus    = ZEPHYRUM;
    s->procul_pendentes  = ZEPHYRUM;
    s->procul_triangula  = ZEPHYRUM;
    per (k = ZEPHYRUM; k < s->locorum; k++)
    {
        AmbulatorSchistiLoculus* l = &s->procul[k];

        si (l->status == AMBULATOR_SCHISTI_VACUUS)
        {
            perge;
        }
        si (   !s->loca[k].valet || _spatium_loci(&s->loca[k], x, z)
            > radius + AMBULATOR_SCHISTI_MORA)
        {
            _loculum_delere(s, l);
            perge;
        }
        (vacuum)_loculum_metere(s, l);
        si (l->status == AMBULATOR_SCHISTI_LABORAT)
        {
            s->procul_pendentes++;
        }
        si (l->status == AMBULATOR_SCHISTI_PARATUS)
        {
            s->procul_numerus++;
            _colorem_ponere(s, l, _spatium_loci(&s->loca[k], x, z),
                _in_horizonte(&s->loca[k], horizon));
            s->procul_triangula += l->pictura.statua->indicum / III;
        }
    }
    /* forma propinqua tota picta figuram procul excipit: color idem */
    per (k = ZEPHYRUM; k < AMBULATOR_SCHISTI_LOCULI; k++)
    {
        AmbulatorSchistiLoculus* l = &s->loculi[k];

        si (l->status == AMBULATOR_SCHISTI_PARATUS && l->materiae)
        {
            _colorem_ponere(s, l, _spatium_loci(&s->loca[l->locus], x,
                z), FALSUM);
        }
    }
    dum (s->procul_pendentes < AMBULATOR_SCHISTI_PROCUL_OPERA)
    {
        k = _procul_eligere(s, x, z, radius);
        si (k >= s->locorum)
        {
            frange;
        }
        /* castella hic non quaeruntur (longe struenda essent):
         * hospes sedes eorum a locis arcet, et si forma prope tamen
         * omittitur, haec quoque cadit */
        si (!_opus_mittere(s, &s->procul[k], k, VERUM))
        {
            frange;
        }
        s->procul_pendentes++;
    }
}

/* forma propinqua adest et TOTA pingitur (StatuaMateria.ubique) */
interior b32
_prope_tota (
    constans AmbulatorSchisti* s,
                          i32  locus)
{
    i32 k;

    per (k = ZEPHYRUM; k < AMBULATOR_SCHISTI_LOCULI; k++)
    {
        constans AmbulatorSchistiLoculus* l = &s->loculi[k];

        si (   l->status == AMBULATOR_SCHISTI_PARATUS
            && l->locus  == locus
            && l->pictura.statua->materiarum > ZEPHYRUM
            && l->pictura.statua->materiae[ZEPHYRUM].ubique)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

i32
ambulator_schisti_procul_locare (
    constans AmbulatorSchisti* s,
                 StatuaLocata* locatae,
                          i32  capacitas)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    si (!s || !s->valet || !locatae)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < s->locorum && numerus < capacitas; k++)
    {
        si (   s->procul[k].status == AMBULATOR_SCHISTI_PARATUS
            && !_prope_tota(s, k))
        {
            locatae[numerus++] = s->procul[k].pictura;
        }
    }
    redde numerus;
}
