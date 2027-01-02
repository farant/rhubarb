/* itinerarium.c - vide include/itinerarium.h */
#include "itinerarium.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VERBA_MAXIMA       VIII
#define LINEA_MAXIMA       CC
#define PRESSIO_SECUNDAE   0.15    /* bulla aut clavis tenta */
#define REPETITIO_SECUNDAE  1.0
#define QUIES_SECUNDAE     0.25    /* et post eam soluta */
#define LONGE_ORDINARIUM   1.0
/* baculus plenus, ut in moderamen_fictum.c */
#define PLENUS             32000.0

nomen enumeratio {
    GRADUS_SEGMENTUM = ZEPHYRUM,
    GRADUS_STATIO,
    GRADUS_PREME,
    GRADUS_CLAVIS,
    GRADUS_AMBULA,
    GRADUS_EXSPECTA,
    GRADUS_PROBA,
    GRADUS_NOTA,
    GRADUS_IMAGO,
    GRADUS_SALTA,
    GRADUS_REPETE
} GradusGenus;

nomen structura {
        GradusGenus genus;
                i32 linea;
    ModeramenLectio lectio;             /* segmentum, preme */
            Eventus clavis;
          character titulus[LXIV];      /* statio, V, locus, imago */
          character operator_;
          character valor[ITINERARII_VALOR];
                b32 meta_numeris;
                f32 x;
                f32 z;
                f64 secundae;
                f64 longe;
} Gradus;

structura Itinerarium {
       Gradus* gradus;
          i32  numerus;
          i32  index;
          b32  coeptus;                  /* gradus currens */
          s64  initium;                  /* ms, gradus currentis */
          b32  clavis_tenta;
    character  scaena[ITINERARII_VALOR];   /* cum ambulare coepit */
    /* statio currens */
    constans character* statio;          /* NIHIL: ante primam */
          s64  stationis_initium;
          b32  stationis_fracta;
          i32  fractae;
          i32  bonae;
          b32  finitum;
          b32  imago_debetur;            /* stationis fractae */
    character  imago[XXXII];
};

nomen structura {
     constans character* titulus;
         ModeramenBulla  bulla;
} BullaTitulus;

hic_manens constans BullaTitulus BULLAE[] = {
    { "A", MODERAMEN_BULLA_INFERA },
    { "B", MODERAMEN_BULLA_DEXTRA },
    { "X", MODERAMEN_BULLA_SINISTRA },
    { "Y", MODERAMEN_BULLA_SUPERA },
    { "LB", MODERAMEN_BULLA_UMERUS_SINISTER },
    { "RB", MODERAMEN_BULLA_UMERUS_DEXTER },
    { "LT", MODERAMEN_BULLA_TRAHENS_SINISTER },
    { "RT", MODERAMEN_BULLA_TRAHENS_DEXTER },
    { "view", MODERAMEN_BULLA_SELECTIO },
    { "menu", MODERAMEN_BULLA_INITIUM },
    { "L3", MODERAMEN_BULLA_BACULUS_SINISTER },
    { "R3", MODERAMEN_BULLA_BACULUS_DEXTER },
    { "sursum", MODERAMEN_BULLA_CRUX_SURSUM },
    { "deorsum", MODERAMEN_BULLA_CRUX_DEORSUM },
    { "sinistra", MODERAMEN_BULLA_CRUX_SINISTRA },
    { "dextra", MODERAMEN_BULLA_CRUX_DEXTRA }
};

nomen structura {
     constans character* titulus;
               clavis_t  clavis;
           EventusCodex  codex;
} ClavisTitulus;

hic_manens constans ClavisTitulus CLAVES[] = {
    { "tabula", CLAVIS_TABULA, EVENTUS_CODEX_TABULA },
    { "effugium", CLAVIS_EFFUGIUM, EVENTUS_CODEX_EFFUGIUM },
    { "reditus", CLAVIS_REDITUS, EVENTUS_CODEX_REDITUS },
    { "spatium", CLAVIS_SPATIUM, EVENTUS_CODEX_SPATIUM }
};

#define NUMERUS(tabula) \
    ((i32)(magnitudo(tabula) / magnitudo(tabula[ZEPHYRUM])))


/* ==================================================
 * Lectio plagulae
 * ================================================== */

interior b32
_numerum (
    constans character* verbum,
                   f64* valor)
{
    character* finis;

    *valor = strtod(verbum, &finis);
    redde finis != verbum && *finis == '\0';
}

interior b32
_tempus (
    constans character* verbum,
                   f64* valor)
{
    redde _numerum(verbum, valor) && *valor > 0.0;
}

/* verbum in campum gradus; FALSUM si nimis longum */
interior b32
_transcribere (
             character* meta,
        memoriae_index  capacitas,
    constans character* verbum)
{
    si (strlen(verbum) >= capacitas)
    {
        redde FALSUM;
    }
    strcpy(meta, verbum);
    redde VERUM;
}

interior b32
_segmentum (
       Gradus* g,
    character* verba[],
          i32  n)
{
           f64  v[IV];
     character* finis;
           i32  k;

    si (n != VI)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        si (!_numerum(verba[k], &v[k]) || v[k] < -1.0 || v[k] > 1.0)
        {
            redde FALSUM;
        }
    }
    g->genus              = GRADUS_SEGMENTUM;
    g->lectio.sinister_x  = (s16)(PLENUS * v[ZEPHYRUM]);
    g->lectio.sinister_y  = (s16)(PLENUS * v[I]);
    g->lectio.dexter_x    = (s16)(PLENUS * v[II]);
    g->lectio.dexter_y    = (s16)(PLENUS * v[III]);
    g->lectio.bullae      = (i32)strtoul(verba[IV], &finis, XVI);
    redde *finis == '\0' && _tempus(verba[V], &g->secundae);
}

interior b32
_bullam (
                Gradus* g,
    constans character* verbum)
{
    i32 k;

    per (k = ZEPHYRUM; k < NUMERUS(BULLAE); k++)
    {
        si (strcmp(BULLAE[k].titulus, verbum) == ZEPHYRUM)
        {
            g->lectio.bullae = (i32)I << BULLAE[k].bulla;
            si (BULLAE[k].bulla == MODERAMEN_BULLA_TRAHENS_SINISTER)
            {
                g->lectio.trahens_sinister = (i8)CCLV;
            }
            si (BULLAE[k].bulla == MODERAMEN_BULLA_TRAHENS_DEXTER)
            {
                g->lectio.trahens_dexter = (i8)CCLV;
            }
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* "f1" .. "f12" in numerum 1 .. 12; 0: clavis functionis non est */
interior s32
_functionem (
    constans character* verbum)
{
    s32 k;

    per (k = I; k <= XII; k++)
    {
        character titulus[VIII];

        sprintf(titulus, "f%d", (integer)k);
        si (strcmp(titulus, verbum) == ZEPHYRUM)
        {
            redde k;
        }
    }
    redde ZEPHYRUM;
}

interior b32
_clavem (
                Gradus* g,
    constans character* verbum)
{
    EventusCodex codex   = EVENTUS_CODEX_IGNOTUS;
             s32 clavis  = (s32)verbum[ZEPHYRUM];
             i32 k;

    si (_functionem(verbum) > ZEPHYRUM)
    {
        clavis  = (s32)CLAVIS_F1 + _functionem(verbum) - I;
        codex   = (EventusCodex)((s32)EVENTUS_CODEX_FUNCTIONES
            + _functionem(verbum) - I);
    }
    alioquin si (strlen(verbum) != I)
    {
        per (k = ZEPHYRUM; k < NUMERUS(CLAVES)
            && strcmp(CLAVES[k].titulus, verbum) != ZEPHYRUM; k++)
        {
        }
        si (k == NUMERUS(CLAVES))
        {
            redde FALSUM;
        }
        clavis  = (s32)CLAVES[k].clavis;
        codex   = CLAVES[k].codex;
    }
    alioquin si (clavis >= 'a' && clavis <= 'z')
    {
        codex = (EventusCodex)((s32)EVENTUS_CODEX_LITTERAE + clavis
            - 'a');
    }
    alioquin si (clavis >= '0' && clavis <= '9')
    {
        codex = (EventusCodex)((s32)EVENTUS_CODEX_NUMERI + clavis
            - '0');
    }
    memset(&g->clavis, ZEPHYRUM, magnitudo(g->clavis));
    g->clavis.datum.clavis.clavis    = (clavis_t)clavis;
    g->clavis.datum.clavis.producta  = clavis;
    g->clavis.datum.clavis.runa      = clavis;
    g->clavis.datum.clavis.codex     = codex;
    redde VERUM;
}

/* META ab verbo @k: titulus aut "X Z". Redde: verba lecta, 0 prava */
interior i32
_metam (
       Gradus* g,
    character* verba[],
          i32  n,
          i32  k)
{
    f64 x;
    f64 z;

    si (k >= n)
    {
        redde ZEPHYRUM;
    }
    si (!_numerum(verba[k], &x))
    {
        redde _transcribere(g->titulus, magnitudo(g->titulus),
            verba[k]) ? I : ZEPHYRUM;
    }
    si (k + I >= n || !_numerum(verba[k + I], &z))
    {
        redde ZEPHYRUM;
    }
    g->meta_numeris  = VERUM;
    g->x             = (f32)x;
    g->z             = (f32)z;
    redde II;
}

/* "V OP N" ab verbo I */
interior b32
_condicionem (
       Gradus* g,
    character* verba[])
{
    g->operator_ = verba[II][ZEPHYRUM];
    redde _transcribere(g->titulus, magnitudo(g->titulus), verba[I])
        && strlen(verba[II]) == I && strchr("=!<>", g->operator_)
        && _transcribere(g->valor, magnitudo(g->valor), verba[III]);
}

/* linea sine commentario; @reliqua: post verbum primum */
interior b32
_gradum_legere (
                Gradus* g,
             character* verba[],
                   i32  n,
    constans character* reliqua)
{
    constans character* v = verba[ZEPHYRUM];
                   f64  numerus;
                   i32  k;

    si (_numerum(v, &numerus))
    {
        redde _segmentum(g, verba, n);
    }
    si (strcmp(v, "statio") == ZEPHYRUM)
    {
        g->genus = GRADUS_STATIO;
        redde n > I && _transcribere(g->titulus,
            magnitudo(g->titulus), reliqua);
    }
    si (   strcmp(v, "preme")  == ZEPHYRUM
        || strcmp(v, "clavis") == ZEPHYRUM)
    {
        g->genus     = v[ZEPHYRUM] == 'p' ? GRADUS_PREME
            : GRADUS_CLAVIS;
        g->secundae  = PRESSIO_SECUNDAE;
        redde (n == II || (n == III && _tempus(verba[II],
                &g->secundae)))
            && (g->genus == GRADUS_PREME ? _bullam(g, verba[I])
                : _clavem(g, verba[I]));
    }
    si (strcmp(v, "ambula") == ZEPHYRUM)
    {
        g->genus  = GRADUS_AMBULA;
        g->longe  = LONGE_ORDINARIUM;
        k         = _metam(g, verba, n, I);
        redde k > ZEPHYRUM
            && (n == k + II || n == k + III)
            && _tempus(verba[k + I], &g->secundae)
            && (n == k + II || _tempus(verba[k + II], &g->longe));
    }
    si (strcmp(v, "salta") == ZEPHYRUM)
    {
        g->genus  = GRADUS_SALTA;
        k         = _metam(g, verba, n, I);
        redde k > ZEPHYRUM && n == k + I;
    }
    si (strcmp(v, "exspecta") == ZEPHYRUM)
    {
        g->genus = GRADUS_EXSPECTA;
        redde n == V && _condicionem(g, verba)
            && _tempus(verba[IV], &g->secundae);
    }
    si (strcmp(v, "proba") == ZEPHYRUM)
    {
        g->genus = GRADUS_PROBA;
        redde n == IV && _condicionem(g, verba);
    }
    si (strcmp(v, "repete") == ZEPHYRUM)
    {
        /* bulla, deinde conditio ut in 'exspecta' */
        g->genus = GRADUS_REPETE;
        redde n == VI && _bullam(g, verba[I])
            && _condicionem(g, verba + I) && _tempus(verba[V],
                &g->secundae);
    }
    g->genus = strcmp(v, "nota") == ZEPHYRUM ? GRADUS_NOTA
        : GRADUS_IMAGO;
    redde (g->genus == GRADUS_NOTA || strcmp(v, "imago") == ZEPHYRUM)
        && n == II && _transcribere(g->titulus,
            magnitudo(g->titulus), verba[I]);
}

/* linea in verba secatur. Redde: numerum verborum */
interior i32
_verba_secare (
             character*  linea,
             character*  verba[],
    constans character*  integra,
    constans character** reliqua)
{
    character* p = linea;
          i32  n = ZEPHYRUM;

    *reliqua = "";
    dum (*p && n < VERBA_MAXIMA)
    {
        dum (*p == ' ')
        {
            p++;
        }
        si (!*p)
        {
            frange;
        }
        si (n == I)
        {
            *reliqua = integra + (p - linea);
        }
        verba[n++] = p;
        dum (*p && *p != ' ')
        {
            p++;
        }
        si (*p)
        {
            *p++ = '\0';
        }
    }
    redde n;
}

/* linea @textus ab @k in @linea: sine commentario, spatiis finalibus;
 * tabulae et '\r' spatia fiunt. FALSUM: nimis longa */
interior b32
_lineam_capere (
       chorda  textus,
          i32* k,
    character* linea)
{
    i32 n          = ZEPHYRUM;
    b32 commentum  = FALSUM;
    b32 bene       = VERUM;

    per (; *k < (i32)textus.mensura && textus.datum[*k] != '\n'; (*k)++)
    {
        character c = (character)textus.datum[*k];

        commentum = commentum || c == '#';
        si (commentum)
        {
            perge;
        }
        si (n + I >= LINEA_MAXIMA)
        {
            bene = FALSUM;
            perge;
        }
        linea[n++] = c == '\t' || c == '\r' ? ' ' : c;
    }
    (*k)++;
    dum (n > ZEPHYRUM && linea[n - I] == ' ')
    {
        n--;
    }
    linea[n] = '\0';
    redde bene;
}

Itinerarium*
itinerarium_legere (
    Piscina* piscina,
     chorda  textus,
        i32* linea_prava)
{
    Itinerarium* it;
            i32  linearum  = I;
            i32  linea     = ZEPHYRUM;
            i32  k;

    *linea_prava = ZEPHYRUM;
    per (k = ZEPHYRUM; k < (i32)textus.mensura; k++)
    {
        linearum += textus.datum[k] == '\n' ? I : ZEPHYRUM;
    }
    it = (Itinerarium*)piscina_allocare_ordinatum(piscina,
        magnitudo(Itinerarium), VIII);
    si (!it)
    {
        redde NIHIL;
    }
    memset(it, ZEPHYRUM, magnitudo(*it));
    it->gradus = (Gradus*)piscina_allocare_ordinatum(piscina,
        linearum * magnitudo(Gradus), VIII);
    si (!it->gradus)
    {
        redde NIHIL;
    }
    memset(it->gradus, ZEPHYRUM, linearum * magnitudo(Gradus));
    k = ZEPHYRUM;
    dum (k < (i32)textus.mensura)
    {
                 character  integra[LINEA_MAXIMA];
                 character  secta[LINEA_MAXIMA];
                 character* verba[VERBA_MAXIMA];
        constans character* reliqua;
                    Gradus* g     = it->gradus + it->numerus;
                       b32  bene  = _lineam_capere(textus, &k,
                           integra);
                       i32 n;

        linea++;
        strcpy(secta, integra);
        n = _verba_secare(secta, verba, integra, &reliqua);
        si (n == ZEPHYRUM && bene)
        {
            perge;
        }
        g->linea = linea;
        si (!bene || !_gradum_legere(g, verba, n, reliqua))
        {
            *linea_prava = linea;
            redde NIHIL;
        }
        it->numerus++;
    }
    redde it->numerus > ZEPHYRUM ? it : NIHIL;
}


/* ==================================================
 * Cursus
 * ================================================== */

interior constans character*
_statio (
    constans Itinerarium* it)
{
    redde it->statio ? it->statio : "(initium)";
}

/* statio currens iudicatur; fracta iam nuntiata est */
interior vacuum
_stationem_finire (
    Itinerarium* it,
            s64  nunc)
{
    si (it->statio && !it->stationis_fracta)
    {
        it->bonae++;
        imprimere("itinerarium: BENE   %s (%.1f s)\n", it->statio,
            (f64)(nunc - it->stationis_initium) / 1000.0);
        (vacuum)fflush(stdout);
    }
    it->statio            = NIHIL;
    it->stationis_fracta  = FALSUM;
}

/* statio fracta: ceteri gradus eius omittuntur */
interior vacuum
_frangere (
           Itinerarium* it,
    constans character* causa)
{
    constans Gradus* g = it->gradus + it->index;

    it->fractae++;
    it->stationis_fracta = VERUM;
    imprimere("itinerarium: FRACTA %s: linea %u: %s\n", _statio(it),
        (insignatus integer)g->linea, causa);
    (vacuum)fflush(stdout);
    sprintf(it->imago, "fracta_%u", (insignatus integer)it->fractae);
    fac
    {
        it->index++;
    } dum (   it->index < it->numerus
           && it->gradus[it->index].genus != GRADUS_STATIO);
    it->coeptus        = FALSUM;
    it->imago_debetur  = VERUM;
}

interior b32
_valet (
       constans Gradus* g,
    constans character* valor)
{
    f64 a;
    f64 b;
    b32 numeri = _numerum(valor, &a) && _numerum(g->valor, &b);

    commutatio (g->operator_)
    {
        casus '<':
            redde numeri && a < b;
        casus '>':
            redde numeri && a > b;
        casus '!':
            redde numeri ? a != b
                : strcmp(valor, g->valor) != ZEPHYRUM;
        ordinarius:
            redde numeri ? a == b
                : strcmp(valor, g->valor) == ZEPHYRUM;
    }
}

interior vacuum
_valorem_rogare (
    constans ItinerariumLudus* ludus,
           constans character* titulus,
                    character* valor)
{
    si (!ludus->valor(ludus->datum, titulus, valor))
    {
        strcpy(valor, "(ignotus)");
    }
}

interior b32
_metam_rogare (
              constans Gradus* g,
    constans ItinerariumLudus* ludus,
                          f32* x,
                          f32* z)
{
    *x = g->x;
    *z = g->z;
    redde g->meta_numeris
        || ludus->locus(ludus->datum, g->titulus, x, z);
}

/* VERUM: gradus finitus aut fractus */
interior b32
_ambulare (
                  Itinerarium* it,
              constans Gradus* g,
    constans ItinerariumLudus* ludus,
                          f64  t,
              ModeramenLectio* lectio)
{
    ItinerariumPersona p;
             character scaena[ITINERARII_VALOR];
             character causa[CCLVI];
                   f32 x;
                   f32 z;
                   f64 d_x;
                   f64 d_z;
                   f64 longe;

    _valorem_rogare(ludus, "scaena", scaena);
    si (strcmp(scaena, it->scaena) != ZEPHYRUM)
    {
        redde VERUM;
    }
    si (!_metam_rogare(g, ludus, &x, &z))
    {
        sprintf(causa, "locus '%s' nullus est", g->titulus);
        _frangere(it, causa);
        redde FALSUM;
    }
    si (!ludus->persona(ludus->datum, &p))
    {
        _frangere(it, "persona hic non ambulat");
        redde FALSUM;
    }
    d_x    = (f64)x - (f64)p.x;
    d_z    = (f64)z - (f64)p.z;
    longe  = sqrt(d_x * d_x + d_z * d_z);
    si (longe < g->longe)
    {
        redde VERUM;
    }
    si (t >= g->secundae)
    {
        sprintf(causa, "meta %.1f %.1f non attingitur: post %.0f s"
            " adhuc %.1f longe, persona %.1f %.1f", (f64)x, (f64)z,
            g->secundae, longe, (f64)p.x, (f64)p.z);
        _frangere(it, causa);
        redde FALSUM;
    }
    lectio->sinister_x = (s16)(PLENUS * (d_x * (f64)p.dextra_x
        + d_z * (f64)p.dextra_z) / longe);
    lectio->sinister_y = (s16)(PLENUS * (d_x * (f64)p.sursum_x
        + d_z * (f64)p.sursum_z) / longe);
    redde FALSUM;
}

/* gradus currens hoc quadro. VERUM: finitus est (idem quadrum gradum
 * proximum incipit, nisi manus iam aliquid agunt) */
interior b32
_agere (
                  Itinerarium* it,
    constans ItinerariumLudus* ludus,
                          s64  nunc,
            ItinerariumIussum* iussum)
{
    constans Gradus* g = it->gradus + it->index;
          character  valor[ITINERARII_VALOR];
          character  causa[CCLVI];
                b32  primum  = !it->coeptus;
                f64  t;

    si (primum)
    {
        it->coeptus = VERUM;
        it->initium = nunc;
        _valorem_rogare(ludus, "scaena", it->scaena);
    }
    t = (f64)(nunc - it->initium) / 1000.0;
    commutatio (g->genus)
    {
    casus GRADUS_SEGMENTUM:
        si (t < g->secundae)
        {
            iussum->lectio = g->lectio;
        }
        redde t >= g->secundae;
    casus GRADUS_PREME:
        si (t < g->secundae)
        {
            iussum->lectio = g->lectio;
        }
        redde t >= g->secundae + QUIES_SECUNDAE;
    casus GRADUS_CLAVIS:
        si (primum || (it->clavis_tenta && t >= g->secundae))
        {
            iussum->clavis_adest   = VERUM;
            iussum->clavis         = g->clavis;
            iussum->clavis.tempus  = nunc;
            iussum->clavis.genus  = primum ? EVENTUS_CLAVIS_DEPRESSUS
                : EVENTUS_CLAVIS_LIBERATUS;
            iussum->clavis.datum.clavis.actio = primum
                ? EVENTUS_ACTIO_PRESSA : EVENTUS_ACTIO_SOLUTA;
            it->clavis_tenta = primum;
        }
        redde !it->clavis_tenta && t >= g->secundae + QUIES_SECUNDAE;
    casus GRADUS_STATIO:
        _stationem_finire(it, nunc);
        it->statio             = g->titulus;
        it->stationis_initium  = nunc;
        redde VERUM;
    casus GRADUS_AMBULA:
        redde _ambulare(it, g, ludus, t, &iussum->lectio);
    casus GRADUS_EXSPECTA:
    casus GRADUS_PROBA:
    casus GRADUS_REPETE:
        _valorem_rogare(ludus, g->titulus, valor);
        si (_valet(g, valor))
        {
            redde VERUM;
        }
        si (   g->genus == GRADUS_REPETE
            && fmod(t, REPETITIO_SECUNDAE) < PRESSIO_SECUNDAE)
        {
            iussum->lectio = g->lectio;
        }
        si (g->genus == GRADUS_PROBA || t >= g->secundae)
        {
            sprintf(causa, "%s %c %s exspectatum, est %s", g->titulus,
                g->operator_, g->valor, valor);
            _frangere(it, causa);
        }
        redde FALSUM;
    casus GRADUS_NOTA:
        _valorem_rogare(ludus, g->titulus, valor);
        imprimere("itinerarium: VALOR  %s %s\n", g->titulus, valor);
        (vacuum)fflush(stdout);
        redde VERUM;
    casus GRADUS_IMAGO:
        si (primum)
        {
            iussum->imago = g->titulus;
        }
        redde !primum;
    casus GRADUS_SALTA:
        si (!primum)
        {
            redde VERUM;
        }
        si (!_metam_rogare(g, ludus, &iussum->saltus_x,
            &iussum->saltus_z))
        {
            sprintf(causa, "locus '%s' nullus est", g->titulus);
            _frangere(it, causa);
            redde FALSUM;
        }
        iussum->saltus = VERUM;
        redde FALSUM;
    ordinarius:
        redde VERUM;
    }
}

vacuum
itinerarium_gradi (
                    Itinerarium* it,
      constans ItinerariumLudus* ludus,
                            s64  nunc,
              ItinerariumIussum* iussum)
{
    memset(iussum, ZEPHYRUM, magnitudo(*iussum));
    si (it->finitum)
    {
        redde;
    }
    dum (it->index < it->numerus && _agere(it, ludus, nunc, iussum))
    {
        it->index++;
        it->coeptus = FALSUM;
    }
    si (it->imago_debetur && !iussum->imago)
    {
        iussum->imago      = it->imago;
        it->imago_debetur  = FALSUM;
        redde;
    }
    si (it->index >= it->numerus)
    {
        _stationem_finire(it, nunc);
        it->finitum = VERUM;
        imprimere("itinerarium: FINIS  %u bonae, %u fractae\n",
            (insignatus integer)it->bonae,
            (insignatus integer)it->fractae);
        (vacuum)fflush(stdout);
    }
}

b32
itinerarium_finitum (
    constans Itinerarium* it)
{
    redde it->finitum;
}

vacuum
itinerarium_abrumpere (
           Itinerarium* it,
    constans character* causa)
{
    i32 omissae = ZEPHYRUM;
    i32 k;

    si (it->finitum)
    {
        redde;
    }
    si (it->index < it->numerus)
    {
        _frangere(it, causa);
    }
    per (k = it->index; k < it->numerus; k++)
    {
        omissae += it->gradus[k].genus == GRADUS_STATIO ? I : ZEPHYRUM;
    }
    it->fractae += omissae;
    it->finitum = VERUM;
    imprimere("itinerarium: FINIS  %u bonae, %u fractae (%u non"
        " temptatae)\n", (insignatus integer)it->bonae,
        (insignatus integer)it->fractae, (insignatus integer)omissae);
    (vacuum)fflush(stdout);
}

i32
itinerarium_fractae (
    constans Itinerarium* it)
{
    redde it->fractae;
}
