/* sermo_vicanorum.c - vide sermo_vicanorum.h */

#include "sermo_vicanorum.h"
#include <string.h>

#define ALLOQUITUR     6.0f       /* unitates; accedentem alloquitur */
#define AUDITUR        9.0f       /* ultra pallescit */
#define SUBAUDITUR     8.0f       /* colloquium alienum incipit */
#define SUBAUDITUR_AD  11.0f
#define OBLIVISCITUR   20.0f      /* abeuntem iterum salutabit */
/* ms */
#define MANET          3500       /* linea tota dicta */
#define REQUIES        9000       /* eiusdem hominis */
#define PAUSA          1800       /* inter homines */
#define PARS_MINIMA    1500       /* antequam alter respondeat */
#define PARS_MAXIMA    4000
#define COLLOQUII_PAUSA  12000
#define ABRUPTI_PAUSA    3000
#define NON_VISA       4000       /* linea extra schirmum: ut finita */
#define LITTERAE_VICANI  XIII     /* in SERMO_BULLAE_MAGNITUDO */
#define CAMPI          V


/* ==================================================
 * Plagula
 * ================================================== */

interior b32
_aequalis (
                chorda  c,
    constans character* literae)
{
    memoriae_index n = strlen(literae);

    redde (memoriae_index)c.mensura == n
        && (n == ZEPHYRUM || memcmp(c.datum, literae, n) == ZEPHYRUM);
}

/* usque ad @signum aut finem; @reliqua post signum incipit. FALSUM:
 * nihil restabat */
interior b32
_secare (
    chorda* reliqua,
        i8  signum,
    chorda* pars)
{
    i32 k = ZEPHYRUM;

    si (!reliqua->datum)
    {
        redde FALSUM;
    }
    dum (k < reliqua->mensura && reliqua->datum[k] != signum)
    {
        k++;
    }
    pars->datum    = reliqua->datum;
    pars->mensura  = k;
    si (k == reliqua->mensura)
    {
        reliqua->datum    = NIHIL;
        reliqua->mensura  = ZEPHYRUM;
        redde VERUM;
    }
    reliqua->datum    += k + I;
    reliqua->mensura  -= k + I;
    redde VERUM;
}

interior b32
_quis_legere (
         chorda  campus,
    SermoRegula* r)
{
    chorda caput;
    chorda pars;

    si (!_secare(&campus, (i8)':', &caput) || caput.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    r->genus  = SERMO_GENUS_SOLUS;
    r->ars    = caput;
    si (_aequalis(caput, "salus"))
    {
        r->genus = SERMO_GENUS_SALUS;
        si (!_secare(&campus, (i8)':', &r->ars))
        {
            redde FALSUM;
        }
    }
    si (_aequalis(caput, "colloquium"))
    {
        r->genus        = SERMO_GENUS_COLLOQUIUM;
        r->ars.mensura  = ZEPHYRUM;
        si (   !_secare(&campus, (i8)':', &r->titulus)
            || !_secare(&campus, (i8)':', &pars)
            || pars.mensura         != I || pars.datum[ZEPHYRUM] < '1'
            || pars.datum[ZEPHYRUM] >= '1' + SERMO_PARTES)
        {
            redde FALSUM;
        }
        r->pars = (i32)(pars.datum[ZEPHYRUM] - '0');
    }
    si (_aequalis(r->ars, "omnes"))
    {
        r->ars.mensura = ZEPHYRUM;
    }
    redde campus.datum == NIHIL;
}

interior b32
_ubi_legere (
         chorda  campus,
    SermoRegula* r)
{
    hic_manens constans character* constans LOCI[SERMO_LOCI] = { "-",
        "area", "ianua", "ecclesia", "specula", "puteus", "porta" };
    i32 k;

    per (k = ZEPHYRUM; k < SERMO_LOCI; k++)
    {
        si (_aequalis(campus, LOCI[k]))
        {
            r->locus = (SermoLocus)k;
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_quando_legere (
         chorda  campus,
    SermoRegula* r)
{
    hic_manens constans character* constans TEMPORA[] = { "mane",
        "dies", "nox", "pluvia", "serenum", "hiems" };
    chorda pars;
       i32 k;

    r->tempora = ZEPHYRUM;
    si (_aequalis(campus, "-"))
    {
        redde VERUM;
    }
    dum (_secare(&campus, (i8)'+', &pars))
    {
        per (k = ZEPHYRUM; k < VI && !_aequalis(pars, TEMPORA[k]); k++)
        {
        }
        si (k == VI)
        {
            redde FALSUM;
        }
        r->tempora |= (i32)I << k;
    }
    redde VERUM;
}

interior b32
_regulas_legere (
    SermoLinguae* l,
          chorda  plagula,
         Piscina* piscina)
{
    chorda linea;
       i32 maximum = I;
       i32 k;

    per (k = ZEPHYRUM; k < plagula.mensura; k++)
    {
        maximum += plagula.datum[k] == '\n' ? I : ZEPHYRUM;
    }
    l->regulae = (SermoRegula*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)maximum * magnitudo(SermoRegula), VIII);
    si (!l->regulae)
    {
        redde FALSUM;
    }
    dum (_secare(&plagula, (i8)'\n', &linea))
    {
        SermoRegula* r = &l->regulae[l->regularum];
             chorda  campi[CAMPI];

        si (   linea.mensura > ZEPHYRUM
            && linea.datum[linea.mensura - I] == '\r')
        {
            linea.mensura--;
        }
        si (linea.mensura == ZEPHYRUM || linea.datum[ZEPHYRUM] == '#')
        {
            perge;
        }
        memset(r, ZEPHYRUM, magnitudo(*r));
        per (k = ZEPHYRUM; k < CAMPI; k++)
        {
            si (!_secare(&linea, (i8)'\t', &campi[k]))
            {
                redde FALSUM;
            }
        }
        si (   linea.datum || !_quis_legere(campi[ZEPHYRUM], r)
            || !_ubi_legere(campi[I], r)
            || !_quando_legere(campi[II], r)
            || campi[III].mensura == ZEPHYRUM)
        {
            redde FALSUM;
        }
        r->textus = campi[III];
        l->regularum++;
    }
    redde l->regularum > ZEPHYRUM;
}


/* ==================================================
 * Initium et finis
 * ================================================== */

vacuum
sermo_vicanorum_incipere (
    SermoVicanorum* s,
               i64  semen)
{
    memset(s, ZEPHYRUM, magnitudo(*s));
    sors_seminare(&s->sors, semen, LIII);
    s->socii[ZEPHYRUM]  = -I;
    s->socii[I]         = -I;
    s->valet            = VERUM;
    s->narraturus       = -I;
}

b32
sermo_vicanorum_linguam_addere (
         SermoVicanorum* s,
                 Lingua  lingua,
     constans character* sarcina,
     constans character* litterae,
                Piscina* piscina)
{
    SermoLinguae* l;
          chorda  verba  = sermo_plagulam_legere(sarcina, "verba.tsv",
              piscina);
          chorda dicta  = sermo_plagulam_legere(sarcina, "vicani.tsv",
              piscina);
          chorda fons   = sermo_plagulam_legere(sarcina, litterae,
              piscina);
          chorda nulla;
             i32 mala;
             i32 k;

    si (   !s->valet || s->linguarum >= SERMO_LINGUAE || !verba.datum
        || !dicta.datum || !fons.datum)
    {
        redde FALSUM;
    }
    l              = &s->linguae[s->linguarum];
    nulla.datum    = NIHIL;
    nulla.mensura  = ZEPHYRUM;
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->lingua = lingua;
    si (   !dicta_tabulam_legere(&l->dicta, verba, nulla, &mala,
        piscina)
        || !_regulas_legere(l, dicta, piscina))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < SERMO_VOCES; k++)
    {
        SermoVox* v = &l->voces[k];

        si (!sermo_bullam_incipere(&v->bulla, fons, piscina))
        {
            dum (k > ZEPHYRUM)
            {
                k--;
                sermo_bullam_claudere(&l->voces[k].bulla);
            }
            redde FALSUM;
        }
        v->bulla.loquela.kana  = &l->kana;
        v->bulla.modulus       = LITTERAE_VICANI;
        v->quis                = -I;
    }
    l->valet = VERUM;
    s->linguarum++;
    s->eruditio_nota = FALSUM;
    redde VERUM;
}

b32
sermo_vicanorum_ligare (
    SermoVicanorum* s,
           Pictrix* pictrix)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < s->linguarum; k++)
    {
        per (j = ZEPHYRUM; j < SERMO_VOCES; j++)
        {
            si (!sermo_bullam_ligare(&s->linguae[k].voces[j].bulla,
                pictrix))
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

b32
sermo_vicanorum_restituere (
    SermoVicanorum* s)
{
    b32 bene = VERUM;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < s->linguarum; k++)
    {
        per (j = ZEPHYRUM; j < SERMO_VOCES; j++)
        {
            bene = sermo_bullam_restituere(
                &s->linguae[k].voces[j].bulla) && bene;
        }
    }
    redde bene;
}

vacuum
sermo_vicanorum_claudere (
    SermoVicanorum* s)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < s->linguarum; k++)
    {
        per (j = ZEPHYRUM; j < SERMO_VOCES; j++)
        {
            sermo_bullam_claudere(&s->linguae[k].voces[j].bulla);
        }
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
}

vacuum
sermo_vicanorum_eruditionem_ponere (
       SermoVicanorum* s,
    constans Eruditio* eruditio)
{
    i32 k;
    i32 j;

    si (   s->eruditio_nota && memcmp(eruditio, &s->eruditio,
        magnitudo(*eruditio)) == ZEPHYRUM)
    {
        redde;
    }
    s->eruditio       = *eruditio;
    s->eruditio_nota  = VERUM;
    per (k = ZEPHYRUM; k < s->linguarum; k++)
    {
        SermoLinguae* l = &s->linguae[k];

        l->kana = eruditio_kana(eruditio);
        per (j = ZEPHYRUM; j < l->dicta.verborum; j++)
        {
            l->dicta.verba[j].inventum = eruditio_verbum_notum(eruditio,
                l->lingua, l->dicta.verba[j].id);
        }
        per (j = ZEPHYRUM; j < SERMO_VOCES; j++)
        {
            l->voces[j].bulla.componenda = l->voces[j].bulla.patet;
        }
    }
}


/* ==================================================
 * Lineae electae
 * ================================================== */

interior SermoLinguae*
_lingua (
    SermoVicanorum* s,
            Lingua  lingua)
{
    i32 k;

    per (k = ZEPHYRUM; k < s->linguarum; k++)
    {
        si (s->linguae[k].lingua == lingua)
        {
            redde &s->linguae[k];
        }
    }
    redde NIHIL;
}

interior i32
_proprietas (
    constans SermoRegula* r)
{
    redde (r->ars.mensura > ZEPHYRUM ? IV : ZEPHYRUM)
        + (r->locus != SERMO_LOCUS_NULLUS ? II : ZEPHYRUM)
        + (r->tempora != ZEPHYRUM ? I : ZEPHYRUM);
}

/* ars eadem, aut genus eius: "viator-it" pro "viator-it-ad" */
interior b32
_ars_convenit (
                chorda  regulae,
    constans character* ars)
{
    memoriae_index n = (memoriae_index)regulae.mensura;

    redde strlen(ars) >= n && memcmp(ars, regulae.datum, n) == ZEPHYRUM
        && (ars[n] == '\0' || ars[n] == '-');
}

/* linea vicani apta minime nuper dicta; pares: propria, deinde sors.
 * NIHIL: nulla */
interior SermoRegula*
_eligere (
           SermoVicanorum* s,
    constans SermoVicanus* v,
               SermoGenus  genus,
                      i32  tempora)
{
    SermoLinguae* l       = _lingua(s, v->lingua);
     SermoRegula* electa  = NIHIL;
             i32  pares   = ZEPHYRUM;
             i32  k;

    per (k = ZEPHYRUM; l && k < l->regularum; k++)
    {
        SermoRegula* r = &l->regulae[k];

        si (   r->genus               != genus || r->pars > I
            || (r->ars.mensura > ZEPHYRUM
            && !_ars_convenit(r->ars, v->ars))
            || (r->ars.mensura == ZEPHYRUM && v->peregrinus
            && genus == SERMO_GENUS_SOLUS)
            || (r->locus != SERMO_LOCUS_NULLUS && r->locus != v->locus)
            || (r->tempora & tempora) != r->tempora)
        {
            perge;
        }
        si (   !electa || r->ultimum < electa->ultimum
            || (r->ultimum == electa->ultimum
            && _proprietas(r) > _proprietas(electa)))
        {
            electa  = r;
            pares   = I;
        }
        alioquin si (   r->ultimum     == electa->ultimum
                     && _proprietas(r) == _proprietas(electa))
        {
            pares++;
            si (sors_casu(&s->sors, I, pares))
            {
                electa = r;
            }
        }
    }
    redde electa;
}

interior SermoRegula*
_partem_invenire (
    SermoVicanorum* s,
            Lingua  lingua,
            chorda  titulus,
               i32  pars)
{
    SermoLinguae* l = _lingua(s, lingua);
             i32  k;

    per (k = ZEPHYRUM; l && k < l->regularum; k++)
    {
        SermoRegula* r = &l->regulae[k];

        si (   r->genus == SERMO_GENUS_COLLOQUIUM && r->pars == pars
            && chorda_aequalis(r->titulus, titulus))
        {
            redde r;
        }
    }
    redde NIHIL;
}


/* ==================================================
 * Dictio
 * ================================================== */

interior vacuum
_desinere (
    SermoDictio* d)
{
    si (d->vox)
    {
        sermo_bullam_solvere(&d->vox->bulla);
    }
    d->vox = NIHIL;
}

/* bulla libera, aut quae iam pallescit; NIHIL: omnes loquuntur */
interior SermoVox*
_vox_libera (
    SermoLinguae* l)
{
    SermoVox* electa = NIHIL;
         i32  k;

    per (k = ZEPHYRUM; k < SERMO_VOCES; k++)
    {
        SermoVox* v = &l->voces[k];

        si (!v->bulla.patet)
        {
            redde v;
        }
        si (v->bulla.evanescit > ZEPHYRUM)
        {
            electa = v;
        }
    }
    redde electa;
}

interior vacuum
_dicere (
           SermoVicanorum* s,
              SermoDictio* d,
    constans SermoVicanus* vicani,
                      s32  quis,
              SermoRegula* regula)
{
    SermoVox* vox;

    _desinere(d);
    vox = _vox_libera(_lingua(s, vicani[quis].lingua));
    si (!vox)
    {
        redde;
    }
    sermo_bullam_vacare(&vox->bulla);
    sermo_bullam_dicere(&vox->bulla, regula->textus, ZEPHYRUM);
    vox->quis        = quis;
    vox->caput       = vicani[quis].caput;
    d->vox           = vox;
    d->aetas         = ZEPHYRUM;
    d->mora          = ZEPHYRUM;
    regula->ultimum  = ++s->numerator;
}

/* linea extra schirmum numquam pingitur, ergo numquam finitur: tempore
 * finita habetur */
interior vacuum
_dictionem_promovere (
    SermoDictio* d,
            i32  ms)
{
    si (!d->vox)
    {
        redde;
    }
    d->aetas += ms;
    si (   sermo_bulla_finita(&d->vox->bulla)
        || (d->vox->bulla.componenda && d->aetas > NON_VISA))
    {
        d->mora += ms;
    }
}


/* ==================================================
 * Singuli lusorem alloquuntur
 * ================================================== */

interior b32
_potest_alloqui (
      constans SermoVicanus* v,
                        f32  finis)
{
    redde v->distantia < finis && v->socius < ZEPHYRUM && !v->tacet
        && !v->latet;
}

interior vacuum
_solum_curare (
           SermoVicanorum* s,
    constans SermoVicanus* vicani,
                      i32  numerus,
                      i32  tempora,
                      b32  alius)
{
    SermoRegula* r;
            s32  proximus = -I;
            i32  k;

    si (s->solus.vox)
    {
        s32 quis = s->solus.vox->quis;

        si (   quis          >= (s32)numerus
            || !_potest_alloqui(&vicani[quis], AUDITUR)
            || s->solus.mora >= MANET)
        {
            b32 narrabit = s->salus && quis < (s32)numerus
                && vicani[quis].peregrinus
                && _potest_alloqui(&vicani[quis], AUDITUR);

            _desinere(&s->solus);
            s->requies[quis]  = narrabit ? ZEPHYRUM : REQUIES;
            s->pausa          = PAUSA;
            s->narraturus     = narrabit ? quis : -I;
        }
        redde;
    }
    si (alius || s->pausa > ZEPHYRUM)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (   _potest_alloqui(&vicani[k], ALLOQUITUR)
            && s->requies[k] == ZEPHYRUM
            && _lingua(s, vicani[k].lingua)
            && (proximus < ZEPHYRUM
            || vicani[k].distantia < vicani[proximus].distantia))
        {
            proximus = (s32)k;
        }
    }
    si (proximus < ZEPHYRUM)
    {
        redde;
    }
    r = _eligere(s, &vicani[proximus], s->salutatus[proximus]
        ? SERMO_GENUS_SOLUS : SERMO_GENUS_SALUS, tempora);
    s->salus                = !s->salutatus[proximus];
    s->narraturus           = -I;
    s->salutatus[proximus]  = VERUM;
    si (r)
    {
        _dicere(s, &s->solus, vicani, proximus, r);
    }
}


/* ==================================================
 * Colloquium subauditur
 * ================================================== */

interior b32
_bini (
    constans SermoVicanus* vicani,
                      i32  numerus,
                      s32  a,
                      s32  b)
{
    redde a >= ZEPHYRUM && b >= ZEPHYRUM && a < (s32)numerus
        && b < (s32)numerus && a != b && vicani[a].socius == b
        && vicani[b].socius == a && !vicani[a].latet
        && !vicani[b].latet;
}

interior f32
_propior (
    constans SermoVicanus* a,
    constans SermoVicanus* b)
{
    redde a->distantia < b->distantia ? a->distantia : b->distantia;
}

/* pars @pars: impar eius qui incepit */
interior s32
_partis_auctor (
    constans SermoVicanorum* s,
                        i32  pars)
{
    redde s->socii[pars % II == I ? ZEPHYRUM : I];
}

interior vacuum
_colloquium_finire (
    SermoVicanorum* s,
               i32  pausa)
{
    _desinere(&s->colloquium);
    s->socii[ZEPHYRUM]  = -I;
    s->socii[I]         = -I;
    s->colloquii_pausa  = pausa;
}

interior vacuum
_colloquium_incipere (
           SermoVicanorum* s,
    constans SermoVicanus* vicani,
                      s32  a,
                      s32  b,
                      i32  tempora)
{
    SermoRegula* r = _eligere(s, &vicani[a], SERMO_GENUS_COLLOQUIUM,
        tempora);
            i32 pars;

    si (!r)
    {
        s->colloquii_pausa = COLLOQUII_PAUSA;
        redde;
    }
    s->socii[ZEPHYRUM]  = a;
    s->socii[I]         = b;
    s->titulus          = r->titulus;
    s->pars             = I;
    per (pars = II; pars <= SERMO_PARTES; pars++)
    {
        si (!_partem_invenire(s, vicani[_partis_auctor(s, pars)].lingua,
            r->titulus, pars))
        {
            _colloquium_finire(s, COLLOQUII_PAUSA);
            redde;
        }
    }
    _dicere(s, &s->colloquium, vicani, a, r);
}

interior vacuum
_colloquium_curare (
           SermoVicanorum* s,
    constans SermoVicanus* vicani,
                      i32  numerus,
                      i32  tempora)
{
    s32 a = s->socii[ZEPHYRUM];
    s32 b = s->socii[I];
    s32 alter;
    i32 k;

    si (a < ZEPHYRUM)
    {
        per (k = ZEPHYRUM; s->colloquii_pausa == ZEPHYRUM
            && k < numerus;
             k++)
        {
            b = vicani[k].socius;
            si (   vicani[k].dicit && _bini(vicani, numerus, (s32)k, b)
                && _propior(&vicani[k], &vicani[b]) < SUBAUDITUR)
            {
                _colloquium_incipere(s, vicani, (s32)k, b, tempora);
                redde;
            }
        }
        redde;
    }
    si (   !_bini(vicani, numerus, a, b)
        || _propior(&vicani[a], &vicani[b]) > SUBAUDITUR_AD
        || !s->colloquium.vox)
    {
        _colloquium_finire(s, ABRUPTI_PAUSA);
        redde;
    }
    si (s->pars == SERMO_PARTES)
    {
        si (s->colloquium.mora >= MANET)
        {
            _colloquium_finire(s, COLLOQUII_PAUSA);
        }
        redde;
    }
    alter = _partis_auctor(s, s->pars + I);
    si (   s->colloquium.mora >= PARS_MAXIMA
        || (s->colloquium.mora >= PARS_MINIMA && vicani[alter].dicit))
    {
        s->pars++;
        _dicere(s, &s->colloquium, vicani, alter, _partem_invenire(s,
            vicani[alter].lingua, s->titulus, s->pars));
    }
}


/* ==================================================
 * Gradus et pictura
 * ================================================== */

interior i32
_minuere (
    i32 v,
    i32 ms)
{
    redde v > ms ? v - ms : ZEPHYRUM;
}

vacuum
sermo_vicanorum_gradui (
           SermoVicanorum* s,
    constans SermoVicanus* vicani,
                      i32  numerus,
                      i32  tempora,
                      b32  alius,
                      i32  ms)
{
    i32 k;
    i32 j;

    si (!s->valet)
    {
        redde;
    }
    numerus = numerus < SERMO_VICANI_MAXIMI ? numerus
        : SERMO_VICANI_MAXIMI;
    per (k = ZEPHYRUM; k < SERMO_VICANI_MAXIMI; k++)
    {
        s->requies[k] = _minuere(s->requies[k], ms);
        si (k >= numerus || vicani[k].distantia > OBLIVISCITUR)
        {
            s->salutatus[k] = FALSUM;
        }
    }
    s->pausa            = _minuere(s->pausa, ms);
    s->colloquii_pausa  = _minuere(s->colloquii_pausa, ms);
    per (k = ZEPHYRUM; k < s->linguarum; k++)
    {
        per (j = ZEPHYRUM; j < SERMO_VOCES; j++)
        {
            SermoVox* v = &s->linguae[k].voces[j];

            sermo_bullam_gradui(&v->bulla, ms);
            si (v->quis >= ZEPHYRUM && v->quis < (s32)numerus)
            {
                v->caput = vicani[v->quis].caput;
            }
        }
    }
    _dictionem_promovere(&s->solus, ms);
    _dictionem_promovere(&s->colloquium, ms);
    _colloquium_curare(s, vicani, numerus, tempora);
    _solum_curare(s, vicani, numerus, tempora, alius);
}

interior vacuum
_vocem_pingere (
               SermoVox* v,
           SermoLinguae* l,
  constans StatuaOculus* oculus,
                    i32  x,
                    i32  y,
                    i32  latitudo,
                    i32  altitudo,
             SermoAreae* areae)
{
    (vacuum)sermo_bullam_pingere(&v->bulla, l->dicta.verba,
        l->dicta.verborum, oculus, v->caput, x, y, latitudo, altitudo,
        areae);
}

/* qui lusorem alloquitur primus locum capit, pallescentes ultimi */
vacuum
sermo_vicanorum_pingere (
           SermoVicanorum* s,
    constans StatuaOculus* oculus,
                      i32  x,
                      i32  y,
                      i32  latitudo,
                      i32  altitudo,
               SermoAreae* areae)
{
    i32 ordo;
    i32 k;
    i32 j;

    per (ordo = ZEPHYRUM; ordo < III; ordo++)
    {
        per (k = ZEPHYRUM; k < s->linguarum; k++)
        {
            per (j = ZEPHYRUM; j < SERMO_VOCES; j++)
            {
                SermoVox* v = &s->linguae[k].voces[j];
                     i32  suus = v == s->solus.vox ? ZEPHYRUM
                         : v == s->colloquium.vox ? I : II;

                si (suus == ordo && v->bulla.patet)
                {
                    _vocem_pingere(v, &s->linguae[k], oculus, x, y,
                        latitudo, altitudo, areae);
                }
            }
        }
    }
}

constans character*
sermo_vicani_textus (
    constans SermoVicanorum* s,
                        s32  index)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < s->linguarum; k++)
    {
        per (j = ZEPHYRUM; j < SERMO_VOCES; j++)
        {
            constans SermoVox* v = &s->linguae[k].voces[j];

            si (   v->quis            == index && v->bulla.patet
                && v->bulla.evanescit == ZEPHYRUM)
            {
                redde sermo_bullae_textus(&v->bulla);
            }
        }
    }
    redde "";
}

b32
sermo_vicani_exspectat (
    constans SermoVicanorum* s,
                        s32  index)
{
    redde index >= ZEPHYRUM && s->narraturus == index
        && s->pausa > ZEPHYRUM;
}
