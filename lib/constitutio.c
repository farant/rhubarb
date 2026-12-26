/* constitutio.c - tabula communis valorum declaratorum; caput
 * include/constitutio.h
 *
 * CELLA locus unus solutus est: valor declaratus, aut campus recordi,
 * aut VITA recordi (cella prima recordi: veritas, praestituta
 * falsum). Ergo creatio et remotio recordi dicta stratorum sunt ut
 * cetera, et eadem lege solvuntur.
 *
 * NEXUS dictum unum est: stratum hoc de cella hac dicit valorem hunc.
 * In catenis duabus pendet, cellae et strati; strato vacato cellae
 * eius solae denuo solvuntur.
 *
 * SOLUTIO in fine fasciculi: cellae sordidae semel solvuntur, nuntius
 * fit solum si valor vere mutatus est. Victor est nexus activus ordinis
 * maximi; ordines stratorum distincti sunt (generatores communem
 * habent, sed cella dictum generatoris unius solum fert), ergo nec
 * ordo insertionis nec ordo friationis quidquam mutat.
 *
 * DIARIUM: grex tentatur in tabula vera, dictis veteribus notatis, et
 * semper retro volvitur aut totus manet. Iudicium ergo operationes
 * priores gregis eiusdem videt, et praevisio eadem via fit.
 */

#include "constitutio.h"
#include "chorda_aedificator.h"
#include "internamentum.h"
#include "tabula_dispersa.h"

#include <stdio.h>
#include <string.h>

#define ORDO_GENERATORUM   I
#define ORDO_ADDITAMENTI   II            /* primi */
#define ORDO_MANUS         0xFFFFFFFDu
#define ORDO_PROGRESSUS    0xFFFFFFFEu
#define ORDO_OMNES         0xFFFFFFFFu

#define CELLAE_INITIALES   CXXVIII

/* 2^53: per f64 sine damno scribitur */
#define TEMPUS_MAXIMUM     ((s64)I << LIII)

nomen enumeratio {
    MODUS_STRICTUS = I,   /* editio viva: leges status quoque */
    MODUS_LAXUS,          /* ex actis */
    MODUS_IMUS            /* generatores et additamenta */
} Modus;

nomen structura Stratum Stratum;
nomen structura Nexus Nexus;

nomen structura {
     chorda titulus;
        i32 versio;       /* minima */
} Postulatum;

nomen structura {
     chorda  titulus;
     chorda  descriptio;
        i32  versio;
        b32  est_additamentum;
        b32  adest;
        b32  volitum;        /* per editionem: in actis manet */
        b32  hoc_cursu;      /* sine editione: cum tabula perit */
        b32  activum;
        b32  in_circulo;     /* postulata se invicem poscunt */
     chorda  vitium;         /* vacua = sanum */
        Xar* postulata;      /* Xar de Postulatum */
    Stratum* stratum;        /* additamenti */
    Stratum* generatoris;
        i32  locus;          /* sedes in ordine vero (scheda) */
} Possessor;

nomen structura {
                     i32 versio;
    ConstitutioRenovatio renovatio;
} Renovatio;

nomen structura {
              chorda  titulus;
              chorda  descriptio;
    ConstitutioForma  forma;
    ConstitutioValor  praestitutum;
                 i32  versio;
                 b32  progreditur;
                 b32  vigens;       /* possessor eum nunc declarat */
           Possessor* possessor;
                 i32  cella;        /* valoris; campis ZEPHYRUM */
                 Xar* veteres;      /* Xar de chorda */
                 Xar* renovationes; /* Xar de Renovatio, aut NIHIL */
} Declaratum;

nomen structura {
        chorda   titulus;
        chorda   descriptio;
     Possessor*  possessor;
           i32   index;
           b32   progreditur;
           b32   vigens;
    Declaratum** campi;          /* I ..; ZEPHYRUM = vita */
           i32   camporum;
           Xar*  veteres;
} Genus;

nomen structura {
    chorda  id;
     Genus* genus;
       i32  index;
       i32  cella;               /* vitae; campi sequuntur */
} Recordum;

structura Nexus {
             Stratum* stratum;
                 i32  cella;
                 b32  habet_infra;
    ConstitutioValor  valor;
    ConstitutioValor  infra;
               Nexus* cellae_proximus;
               Nexus* strati_prior;
               Nexus* strati_proximus;
};

structura Stratum {
    ConstitutioStratumGenus  genus;
                  Possessor* possessor;
                        i32  index;
                        i32  ordo;
                        b32  activum;
                      Nexus* primus;
                        i64  digestum[IV];   /* editionum solum */
};

nomen structura {
         Nexus* primus;
    Declaratum* declaratum;
      Recordum* recordum;     /* NIHIL si valor */
           i32  revisio;
           i32  ligamen;      /* index + I */
           b32  sordida;
           b32  nuntiata;
} Cella;

nomen structura {
        i32  cella;
     vacuum* locus;
        i32  revisio;
        b32  scriptum;
} Ligamen;

nomen enumeratio {
    DIARIUM_NEXUS = I,
    DIARIUM_VOLITUM,
    DIARIUM_ORDINATIO
} DiariumGenus;

nomen structura {
        DiariumGenus  genus;
             Stratum* stratum;
                 i32  cella;
                 b32  habuit;        /* nexus erat; volitum erat */
                 b32  habet_infra;
    ConstitutioValor  valor;
    ConstitutioValor  infra;
           Possessor* possessor;
                 Xar* ordinatio;
} Diarium;

nomen structura {
    ConstitutioScriptor  functio;
                 vacuum* ctx;
} Scriptor;

structura Constitutio {
                Piscina* piscina;
                Piscina* scheda;
    InternamentumChorda* intern;

                    Xar* possessores;    /* Possessor */
                    Xar* declarata;      /* Declaratum valorum */
                    Xar* genera;         /* Genus; index - I */
                    Xar* recorda;        /* Recordum; index - I */
                    Xar* strata;         /* Stratum */
                    Xar* ordinatio;      /* Possessor*, iussa */
                    Xar* ordo;           /* Possessor*, verus */
                    Xar* ligamina;       /* Ligamen */

         TabulaDispersa* per_titulum;    /* -> Declaratum */
         TabulaDispersa* per_genus;      /* -> Genus */
         TabulaDispersa* per_id;         /* -> Recordum */
         TabulaDispersa* per_possessorem;

                  Cella* cellae;         /* ZEPHYRUM = neutra */
       ConstitutioValor* soluta;
                    i32  cellarum;
                    i32  capacitas;

                  Nexus* liberi;
                    i32  nexuum;

                    i32  profunditas;    /* fasciculi */
                    Xar* sordidae;       /* i32 */
                    Xar* nuntii;         /* i32 */
                    i32  nuntius_proximus;
                    i32  revisio;
                    i32  solutiones;

                    b32  in_diario;
                    Xar* diarium;

               Scriptor scriptores[III];
             Declaratum vita;
             Declaratum neutrum;
};

structura ConstitutioGrex {
          Constitutio* tabula;
              Piscina* piscina;
              Stratum* stratum;
    ConstitutioAuctor  auctor;
                  Xar* operationes;
                  b32  consummatus;
};


/* ==================================================
 * Auxilia
 * ================================================== */

interior chorda
_vacua (
    vacuum)
{
    chorda c;

    c.datum    = NIHIL;
    c.mensura  = ZEPHYRUM;
    redde c;
}

/* sine copia: solum ubi litterae vocationem superant */
interior chorda
_litterae (
    constans character* s)
{
    chorda c;
    unio {
        constans character* fons;
                        i8* datum;
    } u;

    si (!s)
    {
        redde _vacua();
    }
    u.fons     = s;
    c.datum    = u.datum;
    c.mensura  = (i32)strlen(s);
    redde c;
}

interior b32
_aequales (
    chorda a,
    chorda b)
{
    redde a.mensura == b.mensura
        && (a.mensura == ZEPHYRUM || a.datum == b.datum
        || memcmp(a.datum, b.datum, (size_t)a.mensura) == ZEPHYRUM);
}

/* ordo octetorum: idem in omni machina */
interior s32
_comparare (
    chorda a,
    chorda b)
{
    integer d;
        i32 n;

    n = a.mensura < b.mensura ? a.mensura : b.mensura;
    d = n > ZEPHYRUM ? memcmp(a.datum, b.datum, (size_t)n) : ZEPHYRUM;
    si (d != ZEPHYRUM)
    {
        redde d < ZEPHYRUM ? -I : I;
    }
    si (a.mensura == b.mensura)
    {
        redde ZEPHYRUM;
    }
    redde a.mensura < b.mensura ? -I : I;
}

/* structurae quarum membrum primum chorda est */
interior s32
_per_chordam_primam (
    constans vacuum* a,
    constans vacuum* b)
{
    redde _comparare(*(constans chorda*)a, *(constans chorda*)b);
}

interior chorda
_internare (
    Constitutio* tabula,
         chorda  c)
{
    chorda* t;

    si (c.mensura == ZEPHYRUM)
    {
        redde _vacua();
    }
    t = chorda_internare(tabula->intern, c);
    redde t ? *t : _vacua();
}

interior b32
_recusare (
      ConstitutioCausa* causa,
    constans character* forma,
                chorda  a,
                chorda  b)
{
    redde constitutio_recusare(causa, forma, a, b, _vacua());
}

/* causam nomine rei praefigere */
interior b32
_praefigere (
    ConstitutioCausa* causa,
              chorda  titulus)
{
    ConstitutioCausa prior;

    si (causa)
    {
        prior = *causa;
        (vacuum)_recusare(causa, "%: %", titulus,
            _litterae(prior.textus));
    }
    redde FALSUM;
}

interior vacuum*
_quaerere (
    TabulaDispersa* t,
            chorda  clavis)
{
    vacuum* v;

    si (   clavis.mensura == ZEPHYRUM
        || !tabula_dispersa_invenire(t, clavis, &v))
    {
        redde NIHIL;
    }
    redde v;
}

/* verbum proximum textus spatiis divisi; FALSUM in fine */
interior b32
_verbum_proximum (
    chorda* textus,
    chorda* verbum)
{
    i32 i;
    i32 finis;

    i = ZEPHYRUM;
    dum (   i < textus->mensura && (textus->datum[i] == ' '
         || textus->datum[i] == '\n' || textus->datum[i] == '\t'))
    {
        i++;
    }
    finis = i;
    dum (   finis < textus->mensura && textus->datum[finis] != ' '
         && textus->datum[finis] != '\n'
         && textus->datum[finis] != '\t')
    {
        finis++;
    }
    si (finis == i)
    {
        redde FALSUM;
    }
    verbum->datum    = textus->datum + i;
    verbum->mensura  = finis - i;
    textus->datum    += finis;
    textus->mensura  -= finis;
    redde VERUM;
}


/* ==================================================
 * Digesta: summa sigillorum dictorum, ergo ordinis immemor et per
 * dictum unum renovabilis
 * ================================================== */

interior vacuum
_friare_i32 (
    SigillumContextus* sc,
                  i32  v)
{
    i8 octeti[IV];

    octeti[ZEPHYRUM]  = (i8)(v >> XXIV);
    octeti[I]         = (i8)((v >> XVI) & 0xFFu);
    octeti[II]        = (i8)((v >> VIII) & 0xFFu);
    octeti[III]       = (i8)(v & 0xFFu);
    sigillum_addere(sc, octeti, magnitudo(octeti));
}

interior vacuum
_friare_chordam (
    SigillumContextus* sc,
               chorda  c)
{
    _friare_i32(sc, c.mensura);
    si (c.mensura > ZEPHYRUM)
    {
        sigillum_addere(sc, c.datum, (memoriae_index)c.mensura);
    }
}

interior vacuum
_friare_valorem (
            SigillumContextus* sc,
    constans ConstitutioValor* v)
{
    i32 bita;

    _friare_i32(sc, (i32)v->genus);
    commutatio (v->genus)
    {
        casus CONSTITUTIO_FRACTUS:
            memcpy(&bita, &v->fractus, magnitudo(bita));
            _friare_i32(sc, bita);
            frange;
        casus CONSTITUTIO_TEXTUS:
        casus CONSTITUTIO_REFERENTIA:
        casus CONSTITUTIO_ELECTIO:
            _friare_chordam(sc, v->textus);
            frange;
        casus CONSTITUTIO_NULLUM:
        casus CONSTITUTIO_VERITAS:
        casus CONSTITUTIO_NUMERUS:
        casus CONSTITUTIO_FIXUS:
        ordinarius:
            _friare_i32(sc, (i32)v->numerus);
            frange;
    }
}

interior vacuum
_digestum_mutare (
                   i64  digestum[IV],
     SigillumContextus* sc,
                   b32  addendum)
{
    Sigillum s;
         i64 verbum;
         i32 i;
         i32 k;

    s = sigillum_finire(sc);
    per (i = ZEPHYRUM; i < IV; i++)
    {
        verbum = ZEPHYRUM;
        per (k = ZEPHYRUM; k < VIII; k++)
        {
            verbum = (verbum << VIII) | (i64)s.octeti[i * VIII + k];
        }
        si (addendum)
        {
            digestum[i] += verbum;
        }
        alioquin
        {
            digestum[i] -= verbum;
        }
    }
}

interior Sigillum
_digestum_sigillare (
    constans i64 digestum[IV])
{
    Sigillum s;
         i32 i;
         i32 k;

    per (i = ZEPHYRUM; i < IV; i++)
    {
        per (k = ZEPHYRUM; k < VIII; k++)
        {
            s.octeti[i * VIII + k] =
                (i8)((digestum[i] >> ((VII - k) * VIII)) & 0xFFu);
        }
    }
    redde s;
}

interior vacuum
_nexum_digerere (
    constans Constitutio* tabula,
          constans Nexus* n,
                     i64  digestum[IV],
                     b32  addendum)
{
    SigillumContextus  sc;
       constans Cella* c;

    c = &tabula->cellae[n->cella];
    sigillum_incipere(&sc);
    si (c->recordum)
    {
        _friare_chordam(&sc, c->recordum->genus->titulus);
        _friare_chordam(&sc, c->recordum->id);
    }
    _friare_chordam(&sc, c->declaratum->titulus);
    _friare_valorem(&sc, &n->valor);
    si (n->habet_infra)
    {
        _friare_valorem(&sc, &n->infra);
    }
    _digestum_mutare(digestum, &sc, addendum);
}


/* ==================================================
 * Cellae et nexus
 * ================================================== */

/* n cellae novae continuae; ZEPHYRUM si memoria deest */
interior i32
_cellas_addere (
    Constitutio* tabula,
            i32  n)
{
               Cella* cellae;
    ConstitutioValor* soluta;
                 i32  capacitas;
                 i32  basis;

    si (tabula->cellarum + n > tabula->capacitas)
    {
        capacitas = tabula->capacitas * II;
        dum (capacitas < tabula->cellarum + n)
        {
            capacitas *= II;
        }
        cellae = (Cella*)piscina_conari_allocare(tabula->piscina,
            (memoriae_index)capacitas * magnitudo(Cella));
        soluta = (ConstitutioValor*)piscina_conari_allocare(
            tabula->piscina,
            (memoriae_index)capacitas * magnitudo(ConstitutioValor));
        si (!cellae || !soluta)
        {
            redde ZEPHYRUM;
        }
        memcpy(cellae, tabula->cellae,
            (size_t)tabula->cellarum * magnitudo(Cella));
        memcpy(soluta, tabula->soluta,
            (size_t)tabula->cellarum * magnitudo(ConstitutioValor));
        tabula->cellae     = cellae;
        tabula->soluta     = soluta;
        tabula->capacitas  = capacitas;
    }
    basis = tabula->cellarum;
    memset(tabula->cellae + basis, ZEPHYRUM,
        (size_t)n * magnitudo(Cella));
    tabula->cellarum += n;
    redde basis;
}

interior vacuum
_cellam_ponere (
    Constitutio* tabula,
            i32  index,
     Declaratum* declaratum,
       Recordum* recordum)
{
    tabula->cellae[index].declaratum  = declaratum;
    tabula->cellae[index].recordum    = recordum;
    tabula->soluta[index]             = declaratum->praestitutum;
}

/* nexus victor inter ordines infra limitem; NIHIL = praestitutum */
interior Nexus*
_victor (
    constans Cella* c,
               i32  limes)
{
    Nexus* n;
    Nexus* optimus;

    optimus = NIHIL;
    per (n = c->primus; n; n = n->cellae_proximus)
    {
        si (   n->stratum->activum && n->stratum->ordo < limes
            && (!optimus || n->stratum->ordo > optimus->stratum->ordo))
        {
            optimus = n;
        }
    }
    redde optimus;
}

interior ConstitutioValor
_valor_infra (
    constans Constitutio* tabula,
                     i32  cella,
                     i32  limes)
{
    constans Cella* c;
             Nexus* n;

    c = &tabula->cellae[cella];
    n = _victor(c, limes);
    redde n ? n->valor : c->declaratum->praestitutum;
}

/* valor verus etiam intra fasciculum */
interior ConstitutioValor
_valor_currens (
    constans Constitutio* tabula,
                     i32  cella)
{
    redde tabula->cellae[cella].sordida
        ? _valor_infra(tabula, cella, ORDO_OMNES)
        : tabula->soluta[cella];
}

interior b32
_vivit (
    constans Constitutio* tabula,
       constans Recordum* r)
{
    redde _valor_currens(tabula, r->cella).numerus != ZEPHYRUM;
}

interior vacuum
_inquinare (
    Constitutio* tabula,
            i32  cella)
{
    si (!tabula->cellae[cella].sordida)
    {
        tabula->cellae[cella].sordida        = VERUM;
        *(i32*)xar_addere(tabula->sordidae)  = cella;
    }
}

interior vacuum
_sordidas_solvere (
    Constitutio* tabula)
{
    ConstitutioValor  v;
               Cella* c;
                 i32  cella;
                 i32  i;

    per (i = ZEPHYRUM; i < xar_numerus(tabula->sordidae); i++)
    {
        cella       = *(i32*)xar_obtinere(tabula->sordidae, i);
        c           = &tabula->cellae[cella];
        c->sordida  = FALSUM;
        v           = _valor_infra(tabula, cella, ORDO_OMNES);
        tabula->solutiones++;
        si (constitutio_valores_aequales(&v, &tabula->soluta[cella]))
        {
            perge;
        }
        tabula->soluta[cella] = v;
        tabula->revisio++;
        c->revisio = tabula->revisio;
        si (!c->nuntiata)
        {
            c->nuntiata                        = VERUM;
            *(i32*)xar_addere(tabula->nuntii)  = cella;
        }
    }
    xar_vacare(tabula->sordidae);
}

vacuum
constitutio_fasciculum_incipere (
    Constitutio* tabula)
{
    tabula->profunditas++;
}

vacuum
constitutio_fasciculum_finire (
    Constitutio* tabula)
{
    si (tabula->profunditas > ZEPHYRUM)
    {
        tabula->profunditas--;
    }
    si (tabula->profunditas == ZEPHYRUM)
    {
        _sordidas_solvere(tabula);
    }
}

interior Nexus*
_nexus (
    constans Constitutio* tabula,
                     i32  cella,
        constans Stratum* stratum)
{
    Nexus* n;

    per (n = tabula->cellae[cella].primus; n; n = n->cellae_proximus)
    {
        si (n->stratum == stratum)
        {
            redde n;
        }
    }
    redde NIHIL;
}

interior b32
_digeritur (
    constans Stratum* s)
{
    redde s->genus == CONSTITUTIO_STRATUM_MANUS
        || s->genus == CONSTITUTIO_STRATUM_PROGRESSUS;
}

interior vacuum
_nexum_notare (
    Constitutio* tabula,
            i32  cella,
        Stratum* stratum,
          Nexus* n)
{
    Diarium* d;

    si (!tabula->in_diario)
    {
        redde;
    }
    d = (Diarium*)xar_addere(tabula->diarium);
    memset(d, ZEPHYRUM, magnitudo(Diarium));
    d->genus    = DIARIUM_NEXUS;
    d->stratum  = stratum;
    d->cella    = cella;
    si (n)
    {
        d->habuit       = VERUM;
        d->habet_infra  = n->habet_infra;
        d->valor        = n->valor;
        d->infra        = n->infra;
    }
}

/* valor et infra iam internati */
interior vacuum
_nexum_ponere (
                  Constitutio* tabula,
                          i32  cella,
                      Stratum* stratum,
             ConstitutioValor  valor,
    constans ConstitutioValor* infra)
{
    Nexus* n;

    n = _nexus(tabula, cella, stratum);
    _nexum_notare(tabula, cella, stratum, n);
    si (n)
    {
        si (_digeritur(stratum))
        {
            _nexum_digerere(tabula, n, stratum->digestum, FALSUM);
        }
    }
    alioquin
    {
        n = tabula->liberi;
        si (n)
        {
            tabula->liberi = n->cellae_proximus;
        }
        alioquin
        {
            n = (Nexus*)piscina_allocare(tabula->piscina,
                magnitudo(Nexus));
        }
        n->stratum                    = stratum;
        n->cella                      = cella;
        n->cellae_proximus            = tabula->cellae[cella].primus;
        tabula->cellae[cella].primus  = n;
        n->strati_prior               = NIHIL;
        n->strati_proximus            = stratum->primus;
        si (stratum->primus)
        {
            stratum->primus->strati_prior = n;
        }
        stratum->primus = n;
        tabula->nexuum++;
    }
    n->valor        = valor;
    n->habet_infra  = infra != NIHIL;
    n->infra        = infra ? *infra : constitutio_valor_nullus();
    si (_digeritur(stratum))
    {
        _nexum_digerere(tabula, n, stratum->digestum, VERUM);
    }
    _inquinare(tabula, cella);
}

interior vacuum
_nexum_tollere (
    Constitutio* tabula,
            i32  cella,
        Stratum* stratum)
{
    Nexus** sedes;
    Nexus*  n;

    per (sedes = &tabula->cellae[cella].primus;
        *sedes && (*sedes)->stratum != stratum;
        sedes = &(*sedes)->cellae_proximus)
    {
        ;
    }
    n = *sedes;
    si (!n)
    {
        redde;
    }
    _nexum_notare(tabula, cella, stratum, n);
    si (_digeritur(stratum))
    {
        _nexum_digerere(tabula, n, stratum->digestum, FALSUM);
    }
    *sedes = n->cellae_proximus;
    si (n->strati_prior)
    {
        n->strati_prior->strati_proximus = n->strati_proximus;
    }
    alioquin
    {
        stratum->primus = n->strati_proximus;
    }
    si (n->strati_proximus)
    {
        n->strati_proximus->strati_prior = n->strati_prior;
    }
    n->cellae_proximus  = tabula->liberi;
    tabula->liberi      = n;
    tabula->nexuum--;
    _inquinare(tabula, cella);
}

interior vacuum
_strati_nexus_tollere (
    Constitutio* tabula,
        Stratum* stratum)
{
    dum (stratum->primus)
    {
        _nexum_tollere(tabula, stratum->primus->cella, stratum);
    }
}

interior vacuum
_strati_cellas_inquinare (
         Constitutio* tabula,
    constans Stratum* stratum)
{
    Nexus* n;

    per (n = stratum->primus; n; n = n->strati_proximus)
    {
        _inquinare(tabula, n->cella);
    }
}


/* ==================================================
 * Vita tabulae
 * ================================================== */

interior Stratum*
_stratum_addere (
                Constitutio* tabula,
    ConstitutioStratumGenus  genus,
                  Possessor* possessor,
                        i32  ordo,
                        b32  activum)
{
    Stratum* s;

    s = (Stratum*)xar_addere(tabula->strata);
    memset(s, ZEPHYRUM, magnitudo(Stratum));
    s->genus      = genus;
    s->possessor  = possessor;
    s->index      = xar_numerus(tabula->strata) - I;
    s->ordo       = ordo;
    s->activum    = activum;
    redde s;
}

Constitutio*
constitutio_creare (
    Piscina* piscina)
{
    Constitutio* t;

    si (!piscina)
    {
        redde NIHIL;
    }
    t = (Constitutio*)piscina_conari_allocare(piscina,
        magnitudo(Constitutio));
    si (!t)
    {
        redde NIHIL;
    }
    memset(t, ZEPHYRUM, magnitudo(Constitutio));
    t->piscina  = piscina;
    t->intern   = internamentum_creare(piscina);
    t->scheda = piscina_generare_dynamicum("constitutio_scheda",
        XVI * M);
    t->possessores = xar_creare(piscina, (i32)magnitudo(Possessor));
    t->declarata = xar_creare(piscina, (i32)magnitudo(Declaratum));
    t->genera = xar_creare(piscina, (i32)magnitudo(Genus));
    t->recorda = xar_creare(piscina, (i32)magnitudo(Recordum));
    t->strata = xar_creare(piscina, (i32)magnitudo(Stratum));
    t->ordinatio = xar_creare(piscina, (i32)magnitudo(Possessor*));
    t->ordo = xar_creare(piscina, (i32)magnitudo(Possessor*));
    t->ligamina = xar_creare(piscina, (i32)magnitudo(Ligamen));
    t->sordidae = xar_creare(piscina, (i32)magnitudo(i32));
    t->nuntii = xar_creare(piscina, (i32)magnitudo(i32));
    t->diarium = xar_creare(piscina, (i32)magnitudo(Diarium));
    t->per_titulum = tabula_dispersa_creare_chorda(piscina, CCLVI);
    t->per_genus = tabula_dispersa_creare_chorda(piscina, XXXII);
    t->per_id = tabula_dispersa_creare_chorda(piscina, CCLVI);
    t->per_possessorem = tabula_dispersa_creare_chorda(piscina, XXXII);
    t->capacitas = CELLAE_INITIALES;
    t->cellae = (Cella*)piscina_conari_allocare(piscina,
        CELLAE_INITIALES * magnitudo(Cella));
    t->soluta = (ConstitutioValor*)piscina_conari_allocare(piscina,
        CELLAE_INITIALES * magnitudo(ConstitutioValor));
    si (!t->scheda || !t->cellae || !t->soluta || !t->per_id)
    {
        redde NIHIL;
    }

    t->neutrum.praestitutum  = constitutio_valor_nullus();
    t->vita.forma.genus      = CONSTITUTIO_VERITAS;
    t->vita.praestitutum     = constitutio_valor_veritas(FALSUM);
    t->vita.vigens           = VERUM;
    t->vita.versio           = I;
    (vacuum)_cellas_addere(t, I);
    _cellam_ponere(t, ZEPHYRUM, &t->neutrum, NIHIL);

    /* indices I et II: CONSTITUTIO_MANUS, CONSTITUTIO_PROGRESSUS */
    (vacuum)_stratum_addere(t, CONSTITUTIO_STRATUM_FUNDAMENTUM, NIHIL,
        ZEPHYRUM, FALSUM);
    (vacuum)_stratum_addere(t, CONSTITUTIO_STRATUM_MANUS, NIHIL,
        ORDO_MANUS, VERUM);
    (vacuum)_stratum_addere(t, CONSTITUTIO_STRATUM_PROGRESSUS, NIHIL,
        ORDO_PROGRESSUS, VERUM);
    redde t;
}

vacuum
constitutio_destruere (
    Constitutio* tabula)
{
    si (tabula && tabula->scheda)
    {
        piscina_destruere(tabula->scheda);
        tabula->scheda = NIHIL;
    }
}

interior Stratum*
_stratum (
    constans Constitutio* tabula,
                     i32  index)
{
    si (index == ZEPHYRUM || index >= xar_numerus(tabula->strata))
    {
        redde NIHIL;
    }
    redde (Stratum*)xar_obtinere(tabula->strata, index);
}

interior Recordum*
_recordum (
    constans Constitutio* tabula,
                     i32  index)
{
    si (index == ZEPHYRUM || index > xar_numerus(tabula->recorda))
    {
        redde NIHIL;
    }
    redde (Recordum*)xar_obtinere(tabula->recorda, index - I);
}

interior Genus*
_genus (
    constans Constitutio* tabula,
                     i32  index)
{
    si (index == ZEPHYRUM || index > xar_numerus(tabula->genera))
    {
        redde NIHIL;
    }
    redde (Genus*)xar_obtinere(tabula->genera, index - I);
}


/* ==================================================
 * Possessores
 * ================================================== */

interior Possessor*
_possessor (
    constans Constitutio* tabula,
                  chorda  titulus)
{
    redde (Possessor*)_quaerere(tabula->per_possessorem, titulus);
}

interior Possessor*
_possessorem_addere (
    Constitutio* tabula,
         chorda  titulus,
            b32  est_additamentum)
{
    Possessor* p;

    p = (Possessor*)xar_addere(tabula->possessores);
    memset(p, ZEPHYRUM, magnitudo(Possessor));
    p->titulus           = _internare(tabula, titulus);
    p->est_additamentum  = est_additamentum;
    p->postulata         = xar_creare(tabula->piscina,
        (i32)magnitudo(Postulatum));
    (vacuum)tabula_dispersa_inserere(tabula->per_possessorem,
        p->titulus, p);
    redde p;
}

/* titulus possessoris: segmentum unum ("aura") */
interior b32
_titulum_possessoris_iudicare (
              chorda  titulus,
    ConstitutioCausa* causa)
{
    i32 i;
    b32 sanus;

    sanus = constitutio_titulus_validus(titulus);
    per (i = ZEPHYRUM; i < titulus.mensura; i++)
    {
        si (titulus.datum[i] == '.')
        {
            sanus = FALSUM;
        }
    }
    si (sanus && chorda_aequalis_literis(titulus, "progressus"))
    {
        sanus = FALSUM;
    }
    redde sanus || _recusare(causa, "titulus possessoris malus: '%'",
        titulus, _vacua());
}

b32
constitutio_modulum_instituere (
             Constitutio* tabula,
      constans character* titulus,
                     i32  versio,
        ConstitutioCausa* causa)
{
    Possessor* p;
       chorda  t;

    t = _litterae(titulus);
    si (!_titulum_possessoris_iudicare(t, causa))
    {
        redde FALSUM;
    }
    si (_possessor(tabula, t))
    {
        redde _recusare(causa, "possessor iam adest: %", t, _vacua());
    }
    p           = _possessorem_addere(tabula, t, FALSUM);
    p->versio   = versio ? versio : I;
    p->adest    = VERUM;
    p->volitum  = VERUM;
    p->activum  = VERUM;
    redde VERUM;
}

interior constans Postulatum*
_postulatum (
    constans Possessor* p,
                   i32  i)
{
    redde (constans Postulatum*)xar_obtinere(p->postulata, i);
}

/* ORDO VERUS additamentorum praesentium: iussa primum, deinde cetera
 * alphabetice; quodque post postulata sua. Quae in circulo se poscunt
 * in fine ponuntur et notantur. n parvus est: quadratum licet */
interior vacuum
_ordinem_computare (
    Constitutio* tabula)
{
    Possessor*  p;
    Possessor*  q;
    Possessor** sedes;
          Xar*  candidati;
          i32   i;
          i32   j;
          i32   k;
          b32   paratum;
          b32   circulus;

    piscina_vacare(tabula->scheda);
    candidati = xar_creare(tabula->scheda, (i32)magnitudo(Possessor*));
    per (i = ZEPHYRUM; i < xar_numerus(tabula->possessores); i++)
    {
        p              = (Possessor*)xar_obtinere(tabula->possessores,
            i);
        p->locus       = ZEPHYRUM;
        p->in_circulo  = FALSUM;
    }
    per (i = ZEPHYRUM; i < xar_numerus(tabula->ordinatio); i++)
    {
        p = *(Possessor**)xar_obtinere(tabula->ordinatio, i);
        si (p->adest)
        {
            p->locus                             = I;
            *(Possessor**)xar_addere(candidati)  = p;
        }
    }
    k = xar_numerus(candidati);
    per (i = ZEPHYRUM; i < xar_numerus(tabula->possessores); i++)
    {
        p = (Possessor*)xar_obtinere(tabula->possessores, i);
        si (!p->est_additamentum || !p->adest || p->locus)
        {
            perge;
        }
        /* insertio alphabetica post iussa */
        (vacuum)xar_addere(candidati);
        per (j = xar_numerus(candidati) - I; j > k; j--)
        {
            q = *(Possessor**)xar_obtinere(candidati, j - I);
            si (_comparare(q->titulus, p->titulus) < ZEPHYRUM)
            {
                frange;
            }
            *(Possessor**)xar_obtinere(candidati, j) = q;
        }
        *(Possessor**)xar_obtinere(candidati, j) = p;
    }
    per (i = ZEPHYRUM; i < xar_numerus(candidati); i++)
    {
        (*(Possessor**)xar_obtinere(candidati, i))->locus = ZEPHYRUM;
    }

    xar_vacare(tabula->ordo);
    circulus = FALSUM;
    dum (xar_numerus(tabula->ordo) < xar_numerus(candidati))
    {
        p = NIHIL;
        per (i = ZEPHYRUM; !p && i < xar_numerus(candidati); i++)
        {
            q = *(Possessor**)xar_obtinere(candidati, i);
            si (q->locus)
            {
                perge;
            }
            paratum = VERUM;
            per (j = ZEPHYRUM; !circulus && paratum
                && j < xar_numerus(q->postulata); j++)
            {
                Possessor* r;

                r = _possessor(tabula, _postulatum(q, j)->titulus);
                paratum = !r || !r->est_additamentum || !r->adest
                    || r->locus != ZEPHYRUM;
            }
            si (paratum)
            {
                p = q;
            }
        }
        si (!p)
        {
            /* nemo paratus: reliqua ordine suo, omnia notata */
            circulus = VERUM;
            perge;
        }
        p->in_circulo  = circulus;
        sedes          = (Possessor**)xar_addere(tabula->ordo);
        *sedes         = p;
        p->locus       = xar_numerus(tabula->ordo);
    }
}

/* iussum quocumque modo */
interior b32
_iussum (
    constans Possessor* p)
{
    redde p->volitum || p->hoc_cursu;
}

/* cur additamentum volitum activum esse nequeat; VERUM si potest.
 * Postulata in ordine priora iam computata esse debent */
interior b32
_postulata_iudicare (
    constans Constitutio* tabula,
      constans Possessor* p,
        ConstitutioCausa* causa)
{
    constans Postulatum* q;
              Possessor* r;
              character  numeri[XXXII];
                    i32  i;

    si (!p->adest)
    {
        redde _recusare(causa, "additamentum non adest: %", p->titulus,
            _vacua());
    }
    si (p->vitium.mensura > ZEPHYRUM)
    {
        redde _recusare(causa, "additamentum vitiatum: %", p->vitium,
            _vacua());
    }
    si (p->in_circulo)
    {
        redde _recusare(causa, "postulata in circulum redeunt: %",
            p->titulus, _vacua());
    }
    per (i = ZEPHYRUM; i < xar_numerus(p->postulata); i++)
    {
        q = _postulatum(p, i);
        r = _possessor(tabula, q->titulus);
        si (!r || !r->adest)
        {
            redde _recusare(causa, "% postulat % quod non adest",
                p->titulus, q->titulus);
        }
        si (r->versio < q->versio)
        {
            sprintf(numeri, "%u, adest %u", (insignatus integer)
                q->versio, (insignatus integer)r->versio);
            redde constitutio_recusare(causa,
                "% postulat % versionis %", p->titulus, q->titulus,
                _litterae(numeri));
        }
        si (!r->activum)
        {
            redde _recusare(causa, "% postulat % quod activum non est",
                p->titulus, q->titulus);
        }
    }
    redde VERUM;
}

/* ordinem et activitatem denuo computare; cellas eorum solum quorum
 * ordo aut activitas mutata est sordidare */
interior vacuum
_additamenta_renovare (
    Constitutio* tabula)
{
    Possessor* p;
          i32  i;
          i32  ordo;
          b32  activum;

    _ordinem_computare(tabula);
    per (i = ZEPHYRUM; i < xar_numerus(tabula->possessores); i++)
    {
        p = (Possessor*)xar_obtinere(tabula->possessores, i);
        si (p->est_additamentum && !p->adest)
        {
            p->activum = FALSUM;
            si (p->stratum)
            {
                p->stratum->activum = FALSUM;
            }
        }
    }
    per (i = ZEPHYRUM; i < xar_numerus(tabula->ordo); i++)
    {
        p           = *(Possessor**)xar_obtinere(tabula->ordo, i);
        activum     = _iussum(p) && _postulata_iudicare(tabula, p,
            NIHIL);
        ordo        = ORDO_ADDITAMENTI + i;
        p->activum  = activum;
        si (   p->stratum->activum != activum
            || (activum && p->stratum->ordo != ordo))
        {
            _strati_cellas_inquinare(tabula, p->stratum);
        }
        p->stratum->activum  = activum;
        p->stratum->ordo     = ordo;
    }
}

b32
constitutio_additamentum_instituere (
                         Constitutio* tabula,
    constans ConstitutioAdditamentum* additamentum,
                    ConstitutioCausa* causa)
{
     Possessor* p;
    Postulatum* q;
        chorda  t;
           i32  i;

    t = _litterae(additamentum->titulus);
    si (!_titulum_possessoris_iudicare(t, causa))
    {
        redde FALSUM;
    }
    p = _possessor(tabula, t);
    si (p && p->adest)
    {
        redde _recusare(causa, "possessor iam adest: %", t, _vacua());
    }
    per (i = ZEPHYRUM; i < additamentum->postulatorum; i++)
    {
        si (!_titulum_possessoris_iudicare(_litterae(
                additamentum->postulata[i].titulus), causa))
        {
            redde _praefigere(causa, t);
        }
    }
    si (!p)
    {
        p = _possessorem_addere(tabula, t, VERUM);
    }
    p->versio      = additamentum->versio ? additamentum->versio : I;
    p->descriptio  = _internare(tabula, _litterae(
        additamentum->descriptio));
    p->adest   = VERUM;
    p->vitium  = _vacua();
    xar_vacare(p->postulata);
    per (i = ZEPHYRUM; i < additamentum->postulatorum; i++)
    {
        q           = (Postulatum*)xar_addere(p->postulata);
        q->titulus  = _internare(tabula, _litterae(
            additamentum->postulata[i].titulus));
        q->versio   = additamentum->postulata[i].versio;
    }
    si (!p->stratum)
    {
        p->stratum = _stratum_addere(tabula,
            CONSTITUTIO_STRATUM_ADDITAMENTUM, p, ORDO_ADDITAMENTI,
            FALSUM);
    }
    constitutio_fasciculum_incipere(tabula);
    _additamenta_renovare(tabula);
    constitutio_fasciculum_finire(tabula);
    redde VERUM;
}

interior vacuum
_declarata_abrogare (
           Constitutio* tabula,
    constans Possessor* p)
{
    Declaratum* d;
         Genus* g;
           i32  i;

    per (i = ZEPHYRUM; i < xar_numerus(tabula->declarata); i++)
    {
        d = (Declaratum*)xar_obtinere(tabula->declarata, i);
        si (d->possessor == p)
        {
            d->vigens = FALSUM;
        }
    }
    per (i = ZEPHYRUM; i < xar_numerus(tabula->genera); i++)
    {
        g = (Genus*)xar_obtinere(tabula->genera, i);
        si (g->possessor == p)
        {
            g->vigens = FALSUM;
        }
    }
}

b32
constitutio_additamentum_removere (
             Constitutio* tabula,
      constans character* titulus,
        ConstitutioCausa* causa)
{
    Possessor* p;

    p = _possessor(tabula, _litterae(titulus));
    si (!p || !p->est_additamentum || !p->adest)
    {
        redde _recusare(causa, "additamentum non adest: %",
            _litterae(titulus), _vacua());
    }
    constitutio_fasciculum_incipere(tabula);
    _strati_nexus_tollere(tabula, p->stratum);
    si (p->generatoris)
    {
        _strati_nexus_tollere(tabula, p->generatoris);
    }
    _declarata_abrogare(tabula, p);
    p->adest = FALSUM;
    _additamenta_renovare(tabula);
    constitutio_fasciculum_finire(tabula);
    redde VERUM;
}

vacuum
constitutio_additamentum_vitiare (
                  Constitutio* tabula,
           constans character* titulus,
    constans ConstitutioCausa* causa)
{
    Possessor* p;

    p = _possessor(tabula, _litterae(titulus));
    si (!p || !p->est_additamentum || !p->adest)
    {
        redde;
    }
    p->vitium = _internare(tabula, causa && causa->textus[ZEPHYRUM]
        ? _litterae(causa->textus) : _litterae("causa ignota"));
    constitutio_fasciculum_incipere(tabula);
    _strati_nexus_tollere(tabula, p->stratum);
    _additamenta_renovare(tabula);
    constitutio_fasciculum_finire(tabula);
}

interior vacuum
_statum_additamenti_addere (
    constans Constitutio* tabula,
      constans Possessor* p,
                     Xar* l,
                 Piscina* piscina)
{
    ConstitutioStatusAdditamenti* s;
                ConstitutioCausa  causa;

    causa.textus[ZEPHYRUM] = '\0';
    si (!p->activum)
    {
        (vacuum)_postulata_iudicare(tabula, p, &causa);
    }
    s              = (ConstitutioStatusAdditamenti*)xar_addere(l);
    s->titulus     = p->titulus;
    s->descriptio  = p->descriptio;
    s->versio      = p->versio;
    s->adest       = p->adest;
    s->volitum     = p->volitum;
    s->hoc_cursu   = p->hoc_cursu;
    s->activum     = p->activum;
    s->causa       = chorda_ex_literis(causa.textus, piscina);
}

Xar*
constitutio_ordo_additamentorum (
    constans Constitutio* tabula,
                 Piscina* piscina)
{
    Possessor* p;
          Xar* l;
          i32  i;

    l = xar_creare(piscina,
        (i32)magnitudo(ConstitutioStatusAdditamenti));
    per (i = ZEPHYRUM; i < xar_numerus(tabula->ordo); i++)
    {
        _statum_additamenti_addere(tabula,
            *(Possessor**)xar_obtinere(tabula->ordo, i), l, piscina);
    }
    per (i = ZEPHYRUM; i < xar_numerus(tabula->possessores); i++)
    {
        p = (Possessor*)xar_obtinere(tabula->possessores, i);
        si (p->est_additamentum && !p->adest && _iussum(p))
        {
            _statum_additamenti_addere(tabula, p, l, piscina);
        }
    }
    redde l;
}

b32
constitutio_adest_additamentum (
    constans Constitutio* tabula,
                  chorda  titulus)
{
    Possessor* p;

    p = _possessor(tabula, titulus);
    redde p && p->adest;
}


/* ==================================================
 * Declarationes
 * ================================================== */

/* fines et gradus: per formam ipsam sine finibus lecti */
interior b32
_finem_legere (
             Declaratum* d,
     constans character* textus,
       ConstitutioValor* exitus,
                    b32* habet,
       ConstitutioCausa* causa)
{
    ConstitutioForma forma;

    *habet = FALSUM;
    si (!textus || !textus[ZEPHYRUM])
    {
        redde VERUM;
    }
    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.genus = d->forma.genus;
    si (forma.genus == CONSTITUTIO_TEXTUS)
    {
        forma.genus = CONSTITUTIO_NUMERUS;
    }
    si (   forma.genus != CONSTITUTIO_NUMERUS
        && forma.genus != CONSTITUTIO_FRACTUS
        && forma.genus != CONSTITUTIO_FIXUS)
    {
        redde _recusare(causa, "genus % fines non habet", _litterae(
            constitutio_genus_titulus(forma.genus)), _vacua());
    }
    si (!constitutio_valorem_legere(&forma, _litterae(textus), exitus,
            causa))
    {
        redde FALSUM;
    }
    *habet = VERUM;
    redde VERUM;
}

interior b32
_optiones_legere (
           Constitutio* tabula,
            Declaratum* d,
    constans character* textus,
      ConstitutioCausa* causa)
{
    chorda residuum;
    chorda verbum;
       i32 n;
       i32 i;

    n         = ZEPHYRUM;
    residuum  = _litterae(textus);
    dum (_verbum_proximum(&residuum, &verbum))
    {
        si (!constitutio_titulus_validus(verbum))
        {
            redde _recusare(causa, "optio mala: '%'", verbum,
                _vacua());
        }
        n++;
    }
    si (n == ZEPHYRUM)
    {
        redde _recusare(causa, "electio sine optionibus", _vacua(),
            _vacua());
    }
    d->forma.optiones = (chorda*)piscina_allocare(tabula->piscina,
        (memoriae_index)n * magnitudo(chorda));
    n         = ZEPHYRUM;
    residuum  = _litterae(textus);
    dum (_verbum_proximum(&residuum, &verbum))
    {
        per (i = ZEPHYRUM; i < n; i++)
        {
            si (_aequales(d->forma.optiones[i], verbum))
            {
                redde _recusare(causa, "optio bis: '%'", verbum,
                    _vacua());
            }
        }
        d->forma.optiones[n] = _internare(tabula, verbum);
        n++;
    }
    d->forma.optionum = n;
    redde VERUM;
}

interior b32
_veteres_legere (
           Constitutio*  tabula,
    constans character*  textus,
                   Xar** exitus,
      ConstitutioCausa*  causa)
{
    chorda residuum;
    chorda verbum;

    *exitus   = xar_creare(tabula->piscina, (i32)magnitudo(chorda));
    residuum  = _litterae(textus);
    dum (_verbum_proximum(&residuum, &verbum))
    {
        si (!constitutio_titulus_validus(verbum))
        {
            redde _recusare(causa, "nomen vetus malum: '%'", verbum,
                _vacua());
        }
        *(chorda*)xar_addere(*exitus) = _internare(tabula, verbum);
    }
    redde VERUM;
}

/* declarationem unam in Declaratum vertere (tabulae nondum inserta).
 * Titulus a vocante iudicatus */
interior b32
_declaratum_struere (
                       Constitutio* tabula,
    constans ConstitutioDeclaratio* fons,
                         Possessor* p,
                        Declaratum* d,
                  ConstitutioCausa* causa)
{
    chorda t;
       b32 sanum;

    memset(d, ZEPHYRUM, magnitudo(Declaratum));
    t               = _litterae(fons->titulus);
    d->titulus      = _internare(tabula, t);
    d->descriptio   = _internare(tabula, _litterae(fons->descriptio));
    d->possessor    = p;
    d->versio       = fons->versio ? fons->versio : I;
    d->progreditur  = fons->progreditur ? VERUM : FALSUM;
    d->vigens       = VERUM;
    d->forma.genus  = fons->genus;
    si (   (i32)fons->genus == (i32)CONSTITUTIO_NULLUM
        || (i32)fons->genus > (i32)CONSTITUTIO_ELECTIO)
    {
        (vacuum)_recusare(causa, "genus valoris ignotum", _vacua(),
            _vacua());
        redde _praefigere(causa, t);
    }
    sanum = _finem_legere(d, fons->minimum, &d->forma.minimum,
            &d->forma.habet_minimum, causa)
        && _finem_legere(d, fons->maximum, &d->forma.maximum,
            &d->forma.habet_maximum, causa)
        && _finem_legere(d, fons->gradus, &d->forma.gradus,
            &d->forma.habet_gradum, causa)
        && _veteres_legere(tabula, fons->veteres, &d->veteres, causa);
    si (   sanum && d->forma.habet_minimum && d->forma.habet_maximum
        && (d->forma.minimum.numerus > d->forma.maximum.numerus
         || d->forma.minimum.fractus > d->forma.maximum.fractus))
    {
        sanum = _recusare(causa, "minimum maximo maius", _vacua(),
            _vacua());
    }
    si (   sanum && d->forma.habet_gradum
        && d->forma.gradus.numerus <= ZEPHYRUM
        && !(d->forma.gradus.fractus > 0.0f))
    {
        sanum = _recusare(causa, "gradus positivus non est", _vacua(),
            _vacua());
    }
    si (   sanum && d->forma.genus == CONSTITUTIO_TEXTUS
        && (d->forma.habet_minimum || d->forma.habet_gradum))
    {
        sanum = _recusare(causa, "textus maximum solum habet",
            _vacua(), _vacua());
    }
    si (sanum && d->forma.genus == CONSTITUTIO_ELECTIO)
    {
        sanum = _optiones_legere(tabula, d, fons->optiones, causa);
    }
    si (sanum && d->forma.genus == CONSTITUTIO_REFERENTIA)
    {
        d->forma.genus_recordi = _internare(tabula, _litterae(
            fons->optiones));
    }
    si (sanum)
    {
        sanum = constitutio_valorem_legere(&d->forma, _litterae(
            fons->praestitutum), &d->praestitutum, causa);
        d->praestitutum.textus = _internare(tabula,
            d->praestitutum.textus);
    }
    redde sanum || _praefigere(causa, t);
}

/* "possessor.pars" */
interior b32
_titulum_possessi_iudicare (
     constans Possessor* p,
                 chorda  titulus,
       ConstitutioCausa* causa)
{
    si (!constitutio_titulus_validus(titulus))
    {
        redde _recusare(causa, "titulus malus: '%'", titulus, _vacua());
    }
    si (   titulus.mensura                   <= p->titulus.mensura + I
        || titulus.datum[p->titulus.mensura] != '.'
        || memcmp(titulus.datum, p->titulus.datum,
            (size_t)p->titulus.mensura) != ZEPHYRUM)
    {
        redde _recusare(causa, "titulus '%' ab '%.' incipere debet",
            titulus, p->titulus);
    }
    redde VERUM;
}

interior Possessor*
_possessor_declarans (
    constans Constitutio* tabula,
      constans character* titulus,
        ConstitutioCausa* causa)
{
    Possessor* p;

    p = _possessor(tabula, _litterae(titulus));
    si (!p || !p->adest)
    {
        (vacuum)_recusare(causa, "possessor ignotus: '%'",
            _litterae(titulus), _vacua());
        redde NIHIL;
    }
    redde p;
}

/* nomen in tabula aut in novis eiusdem declarationis iam adest?
 * 'idem' = res ipsa quae denuo declaratur */
interior b32
_nomen_occupatum (
      TabulaDispersa* tabula_nominum,
      TabulaDispersa* nova,
              chorda  titulus,
     constans vacuum* idem,
    ConstitutioCausa* causa)
{
    vacuum* v;

    v = _quaerere(tabula_nominum, titulus);
    si ((v && v != idem) || tabula_dispersa_continet(nova, titulus))
    {
        (vacuum)_recusare(causa, "nomen iam declaratum: %", titulus,
            _vacua());
        redde VERUM;
    }
    (vacuum)tabula_dispersa_inserere(nova, titulus, nova);
    redde FALSUM;
}

interior b32
_nomina_libera (
      TabulaDispersa* tabula_nominum,
      TabulaDispersa* nova,
              chorda  titulus,
        constans Xar* veteres,
     constans vacuum* idem,
    ConstitutioCausa* causa)
{
    i32 i;

    si (_nomen_occupatum(tabula_nominum, nova, titulus, idem, causa))
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < xar_numerus(veteres); i++)
    {
        si (_nomen_occupatum(tabula_nominum, nova,
                *(chorda*)xar_obtinere(veteres, i), idem, causa))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_nomina_inserere (
    TabulaDispersa* tabula_nominum,
            chorda  titulus,
      constans Xar* veteres,
            vacuum* res)
{
    i32 i;

    (vacuum)tabula_dispersa_inserere(tabula_nominum, titulus, res);
    per (i = ZEPHYRUM; i < xar_numerus(veteres); i++)
    {
        (vacuum)tabula_dispersa_inserere(tabula_nominum,
            *(chorda*)xar_obtinere(veteres, i), res);
    }
}

b32
constitutio_valores_declarare (
                       Constitutio* tabula,
                constans character* possessor,
    constans ConstitutioDeclaratio* valores,
                               i32  numerus,
                  ConstitutioCausa* causa)
{
         Possessor* p;
        Declaratum* nova;
        Declaratum* d;
    TabulaDispersa* nomina;
               i32  i;
               i32  cella;

    p = _possessor_declarans(tabula, possessor, causa);
    si (!p)
    {
        redde FALSUM;
    }
    si (numerus == ZEPHYRUM)
    {
        redde VERUM;
    }
    piscina_vacare(tabula->scheda);
    nomina = tabula_dispersa_creare_chorda(tabula->scheda, LXIV);
    nova = (Declaratum*)piscina_allocare(tabula->scheda,
        (memoriae_index)numerus * magnitudo(Declaratum));
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        si (   !_titulum_possessi_iudicare(p,
                _litterae(valores[i].titulus), causa)
            || !_declaratum_struere(tabula, &valores[i], p, &nova[i],
                causa))
        {
            redde FALSUM;
        }
        /* additamentum remotum et reversum res suas denuo capit */
        d = (Declaratum*)_quaerere(tabula->per_titulum,
            nova[i].titulus);
        si (   d && (d->vigens || d->possessor != p
                || !_aequales(d->titulus, nova[i].titulus)))
        {
            redde _recusare(causa, "nomen iam declaratum: %",
                nova[i].titulus, _vacua());
        }
        si (d && d->forma.genus != nova[i].forma.genus)
        {
            redde _recusare(causa,
                "% genus mutavit: tabula nova opus est",
                nova[i].titulus, _vacua());
        }
        si (!_nomina_libera(tabula->per_titulum, nomina,
                nova[i].titulus, nova[i].veteres, d, causa))
        {
            redde FALSUM;
        }
    }

    constitutio_fasciculum_incipere(tabula);
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        d = (Declaratum*)_quaerere(tabula->per_titulum,
            nova[i].titulus);
        si (d)
        {
            cella                 = d->cella;
            nova[i].renovationes  = d->renovationes;
            *d                    = nova[i];
            d->cella              = cella;
            _inquinare(tabula, cella);
        }
        alioquin
        {
            d         = (Declaratum*)xar_addere(tabula->declarata);
            *d        = nova[i];
            d->cella  = _cellas_addere(tabula, I);
            _cellam_ponere(tabula, d->cella, d, NIHIL);
        }
        _nomina_inserere(tabula->per_titulum, d->titulus, d->veteres,
            d);
    }
    constitutio_fasciculum_finire(tabula);
    redde VERUM;
}

interior i32
_campum_quaerere (
    constans Genus* g,
            chorda  titulus)
{
    i32 i;
    i32 k;

    per (i = I; i <= g->camporum; i++)
    {
        si (_aequales(g->campi[i]->titulus, titulus))
        {
            redde i;
        }
    }
    per (i = I; i <= g->camporum; i++)
    {
        per (k = ZEPHYRUM; k < xar_numerus(g->campi[i]->veteres); k++)
        {
            si (_aequales(*(chorda*)xar_obtinere(g->campi[i]->veteres,
                    k), titulus))
            {
                redde i;
            }
        }
    }
    redde ZEPHYRUM;
}

b32
constitutio_genus_declarare (
                         Constitutio* tabula,
                  constans character* possessor,
    constans ConstitutioGenusRecordi* genus,
                    ConstitutioCausa* causa)
{
         Possessor* p;
             Genus* g;
          Recordum* r;
        Declaratum* nova;
    TabulaDispersa* nomina;
               Xar* veteres;
            chorda  t;
               i32  i;
               i32  k;

    p = _possessor_declarans(tabula, possessor, causa);
    t = _litterae(genus->titulus);
    si (!p || !_titulum_possessi_iudicare(p, t, causa))
    {
        redde FALSUM;
    }
    t = _internare(tabula, t);
    piscina_vacare(tabula->scheda);
    nomina = tabula_dispersa_creare_chorda(tabula->scheda, XXXII);
    nova = (Declaratum*)piscina_allocare(tabula->scheda,
        (memoriae_index)(genus->camporum + I) * magnitudo(Declaratum));
    per (i = ZEPHYRUM; i < genus->camporum; i++)
    {
        si (   !_titulum_possessoris_iudicare(_litterae(
                genus->campi[i].titulus), causa)
            || !_declaratum_struere(tabula, &genus->campi[i], p,
                &nova[i], causa)
            || !_nomina_libera(nomina, nomina, nova[i].titulus,
                nova[i].veteres, NIHIL, causa))
        {
            redde _praefigere(causa, t);
        }
    }
    si (!_veteres_legere(tabula, genus->veteres, &veteres, causa))
    {
        redde _praefigere(causa, t);
    }
    g = (Genus*)_quaerere(tabula->per_genus, t);
    si (   g && (g->vigens || g->possessor != p
            || !_aequales(g->titulus, t)))
    {
        redde _recusare(causa, "genus iam declaratum: %", t, _vacua());
    }
    si (g)
    {
        /* forma recordorum iam natorum eadem manere debet */
        k = g->camporum == genus->camporum ? I : ZEPHYRUM;
        per (i = I; k && i <= g->camporum; i++)
        {
            si (   !_aequales(g->campi[i]->titulus,
                    nova[i - I].titulus)
                || g->campi[i]->forma.genus != nova[i - I].forma.genus)
            {
                k = ZEPHYRUM;
            }
        }
        si (!k)
        {
            redde _recusare(causa,
                "% campos mutavit: tabula nova opus est", t, _vacua());
        }
    }
    tabula_dispersa_vacare(nomina);
    si (!_nomina_libera(tabula->per_genus, nomina, t, veteres, g,
            causa))
    {
        redde FALSUM;
    }

    si (!g)
    {
        g         = (Genus*)xar_addere(tabula->genera);
        memset(g, ZEPHYRUM, magnitudo(Genus));
        g->index     = xar_numerus(tabula->genera);
        g->titulus   = t;
        g->camporum  = genus->camporum;
        g->campi     = (Declaratum**)piscina_allocare(tabula->piscina,
            (memoriae_index)(genus->camporum + I)
            * magnitudo(Declaratum*));
        g->campi[ZEPHYRUM] = &tabula->vita;
        per (i = I; i <= g->camporum; i++)
        {
            g->campi[i] = (Declaratum*)piscina_allocare(
                tabula->piscina, magnitudo(Declaratum));
            g->campi[i]->renovationes = NIHIL;
        }
    }
    g->possessor    = p;
    g->descriptio   = _internare(tabula, _litterae(genus->descriptio));
    g->progreditur  = genus->progreditur ? VERUM : FALSUM;
    g->vigens       = VERUM;
    g->veteres      = veteres;
    per (i = I; i <= g->camporum; i++)
    {
        nova[i - I].renovationes  = g->campi[i]->renovationes;
        *g->campi[i]              = nova[i - I];
    }
    _nomina_inserere(tabula->per_genus, t, veteres, g);
    constitutio_fasciculum_incipere(tabula);
    per (i = ZEPHYRUM; i < xar_numerus(tabula->recorda); i++)
    {
        r = (Recordum*)xar_obtinere(tabula->recorda, i);
        per (k = I; r->genus == g && k <= g->camporum; k++)
        {
            _inquinare(tabula, r->cella + k);
        }
    }
    constitutio_fasciculum_finire(tabula);
    redde VERUM;
}

interior Declaratum*
_declaratum_quaerere (
    constans Constitutio* tabula,
                  chorda  titulus,
        ConstitutioCausa* causa)
{
    Declaratum* d;

    d = (Declaratum*)_quaerere(tabula->per_titulum, titulus);
    si (!d || !d->vigens)
    {
        (vacuum)_recusare(causa, "valor non declaratus: '%'", titulus,
            _vacua());
        redde NIHIL;
    }
    redde d;
}

interior Genus*
_genus_quaerere (
    constans Constitutio* tabula,
                  chorda  titulus,
        ConstitutioCausa* causa)
{
    Genus* g;

    g = (Genus*)_quaerere(tabula->per_genus, titulus);
    si (!g || !g->vigens)
    {
        (vacuum)_recusare(causa, "genus non declaratum: '%'", titulus,
            _vacua());
        redde NIHIL;
    }
    redde g;
}

b32
constitutio_renovationem_ponere (
             Constitutio* tabula,
      constans character* titulus,
      constans character* campus,
                     i32  versio,
    ConstitutioRenovatio  renovatio,
        ConstitutioCausa* causa)
{
    Declaratum* d;
         Genus* g;
     Renovatio* r;
           i32  k;

    si (campus)
    {
        g = _genus_quaerere(tabula, _litterae(titulus), causa);
        si (!g)
        {
            redde FALSUM;
        }
        k = _campum_quaerere(g, _litterae(campus));
        si (k == ZEPHYRUM)
        {
            redde _recusare(causa, "campus non declaratus: '%' in %",
                _litterae(campus), g->titulus);
        }
        d = g->campi[k];
    }
    alioquin
    {
        d = _declaratum_quaerere(tabula, _litterae(titulus), causa);
        si (!d)
        {
            redde FALSUM;
        }
    }
    si (!renovatio || versio == ZEPHYRUM || versio >= d->versio)
    {
        redde _recusare(causa, "renovatio mala: %", d->titulus,
            _vacua());
    }
    si (!d->renovationes)
    {
        d->renovationes = xar_creare(tabula->piscina,
            (i32)magnitudo(Renovatio));
    }
    r             = (Renovatio*)xar_addere(d->renovationes);
    r->versio     = versio;
    r->renovatio  = renovatio;
    redde VERUM;
}


/* ==================================================
 * Valores accepti
 * ================================================== */

interior ConstitutioRenovatio
_renovatio (
    constans Declaratum* d,
                    i32  versio)
{
    Renovatio* r;
          i32  i;

    per (i = ZEPHYRUM; d->renovationes
        && i < xar_numerus(d->renovationes); i++)
    {
        r = (Renovatio*)xar_obtinere(d->renovationes, i);
        si (r->versio == versio)
        {
            redde r->renovatio;
        }
    }
    redde NIHIL;
}

/* valorem datum (typatum aut crudum, versionis cuiusvis) contra
 * declarationem iudicare et internare */
interior b32
_valorem_accipere (
                  Constitutio* tabula,
          constans Declaratum* d,
                          i32  versio,
             ConstitutioValor  datum,
             ConstitutioValor* exitus,
             ConstitutioCausa* causa)
{
    ConstitutioRenovatio  renovatio;
                 Piscina* piscina;
               character  numeri[XXXII];
                     b32  sanum;

    piscina = NIHIL;
    si (versio != ZEPHYRUM && versio != d->versio)
    {
        si (versio > d->versio || datum.genus != CONSTITUTIO_NULLUM)
        {
            sprintf(numeri, "%u", (insignatus integer)versio);
            (vacuum)_recusare(causa,
                "valor versionis % quam declaratio nondum novit",
                _litterae(numeri), _vacua());
            redde _praefigere(causa, d->titulus);
        }
        piscina = piscina_generare_dynamicum("constitutio_renovatio",
            IV * M);
        per (; versio < d->versio; versio++)
        {
            renovatio = _renovatio(d, versio);
            si (   !renovatio || !renovatio(datum.textus, piscina,
                    &datum.textus))
            {
                piscina_destruere(piscina);
                sprintf(numeri, "%u", (insignatus integer)versio);
                (vacuum)_recusare(causa,
                    "valor versionis % renovari non potest",
                    _litterae(numeri), _vacua());
                redde _praefigere(causa, d->titulus);
            }
        }
    }
    si (datum.genus == CONSTITUTIO_NULLUM)
    {
        sanum = constitutio_valorem_legere(&d->forma, datum.textus,
            &datum, causa);
    }
    alioquin
    {
        sanum = constitutio_valorem_iudicare(&d->forma, &datum, causa);
    }
    si (sanum)
    {
        datum.textus  = _internare(tabula, datum.textus);
        *exitus       = datum;
    }
    si (piscina)
    {
        piscina_destruere(piscina);
    }
    redde sanum || _praefigere(causa, d->titulus);
}


/* ==================================================
 * Recorda
 * ================================================== */

interior Recordum*
_recordum_quaerere (
    constans Constitutio* tabula,
                  chorda  id)
{
    redde (Recordum*)_quaerere(tabula->per_id, id);
}

/* recordum id dati, natum si deest; NIHIL si genus aliud */
interior Recordum*
_recordum_certum (
         Constitutio* tabula,
               Genus* g,
              chorda  id,
    ConstitutioCausa* causa)
{
    Recordum* r;
         i32  i;

    r = _recordum_quaerere(tabula, id);
    si (r)
    {
        si (r->genus != g)
        {
            (vacuum)constitutio_recusare(causa,
                "recordum % generis % est, non %", id,
                r->genus->titulus, g->titulus);
            redde NIHIL;
        }
        redde r;
    }
    r         = (Recordum*)xar_addere(tabula->recorda);
    r->id     = _internare(tabula, id);
    r->genus  = g;
    r->index  = xar_numerus(tabula->recorda);
    r->cella  = _cellas_addere(tabula, g->camporum + I);
    per (i = ZEPHYRUM; i <= g->camporum; i++)
    {
        _cellam_ponere(tabula, r->cella + i, g->campi[i], r);
    }
    (vacuum)tabula_dispersa_inserere(tabula->per_id, r->id, r);
    redde r;
}

interior b32
_signum_continet (
    chorda c,
        i8 signum)
{
    i32 i;

    per (i = ZEPHYRUM; i < c.mensura; i++)
    {
        si (c.datum[i] == signum)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_incipit (
    chorda c,
    chorda praefixum,
        i8 separator)
{
    redde c.mensura > praefixum.mensura + I
        && c.datum[praefixum.mensura] == separator
        && memcmp(c.datum, praefixum.datum, (size_t)praefixum.mensura)
           == ZEPHYRUM;
}

/* SPATIA ID: quisque in suo solo recorda nominat */
interior b32
_id_iudicare (
     constans Stratum* s,
               chorda  id,
     ConstitutioCausa* causa)
{
    b32 suum;

    si (!constitutio_id_validum(id))
    {
        redde _recusare(causa, "id recordi malum: '%'", id, _vacua());
    }
    commutatio (s->genus)
    {
        casus CONSTITUTIO_STRATUM_GENERATOR:
            suum = _incipit(id, s->possessor->titulus, ':');
            frange;
        casus CONSTITUTIO_STRATUM_ADDITAMENTUM:
            suum = _incipit(id, s->possessor->titulus, '.');
            frange;
        casus CONSTITUTIO_STRATUM_PROGRESSUS:
            suum = _incipit(id, _litterae("progressus"), ':');
            frange;
        casus CONSTITUTIO_STRATUM_MANUS:
        casus CONSTITUTIO_STRATUM_FUNDAMENTUM:
        ordinarius:
            suum = !_signum_continet(id, '.')
                && !_signum_continet(id, ':');
            frange;
    }
    redde suum || _recusare(causa,
        "id '%' extra spatium strati sui est", id, _vacua());
}


/* ==================================================
 * Operationes
 * ================================================== */

interior vacuum
_priora_notare (
    constans Constitutio* tabula,
        constans Stratum* s,
                     i32  cella,
     ConstitutioOperatio* op)
{
    op->habet_prius  = VERUM;
    op->prius        = _valor_currens(tabula, cella);
    op->infra        = _valor_infra(tabula, cella, s->ordo);
}

/* infra ex actis: textus qui iam non legitur monitum solum perdit */
interior b32
_infra_legere (
                     Constitutio* tabula,
             constans Declaratum* d,
    constans ConstitutioOperatio* op,
                ConstitutioValor* exitus)
{
    redde op->habet_prius && _valorem_accipere(tabula, d, op->versio,
        op->infra, exitus, NIHIL);
}

interior b32
_generatorem_iudicare (
    constans Constitutio* tabula,
        constans Stratum* s,
                     i32  cella,
        ConstitutioCausa* causa)
{
    Nexus* n;

    si (s->genus != CONSTITUTIO_STRATUM_GENERATOR)
    {
        redde VERUM;
    }
    per (n = tabula->cellae[cella].primus; n; n = n->cellae_proximus)
    {
        si (   n->stratum->genus == CONSTITUTIO_STRATUM_GENERATOR
            && n->stratum        != s)
        {
            redde _recusare(causa,
                "generator alius (%) idem iam dicit",
                n->stratum->possessor->titulus, _vacua());
        }
    }
    redde VERUM;
}

/* valorem in cellam dicere: commune valoribus et campis */
interior b32
_dicere (
            Constitutio* tabula,
                Stratum* s,
             Declaratum* d,
                    i32  cella,
    ConstitutioOperatio* op,
                  Modus  modus,
       ConstitutioCausa* causa)
{
    ConstitutioValor v;
    ConstitutioValor infra;
                 b32 habet_infra;

    si (   s->genus == CONSTITUTIO_STRATUM_PROGRESSUS
        && !d->progreditur)
    {
        redde _recusare(causa, "% progressu mutari non licet",
            d->titulus, _vacua());
    }
    si (   !_generatorem_iudicare(tabula, s, cella, causa)
        || !_valorem_accipere(tabula, d, op->versio, op->valor, &v,
            causa))
    {
        redde FALSUM;
    }
    si (   v.genus == CONSTITUTIO_REFERENTIA
        && modus   != MODUS_LAXUS
        && d->forma.genus_recordi.mensura > ZEPHYRUM)
    {
        Recordum* r;

        r = _recordum_quaerere(tabula, v.textus);
        si (r && !_aequales(r->genus->titulus, d->forma.genus_recordi))
        {
            redde constitutio_recusare(causa,
                "%: recordum % generis % est", d->titulus, v.textus,
                r->genus->titulus);
        }
    }
    habet_infra = FALSUM;
    si (modus == MODUS_STRICTUS)
    {
        _priora_notare(tabula, s, cella, op);
        op->valor    = v;
        op->versio   = d->versio;
        infra        = op->infra;
        habet_infra  = VERUM;
    }
    alioquin si (modus == MODUS_LAXUS)
    {
        habet_infra = _infra_legere(tabula, d, op, &infra);
    }
    _nexum_ponere(tabula, cella, s, v, habet_infra ? &infra : NIHIL);
    redde VERUM;
}

/* dictum tollere: valor aut campus */
interior b32
_retractare (
            Constitutio* tabula,
                Stratum* s,
                    i32  cella,
    ConstitutioOperatio* op,
                  Modus  modus,
       ConstitutioCausa* causa)
{
    si (modus == MODUS_STRICTUS)
    {
        si (!_nexus(tabula, cella, s))
        {
            redde _recusare(causa, "%: nihil tollendum",
                tabula->cellae[cella].declaratum->titulus, _vacua());
        }
        _priora_notare(tabula, s, cella, op);
        op->versio = tabula->cellae[cella].declaratum->versio;
    }
    _nexum_tollere(tabula, cella, s);
    redde VERUM;
}

/* recordum operationis invenire: genus per titulum aut (si vacuus)
 * per id notum. Strictum: vivere debet */
interior Recordum*
_recordum_operationis (
            Constitutio* tabula,
    ConstitutioOperatio* op,
                  Modus  modus,
       ConstitutioCausa* causa)
{
    Recordum* r;
       Genus* g;

    r = _recordum_quaerere(tabula, op->id);
    si (op->titulus.mensura == ZEPHYRUM)
    {
        si (!r)
        {
            (vacuum)_recusare(causa, "recordum ignotum: '%'", op->id,
                _vacua());
            redde NIHIL;
        }
        op->titulus = r->genus->titulus;
    }
    g = _genus_quaerere(tabula, op->titulus, causa);
    si (!g)
    {
        redde NIHIL;
    }
    op->titulus = g->titulus;
    si (!constitutio_id_validum(op->id))
    {
        (vacuum)_recusare(causa, "id recordi malum: '%'", op->id,
            _vacua());
        redde NIHIL;
    }
    si (modus == MODUS_STRICTUS && !r)
    {
        (vacuum)_recusare(causa, "recordum ignotum: '%'", op->id,
            _vacua());
        redde NIHIL;
    }
    redde _recordum_certum(tabula, g, op->id, causa);
}

interior b32
_vitam_licet (
     constans Stratum* s,
       constans Genus* g,
     ConstitutioCausa* causa)
{
    si (   s->genus == CONSTITUTIO_STRATUM_PROGRESSUS
        && !g->progreditur)
    {
        redde _recusare(causa,
            "recorda generis % progressu mutari non licet", g->titulus,
            _vacua());
    }
    redde VERUM;
}

interior b32
_recordum_addere (
            Constitutio* tabula,
                Stratum* s,
    ConstitutioOperatio* op,
                  Modus  modus,
       ConstitutioCausa* causa)
{
    Recordum* r;
       Genus* g;
       Nexus* n;

    g = _genus_quaerere(tabula, op->titulus, causa);
    si (   !g || !_vitam_licet(s, g, causa)
        || !_id_iudicare(s, op->id, causa))
    {
        redde FALSUM;
    }
    op->titulus  = g->titulus;
    r            = _recordum_quaerere(tabula, op->id);
    si (r && r->genus == g && modus != MODUS_LAXUS)
    {
        n = tabula->cellae[r->cella].primus;
        si (modus == MODUS_IMUS)
        {
            /* sub editionibus hominis nasci licet */
            n = _nexus(tabula, r->cella, s);
        }
        si (n)
        {
            redde _recusare(causa, "id iam adhibitum: '%'", op->id,
                _vacua());
        }
    }
    r = _recordum_certum(tabula, g, op->id, causa);
    si (!r)
    {
        redde FALSUM;
    }
    _nexum_ponere(tabula, r->cella, s, constitutio_valor_veritas(VERUM),
        NIHIL);
    redde VERUM;
}

interior b32
_recordum_removere (
            Constitutio* tabula,
                Stratum* s,
    ConstitutioOperatio* op,
                  Modus  modus,
       ConstitutioCausa* causa)
{
    Recordum* r;

    r = _recordum_operationis(tabula, op, modus, causa);
    si (!r || !_vitam_licet(s, r->genus, causa))
    {
        redde FALSUM;
    }
    si (modus == MODUS_STRICTUS && !_vivit(tabula, r))
    {
        redde _recusare(causa, "recordum non vivit: '%'", op->id,
            _vacua());
    }
    _nexum_ponere(tabula, r->cella, s,
        constitutio_valor_veritas(FALSUM), NIHIL);
    redde VERUM;
}

/* remotio strati huius tollitur. Recordum in hoc strato natum (id
 * spatii sui) iterum ponitur: spatium, non status, iudicat, ut
 * replicatio idem semper faciat */
interior b32
_recordum_restituere (
            Constitutio* tabula,
                Stratum* s,
    ConstitutioOperatio* op,
                  Modus  modus,
       ConstitutioCausa* causa)
{
    Recordum* r;
       Nexus* n;

    r = _recordum_operationis(tabula, op, modus, causa);
    si (!r || !_vitam_licet(s, r->genus, causa))
    {
        redde FALSUM;
    }
    n = _nexus(tabula, r->cella, s);
    si (modus == MODUS_STRICTUS && (!n || n->valor.numerus))
    {
        redde _recusare(causa, "recordum hic remotum non est: '%'",
            op->id, _vacua());
    }
    si (_id_iudicare(s, op->id, NIHIL))
    {
        _nexum_ponere(tabula, r->cella, s,
            constitutio_valor_veritas(VERUM), NIHIL);
    }
    alioquin
    {
        _nexum_tollere(tabula, r->cella, s);
    }
    redde VERUM;
}

interior b32
_campum_mutare (
            Constitutio* tabula,
                Stratum* s,
    ConstitutioOperatio* op,
                  Modus  modus,
       ConstitutioCausa* causa)
{
    Recordum* r;
       Genus* g;
         i32  k;

    /* campus ante recordum: recusatio recordum non gignit */
    r = _recordum_quaerere(tabula, op->id);
    g = op->titulus.mensura == ZEPHYRUM && r ? r->genus
        : (Genus*)_quaerere(tabula->per_genus, op->titulus);
    k = g ? _campum_quaerere(g, op->campus) : ZEPHYRUM;
    si (g && k == ZEPHYRUM)
    {
        redde _recusare(causa, "campus non declaratus: '%' in %",
            op->campus, g->titulus);
    }
    r = _recordum_operationis(tabula, op, modus, causa);
    si (!r)
    {
        redde FALSUM;
    }
    si (modus == MODUS_STRICTUS && !_vivit(tabula, r))
    {
        redde _recusare(causa, "recordum non vivit: '%'", op->id,
            _vacua());
    }
    op->campus = g->campi[k]->titulus;
    redde op->genus == CONSTITUTIO_CAMPUM_PONERE
        ? _dicere(tabula, s, g->campi[k], r->cella + k, op, modus,
            causa)
        : _retractare(tabula, s, r->cella + k, op, modus, causa);
}

interior vacuum
_volitum_ponere (
    Constitutio* tabula,
      Possessor* p,
            b32  volitum)
{
    Diarium* d;

    si (tabula->in_diario)
    {
        d = (Diarium*)xar_addere(tabula->diarium);
        memset(d, ZEPHYRUM, magnitudo(Diarium));
        d->genus      = DIARIUM_VOLITUM;
        d->possessor  = p;
        d->habuit     = p->volitum;
    }
    p->volitum = volitum;
}

interior vacuum
_ordinationem_ponere (
    Constitutio* tabula,
            Xar* ordinatio)
{
    Diarium* d;

    si (tabula->in_diario)
    {
        d = (Diarium*)xar_addere(tabula->diarium);
        memset(d, ZEPHYRUM, magnitudo(Diarium));
        d->genus      = DIARIUM_ORDINATIO;
        d->ordinatio  = tabula->ordinatio;
    }
    tabula->ordinatio = ordinatio;
}

/* additamentum operationis; laxum: absens quoque, notatum manet */
interior Possessor*
_additamentum_operationis (
         Constitutio* tabula,
              chorda  titulus,
               Modus  modus,
    ConstitutioCausa* causa)
{
    Possessor* p;

    p = _possessor(tabula, titulus);
    si (p && !p->est_additamentum)
    {
        (vacuum)_recusare(causa, "% modulus est, non additamentum",
            titulus, _vacua());
        redde NIHIL;
    }
    si (modus == MODUS_STRICTUS && (!p || !p->adest))
    {
        (vacuum)_recusare(causa, "additamentum non adest: '%'",
            titulus, _vacua());
        redde NIHIL;
    }
    si (!p)
    {
        si (!_titulum_possessoris_iudicare(titulus, causa))
        {
            redde NIHIL;
        }
        p = _possessorem_addere(tabula, titulus, VERUM);
    }
    redde p;
}

/* additamentum activum quod p postulat; NIHIL si nullum */
interior constans Possessor*
_postulans (
    constans Constitutio* tabula,
      constans Possessor* p)
{
    constans Possessor* q;
                   i32  i;
                   i32  k;

    per (i = ZEPHYRUM; i < xar_numerus(tabula->ordo); i++)
    {
        q = *(Possessor**)xar_obtinere(tabula->ordo, i);
        per (k = ZEPHYRUM; q->activum && k < xar_numerus(q->postulata);
            k++)
        {
            si (_aequales(_postulatum(q, k)->titulus, p->titulus))
            {
                redde q;
            }
        }
    }
    redde NIHIL;
}

/* postulatum quod sola electio cursus tenet; NIHIL si nullum */
interior constans Possessor*
_postulatum_cursus (
    constans Constitutio* tabula,
      constans Possessor* p)
{
    constans Possessor* q;
                   i32  i;

    per (i = ZEPHYRUM; i < xar_numerus(p->postulata); i++)
    {
        q = _possessor(tabula, _postulatum(p, i)->titulus);
        si (q && q->est_additamentum && !q->volitum && q->hoc_cursu)
        {
            redde q;
        }
    }
    redde NIHIL;
}

interior b32
_activitatem_mutare (
            Constitutio* tabula,
    ConstitutioOperatio* op,
                  Modus  modus,
       ConstitutioCausa* causa)
{
             Possessor* p;
    constans Possessor* q;
                   b32  volitum;

    p = _additamentum_operationis(tabula, op->titulus, modus, causa);
    si (!p)
    {
        redde FALSUM;
    }
    volitum = op->genus == CONSTITUTIO_ACTIVARE;
    si (modus == MODUS_STRICTUS)
    {
        si (p->volitum == volitum)
        {
            redde _recusare(causa, volitum
                ? "additamentum iam activatum: %"
                : p->hoc_cursu
                ? "additamentum hoc cursu solum activum est: %"
                : "additamentum activatum non est: %", p->titulus,
                _vacua());
        }
        si (volitum && !_postulata_iudicare(tabula, p, causa))
        {
            redde FALSUM;
        }
        /* editio manet: in eo quod cum cursu perit niti non potest */
        q = volitum ? _postulatum_cursus(tabula, p) : NIHIL;
        si (q)
        {
            redde _recusare(causa,
                "% postulat % quod hoc cursu solum activum est",
                p->titulus, q->titulus);
        }
        q = volitum || p->hoc_cursu ? NIHIL : _postulans(tabula, p);
        si (q)
        {
            redde _recusare(causa, "% postulat %: illud prius",
                q->titulus, p->titulus);
        }
    }
    _volitum_ponere(tabula, p, volitum);
    _additamenta_renovare(tabula);
    redde VERUM;
}

b32
constitutio_additamentum_hoc_cursu_ponere (
             Constitutio* tabula,
      constans character* titulus,
                     b32  activum,
        ConstitutioCausa* causa)
{
             Possessor* p;
    constans Possessor* q;

    p = _additamentum_operationis(tabula, _litterae(titulus),
        MODUS_STRICTUS, causa);
    si (!p)
    {
        redde FALSUM;
    }
    si (activum && !_postulata_iudicare(tabula, p, causa))
    {
        redde FALSUM;
    }
    q = activum || !p->hoc_cursu || p->volitum ? NIHIL
        : _postulans(tabula, p);
    si (q)
    {
        redde _recusare(causa, "% postulat %: illud prius", q->titulus,
            p->titulus);
    }
    constitutio_fasciculum_incipere(tabula);
    p->hoc_cursu = activum ? VERUM : FALSUM;
    _additamenta_renovare(tabula);
    constitutio_fasciculum_finire(tabula);
    redde VERUM;
}

interior b32
_ordinare (
            Constitutio* tabula,
    ConstitutioOperatio* op,
                  Modus  modus,
       ConstitutioCausa* causa)
{
    Possessor* p;
    Possessor* prior;
          Xar* ordinatio;
       chorda  residuum;
       chorda  verbum;
          i32  i;

    ordinatio  = xar_creare(tabula->piscina,
        (i32)magnitudo(Possessor*));
    residuum   = op->titulus;
    dum (_verbum_proximum(&residuum, &verbum))
    {
        p = _additamentum_operationis(tabula, verbum, modus, causa);
        si (!p)
        {
            redde FALSUM;
        }
        per (i = ZEPHYRUM; i < xar_numerus(ordinatio); i++)
        {
            si (*(Possessor**)xar_obtinere(ordinatio, i) == p)
            {
                redde _recusare(causa, "additamentum bis: %", verbum,
                    _vacua());
            }
        }
        *(Possessor**)xar_addere(ordinatio) = p;
    }
    _ordinationem_ponere(tabula, ordinatio);
    _additamenta_renovare(tabula);
    per (i = I; modus == MODUS_STRICTUS && i < xar_numerus(ordinatio);
        i++)
    {
        prior  = *(Possessor**)xar_obtinere(ordinatio, i - I);
        p      = *(Possessor**)xar_obtinere(ordinatio, i);
        si (prior->locus > p->locus)
        {
            redde _recusare(causa,
                "% ante % stare non potest: postulata repugnant",
                prior->titulus, p->titulus);
        }
    }
    redde VERUM;
}

/* operationem unam in stratum. FALSUM: causa; mutationes partiales
 * (ordo additamentorum solum) diario retro volvuntur */
interior b32
_operari (
            Constitutio* tabula,
                Stratum* s,
    ConstitutioOperatio* op,
                  Modus  modus,
       ConstitutioCausa* causa)
{
    Declaratum* d;

    commutatio (op->genus)
    {
        casus CONSTITUTIO_PONERE:
        casus CONSTITUTIO_TOLLERE:
            d = _declaratum_quaerere(tabula, op->titulus, causa);
            si (!d)
            {
                redde FALSUM;
            }
            op->titulus = d->titulus;
            redde op->genus == CONSTITUTIO_PONERE
                ? _dicere(tabula, s, d, d->cella, op, modus, causa)
                : _retractare(tabula, s, d->cella, op, modus, causa);
        casus CONSTITUTIO_RECORDUM_ADDERE:
            redde _recordum_addere(tabula, s, op, modus, causa);
        casus CONSTITUTIO_RECORDUM_REMOVERE:
            redde _recordum_removere(tabula, s, op, modus, causa);
        casus CONSTITUTIO_RECORDUM_RESTITUERE:
            redde _recordum_restituere(tabula, s, op, modus, causa);
        casus CONSTITUTIO_CAMPUM_PONERE:
        casus CONSTITUTIO_CAMPUM_TOLLERE:
            redde _campum_mutare(tabula, s, op, modus, causa);
        casus CONSTITUTIO_ACTIVARE:
        casus CONSTITUTIO_DEACTIVARE:
        casus CONSTITUTIO_ORDINARE:
            si (s->genus != CONSTITUTIO_STRATUM_MANUS)
            {
                redde _recusare(causa,
                    "additamenta sola manus eligit", _vacua(),
                    _vacua());
            }
            redde op->genus == CONSTITUTIO_ORDINARE
                ? _ordinare(tabula, op, modus, causa)
                : _activitatem_mutare(tabula, op, modus, causa);
        ordinarius:
            redde _recusare(causa, "operatio ignota", _vacua(),
                _vacua());
    }
}


/* ==================================================
 * Strata inferiora
 * ================================================== */

i32
constitutio_stratum_generatoris (
             Constitutio* tabula,
      constans character* possessor,
        ConstitutioCausa* causa)
{
    Possessor* p;

    p = _possessor_declarans(tabula, possessor, causa);
    si (!p)
    {
        redde ZEPHYRUM;
    }
    si (!p->generatoris)
    {
        p->generatoris = _stratum_addere(tabula,
            CONSTITUTIO_STRATUM_GENERATOR, p, ORDO_GENERATORUM, VERUM);
    }
    redde p->generatoris->index;
}

i32
constitutio_stratum_additamenti (
             Constitutio* tabula,
      constans character* titulus,
        ConstitutioCausa* causa)
{
    Possessor* p;

    p = _possessor_declarans(tabula, titulus, causa);
    si (!p)
    {
        redde ZEPHYRUM;
    }
    si (!p->stratum)
    {
        (vacuum)_recusare(causa, "% modulus est, non additamentum",
            p->titulus, _vacua());
        redde ZEPHYRUM;
    }
    redde p->stratum->index;
}

interior b32
_strato_operari (
            Constitutio* tabula,
                    i32  stratum,
    ConstitutioOperatio* op,
       ConstitutioCausa* causa)
{
    Stratum* s;
        b32  factum;

    s = _stratum(tabula, stratum);
    si (   !s || (s->genus != CONSTITUTIO_STRATUM_GENERATOR
            && s->genus != CONSTITUTIO_STRATUM_ADDITAMENTUM))
    {
        redde _recusare(causa, "stratum generatoris aut additamenti "
            "non est", _vacua(), _vacua());
    }
    si (!s->possessor->adest)
    {
        redde _recusare(causa, "possessor non adest: %",
            s->possessor->titulus, _vacua());
    }
    constitutio_fasciculum_incipere(tabula);
    factum = _operari(tabula, s, op, MODUS_IMUS, causa);
    constitutio_fasciculum_finire(tabula);
    redde factum;
}

interior ConstitutioOperatio
_operatio (
    ConstitutioOperatioGenus genus,
                      chorda titulus,
                      chorda id,
                      chorda campus)
{
    ConstitutioOperatio op;

    memset(&op, ZEPHYRUM, magnitudo(op));
    op.genus    = genus;
    op.titulus  = titulus;
    op.id       = id;
    op.campus   = campus;
    op.valor    = constitutio_valor_nullus();
    op.prius    = op.valor;
    op.infra    = op.valor;
    redde op;
}

b32
constitutio_strato_valorem_ponere (
             Constitutio* tabula,
                     i32  stratum,
      constans character* titulus,
        ConstitutioValor  valor,
        ConstitutioCausa* causa)
{
    ConstitutioOperatio op;

    op = _operatio(CONSTITUTIO_PONERE, _litterae(titulus), _vacua(),
        _vacua());
    op.valor = valor;
    redde _strato_operari(tabula, stratum, &op, causa);
}

i32
constitutio_strato_recordum_addere (
             Constitutio* tabula,
                     i32  stratum,
      constans character* genus,
                  chorda  id,
        ConstitutioCausa* causa)
{
    ConstitutioOperatio op;

    op = _operatio(CONSTITUTIO_RECORDUM_ADDERE, _litterae(genus), id,
        _vacua());
    redde _strato_operari(tabula, stratum, &op, causa)
        ? constitutio_recordum(tabula, id) : ZEPHYRUM;
}

b32
constitutio_strato_campum_ponere (
             Constitutio* tabula,
                     i32  stratum,
      constans character* genus,
                  chorda  id,
      constans character* campus,
        ConstitutioValor  valor,
        ConstitutioCausa* causa)
{
    ConstitutioOperatio op;

    op = _operatio(CONSTITUTIO_CAMPUM_PONERE, _litterae(genus), id,
        _litterae(campus));
    op.valor = valor;
    redde _strato_operari(tabula, stratum, &op, causa);
}

b32
constitutio_strato_recordum_removere (
             Constitutio* tabula,
                     i32  stratum,
      constans character* genus,
                  chorda  id,
        ConstitutioCausa* causa)
{
    ConstitutioOperatio op;

    op = _operatio(CONSTITUTIO_RECORDUM_REMOVERE, _litterae(genus), id,
        _vacua());
    redde _strato_operari(tabula, stratum, &op, causa);
}

interior b32
_stratum_inferius (
    constans Stratum* s)
{
    redde s && (s->genus == CONSTITUTIO_STRATUM_GENERATOR
        || s->genus == CONSTITUTIO_STRATUM_ADDITAMENTUM);
}

vacuum
constitutio_strati_recordum_oblivisci (
    Constitutio* tabula,
            i32  stratum,
         chorda  id)
{
     Stratum* s;
    Recordum* r;
         i32  i;

    s = _stratum(tabula, stratum);
    r = _recordum_quaerere(tabula, id);
    si (!_stratum_inferius(s) || !r)
    {
        redde;
    }
    constitutio_fasciculum_incipere(tabula);
    per (i = ZEPHYRUM; i <= r->genus->camporum; i++)
    {
        _nexum_tollere(tabula, r->cella + i, s);
    }
    constitutio_fasciculum_finire(tabula);
}

vacuum
constitutio_stratum_vacare (
    Constitutio* tabula,
            i32  stratum)
{
    Stratum* s;

    s = _stratum(tabula, stratum);
    si (_stratum_inferius(s))
    {
        constitutio_fasciculum_incipere(tabula);
        _strati_nexus_tollere(tabula, s);
        constitutio_fasciculum_finire(tabula);
    }
}

chorda
constitutio_id_genitum (
    constans character* generator,
    constans character* regula,
                   i32  tentamen,
               Piscina* piscina)
{
    ChordaAedificator* a;

    a = chorda_aedificator_creare(piscina, LXIV);
    (vacuum)chorda_aedificator_appendere_literis(a, generator);
    (vacuum)chorda_aedificator_appendere_character(a, ':');
    (vacuum)chorda_aedificator_appendere_literis(a, regula);
    (vacuum)chorda_aedificator_appendere_character(a, ':');
    (vacuum)chorda_aedificator_appendere_i32(a, tentamen);
    redde chorda_aedificator_finire(a);
}


/* ==================================================
 * Lectio
 * ================================================== */

i32
constitutio_ansa (
    constans Constitutio* tabula,
      constans character* titulus,
        ConstitutioGenus  genus,
        ConstitutioCausa* causa)
{
    Declaratum* d;

    d = _declaratum_quaerere(tabula, _litterae(titulus), causa);
    si (!d)
    {
        redde ZEPHYRUM;
    }
    si (genus != CONSTITUTIO_NULLUM && genus != d->forma.genus)
    {
        (vacuum)constitutio_recusare(causa,
            "% genus % habet, non %", d->titulus,
            _litterae(constitutio_genus_titulus(d->forma.genus)),
            _litterae(constitutio_genus_titulus(genus)));
        redde ZEPHYRUM;
    }
    redde d->cella;
}

/* ansa mala cellam neutram legit */
interior constans ConstitutioValor*
_solutum (
    constans Constitutio* tabula,
                     i32  ansa)
{
    redde &tabula->soluta[ansa < tabula->cellarum ? ansa : ZEPHYRUM];
}

b32
constitutio_veritas (
    constans Constitutio* tabula,
                     i32  ansa)
{
    redde _solutum(tabula, ansa)->numerus != ZEPHYRUM;
}

s32
constitutio_numerus (
    constans Constitutio* tabula,
                     i32  ansa)
{
    redde _solutum(tabula, ansa)->numerus;
}

f32
constitutio_fractus (
    constans Constitutio* tabula,
                     i32  ansa)
{
    redde _solutum(tabula, ansa)->fractus;
}

s32
constitutio_fixus (
    constans Constitutio* tabula,
                     i32  ansa)
{
    redde _solutum(tabula, ansa)->numerus;
}

s32
constitutio_electio (
    constans Constitutio* tabula,
                     i32  ansa)
{
    redde _solutum(tabula, ansa)->numerus;
}

chorda
constitutio_textus (
    constans Constitutio* tabula,
                     i32  ansa)
{
    redde _solutum(tabula, ansa)->textus;
}

ConstitutioValor
constitutio_valor_ansae (
    constans Constitutio* tabula,
                     i32  ansa)
{
    redde *_solutum(tabula, ansa);
}

i32
constitutio_genus (
    constans Constitutio* tabula,
      constans character* titulus,
        ConstitutioCausa* causa)
{
    Genus* g;

    g = _genus_quaerere(tabula, _litterae(titulus), causa);
    redde g ? g->index : ZEPHYRUM;
}

i32
constitutio_campus (
    constans Constitutio* tabula,
                     i32  genus,
      constans character* titulus,
        ConstitutioGenus  genus_valoris,
        ConstitutioCausa* causa)
{
    Genus* g;
      i32  k;

    g = _genus(tabula, genus);
    k = g ? _campum_quaerere(g, _litterae(titulus)) : ZEPHYRUM;
    si (k == ZEPHYRUM)
    {
        (vacuum)_recusare(causa, "campus non declaratus: '%' in %",
            _litterae(titulus), g ? g->titulus : _vacua());
        redde ZEPHYRUM;
    }
    si (   genus_valoris != CONSTITUTIO_NULLUM
        && genus_valoris != g->campi[k]->forma.genus)
    {
        (vacuum)constitutio_recusare(causa, "% genus % habet, non %",
            g->campi[k]->titulus, _litterae(constitutio_genus_titulus(
            g->campi[k]->forma.genus)),
            _litterae(constitutio_genus_titulus(genus_valoris)));
        redde ZEPHYRUM;
    }
    redde k;
}

i32
constitutio_recordum (
    constans Constitutio* tabula,
                  chorda  id)
{
    Recordum* r;

    r = _recordum_quaerere(tabula, id);
    redde r ? r->index : ZEPHYRUM;
}

b32
constitutio_recordum_vivit (
    constans Constitutio* tabula,
                     i32  recordum)
{
    Recordum* r;

    r = _recordum(tabula, recordum);
    redde r && tabula->soluta[r->cella].numerus != ZEPHYRUM;
}

chorda
constitutio_recordi_id (
    constans Constitutio* tabula,
                     i32  recordum)
{
    Recordum* r;

    r = _recordum(tabula, recordum);
    redde r ? r->id : _vacua();
}

i32
constitutio_recordi_genus (
    constans Constitutio* tabula,
                     i32  recordum)
{
    Recordum* r;

    r = _recordum(tabula, recordum);
    redde r ? r->genus->index : ZEPHYRUM;
}

i32
constitutio_ansae_recordum (
    constans Constitutio* tabula,
                     i32  ansa)
{
    redde ansa < tabula->cellarum && tabula->cellae[ansa].recordum
        ? tabula->cellae[ansa].recordum->index : ZEPHYRUM;
}

i32
constitutio_campi_ansa (
    constans Constitutio* tabula,
                     i32  recordum,
                     i32  campus)
{
    Recordum* r;

    r = _recordum(tabula, recordum);
    si (!r || campus == ZEPHYRUM || campus > r->genus->camporum)
    {
        redde ZEPHYRUM;
    }
    redde r->cella + campus;
}

nomen structura {
    chorda id;
       i32 index;
} RecordumOrdinatum;

/* recorda generis (ZEPHYRUM = omnium) quibus 'iudex' favet, per id */
interior Xar*
_recorda_colligere (
    constans Constitutio* tabula,
                     i32  genus,
                     b32  orba,
                 Piscina* piscina)
{
    RecordumOrdinatum* o;
             Recordum* r;
                Nexus* n;
                  Xar* ordinata;
                  Xar* l;
                  i32  i;
                  b32  eligitur;

    ordinata = xar_creare(piscina, (i32)magnitudo(RecordumOrdinatum));
    per (i = ZEPHYRUM; i < xar_numerus(tabula->recorda); i++)
    {
        r = (Recordum*)xar_obtinere(tabula->recorda, i);
        si (genus != ZEPHYRUM && r->genus->index != genus)
        {
            perge;
        }
        si (orba)
        {
            i32 k;

            eligitur = FALSUM;
            per (k = ZEPHYRUM; k <= r->genus->camporum; k++)
            {
                eligitur = eligitur
                    || tabula->cellae[r->cella + k].primus != NIHIL;
            }
            per (n = tabula->cellae[r->cella].primus; n;
                n = n->cellae_proximus)
            {
                si (n->valor.numerus && n->stratum->activum)
                {
                    eligitur = FALSUM;
                }
            }
        }
        alioquin
        {
            eligitur = tabula->soluta[r->cella].numerus != ZEPHYRUM;
        }
        si (eligitur)
        {
            o         = (RecordumOrdinatum*)xar_addere(ordinata);
            o->id     = r->id;
            o->index  = r->index;
        }
    }
    xar_ordinare(ordinata, _per_chordam_primam);
    l = xar_creare(piscina, (i32)magnitudo(i32));
    per (i = ZEPHYRUM; i < xar_numerus(ordinata); i++)
    {
        *(i32*)xar_addere(l) =
            ((RecordumOrdinatum*)xar_obtinere(ordinata, i))->index;
    }
    redde l;
}

Xar*
constitutio_recorda (
    constans Constitutio* tabula,
                     i32  genus,
                 Piscina* piscina)
{
    si (!_genus(tabula, genus))
    {
        redde xar_creare(piscina, (i32)magnitudo(i32));
    }
    redde _recorda_colligere(tabula, genus, FALSUM, piscina);
}

Xar*
constitutio_recorda_orba (
    constans Constitutio* tabula,
                 Piscina* piscina)
{
    redde _recorda_colligere(tabula, ZEPHYRUM, VERUM, piscina);
}


/* ==================================================
 * Greges
 * ================================================== */

ConstitutioGrex*
constitutio_gregem_incipere (
                   Constitutio* tabula,
                           i32  stratum,
    constans ConstitutioAuctor* auctor,
                       Piscina* piscina)
{
    ConstitutioGrex* g;

    si (   !tabula || !auctor || !piscina
        || (stratum != CONSTITUTIO_MANUS
         && stratum != CONSTITUTIO_PROGRESSUS))
    {
        redde NIHIL;
    }
    g = (ConstitutioGrex*)piscina_allocare(piscina,
        magnitudo(ConstitutioGrex));
    memset(g, ZEPHYRUM, magnitudo(ConstitutioGrex));
    g->tabula   = tabula;
    g->piscina  = piscina;
    g->stratum  = _stratum(tabula, stratum);
    g->auctor.auctor        = chorda_transcribere(auctor->auctor,
        piscina);
    g->auctor.additamentum  = chorda_transcribere(auctor->additamentum,
        piscina);
    g->auctor.tempus        = auctor->tempus;
    g->operationes = xar_creare(piscina,
        (i32)magnitudo(ConstitutioOperatio));
    redde g;
}

interior ConstitutioOperatio*
_gregi_addere (
             ConstitutioGrex* grex,
    ConstitutioOperatioGenus  genus,
                      chorda  titulus,
                      chorda  id,
                      chorda  campus)
{
    ConstitutioOperatio* op;

    op   = (ConstitutioOperatio*)xar_addere(grex->operationes);
    *op  = _operatio(genus, chorda_transcribere(titulus,
        grex->piscina), chorda_transcribere(id, grex->piscina),
        chorda_transcribere(campus, grex->piscina));
    redde op;
}

vacuum
constitutio_grex_ponere (
         ConstitutioGrex* grex,
      constans character* titulus,
        ConstitutioValor  valor)
{
    valor.textus = chorda_transcribere(valor.textus, grex->piscina);
    _gregi_addere(grex, CONSTITUTIO_PONERE, _litterae(titulus),
        _vacua(), _vacua())->valor = valor;
}

vacuum
constitutio_grex_tollere (
         ConstitutioGrex* grex,
      constans character* titulus)
{
    (vacuum)_gregi_addere(grex, CONSTITUTIO_TOLLERE,
        _litterae(titulus), _vacua(), _vacua());
}

vacuum
constitutio_grex_recordum_addere (
         ConstitutioGrex* grex,
      constans character* genus,
                  chorda  id)
{
    (vacuum)_gregi_addere(grex, CONSTITUTIO_RECORDUM_ADDERE,
        _litterae(genus), id, _vacua());
}

vacuum
constitutio_grex_recordum_removere (
         ConstitutioGrex* grex,
                  chorda  id)
{
    (vacuum)_gregi_addere(grex, CONSTITUTIO_RECORDUM_REMOVERE,
        _vacua(), id, _vacua());
}

vacuum
constitutio_grex_recordum_restituere (
         ConstitutioGrex* grex,
                  chorda  id)
{
    (vacuum)_gregi_addere(grex, CONSTITUTIO_RECORDUM_RESTITUERE,
        _vacua(), id, _vacua());
}

vacuum
constitutio_grex_campum_ponere (
         ConstitutioGrex* grex,
                  chorda  id,
      constans character* campus,
        ConstitutioValor  valor)
{
    valor.textus = chorda_transcribere(valor.textus, grex->piscina);
    _gregi_addere(grex, CONSTITUTIO_CAMPUM_PONERE, _vacua(), id,
        _litterae(campus))->valor = valor;
}

vacuum
constitutio_grex_campum_tollere (
         ConstitutioGrex* grex,
                  chorda  id,
      constans character* campus)
{
    (vacuum)_gregi_addere(grex, CONSTITUTIO_CAMPUM_TOLLERE, _vacua(),
        id, _litterae(campus));
}

vacuum
constitutio_grex_activare (
         ConstitutioGrex* grex,
      constans character* additamentum)
{
    (vacuum)_gregi_addere(grex, CONSTITUTIO_ACTIVARE,
        _litterae(additamentum), _vacua(), _vacua());
}

vacuum
constitutio_grex_deactivare (
         ConstitutioGrex* grex,
      constans character* additamentum)
{
    (vacuum)_gregi_addere(grex, CONSTITUTIO_DEACTIVARE,
        _litterae(additamentum), _vacua(), _vacua());
}

vacuum
constitutio_grex_ordinare (
         ConstitutioGrex* grex,
      constans character* tituli)
{
    (vacuum)_gregi_addere(grex, CONSTITUTIO_ORDINARE,
        _litterae(tituli), _vacua(), _vacua());
}

constans ConstitutioAuctor*
constitutio_grex_auctor (
    constans ConstitutioGrex* grex)
{
    redde &grex->auctor;
}

i32
constitutio_grex_numerus (
    constans ConstitutioGrex* grex)
{
    redde xar_numerus(grex->operationes);
}

constans ConstitutioOperatio*
constitutio_grex_operatio (
    constans ConstitutioGrex* grex,
                         i32  index)
{
    redde index < xar_numerus(grex->operationes)
        ? (constans ConstitutioOperatio*)xar_obtinere(
            grex->operationes, index)
        : NIHIL;
}

/* omnia post diarium inceptum retro volvere; recorda nata abeunt */
interior vacuum
_diarium_revolvere (
    Constitutio* tabula,
            i32  recordorum,
            i32  cellarum)
{
     Diarium* d;
    Recordum* r;
         i32  i;
         b32  additamenta;

    tabula->in_diario  = FALSUM;
    additamenta        = FALSUM;
    per (i = xar_numerus(tabula->diarium); i > ZEPHYRUM; i--)
    {
        d = (Diarium*)xar_obtinere(tabula->diarium, i - I);
        commutatio (d->genus)
        {
            casus DIARIUM_NEXUS:
                si (d->habuit)
                {
                    _nexum_ponere(tabula, d->cella, d->stratum,
                        d->valor, d->habet_infra ? &d->infra : NIHIL);
                }
                alioquin
                {
                    _nexum_tollere(tabula, d->cella, d->stratum);
                }
                frange;
            casus DIARIUM_VOLITUM:
                d->possessor->volitum  = d->habuit;
                additamenta            = VERUM;
                frange;
            casus DIARIUM_ORDINATIO:
                tabula->ordinatio  = d->ordinatio;
                additamenta        = VERUM;
                frange;
            ordinarius:
                frange;
        }
    }
    si (additamenta)
    {
        _additamenta_renovare(tabula);
    }
    xar_vacare(tabula->diarium);
    /* status prior redditus est: nihil solvendum, nihil nuntiandum */
    per (i = ZEPHYRUM; i < xar_numerus(tabula->sordidae); i++)
    {
        tabula->cellae[*(i32*)xar_obtinere(tabula->sordidae,
            i)].sordida = FALSUM;
    }
    xar_vacare(tabula->sordidae);
    per (i = xar_numerus(tabula->recorda); i > recordorum; i--)
    {
        r = (Recordum*)xar_obtinere(tabula->recorda, i - I);
        (vacuum)tabula_dispersa_delere(tabula->per_id, r->id);
    }
    xar_truncare(tabula->recorda, recordorum);
    tabula->cellarum = cellarum;
}

interior b32
_gregem_iudicare (
     ConstitutioGrex* grex,
    ConstitutioCausa* causa)
{
    ConstitutioForma  forma;
    ConstitutioValor  auctor;
           Possessor* p;

    si (grex->consummatus)
    {
        redde _recusare(causa, "grex iam commissus", _vacua(),
            _vacua());
    }
    si (grex->tabula->profunditas != ZEPHYRUM)
    {
        redde _recusare(causa, "fasciculus apertus est", _vacua(),
            _vacua());
    }
    si (xar_numerus(grex->operationes) == ZEPHYRUM)
    {
        redde _recusare(causa, "grex vacuus", _vacua(), _vacua());
    }
    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.genus  = CONSTITUTIO_TEXTUS;
    auctor       = constitutio_valor_textus(grex->auctor.auctor);
    si (   grex->auctor.auctor.mensura == ZEPHYRUM
        || !constitutio_valorem_iudicare(&forma, &auctor, NIHIL))
    {
        redde _recusare(causa, "auctor malus aut nullus", _vacua(),
            _vacua());
    }
    si (   grex->auctor.tempus < ZEPHYRUM
        || grex->auctor.tempus > TEMPUS_MAXIMUM)
    {
        redde _recusare(causa, "tempus extra fines", _vacua(),
            _vacua());
    }
    si (grex->auctor.additamentum.mensura > ZEPHYRUM)
    {
        p = _possessor(grex->tabula, grex->auctor.additamentum);
        si (!p || !p->adest)
        {
            redde _recusare(causa, "auctor ignotum nominat: %",
                grex->auctor.additamentum, _vacua());
        }
    }
    redde VERUM;
}

/* operationes omnes sub diario tentare. FALSUM: iam retro voluta */
interior b32
_gregem_tentare (
     ConstitutioGrex* grex,
    ConstitutioCausa* causa,
                 i32* recordorum,
                 i32* cellarum)
{
    Constitutio* t;
      character  numeri[XXXII];
            i32  i;

    t            = grex->tabula;
    *recordorum  = xar_numerus(t->recorda);
    *cellarum    = t->cellarum;
    xar_vacare(t->diarium);
    t->in_diario = VERUM;
    per (i = ZEPHYRUM; i < xar_numerus(grex->operationes); i++)
    {
        si (!_operari(t, grex->stratum, (ConstitutioOperatio*)
                xar_obtinere(grex->operationes, i), MODUS_STRICTUS,
                causa))
        {
            _diarium_revolvere(t, *recordorum, *cellarum);
            si (xar_numerus(grex->operationes) > I)
            {
                sprintf(numeri, "operatio %u", (insignatus integer)
                    (i + I));
                (vacuum)_praefigere(causa, _litterae(numeri));
            }
            redde FALSUM;
        }
    }
    redde VERUM;
}

b32
constitutio_gregem_committere (
     ConstitutioGrex* grex,
    ConstitutioCausa* causa)
{
    Constitutio* t;
       Scriptor* s;
            i32  recordorum;
            i32  cellarum;

    si (   !_gregem_iudicare(grex, causa)
        || !_gregem_tentare(grex, causa, &recordorum, &cellarum))
    {
        redde FALSUM;
    }
    t = grex->tabula;
    s = &t->scriptores[grex->stratum->index];
    si (s->functio)
    {
        /* acta prius, tabula per acta ipsa: via una cum replicatione */
        _diarium_revolvere(t, recordorum, cellarum);
        constitutio_fasciculum_incipere(t);
        grex->consummatus = s->functio(s->ctx, grex, causa);
        constitutio_fasciculum_finire(t);
        redde grex->consummatus;
    }
    t->in_diario = FALSUM;
    xar_vacare(t->diarium);
    _sordidas_solvere(t);
    grex->consummatus = VERUM;
    redde VERUM;
}

b32
constitutio_ponere (
                   Constitutio* tabula,
                           i32  stratum,
    constans ConstitutioAuctor* auctor,
            constans character* titulus,
              ConstitutioValor  valor,
              ConstitutioCausa* causa)
{
    ConstitutioGrex* grex;
            Piscina* piscina;
                b32  factum;

    piscina  = piscina_generare_dynamicum("constitutio_grex", IV * M);
    grex     = constitutio_gregem_incipere(tabula, stratum, auctor,
        piscina);
    si (!grex)
    {
        piscina_destruere(piscina);
        redde _recusare(causa, "stratum aut auctor malus", _vacua(),
            _vacua());
    }
    constitutio_grex_ponere(grex, titulus, valor);
    factum = constitutio_gregem_committere(grex, causa);
    piscina_destruere(piscina);
    redde factum;
}


/* ==================================================
 * Relationes
 * ================================================== */

chorda
constitutio_locus (
    constans Constitutio* tabula,
                     i32  ansa,
                 Piscina* piscina)
{
    ChordaAedificator* a;
       constans Cella* c;

    si (ansa == ZEPHYRUM || ansa >= tabula->cellarum)
    {
        redde _vacua();
    }
    c = &tabula->cellae[ansa];
    si (!c->recordum)
    {
        redde c->declaratum->titulus;
    }
    a = chorda_aedificator_creare(piscina, LXIV);
    (vacuum)chorda_aedificator_appendere_chorda(a,
        c->recordum->genus->titulus);
    (vacuum)chorda_aedificator_appendere_character(a, '/');
    (vacuum)chorda_aedificator_appendere_chorda(a, c->recordum->id);
    si (ansa != c->recordum->cella)
    {
        (vacuum)chorda_aedificator_appendere_character(a, '/');
        (vacuum)chorda_aedificator_appendere_chorda(a,
            c->declaratum->titulus);
    }
    redde chorda_aedificator_finire(a);
}

Xar*
constitutio_gregem_praevidere (
     ConstitutioGrex* grex,
             Piscina* piscina,
    ConstitutioCausa* causa)
{
    ConstitutioDifferentia* d;
               Constitutio* t;
          ConstitutioValor  post;
                       Xar* l;
                       i32  recordorum;
                       i32  cellarum;
                       i32  cella;
                       i32  i;

    si (   !_gregem_iudicare(grex, causa)
        || !_gregem_tentare(grex, causa, &recordorum, &cellarum))
    {
        redde NIHIL;
    }
    t = grex->tabula;
    l = xar_creare(piscina, (i32)magnitudo(ConstitutioDifferentia));
    per (i = ZEPHYRUM; i < xar_numerus(t->sordidae); i++)
    {
        cella  = *(i32*)xar_obtinere(t->sordidae, i);
        post   = _valor_currens(t, cella);
        si (constitutio_valores_aequales(&post, &t->soluta[cella]))
        {
            perge;
        }
        d         = (ConstitutioDifferentia*)xar_addere(l);
        d->locus  = constitutio_locus(t, cella, piscina);
        /* ansa recordi nondum nati nulla est */
        d->ansa = cella < cellarum ? cella : ZEPHYRUM;
        d->ante = t->soluta[cella];
        d->post = post;
    }
    _diarium_revolvere(t, recordorum, cellarum);
    xar_ordinare(l, _per_chordam_primam);
    redde l;
}

/* nexus cellae ordine ab imo (pauci: insertio) */
interior Xar*
_nexus_ordinare (
    constans Cella* c,
           Piscina* piscina)
{
      Xar* l;
    Nexus* n;
    Nexus* q;
      i32  j;

    l = xar_creare(piscina, (i32)magnitudo(Nexus*));
    per (n = c->primus; n; n = n->cellae_proximus)
    {
        (vacuum)xar_addere(l);
        per (j = xar_numerus(l) - I; j > ZEPHYRUM; j--)
        {
            q = *(Nexus**)xar_obtinere(l, j - I);
            /* inactiva ordines pares habere possunt: per titulum */
            si (   q->stratum->ordo < n->stratum->ordo
                || (q->stratum->ordo == n->stratum->ordo
                 && _comparare(q->stratum->possessor->titulus,
                    n->stratum->possessor->titulus) < ZEPHYRUM))
            {
                frange;
            }
            *(Nexus**)xar_obtinere(l, j) = q;
        }
        *(Nexus**)xar_obtinere(l, j) = n;
    }
    redde l;
}

Xar*
constitutio_explicare (
    constans Constitutio* tabula,
                     i32  ansa,
                 Piscina* piscina)
{
    ConstitutioExplicatio* e;
           constans Cella* c;
                    Nexus* n;
                    Nexus* victor;
                      Xar* ordinati;
                      Xar* l;
                      i32  i;

    l = xar_creare(piscina, (i32)magnitudo(ConstitutioExplicatio));
    si (ansa == ZEPHYRUM || ansa >= tabula->cellarum)
    {
        redde l;
    }
    c         = &tabula->cellae[ansa];
    victor    = _victor(c, ORDO_OMNES);
    e         = (ConstitutioExplicatio*)xar_addere(l);
    e->genus  = CONSTITUTIO_STRATUM_FUNDAMENTUM;
    e->titulus  = c->declaratum->possessor
                ? c->declaratum->possessor->titulus : _vacua();
    e->valor    = c->declaratum->praestitutum;
    e->activum  = VERUM;
    e->vincit   = victor == NIHIL;
    ordinati    = _nexus_ordinare(c, piscina);
    per (i = ZEPHYRUM; i < xar_numerus(ordinati); i++)
    {
        n         = *(Nexus**)xar_obtinere(ordinati, i);
        e         = (ConstitutioExplicatio*)xar_addere(l);
        e->genus  = n->stratum->genus;
        e->titulus  = n->stratum->possessor
                    ? n->stratum->possessor->titulus : _vacua();
        e->valor    = n->valor;
        e->activum  = n->stratum->activum;
        e->vincit   = n == victor;
    }
    redde l;
}

hic_manens constans character* constans TITULI_STRATORUM[] = {
    "fundamentum", "manus", "progressus", "generator", "additamentum"
};

chorda
constitutio_explicationem_scribere (
    constans Constitutio* tabula,
                     i32  ansa,
                 Piscina* piscina)
{
    ConstitutioExplicatio* e;
        ChordaAedificator* a;
                      Xar* l;
                      i32  i;

    l = constitutio_explicare(tabula, ansa, piscina);
    a = chorda_aedificator_creare(piscina, CCLVI);
    (vacuum)chorda_aedificator_appendere_chorda(a,
        constitutio_locus(tabula, ansa, piscina));
    (vacuum)chorda_aedificator_appendere_character(a, '\n');
    per (i = ZEPHYRUM; i < xar_numerus(l); i++)
    {
        e = (ConstitutioExplicatio*)xar_obtinere(l, i);
        (vacuum)chorda_aedificator_appendere_literis(a, e->vincit
            ? "* " : "  ");
        (vacuum)chorda_aedificator_appendere_literis(a,
            TITULI_STRATORUM[e->genus]);
        si (e->titulus.mensura > ZEPHYRUM)
        {
            (vacuum)chorda_aedificator_appendere_character(a, ' ');
            (vacuum)chorda_aedificator_appendere_chorda(a, e->titulus);
        }
        (vacuum)chorda_aedificator_appendere_literis(a, " = ");
        (vacuum)chorda_aedificator_appendere_chorda(a,
            constitutio_valorem_scribere(&e->valor, piscina));
        si (!e->activum)
        {
            (vacuum)chorda_aedificator_appendere_literis(a,
                " (inactivum)");
        }
        (vacuum)chorda_aedificator_appendere_character(a, '\n');
    }
    redde chorda_aedificator_finire(a);
}

Xar*
constitutio_conflictus (
    constans Constitutio* tabula,
                 Piscina* piscina)
{
      ConstitutioConflictus* k;
             constans Cella* c;
                  Possessor* p;
                      Nexus* n;
                      Nexus* m;
                      Nexus* victor;
                        Xar* l;
                        Xar* ordinati;
                        i32  i;
                        i32  j;

    l = xar_creare(piscina, (i32)magnitudo(ConstitutioConflictus));
    per (i = ZEPHYRUM; i < xar_numerus(tabula->ordo); i++)
    {
        p = *(Possessor**)xar_obtinere(tabula->ordo, i);
        per (n = p->activum ? p->stratum->primus : NIHIL; n;
            n = n->strati_proximus)
        {
            /* a victore solo narratur, ergo semel */
            c       = &tabula->cellae[n->cella];
            victor  = _victor(c, ORDO_MANUS);
            si (n != victor)
            {
                perge;
            }
            ordinati = NIHIL;
            per (m = c->primus; m && !ordinati; m = m->cellae_proximus)
            {
                si (   m != n && m->stratum->activum
                    && m->stratum->genus
                       == CONSTITUTIO_STRATUM_ADDITAMENTUM
                    && !constitutio_valores_aequales(&m->valor,
                        &n->valor))
                {
                    ordinati = _nexus_ordinare(c, piscina);
                }
            }
            per (j = ZEPHYRUM; ordinati && j < xar_numerus(ordinati);
                j++)
            {
                m = *(Nexus**)xar_obtinere(ordinati, j);
                si (   m == n || !m->stratum->activum
                    || m->stratum->genus
                       != CONSTITUTIO_STRATUM_ADDITAMENTUM
                    || constitutio_valores_aequales(&m->valor,
                        &n->valor))
                {
                    perge;
                }
                k = (ConstitutioConflictus*)xar_addere(l);
                k->locus = constitutio_locus(tabula, n->cella,
                    piscina);
                k->ansa            = n->cella;
                k->victor          = p->titulus;
                k->victus          = m->stratum->possessor->titulus;
                k->valor_victoris  = n->valor;
                k->valor_victi     = m->valor;
            }
        }
    }
    xar_ordinare(l, _per_chordam_primam);
    redde l;
}

Xar*
constitutio_declinationes (
    constans Constitutio* tabula,
                     i32  stratum,
                 Piscina* piscina)
{
    ConstitutioDeclinatio* d;
         ConstitutioValor  nunc;
                  Stratum* s;
                    Nexus* n;
                      Xar* l;

    l = xar_creare(piscina, (i32)magnitudo(ConstitutioDeclinatio));
    s = _stratum(tabula, stratum);
    per (n = s && _digeritur(s) ? s->primus : NIHIL; n;
        n = n->strati_proximus)
    {
        si (!n->habet_infra)
        {
            perge;
        }
        nunc = _valor_infra(tabula, n->cella, s->ordo);
        si (!constitutio_valores_aequales(&nunc, &n->infra))
        {
            d          = (ConstitutioDeclinatio*)xar_addere(l);
            d->locus   = constitutio_locus(tabula, n->cella, piscina);
            d->ansa    = n->cella;
            d->editus  = n->valor;
            d->tunc    = n->infra;
            d->nunc    = nunc;
        }
    }
    xar_ordinare(l, _per_chordam_primam);
    redde l;
}

nomen structura {
    chorda locus;
       i32 ansa;
} LineaTabulae;

interior vacuum
_lineam_addere (
    constans Constitutio* tabula,
                     Xar* l,
                     i32  ansa,
                 Piscina* piscina)
{
    LineaTabulae* linea;

    linea         = (LineaTabulae*)xar_addere(l);
    linea->locus  = constitutio_locus(tabula, ansa, piscina);
    linea->ansa   = ansa;
}

chorda
constitutio_tabulam_scribere (
    constans Constitutio* tabula,
                 Piscina* piscina)
{
    ChordaAedificator* a;
         LineaTabulae* linea;
           Declaratum* d;
             Recordum* r;
                  Xar* l;
                  i32  i;
                  i32  k;

    l = xar_creare(piscina, (i32)magnitudo(LineaTabulae));
    per (i = ZEPHYRUM; i < xar_numerus(tabula->declarata); i++)
    {
        d = (Declaratum*)xar_obtinere(tabula->declarata, i);
        si (d->vigens)
        {
            _lineam_addere(tabula, l, d->cella, piscina);
        }
    }
    per (i = ZEPHYRUM; i < xar_numerus(tabula->recorda); i++)
    {
        r = (Recordum*)xar_obtinere(tabula->recorda, i);
        per (k = ZEPHYRUM; tabula->soluta[r->cella].numerus
            && k <= r->genus->camporum; k++)
        {
            _lineam_addere(tabula, l, r->cella + k, piscina);
        }
    }
    xar_ordinare(l, _per_chordam_primam);
    a = chorda_aedificator_creare(piscina, IV * M);
    per (i = ZEPHYRUM; i < xar_numerus(l); i++)
    {
        linea = (LineaTabulae*)xar_obtinere(l, i);
        (vacuum)chorda_aedificator_appendere_chorda(a, linea->locus);
        (vacuum)chorda_aedificator_appendere_literis(a, " = ");
        (vacuum)chorda_aedificator_appendere_chorda(a,
            constitutio_valorem_scribere(&tabula->soluta[linea->ansa],
            piscina));
        (vacuum)chorda_aedificator_appendere_character(a, '\n');
    }
    redde chorda_aedificator_finire(a);
}

b32
constitutio_probare (
    constans Constitutio* tabula,
        ConstitutioCausa* causa)
{
    ConstitutioValor  v;
             Stratum* s;
               Nexus* n;
             Piscina* piscina;
                 i64  digestum[IV];
                 i32  i;
                 i32  nexuum;
                 b32  sanum;

    per (i = ZEPHYRUM; i < tabula->cellarum; i++)
    {
        v = _valor_infra(tabula, i, ORDO_OMNES);
        si (   tabula->cellae[i].sordida
            || !constitutio_valores_aequales(&v, &tabula->soluta[i]))
        {
            piscina = piscina_generare_dynamicum("constitutio_probare",
                M);
            (vacuum)_recusare(causa, "tabula corrupta: %",
                constitutio_locus(tabula, i, piscina), _vacua());
            piscina_destruere(piscina);
            redde FALSUM;
        }
    }
    nexuum  = ZEPHYRUM;
    sanum   = VERUM;
    per (i = ZEPHYRUM; i < xar_numerus(tabula->strata); i++)
    {
        s = (Stratum*)xar_obtinere(tabula->strata, i);
        memset(digestum, ZEPHYRUM, magnitudo(digestum));
        per (n = s->primus; n; n = n->strati_proximus)
        {
            nexuum++;
            sanum = sanum && _nexus(tabula, n->cella, s) == n;
            si (_digeritur(s))
            {
                _nexum_digerere(tabula, n, digestum, VERUM);
            }
        }
        sanum = sanum && memcmp(digestum, s->digestum,
            magnitudo(digestum)) == ZEPHYRUM;
    }
    si (!sanum || nexuum != tabula->nexuum)
    {
        redde _recusare(causa, "strata corrupta", _vacua(), _vacua());
    }
    redde VERUM;
}

ConstitutioCensus
constitutio_census (
    constans Constitutio* tabula)
{
    ConstitutioCensus c;

    c.valores     = xar_numerus(tabula->declarata);
    c.genera      = xar_numerus(tabula->genera);
    c.recorda     = xar_numerus(tabula->recorda);
    c.nexus       = tabula->nexuum;
    c.solutiones  = tabula->solutiones;
    redde c;
}

b32
constitutio_describere (
    constans Constitutio* tabula,
                     i32  ansa,
   ConstitutioDescriptio* exitus)
{
    constans Declaratum* d;

    si (ansa == ZEPHYRUM || ansa >= tabula->cellarum)
    {
        redde FALSUM;
    }
    d                   = tabula->cellae[ansa].declaratum;
    exitus->titulus     = d->titulus;
    exitus->descriptio  = d->descriptio;
    exitus->possessor     = d->possessor ? d->possessor->titulus
        : _vacua();
    exitus->forma         = d->forma;
    exitus->praestitutum  = d->praestitutum;
    exitus->versio        = d->versio;
    exitus->progreditur   = d->progreditur;
    redde VERUM;
}


/* ==================================================
 * Nuntii
 * ================================================== */

b32
constitutio_mutatio_proxima (
           Constitutio* tabula,
    ConstitutioMutatio* mutatio)
{
    Cella* c;
      i32  cella;

    si (tabula->nuntius_proximus >= xar_numerus(tabula->nuntii))
    {
        xar_vacare(tabula->nuntii);
        tabula->nuntius_proximus = ZEPHYRUM;
        redde FALSUM;
    }
    cella = *(i32*)xar_obtinere(tabula->nuntii,
        tabula->nuntius_proximus);
    tabula->nuntius_proximus++;
    c                  = &tabula->cellae[cella];
    c->nuntiata        = FALSUM;
    mutatio->ansa      = cella;
    mutatio->recordum  = ZEPHYRUM;
    mutatio->campus    = ZEPHYRUM;
    mutatio->genus     = CONSTITUTIO_VALOR_MUTATUS;
    si (c->recordum)
    {
        mutatio->recordum  = c->recordum->index;
        mutatio->campus    = cella - c->recordum->cella;
        mutatio->genus     = CONSTITUTIO_CAMPUS_MUTATUS;
        si (mutatio->campus == ZEPHYRUM)
        {
            mutatio->genus = tabula->soluta[cella].numerus
                ? CONSTITUTIO_RECORDUM_NATUM
                : CONSTITUTIO_RECORDUM_MORTUUM;
        }
    }
    redde VERUM;
}

i32
constitutio_revisio (
    constans Constitutio* tabula)
{
    redde tabula->revisio;
}

i32
constitutio_revisio_ansae (
    constans Constitutio* tabula,
                     i32  ansa)
{
    redde ansa < tabula->cellarum ? tabula->cellae[ansa].revisio
        : ZEPHYRUM;
}


/* ==================================================
 * Ligamina
 * ================================================== */

interior memoriae_index
_mensura_loci (
    ConstitutioGenus genus)
{
    commutatio (genus)
    {
        casus CONSTITUTIO_VERITAS:
            redde magnitudo(b32);
        casus CONSTITUTIO_NUMERUS:
        casus CONSTITUTIO_FIXUS:
        casus CONSTITUTIO_ELECTIO:
            redde magnitudo(s32);
        casus CONSTITUTIO_FRACTUS:
            redde magnitudo(f32);
        casus CONSTITUTIO_TEXTUS:
        casus CONSTITUTIO_REFERENTIA:
            redde magnitudo(chorda);
        casus CONSTITUTIO_NULLUM:
        ordinarius:
            redde ZEPHYRUM;
    }
}

b32
constitutio_ligare (
         Constitutio* tabula,
                 i32  ansa,
              vacuum* locus,
      memoriae_index  mensura,
    ConstitutioCausa* causa)
{
    ConstitutioGenus  genus;
             Ligamen* l;

    si (ansa == ZEPHYRUM || ansa >= tabula->cellarum || !locus)
    {
        redde _recusare(causa, "ansa aut locus malus", _vacua(),
            _vacua());
    }
    genus = tabula->cellae[ansa].declaratum->forma.genus;
    si (_mensura_loci(genus) != mensura)
    {
        redde _recusare(causa, "%: locus generi % non congruit",
            tabula->cellae[ansa].declaratum->titulus,
            _litterae(constitutio_genus_titulus(genus)));
    }
    si (tabula->cellae[ansa].ligamen == ZEPHYRUM)
    {
        (vacuum)xar_addere(tabula->ligamina);
        tabula->cellae[ansa].ligamen = xar_numerus(tabula->ligamina);
    }
    l = (Ligamen*)xar_obtinere(tabula->ligamina,
        tabula->cellae[ansa].ligamen - I);
    l->cella     = ansa;
    l->locus     = locus;
    l->revisio   = ZEPHYRUM;
    l->scriptum  = FALSUM;
    redde VERUM;
}

interior Ligamen*
_ligamen (
    constans Constitutio* tabula,
                     i32  ansa)
{
    si (   ansa                         >= tabula->cellarum
        || tabula->cellae[ansa].ligamen == ZEPHYRUM)
    {
        redde NIHIL;
    }
    redde (Ligamen*)xar_obtinere(tabula->ligamina,
        tabula->cellae[ansa].ligamen - I);
}

vacuum
constitutio_ligamen_solvere (
    Constitutio* tabula,
            i32  ansa)
{
    Ligamen* l;

    l = _ligamen(tabula, ansa);
    si (l)
    {
        l->locus = NIHIL;
    }
}

b32
constitutio_ligatum_legere (
    constans Constitutio* tabula,
                     i32  ansa,
        ConstitutioValor* exitus)
{
    Ligamen* l;
        i32  k;

    l = _ligamen(tabula, ansa);
    si (!l || !l->locus)
    {
        redde FALSUM;
    }
    *exitus        = constitutio_valor_nullus();
    exitus->genus  = tabula->cellae[ansa].declaratum->forma.genus;
    commutatio (exitus->genus)
    {
        casus CONSTITUTIO_VERITAS:
            exitus->numerus = *(b32*)l->locus ? I : ZEPHYRUM;
            frange;
        casus CONSTITUTIO_FRACTUS:
            exitus->fractus = *(f32*)l->locus;
            frange;
        casus CONSTITUTIO_TEXTUS:
        casus CONSTITUTIO_REFERENTIA:
            exitus->textus = *(chorda*)l->locus;
            frange;
        casus CONSTITUTIO_ELECTIO:
            exitus->numerus  = *(s32*)l->locus;
            k                = (i32)exitus->numerus;
            si (k < tabula->cellae[ansa].declaratum->forma.optionum)
            {
                exitus->textus = tabula->cellae[ansa].declaratum
                    ->forma.optiones[k];
            }
            frange;
        casus CONSTITUTIO_NUMERUS:
        casus CONSTITUTIO_FIXUS:
        casus CONSTITUTIO_NULLUM:
        ordinarius:
            exitus->numerus = *(s32*)l->locus;
            frange;
    }
    redde VERUM;
}

i32
constitutio_ligata_scribere (
    Constitutio* tabula,
            b32  omnia)
{
    constans ConstitutioValor* v;
                      Ligamen* l;
                          i32  i;
                          i32  n;

    n = ZEPHYRUM;
    per (i = ZEPHYRUM; i < xar_numerus(tabula->ligamina); i++)
    {
        l = (Ligamen*)xar_obtinere(tabula->ligamina, i);
        si (   !l->locus || (!omnia && l->scriptum
                && l->revisio == tabula->cellae[l->cella].revisio))
        {
            perge;
        }
        v = &tabula->soluta[l->cella];
        commutatio (v->genus)
        {
            casus CONSTITUTIO_VERITAS:
                *(b32*)l->locus = v->numerus ? VERUM : FALSUM;
                frange;
            casus CONSTITUTIO_FRACTUS:
                *(f32*)l->locus = v->fractus;
                frange;
            casus CONSTITUTIO_TEXTUS:
            casus CONSTITUTIO_REFERENTIA:
                *(chorda*)l->locus = v->textus;
                frange;
            casus CONSTITUTIO_NUMERUS:
            casus CONSTITUTIO_FIXUS:
            casus CONSTITUTIO_ELECTIO:
            casus CONSTITUTIO_NULLUM:
            ordinarius:
                *(s32*)l->locus = v->numerus;
                frange;
        }
        l->revisio   = tabula->cellae[l->cella].revisio;
        l->scriptum  = VERUM;
        n++;
    }
    redde n;
}


/* ==================================================
 * Pro actis
 * ================================================== */

b32
constitutio_scriptorem_ponere (
            Constitutio* tabula,
                    i32  stratum,
    ConstitutioScriptor  scriptor,
                 vacuum* ctx)
{
    si (   (stratum != CONSTITUTIO_MANUS
            && stratum != CONSTITUTIO_PROGRESSUS)
        || (scriptor && tabula->scriptores[stratum].functio))
    {
        redde FALSUM;
    }
    tabula->scriptores[stratum].functio  = scriptor;
    tabula->scriptores[stratum].ctx      = ctx;
    redde VERUM;
}

b32
constitutio_proicere (
                     Constitutio* tabula,
                             i32  stratum,
    constans ConstitutioOperatio* operatio,
                ConstitutioCausa* causa)
{
    ConstitutioOperatio op;
                    b32 factum;

    si (   stratum != CONSTITUTIO_MANUS
        && stratum != CONSTITUTIO_PROGRESSUS)
    {
        redde _recusare(causa, "stratum editionum non est", _vacua(),
            _vacua());
    }
    op = *operatio;
    constitutio_fasciculum_incipere(tabula);
    factum = _operari(tabula, _stratum(tabula, stratum), &op,
        MODUS_LAXUS, causa);
    constitutio_fasciculum_finire(tabula);
    redde factum;
}

vacuum
constitutio_proiectionem_vacare (
    Constitutio* tabula,
            i32  stratum)
{
    i32 i;

    si (   stratum != CONSTITUTIO_MANUS
        && stratum != CONSTITUTIO_PROGRESSUS)
    {
        redde;
    }
    constitutio_fasciculum_incipere(tabula);
    _strati_nexus_tollere(tabula, _stratum(tabula, stratum));
    si (stratum == CONSTITUTIO_MANUS)
    {
        per (i = ZEPHYRUM; i < xar_numerus(tabula->possessores); i++)
        {
            Possessor* p;

            p = (Possessor*)xar_obtinere(tabula->possessores, i);
            si (p->est_additamentum)
            {
                p->volitum = FALSUM;
            }
        }
        tabula->ordinatio = xar_creare(tabula->piscina,
            (i32)magnitudo(Possessor*));
        _additamenta_renovare(tabula);
    }
    constitutio_fasciculum_finire(tabula);
}

Xar*
constitutio_stratum_enumerare (
    constans Constitutio* tabula,
                     i32  stratum,
                 Piscina* piscina)
{
    ConstitutioOperatio* op;
      ChordaAedificator* a;
         constans Cella* c;
              Possessor* p;
                Stratum* s;
                  Nexus* n;
                    Xar* l;
                    i32  i;

    l = xar_creare(piscina, (i32)magnitudo(ConstitutioOperatio));
    s = _stratum(tabula, stratum);
    si (!s)
    {
        redde l;
    }
    per (n = s->primus; n; n = n->strati_proximus)
    {
        c   = &tabula->cellae[n->cella];
        op  = (ConstitutioOperatio*)xar_addere(l);
        si (c->recordum)
        {
            *op = _operatio(CONSTITUTIO_CAMPUM_PONERE,
                c->recordum->genus->titulus, c->recordum->id,
                c->declaratum->titulus);
            si (n->cella == c->recordum->cella)
            {
                op->genus = n->valor.numerus
                    ? CONSTITUTIO_RECORDUM_ADDERE
                    : CONSTITUTIO_RECORDUM_REMOVERE;
                perge;
            }
        }
        alioquin
        {
            *op = _operatio(CONSTITUTIO_PONERE,
                c->declaratum->titulus, _vacua(), _vacua());
        }
        op->valor        = n->valor;
        op->versio       = c->declaratum->versio;
        op->habet_prius  = n->habet_infra;
        op->infra        = n->infra;
        op->prius        = n->infra;
    }
    si (s->genus != CONSTITUTIO_STRATUM_MANUS)
    {
        redde l;
    }
    per (i = ZEPHYRUM; i < xar_numerus(tabula->possessores); i++)
    {
        p = (Possessor*)xar_obtinere(tabula->possessores, i);
        si (p->est_additamentum && p->volitum)
        {
            op   = (ConstitutioOperatio*)xar_addere(l);
            *op  = _operatio(CONSTITUTIO_ACTIVARE, p->titulus,
                _vacua(), _vacua());
        }
    }
    si (xar_numerus(tabula->ordinatio) > ZEPHYRUM)
    {
        a = chorda_aedificator_creare(piscina, CXXVIII);
        per (i = ZEPHYRUM; i < xar_numerus(tabula->ordinatio); i++)
        {
            si (i > ZEPHYRUM)
            {
                (vacuum)chorda_aedificator_appendere_character(a, ' ');
            }
            (vacuum)chorda_aedificator_appendere_chorda(a,
                (*(Possessor**)xar_obtinere(tabula->ordinatio,
                i))->titulus);
        }
        op   = (ConstitutioOperatio*)xar_addere(l);
        *op  = _operatio(CONSTITUTIO_ORDINARE,
            chorda_aedificator_finire(a), _vacua(), _vacua());
    }
    redde l;
}

Sigillum
constitutio_sigillum_strati (
    constans Constitutio* tabula,
                     i32  stratum)
{
    SigillumContextus  sc;
            Possessor* p;
              Stratum* s;
                  i64  digestum[IV];
                  i32  i;

    memset(digestum, ZEPHYRUM, magnitudo(digestum));
    s = _stratum(tabula, stratum);
    si (s)
    {
        memcpy(digestum, s->digestum, magnitudo(digestum));
    }
    /* electiones additamentorum paucae sunt: per vicem friantur */
    per (i = ZEPHYRUM; s && s->genus == CONSTITUTIO_STRATUM_MANUS
        && i < xar_numerus(tabula->possessores); i++)
    {
        p = (Possessor*)xar_obtinere(tabula->possessores, i);
        si (p->est_additamentum && p->volitum)
        {
            sigillum_incipere(&sc);
            _friare_chordam(&sc, _litterae("volitum"));
            _friare_chordam(&sc, p->titulus);
            _digestum_mutare(digestum, &sc, VERUM);
        }
    }
    per (i = ZEPHYRUM; s && s->genus == CONSTITUTIO_STRATUM_MANUS
        && i < xar_numerus(tabula->ordinatio); i++)
    {
        p = *(Possessor**)xar_obtinere(tabula->ordinatio, i);
        sigillum_incipere(&sc);
        _friare_chordam(&sc, _litterae("ordo"));
        _friare_i32(&sc, i);
        _friare_chordam(&sc, p->titulus);
        _digestum_mutare(digestum, &sc, VERUM);
    }
    redde _digestum_sigillare(digestum);
}

interior vacuum
_declaratum_digerere (
    constans Declaratum* d,
                 chorda  genus,
                    i64  digestum[IV])
{
    SigillumContextus sc;
                  i32 i;

    sigillum_incipere(&sc);
    _friare_chordam(&sc, genus);
    _friare_chordam(&sc, d->titulus);
    _friare_i32(&sc, d->versio);
    _friare_i32(&sc, d->progreditur ? I : ZEPHYRUM);
    _friare_i32(&sc, (i32)d->forma.genus);
    _friare_i32(&sc, d->forma.habet_minimum ? I : ZEPHYRUM);
    _friare_i32(&sc, d->forma.habet_maximum ? I : ZEPHYRUM);
    si (d->forma.habet_minimum)
    {
        _friare_valorem(&sc, &d->forma.minimum);
    }
    si (d->forma.habet_maximum)
    {
        _friare_valorem(&sc, &d->forma.maximum);
    }
    per (i = ZEPHYRUM; i < d->forma.optionum; i++)
    {
        _friare_chordam(&sc, d->forma.optiones[i]);
    }
    per (i = ZEPHYRUM; i < xar_numerus(d->veteres); i++)
    {
        _friare_chordam(&sc, *(chorda*)xar_obtinere(d->veteres, i));
    }
    _friare_i32(&sc, d->renovationes ? xar_numerus(d->renovationes)
        : ZEPHYRUM);
    _digestum_mutare(digestum, &sc, VERUM);
}

Sigillum
constitutio_sigillum_declarationum (
    constans Constitutio* tabula)
{
    SigillumContextus  sc;
           Declaratum* d;
            Possessor* p;
                Genus* g;
                  i64  digestum[IV];
                  i32  i;
                  i32  k;

    memset(digestum, ZEPHYRUM, magnitudo(digestum));
    per (i = ZEPHYRUM; i < xar_numerus(tabula->declarata); i++)
    {
        d = (Declaratum*)xar_obtinere(tabula->declarata, i);
        si (d->vigens)
        {
            _declaratum_digerere(d, _vacua(), digestum);
        }
    }
    per (i = ZEPHYRUM; i < xar_numerus(tabula->genera); i++)
    {
        g = (Genus*)xar_obtinere(tabula->genera, i);
        si (!g->vigens)
        {
            perge;
        }
        sigillum_incipere(&sc);
        _friare_chordam(&sc, g->titulus);
        _friare_i32(&sc, g->progreditur ? I : ZEPHYRUM);
        per (k = ZEPHYRUM; k < xar_numerus(g->veteres); k++)
        {
            _friare_chordam(&sc, *(chorda*)xar_obtinere(g->veteres,
                k));
        }
        _digestum_mutare(digestum, &sc, VERUM);
        per (k = I; k <= g->camporum; k++)
        {
            _declaratum_digerere(g->campi[k], g->titulus, digestum);
        }
    }
    per (i = ZEPHYRUM; i < xar_numerus(tabula->possessores); i++)
    {
        p = (Possessor*)xar_obtinere(tabula->possessores, i);
        si (p->adest)
        {
            sigillum_incipere(&sc);
            _friare_chordam(&sc, p->titulus);
            _friare_i32(&sc, p->est_additamentum ? I : ZEPHYRUM);
            _digestum_mutare(digestum, &sc, VERUM);
        }
    }
    redde _digestum_sigillare(digestum);
}
