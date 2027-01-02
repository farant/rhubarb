/* memoriale.c - vide memoriale.h */

#include "memoriale.h"
#include "iter_directoria.h"
#include "chorda.h"
#include "fenestra_tempus.h"
#include "filum.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PARTIS_CAPACITAS  (MXXIV * MXXIV)
#define PARTIS_TRADENDAE  (XXXII * MXXIV)
#define TRADENDI_MS       M
#define LINEA_MAXIMA      M
#define SIGNORUM_CAPACITAS  (IV * MXXIV)
#define VALOR_MAXIMUS     CXXVIII
#define TITULI_MENSURA    XLVIII
#define CURSUS_MAXIMI     DXII      /* in directorio simul spectati */
#define CURSUS_TITULUS    XCVI

/* genera titulorum: idem titulus in genere altero alius est */
nomen enumeratio {
    TITULUS_MENSURAE = ZEPHYRUM,
    TITULUS_SPATII,
    TITULUS_MOMENTI,
    TITULUS_OPERIS
} TitulusGenus;

nomen structura {
    TitulusGenus genus;
       character textus[TITULI_MENSURA];
             b32 apertum;         /* spatii */
} Titulus;

nomen structura {
    character titulus[TITULI_MENSURA];
    character valor[VALOR_MAXIMUS];
} Res;

nomen structura {
     i8* octeti;
    i32  numerus;
} Pars;

/* quid operarius accipit: scriptores dum opus vivit eius solius sunt */
nomen structura {
    FilumScriptor* acta;
      constans i8* octeti;
              i32  numerus;
    FilumScriptor* signa;
      constans i8* signorum;
              i32  signorum_numerus;
} ScripturaIngressus;

structura Memoriale {
          character  ludus[XXXII];
          character  sedes[MEMORIALIS_VIA];
                i32  servanda;
                i32  octeti_omnium;
                i32  octeti_cursus;
           Opifices* opifices;
    OpificisTessera  tessera;
    /* duae partes: una impletur, altera scribitur */
           Pars  partes[II];
            i32  praesens;
             i8* signa[II];
            i32  signorum[II];      /* octeti */
    /* cursus */
         Piscina* piscina_cursus;
       character  via[MEMORIALIS_VIA];
   FilumScriptor* acta;
   FilumScriptor* scriptor_signorum;
             s64  ms;
             s64  ms_traditum;
             s64  ms_quadri;         /* linea 'q' ultima; -1: nulla */
             i32  gradus;
         Titulus  tituli[MEMORIALIS_TITULI];
             i32  titulorum;
             Res  res[MEMORIALIS_TITULI];
             i32  rerum;
             i32  amissae_notandae;
MemorialisNumeri  numeri;
};


/* ==================================================
 * Discus: in filo operarii
 * ================================================== */

/* EXCEPTIO regulae opificum "filum in opere ne tangatur": scriptores
 * iam aperti sunt, lectiones (processus totius) solum in aperiendo
 * notantur, et dominus scriptores non tangit dum opus vivit */
interior vacuum*
_scripturae_opus (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans ScripturaIngressus* s
        = (constans ScripturaIngressus*)ingressus;
    b32* bene = (b32*)piscina_allocare(piscina, magnitudo(b32));

    (vacuum)contextus;
    si (!bene)
    {
        redde NIHIL;
    }
    *bene = filum_scriptor_octetos_scribere(s->acta, s->octeti,
                s->numerus)
        && filum_scriptor_sync(s->acta);
    si (s->signorum_numerus > ZEPHYRUM)
    {
        *bene = filum_scriptor_octetos_scribere(s->signa, s->signorum,
                    s->signorum_numerus)
            && filum_scriptor_sync(s->signa) && *bene;
    }
    redde bene;
}

/* opus finitum metere. VERUM: operarius liber est */
interior b32
_scripturam_metere (
    Memoriale* m)
{
    Piscina* piscina  = NIHIL;
     vacuum* exitus   = NIHIL;

    si (m->tessera == ZEPHYRUM)
    {
        redde VERUM;
    }
    si (!opifices_metere(m->opifices, m->tessera, &exitus, &piscina))
    {
        redde FALSUM;
    }
    si (!exitus || !*(b32*)exitus)
    {
        m->numeri.fractum = VERUM;
    }
    si (piscina)
    {
        piscina_destruere(piscina);
    }
    m->tessera = ZEPHYRUM;
    redde VERUM;
}

/* pars praesens operario traditur, altera vacua impletur */
interior vacuum
_partem_tradere (
    Memoriale* m)
{
    ScripturaIngressus s;
                   i32 k = m->praesens;

    si (m->partes[k].numerus == ZEPHYRUM && m->signorum[k] == ZEPHYRUM)
    {
        redde;
    }
    memset(&s, ZEPHYRUM, magnitudo(s));
    s.acta              = m->acta;
    s.octeti            = m->partes[k].octeti;
    s.numerus           = m->partes[k].numerus;
    s.signa             = m->scriptor_signorum;
    s.signorum          = m->signa[k];
    s.signorum_numerus  = m->signorum[k];
    m->tessera = opifices_mittere(m->opifices, _scripturae_opus, &s,
        magnitudo(s), MXXIV);
    si (m->tessera == ZEPHYRUM)
    {
        redde;      /* memoria deest: pars manet, postea iterum */
    }
    m->praesens               = I - k;
    m->partes[I - k].numerus  = ZEPHYRUM;
    m->signorum[I - k]        = ZEPHYRUM;
    m->ms_traditum            = m->ms;
}


/* ==================================================
 * Lineae
 * ================================================== */

/* @textus cum '\n' suo, totus aut nihil */
interior vacuum
_octetos_addere (
              Memoriale* m,
     constans character* textus,
                    i32  n)
{
    Pars* p = &m->partes[m->praesens];

    si (m->numeri.plenum)
    {
        redde;
    }
    si (m->numeri.octeti + n > m->octeti_cursus)
    {
        /* linea ultima locum suum semper habet (capacitas partis) */
        m->numeri.plenum = VERUM;
        redde;
    }
    si (p->numerus + n + C > PARTIS_CAPACITAS)
    {
        m->numeri.amissae++;
        m->amissae_notandae++;
        redde;
    }
    si (m->amissae_notandae > ZEPHYRUM)
    {
        character monitum[XXXII];
              i32 k;

        k = (i32)sprintf(monitum, "a %u\n",
            (insignatus integer)m->amissae_notandae);
        memcpy(p->octeti + p->numerus, monitum, (memoriae_index)k);
        p->numerus           += k;
        m->numeri.octeti     += k;
        m->amissae_notandae  = ZEPHYRUM;
    }
    memcpy(p->octeti + p->numerus, textus, (memoriae_index)n);
    p->numerus        += n;
    m->numeri.octeti  += n;
    m->numeri.lineae++;
}

/* LINEA in via calida: sprintf hic decies tardior esset */
nomen structura {
    character textus[LINEA_MAXIMA];
          i32 n;
} Linea;

interior vacuum
_lineam_incipere (
        Linea* l,
    character  littera)
{
    l->textus[ZEPHYRUM]  = littera;
    l->n                 = I;
}

interior vacuum
_numerum_ponere (
    Linea* l,
      s64  valor)
{
    character cifrae[XXIV];
          i64 v = valor < ZEPHYRUM ? (i64)ZEPHYRUM - (i64)valor
              : (i64)valor;
          i32 k = ZEPHYRUM;

    si (l->n + XXVI > LINEA_MAXIMA)
    {
        redde;
    }
    l->textus[l->n++] = ' ';
    si (valor < ZEPHYRUM)
    {
        l->textus[l->n++] = '-';
    }
    fac
    {
        cifrae[k++]  = (character)('0' + (integer)(v % X));
        v            /= X;
    } dum (v > ZEPHYRUM);
    dum (k > ZEPHYRUM)
    {
        l->textus[l->n++] = cifrae[--k];
    }
}

/* textus alienus: lineam frangere non potest, et deciditur */
interior vacuum
_textum_ponere (
                 Linea* l,
    constans character* textus)
{
    i32 k;

    si (l->n + II > LINEA_MAXIMA)
    {
        redde;
    }
    l->textus[l->n++] = ' ';
    per (k = ZEPHYRUM; textus && textus[k]
         && l->n + I < LINEA_MAXIMA; k++)
    {
        character z = textus[k];

        l->textus[l->n++] = (insignatus character)z < XXXII ? ' ' : z;
    }
}

interior vacuum
_lineam_finire (
    Memoriale* m,
        Linea* l)
{
    si (l->n >= LINEA_MAXIMA)
    {
        l->n = LINEA_MAXIMA - I;
    }
    l->textus[l->n++] = '\n';
    _octetos_addere(m, l->textus, l->n);
}

interior vacuum
_titulum_copiare (
             character* locus,
    constans character* textus)
{
    strncpy(locus, textus ? textus : "", TITULI_MENSURA - I);
    locus[TITULI_MENSURA - I] = '\0';
}

/* numerus tituli, primo usu scriptus. MEMORIALIS_TITULI: tabula plena */
interior i32
_titulus (
             Memoriale* m,
          TitulusGenus  genus,
    constans character* textus)
{
    character brevis_textus[TITULI_MENSURA];
        Linea l;
          i32 k;

    _titulum_copiare(brevis_textus, textus);
    per (k = ZEPHYRUM; k < m->titulorum; k++)
    {
        si (   m->tituli[k].genus                         == genus
            && strcmp(m->tituli[k].textus, brevis_textus) == ZEPHYRUM)
        {
            redde k;
        }
    }
    si (k >= MEMORIALIS_TITULI)
    {
        redde k;
    }
    m->tituli[k].genus    = genus;
    m->tituli[k].apertum  = FALSUM;
    strcpy(m->tituli[k].textus, brevis_textus);
    m->titulorum++;
    _lineam_incipere(&l, 't');
    _numerum_ponere(&l, (s64)k);
    _textum_ponere(&l, brevis_textus);
    _lineam_finire(m, &l);
    redde k;
}


/* ==================================================
 * Cursus veteres
 * ================================================== */

nomen structura {
    character titulus[CURSUS_TITULUS];
          i32 octeti;
          b32 signatus_est;
} CursusVetus;

interior integer
_veteres_conferre (
    constans vacuum* a,
    constans vacuum* b)
{
    /* novissimus primus: dies in titulo est */
    redde strcmp(((constans CursusVetus*)b)->titulus,
        ((constans CursusVetus*)a)->titulus);
}

/* "memoriale-AAAAMMDD-HHMMSS-...": forma nostra sola */
interior b32
_titulus_noster (
    chorda t)
{
    hic_manens constans character FORMA[]
        = "memoriale-00000000-000000-";
    i32 k;

    si (   t.mensura < (i32)magnitudo(FORMA)
        || t.mensura >= CURSUS_TITULUS)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; FORMA[k]; k++)
    {
        character z = (character)t.datum[k];

        si (FORMA[k] == '0' ? (z < '0' || z > '9') : z != FORMA[k])
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* non signati ultra numerum aut octetos delentur, vetustissimi primi.
 * Unus locus novo relinquitur */
interior vacuum
_veteres_delere (
    Memoriale* m)
{
                 Piscina* piscina = piscina_generare_dynamicum(
                     "memorialia vetera", CXXVIII * MXXIV);
     DirectoriumIterator* iterator;
    DirectoriumIntroitus* introitus;
             CursusVetus* veteres;
               character  via[MEMORIALIS_VIA * II];
                     i32  numerus  = ZEPHYRUM;
                     i32  servati  = I;
                     i32  summa    = ZEPHYRUM;
                     i32  k;

    si (!piscina)
    {
        redde;
    }
    veteres = (CursusVetus*)piscina_allocare_ordinatum(piscina,
        CURSUS_MAXIMI * magnitudo(CursusVetus), VIII);
    iterator = veteres ? directorium_iterator_aperire(m->sedes, piscina)
        : NIHIL;
    dum (   iterator && numerus < CURSUS_MAXIMI
         && (introitus = directorium_iterator_proximum(iterator)))
    {
        si (   introitus->genus == INTROITUS_DIRECTORIUM
            && _titulus_noster(introitus->titulus))
        {
            CursusVetus* v = &veteres[numerus++];

            memcpy(v->titulus, introitus->titulus.datum,
                (memoriae_index)introitus->titulus.mensura);
            v->titulus[introitus->titulus.mensura] = '\0';
        }
    }
    si (iterator)
    {
        directorium_iterator_claudere(iterator);
    }
    si (veteres)
    {
        qsort(veteres, (memoriae_index)numerus, magnitudo(CursusVetus),
            _veteres_conferre);
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        sprintf(via, "%s/%s/signa.txt", m->sedes, veteres[k].titulus);
        si (filum_mensura(via) > ZEPHYRUM)
        {
            perge;      /* signatus: nec numeratur nec deletur */
        }
        sprintf(via, "%s/%s/acta.txt", m->sedes, veteres[k].titulus);
        veteres[k].octeti = (i32)filum_mensura(via);
        sprintf(via, "%s/%s/servatum.volumen", m->sedes,
            veteres[k].titulus);
        veteres[k].octeti += (i32)filum_mensura(via);
        si (   servati < m->servanda
            && veteres[k].octeti <= m->octeti_omnium - summa)
        {
            servati++;
            summa += veteres[k].octeti;
            perge;
        }
        sprintf(via, "%s/%s", m->sedes, veteres[k].titulus);
        (vacuum)filum_arborem_delere(via);
    }
    piscina_destruere(piscina);
}


/* ==================================================
 * Vita
 * ================================================== */

Memoriale*
memoriale_creare (
    constans MemorialisOptiones* optiones,
                        Piscina* piscina)
{
    Memoriale* m;
          i32  k;

    si (   !optiones || !piscina || !optiones->directorium
        || !optiones->directorium[ZEPHYRUM]
        || strlen(optiones->directorium) > CCCL
        || !filum_directorium_creare_cum_parentibus(
               optiones->directorium))
    {
        redde NIHIL;
    }
    m = (Memoriale*)piscina_allocare_ordinatum(piscina,
        magnitudo(Memoriale), VIII);
    si (!m)
    {
        redde NIHIL;
    }
    memset(m, ZEPHYRUM, magnitudo(*m));
    strcpy(m->sedes, optiones->directorium);
    per (k = ZEPHYRUM; optiones->ludus && optiones->ludus[k]
         && k < XXIV; k++)
    {
        character z = optiones->ludus[k];

        m->ludus[k] = (z >= 'a' && z <= 'z') || (z >= '0' && z <= '9')
            ? z : '_';
    }
    si (k == ZEPHYRUM)
    {
        strcpy(m->ludus, "ludus");
    }
    m->servanda = optiones->servanda > ZEPHYRUM ? optiones->servanda
        : MEMORIALIA_SERVATA;
    m->octeti_omnium = optiones->octeti_omnium > ZEPHYRUM
        ? optiones->octeti_omnium : MEMORIALIUM_OCTETI_MAXIMI;
    m->octeti_cursus = optiones->octeti_cursus > ZEPHYRUM
        ? optiones->octeti_cursus : MEMORIALIS_OCTETI_MAXIMI;
    per (k = ZEPHYRUM; k < II; k++)
    {
        m->partes[k].octeti = (i8*)piscina_allocare(piscina,
            PARTIS_CAPACITAS);
        m->signa[k] = (i8*)piscina_allocare(piscina,
            SIGNORUM_CAPACITAS);
        si (!m->partes[k].octeti || !m->signa[k])
        {
            redde NIHIL;
        }
        /* paginae nunc tanguntur, non in quadris */
        memset(m->partes[k].octeti, ZEPHYRUM, PARTIS_CAPACITAS);
    }
    m->opifices = opifices_creare(I, piscina);
    redde m->opifices ? m : NIHIL;
}

vacuum
memoriale_destruere (
    Memoriale* m)
{
    si (m)
    {
        memoriale_finire(m);
        opifices_destruere(m->opifices);
        m->opifices = NIHIL;
    }
}

/* servatum, et diarium eius si adest, iuxta acta */
interior constans character*
_servatum_transcribere (
             Memoriale* m,
    constans character* via_servati)
{
    hic_manens constans character* constans COMITES[II] = {
        "-wal", "-journal" };
    character fons[MEMORIALIS_VIA * II];
    character meta[MEMORIALIS_VIA * II];
          i32 k;

    si (   !via_servati || strlen(via_servati) >= MEMORIALIS_VIA
        || !filum_existit(via_servati))
    {
        redde "nullum";
    }
    sprintf(meta, "%s/servatum.volumen", m->via);
    si (!filum_copiare(via_servati, meta))
    {
        redde "transcribi non potuit";
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        sprintf(fons, "%s%s", via_servati, COMITES[k]);
        si (filum_mensura(fons) > ZEPHYRUM)
        {
            sprintf(meta, "%s/servatum.volumen%s", m->via, COMITES[k]);
            si (!filum_copiare(fons, meta))
            {
                redde "transcribi non potuit";
            }
        }
    }
    redde "servatum.volumen";
}

b32
memoriale_incipere (
             Memoriale* m,
    constans character* via_servati)
{
                   time_t nunc = time(NIHIL);
    constans structura tm* hora;
                character dies[XXXII];
                character linea[CXXVIII];
                character via[MEMORIALIS_VIA * II];
                      i32 pulsus;
                      i32 k;

    si (!m)
    {
        redde FALSUM;
    }
    memoriale_finire(m);
    _veteres_delere(m);
    hora = localtime(&nunc);
    si (   !hora || strftime(dies, magnitudo(dies), "%Y%m%d-%H%M%S",
        hora) == ZEPHYRUM)
    {
        redde FALSUM;
    }
    /* pulsus infimi cursus eiusdem secundae separant */
    pulsus = (i32)(fenestra_tempus_obtinere_pulsus() & 0xFFFFu);
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        sprintf(m->via, "%s/memoriale-%s-%s-%04x", m->sedes, dies,
            m->ludus, (insignatus integer)((pulsus + k) & 0xFFFFu));
        si (!filum_directorium_existit(m->via))
        {
            frange;
        }
    }
    m->piscina_cursus = piscina_generare_dynamicum("memoriale",
        LXIV * MXXIV);
    si (   k == XVI || !m->piscina_cursus
        || !filum_directorium_creare_si_necesse(m->via))
    {
        memoriale_finire(m);
        redde FALSUM;
    }
    sprintf(via, "%s/acta.txt", m->via);
    m->acta = filum_scriptor_aperire(via, FILUM_MODUS_CREARE,
        m->piscina_cursus);
    sprintf(via, "%s/signa.txt", m->via);
    m->scriptor_signorum = m->acta ? filum_scriptor_aperire(via,
        FILUM_MODUS_CREARE, m->piscina_cursus) : NIHIL;
    si (!m->scriptor_signorum)
    {
        memoriale_finire(m);
        redde FALSUM;
    }
    memset(&m->numeri, ZEPHYRUM, magnitudo(m->numeri));
    m->partes[ZEPHYRUM].numerus  = ZEPHYRUM;
    m->partes[I].numerus         = ZEPHYRUM;
    m->signorum[ZEPHYRUM]        = ZEPHYRUM;
    m->signorum[I]               = ZEPHYRUM;
    m->ms                        = ZEPHYRUM;
    m->ms_traditum               = ZEPHYRUM;
    m->ms_quadri                 = -1;
    m->gradus                    = ZEPHYRUM;
    m->titulorum                 = ZEPHYRUM;
    m->rerum                     = ZEPHYRUM;
    m->amissae_notandae          = ZEPHYRUM;
    sprintf(linea, "memoriale 1 %s %s\n", m->ludus, dies);
    _octetos_addere(m, linea, (i32)strlen(linea));
    memoriale_rem(m, "servatum", _servatum_transcribere(m,
        via_servati));
    redde VERUM;
}

vacuum
memoriale_finire (
    Memoriale* m)
{
    si (!m)
    {
        redde;
    }
    si (m->acta && m->scriptor_signorum)
    {
        Linea l;

        /* finis ipse finem octetorum superare licet */
        m->octeti_cursus += LINEA_MAXIMA;
        m->numeri.plenum = FALSUM;
        _lineam_incipere(&l, 'f');
        memcpy(l.textus, "finis", V);
        l.n = V;
        _numerum_ponere(&l, (s64)m->gradus);
        _numerum_ponere(&l, m->ms);
        _lineam_finire(m, &l);
        m->octeti_cursus -= LINEA_MAXIMA;
        si (m->tessera != ZEPHYRUM)
        {
            (vacuum)opifices_exspectare(m->opifices, m->tessera,
                ZEPHYRUM);
        }
        si (_scripturam_metere(m))
        {
            _partem_tradere(m);
            si (m->tessera != ZEPHYRUM)
            {
                (vacuum)opifices_exspectare(m->opifices, m->tessera,
                    ZEPHYRUM);
                (vacuum)_scripturam_metere(m);
            }
        }
    }
    si (m->acta)
    {
        filum_scriptor_claudere(m->acta);
        m->acta = NIHIL;
    }
    si (m->scriptor_signorum)
    {
        filum_scriptor_claudere(m->scriptor_signorum);
        m->scriptor_signorum = NIHIL;
    }
    si (m->piscina_cursus)
    {
        piscina_destruere(m->piscina_cursus);
        m->piscina_cursus = NIHIL;
    }
}

b32
memoriale_currit (
    constans Memoriale* m)
{
    redde m && m->scriptor_signorum != NIHIL;
}

constans character*
memoriale_via (
    constans Memoriale* m)
{
    redde memoriale_currit(m) ? m->via : NIHIL;
}

i32
memoriale_gradus_numerus (
    constans Memoriale* m)
{
    redde m ? m->gradus : ZEPHYRUM;
}

s64
memoriale_ms (
    constans Memoriale* m)
{
    redde m ? m->ms : (s64)ZEPHYRUM;
}


/* ==================================================
 * Notare
 * ================================================== */

vacuum
memoriale_gradus (
    Memoriale* m,
          s64  ms)
{
    Linea l;

    si (!memoriale_currit(m))
    {
        redde;
    }
    m->gradus++;
    m->ms += ms;
    _lineam_incipere(&l, 'g');
    _numerum_ponere(&l, ms);
    _lineam_finire(m, &l);
}

vacuum
memoriale_quadrum (
    Memoriale* m,
          i32  quadrum)
{
    Linea l;

    si (   !memoriale_currit(m)
        || (m->ms_quadri >= ZEPHYRUM && m->ms - m->ms_quadri < M))
    {
        redde;
    }
    m->ms_quadri = m->ms;
    _lineam_incipere(&l, 'q');
    _numerum_ponere(&l, (s64)m->gradus);
    _numerum_ponere(&l, (s64)quadrum);
    _numerum_ponere(&l, m->ms);
    _lineam_finire(m, &l);
}

vacuum
memoriale_eventum (
           Memoriale* m,
    constans Eventus* e)
{
    Linea l;

    si (!memoriale_currit(m) || !e)
    {
        redde;
    }
    _lineam_incipere(&l, 'e');
    _numerum_ponere(&l, (s64)e->genus);
    _numerum_ponere(&l, e->tempus);
    commutatio (e->genus)
    {
        casus EVENTUS_MUTARE_MAGNITUDINEM:
            _numerum_ponere(&l,
                (s64)e->datum.mutare_magnitudinem.latitudo);
            _numerum_ponere(&l,
                (s64)e->datum.mutare_magnitudinem.altitudo);
            frange;
        casus EVENTUS_CLAVIS_DEPRESSUS:
        casus EVENTUS_CLAVIS_LIBERATUS:
            _numerum_ponere(&l, (s64)e->datum.clavis.clavis);
            _numerum_ponere(&l, (s64)e->datum.clavis.producta);
            _numerum_ponere(&l, (s64)e->datum.clavis.modificantes);
            _numerum_ponere(&l, (s64)e->datum.clavis.runa);
            _numerum_ponere(&l, (s64)e->datum.clavis.codex);
            _numerum_ponere(&l, (s64)e->datum.clavis.actio);
            frange;
        casus EVENTUS_MUS_DEPRESSUS:
        casus EVENTUS_MUS_LIBERATUS:
        casus EVENTUS_MUS_MOTUS:
        casus EVENTUS_MUS_DUPLEX:
            _numerum_ponere(&l, (s64)e->datum.mus.x);
            _numerum_ponere(&l, (s64)e->datum.mus.y);
            _numerum_ponere(&l, (s64)e->datum.mus.botton);
            _numerum_ponere(&l, (s64)e->datum.mus.modificantes);
            _numerum_ponere(&l, (s64)e->datum.mus.indicator);
            _numerum_ponere(&l, (s64)e->datum.mus.indicator_genus);
            _numerum_ponere(&l, (s64)e->datum.mus.pressio);
            frange;
        casus EVENTUS_MUS_ROTULA:
            _numerum_ponere(&l, (s64)e->datum.rotula.dx);
            _numerum_ponere(&l, (s64)e->datum.rotula.dy);
            _numerum_ponere(&l, (s64)e->datum.rotula.genus);
            _numerum_ponere(&l, (s64)e->datum.rotula.x);
            _numerum_ponere(&l, (s64)e->datum.rotula.y);
            _numerum_ponere(&l, (s64)e->datum.rotula.modificantes);
            frange;
        casus EVENTUS_TEXTUS:
            /* octeti in numeris: textus lineam frangere posset */
            _numerum_ponere(&l, (s64)e->datum.textus.genus);
            _numerum_ponere(&l, (s64)e->datum.textus.cursor);
            _numerum_ponere(&l, (s64)e->datum.textus.origo);
            _numerum_ponere(&l, (s64)e->datum.textus.contentum.mensura);
            {
                i32 k;

                per (k = ZEPHYRUM; k < CXXVIII
                     && k < e->datum.textus.contentum.mensura; k++)
                {
                    _numerum_ponere(&l, (s64)
                        e->datum.textus.contentum.datum[k]);
                }
            }
            frange;
        casus EVENTUS_MENU:
            _numerum_ponere(&l, (s64)e->datum.menu.signum);
            frange;
        ordinarius:
            frange;
    }
    _lineam_finire(m, &l);
}

vacuum
memoriale_moderamen (
                    Memoriale* m,
    constans ModeramenNotitia* notitia)
{
    Linea l;

    si (!memoriale_currit(m) || !notitia)
    {
        redde;
    }
    _lineam_incipere(&l, 'm');
    _numerum_ponere(&l, (s64)notitia->sedes);
    _numerum_ponere(&l, (s64)notitia->genus);
    _numerum_ponere(&l, notitia->tempus_ms);
    _numerum_ponere(&l, (s64)notitia->lectio.bullae);
    _numerum_ponere(&l, (s64)notitia->lectio.sinister_x);
    _numerum_ponere(&l, (s64)notitia->lectio.sinister_y);
    _numerum_ponere(&l, (s64)notitia->lectio.dexter_x);
    _numerum_ponere(&l, (s64)notitia->lectio.dexter_y);
    _numerum_ponere(&l, (s64)notitia->lectio.trahens_sinister);
    _numerum_ponere(&l, (s64)notitia->lectio.trahens_dexter);
    _lineam_finire(m, &l);
}

vacuum
memoriale_rem (
             Memoriale* m,
    constans character* titulus,
    constans character* textus)
{
    character brevis_titulus[TITULI_MENSURA];
        Linea l;
          i32 k;

    si (!memoriale_currit(m) || !titulus)
    {
        redde;
    }
    textus = textus ? textus : "";
    _titulum_copiare(brevis_titulus, titulus);
    per (k = ZEPHYRUM; brevis_titulus[k]; k++)
    {
        /* titulus verbum unum est: lector ad spatium primum dividit */
        brevis_titulus[k] = brevis_titulus[k] == ' ' ? '_'
            : brevis_titulus[k];
    }
    per (k = ZEPHYRUM; k < m->rerum; k++)
    {
        si (strcmp(m->res[k].titulus, brevis_titulus) == ZEPHYRUM)
        {
            frange;
        }
    }
    si (   k < m->rerum
        && strncmp(m->res[k].valor, textus, VALOR_MAXIMUS - I)
           == ZEPHYRUM)
    {
        redde;
    }
    si (k < MEMORIALIS_TITULI)
    {
        m->rerum = k == m->rerum ? k + I : m->rerum;
        strcpy(m->res[k].titulus, brevis_titulus);
        strncpy(m->res[k].valor, textus, VALOR_MAXIMUS - I);
        m->res[k].valor[VALOR_MAXIMUS - I] = '\0';
    }
    _lineam_incipere(&l, 'c');
    _textum_ponere(&l, brevis_titulus);
    _textum_ponere(&l, textus);
    _lineam_finire(m, &l);
}

vacuum
memoriale_rem_numeri (
             Memoriale* m,
    constans character* titulus,
                   s64  valor)
{
    Linea l;

    si (!memoriale_currit(m))
    {
        redde;
    }
    l.n = ZEPHYRUM;
    _numerum_ponere(&l, valor);
    l.textus[l.n] = '\0';
    memoriale_rem(m, titulus, l.textus + I);
}

vacuum
memoriale_mensuras (
             Memoriale* m,
    constans character* titulus,
          constans s32* valores,
                   i32  numerus)
{
    Linea l;
      i32 t;
      i32 k;

    si (   !memoriale_currit(m) || !titulus || !valores
        || (t = _titulus(m, TITULUS_MENSURAE, titulus))
           >= MEMORIALIS_TITULI)
    {
        redde;
    }
    _lineam_incipere(&l, 'n');
    _numerum_ponere(&l, (s64)t);
    per (k = ZEPHYRUM; k < numerus && k < MEMORIALIS_MENSURAE; k++)
    {
        _numerum_ponere(&l, (s64)valores[k]);
    }
    _lineam_finire(m, &l);
}

/* "LITTERA N VALOR" */
interior vacuum
_valorem_notare (
     Memoriale* m,
     character  littera,
           i32  t,
           s64  valor)
{
    Linea l;

    _lineam_incipere(&l, littera);
    _numerum_ponere(&l, (s64)t);
    _numerum_ponere(&l, valor);
    _lineam_finire(m, &l);
}

vacuum
memoriale_spatium (
             Memoriale* m,
    constans character* titulus,
                   b32  apertum)
{
    i32 t;

    si (   !memoriale_currit(m) || !titulus
        || (t = _titulus(m, TITULUS_SPATII, titulus))
           >= MEMORIALIS_TITULI
        || (m->tituli[t].apertum != FALSUM) == (apertum != FALSUM))
    {
        redde;
    }
    m->tituli[t].apertum = apertum != FALSUM;
    _valorem_notare(m, 's', t, apertum ? I : ZEPHYRUM);
}

vacuum
memoriale_momentum (
             Memoriale* m,
    constans character* titulus,
                   s32  valor)
{
    i32 t;

    si (   !memoriale_currit(m) || !titulus
        || (t = _titulus(m, TITULUS_MOMENTI, titulus))
           >= MEMORIALIS_TITULI)
    {
        redde;
    }
    _valorem_notare(m, 'i', t, (s64)valor);
}

vacuum
memoriale_messes (
             Memoriale* m,
              Opifices* o,
    constans character* ordo)
{
    OpificisMessis messis;

    si (!memoriale_currit(m))
    {
        redde;
    }
    dum (opifices_messem_haurire(o, &messis))
    {
        character titulus[TITULI_MENSURA];
              i32 t;

        sprintf(titulus, "%.12s: %.32s", ordo ? ordo : "",
            messis.titulus);
        t = _titulus(m, TITULUS_OPERIS, titulus);
        si (t < MEMORIALIS_TITULI)
        {
            _valorem_notare(m, 'o', t, (s64)messis.ordinalis);
        }
    }
}

vacuum
memoriale_friationem (
             Memoriale* m,
    constans character* textus)
{
    Linea l;

    si (!memoriale_currit(m))
    {
        redde;
    }
    _lineam_incipere(&l, 'f');
    _textum_ponere(&l, textus);
    _lineam_finire(m, &l);
}

vacuum
memoriale_signum (
             Memoriale* m,
    constans character* causa)
{
    Linea l;
      i32 k;

    si (!memoriale_currit(m))
    {
        redde;
    }
    k = m->praesens;
    _lineam_incipere(&l, 'b');
    _numerum_ponere(&l, (s64)m->gradus);
    _numerum_ponere(&l, m->ms);
    _textum_ponere(&l, causa);
    l.n = l.n > D ? D : l.n;
    _lineam_finire(m, &l);
    si (m->signorum[k] + l.n <= SIGNORUM_CAPACITAS)
    {
        memcpy(m->signa[k] + m->signorum[k], l.textus,
            (memoriae_index)l.n);
        m->signorum[k] += l.n;
        m->numeri.signa++;
    }
    m->ms_traditum = m->ms - TRADENDI_MS;      /* statim in discum */
}

vacuum
memoriale_curare (
    Memoriale* m)
{
    si (!memoriale_currit(m) || !_scripturam_metere(m))
    {
        redde;
    }
    si (   m->partes[m->praesens].numerus >= PARTIS_TRADENDAE
        || m->ms - m->ms_traditum         >= TRADENDI_MS)
    {
        _partem_tradere(m);
    }
}

vacuum
memoriale_numeri (
    constans Memoriale* m,
      MemorialisNumeri* numeri)
{
    si (numeri)
    {
        memset(numeri, ZEPHYRUM, magnitudo(*numeri));
        si (m)
        {
            *numeri = m->numeri;
        }
    }
}
