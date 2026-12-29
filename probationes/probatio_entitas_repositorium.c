/* probatio_entitas_repositorium.c - Probationes EntitasRepositorium
 *
 * Probare unified repositorium cum ambobus backends:
 * - persistentia_memoria (in-memory)
 * - persistentia_nuntium (file-based)
 */
#include "postulata_posix.h"
#include "latina.h"
#include "persistentia.h"
#include "entitas_repositorium.h"
#include "internamentum.h"
#include "piscina.h"
#include "chorda.h"
#include "uuid.h"
#include "credo.h"
#include "filum.h"
#include <stdio.h>


/* ==================================================
 * Auxiliares
 * ================================================== */

/* via in area sectionis (credo_area): cursus duo simul (sessiones,
 * arbores duae) plagulas alterius non tangunt */
interior constans character*
_in_area (
         CredoContextus* c,
     constans character* titulus)
{
    redde chorda_ut_cstr(chorda_concatenare(chorda_ex_literis(
        credo_area(c), c->piscina), chorda_ex_literis(titulus,
        c->piscina), c->piscina), c->piscina);
}

/* Creare repositorium cum memoria backend */
interior EntitasRepositorium*
_creare_repo_memoria (
    Piscina* piscina)
{
    Persistentia* pers;

    pers = persistentia_memoria_creare(piscina);
    si (!pers)
    {
        redde NIHIL;
    }

    redde entitas_repositorium_creare(piscina, pers);
}

/* Creare persistentiam nuntium (novum file); vocans eam claudit */
interior Persistentia*
_creare_pers_nuntium (
               Piscina* piscina,
    constans character* via)
{
    /* Delere file si existit */
    (vacuum)filum_delere(via);

    redde persistentia_nuntium_creare(piscina, via);
}


/* ==================================================
 * Probationes Communes (currunt pro ambobus backends)
 * ================================================== */

interior vacuum
probare_entitas_creare(EntitasRepositorium* repo)
{
    Entitas* entitas;

    imprimere("  entitas_creare...\n");

    entitas = repo->entitas_creare(repo->datum, "Document");
    CREDO_NON_NIHIL(entitas);
    CREDO_NON_NIHIL(entitas->id);
    CREDO_VERUM(chorda_aequalis_literis(*entitas->genus, "Document"));

    /* Capere per ID debet invenire */
    CREDO_AEQUALIS_PTR(repo->capere_entitatem(repo->datum, entitas->id),
        entitas);
}

interior vacuum
probare_entitas_scaffoldare(EntitasRepositorium* repo)
{
    Entitas* entitas_1;
    Entitas* entitas_2;
    Entitas* entitas_3;

    imprimere("  entitas_scaffoldare...\n");

    /* Prima vocatio creat */
    entitas_1 = repo->entitas_scaffoldare(repo->datum, "Page", "home");
    CREDO_NON_NIHIL(entitas_1);
    CREDO_VERUM(chorda_aequalis_literis(*entitas_1->genus, "Page"));

    /* Secunda vocatio reddit eadem */
    entitas_2 = repo->entitas_scaffoldare(repo->datum, "Page", "home");
    CREDO_AEQUALIS_PTR(entitas_1, entitas_2);

    /* Differens slug creat novam */
    entitas_3 = repo->entitas_scaffoldare(repo->datum, "Page", "about");
    CREDO_NON_NIHIL(entitas_3);
    CREDO_VERUM(entitas_1 != entitas_3);
}

interior vacuum
probare_proprietas_ponere(EntitasRepositorium* repo)
{
    Entitas* entitas;
     chorda* valor;

    imprimere("  proprietas_ponere...\n");

    entitas = repo->entitas_scaffoldare(repo->datum, "Item",
        "test-props");
    CREDO_NON_NIHIL(entitas);

    /* Ponere proprietas */
    CREDO_VERUM(repo->proprietas_ponere(repo->datum, entitas, "name",
        "Test Item"));
    CREDO_VERUM(repo->proprietas_ponere(repo->datum, entitas, "count",
        "42"));

    /* Verificare */
    valor = entitas_proprietas_capere(entitas,
        chorda_internare_ex_literis(
        internamentum_globale(), "name"));
    CREDO_NON_NIHIL(valor);
    CREDO_VERUM(chorda_aequalis_literis(*valor, "Test Item"));

    /* Superscribere */
    CREDO_VERUM(repo->proprietas_ponere(repo->datum, entitas, "name",
        "Updated"));
    valor = entitas_proprietas_capere(entitas,
        chorda_internare_ex_literis(
        internamentum_globale(), "name"));
    CREDO_VERUM(chorda_aequalis_literis(*valor, "Updated"));
}

interior vacuum
probare_proprietas_delere(EntitasRepositorium* repo)
{
    Entitas* entitas;
     chorda* clavis;

    imprimere("  proprietas_delere...\n");

    entitas = repo->entitas_scaffoldare(repo->datum, "Item",
        "test-del-props");
    repo->proprietas_ponere(repo->datum, entitas, "temp", "value");

    clavis = chorda_internare_ex_literis(internamentum_globale(),
        "temp");
    CREDO_VERUM(entitas_proprietas_habet(entitas, clavis));

    CREDO_VERUM(repo->proprietas_delere(repo->datum, entitas, "temp"));
    CREDO_FALSUM(entitas_proprietas_habet(entitas, clavis));
}

interior vacuum
probare_relatio_addere(EntitasRepositorium* repo)
{
    Entitas* parent;
    Entitas* child_1;
    Entitas* child_2;
    Relatio* rel;
        Xar* relatae;

    imprimere("  relatio_addere...\n");

    parent = repo->entitas_scaffoldare(repo->datum, "Folder", "parent");
    child_1 = repo->entitas_scaffoldare(repo->datum, "File", "child1");
    child_2 = repo->entitas_scaffoldare(repo->datum, "File", "child2");

    rel = repo->relatio_addere(repo->datum, parent, "contains",
        child_1->id);
    CREDO_NON_NIHIL(rel);
    CREDO_VERUM(chorda_aequalis_literis(*rel->genus, "contains"));
    CREDO_AEQUALIS_PTR(rel->destinatio_id, child_1->id);

    repo->relatio_addere(repo->datum, parent, "contains", child_2->id);

    /* Verificare capere_entitates_relatae */
    relatae = repo->capere_entitates_relatae(
        repo->datum, parent,
        chorda_internare_ex_literis(internamentum_globale(),
        "contains"));
    CREDO_NON_NIHIL(relatae);
    CREDO_AEQUALIS_I32(xar_numerus(relatae), II);
}

interior vacuum
probare_relatio_delere(EntitasRepositorium* repo)
{
    Entitas* a;
    Entitas* b;
    Relatio* rel;
        Xar* relatae;
     chorda* contains;

    imprimere("  relatio_delere...\n");

    a = repo->entitas_scaffoldare(repo->datum, "Node", "a");
    b = repo->entitas_scaffoldare(repo->datum, "Node", "b");

    rel = repo->relatio_addere(repo->datum, a, "links", b->id);
    CREDO_NON_NIHIL(rel);

    contains = chorda_internare_ex_literis(internamentum_globale(),
        "links");
    relatae = repo->capere_entitates_relatae(repo->datum, a, contains);
    CREDO_AEQUALIS_I32(xar_numerus(relatae), I);

    CREDO_VERUM(repo->relatio_delere(repo->datum, rel->id));

    relatae = repo->capere_entitates_relatae(repo->datum, a, contains);
    CREDO_AEQUALIS_I32(xar_numerus(relatae), ZEPHYRUM);
}

interior vacuum
probare_nota_addere(EntitasRepositorium* repo)
{
    Entitas* entitas;
        Xar* resultus;

    imprimere("  nota_addere...\n");

    entitas = repo->entitas_scaffoldare(repo->datum, "Task", "task1");

    CREDO_VERUM(repo->nota_addere(repo->datum, entitas, "#important"));
    CREDO_VERUM(repo->nota_addere(repo->datum, entitas, "#urgent"));

    CREDO_AEQUALIS_I32(entitas_numerus_notarum(entitas), II);

    /* Quaerere per nota */
    resultus = repo->quaerere_cum_nota(
        repo->datum,
        chorda_internare_ex_literis(internamentum_globale(),
        "#important"));
    CREDO_NON_NIHIL(resultus);
    CREDO_AEQUALIS_I32(xar_numerus(resultus), I);
}

interior vacuum
probare_nota_delere(EntitasRepositorium* repo)
{
    Entitas* entitas;
        Xar* resultus;
     chorda* nota;

    imprimere("  nota_delere...\n");

    entitas = repo->entitas_scaffoldare(repo->datum, "Task",
        "task-del");
    repo->nota_addere(repo->datum, entitas, "#temp");

    nota = chorda_internare_ex_literis(internamentum_globale(),
        "#temp");
    resultus = repo->quaerere_cum_nota(repo->datum, nota);
    CREDO_AEQUALIS_I32(xar_numerus(resultus), I);

    CREDO_VERUM(repo->nota_delere(repo->datum, entitas, "#temp"));

    resultus = repo->quaerere_cum_nota(repo->datum, nota);
    CREDO_AEQUALIS_I32(xar_numerus(resultus), ZEPHYRUM);
}

interior vacuum
probare_capere_radices(EntitasRepositorium* repo)
{
    Entitas* root;
        Xar* radices;

    imprimere("  capere_radices...\n");

    /* Scaffoldare root cum nota #root */
    root = repo->entitas_scaffoldare(repo->datum, "Root", "system");
    repo->nota_addere(repo->datum, root, "#root");

    radices = repo->capere_radices(repo->datum);
    CREDO_NON_NIHIL(radices);
    CREDO_AEQUALIS_I32(xar_numerus(radices), I);
    CREDO_AEQUALIS_PTR(*(Entitas**)xar_obtinere(radices, ZEPHYRUM),
        root);
}

interior vacuum
probare_genus_hierarchia(EntitasRepositorium* repo)
{
    Entitas* article;
    Entitas* genus_content;
    Entitas* genus_document;
    Entitas* genus_article;

    imprimere("  genus_hierarchia...\n");

    /* Creare entitas cum genus hierarchico */
    article = repo->entitas_scaffoldare(
        repo->datum, "Content::Document::Article", "post1");
    CREDO_NON_NIHIL(article);

    /* Verificare genus entitates auto-scaffoldatae */
    genus_content = repo->entitas_scaffoldare(repo->datum, "Genus",
        "Content");
    genus_document = repo->entitas_scaffoldare(
        repo->datum, "Genus", "Content::Document");
    genus_article = repo->entitas_scaffoldare(
        repo->datum, "Genus", "Content::Document::Article");

    CREDO_NON_NIHIL(genus_content);
    CREDO_NON_NIHIL(genus_document);
    CREDO_NON_NIHIL(genus_article);

    /* Verificare relationes inter genus entitates */
    /* genus_content --contains--> genus_document --contains--> genus_article */
}

interior vacuum
probare_entitas_delere(EntitasRepositorium* repo)
{
    Entitas* entitas;
     chorda* id;

    imprimere("  entitas_delere...\n");

    entitas = repo->entitas_scaffoldare(repo->datum, "Temp",
        "to-delete");
    CREDO_NON_NIHIL(entitas);

    id = entitas->id;
    CREDO_NON_NIHIL(repo->capere_entitatem(repo->datum, id));

    CREDO_VERUM(repo->entitas_delere(repo->datum, id));
    CREDO_NIHIL(repo->capere_entitatem(repo->datum, id));
}

interior vacuum
probare_quaerere_textum(EntitasRepositorium* repo)
{
    Entitas* e1;
    Entitas* e2;
        Xar* resultus;

    imprimere("  quaerere_textum...\n");

    e1 = repo->entitas_scaffoldare(repo->datum, "Doc", "search1");
    e2 = repo->entitas_scaffoldare(repo->datum, "Doc", "search2");

    repo->proprietas_ponere(repo->datum, e1, "title", "Hello World");
    repo->proprietas_ponere(repo->datum, e2, "title", "Goodbye World");

    resultus = repo->quaerere_textum(repo->datum, "World");
    CREDO_NON_NIHIL(resultus);
    CREDO_AEQUALIS_I32(xar_numerus(resultus), II);

    resultus = repo->quaerere_textum(repo->datum, "Hello");
    CREDO_AEQUALIS_I32(xar_numerus(resultus), I);

    resultus = repo->quaerere_textum(repo->datum, "NotFound");
    CREDO_AEQUALIS_I32(xar_numerus(resultus), ZEPHYRUM);
}

interior vacuum
probare_quaerere_cum_praefixo_notae(EntitasRepositorium* repo)
{
    Entitas* e1;
    Entitas* e2;
    Entitas* e3;
        Xar* resultus;

    imprimere("  quaerere_cum_praefixo_notae...\n");

    e1 = repo->entitas_scaffoldare(repo->datum, "Project", "alpha");
    e2 = repo->entitas_scaffoldare(repo->datum, "Project", "beta");
    e3 = repo->entitas_scaffoldare(repo->datum, "Task", "other");

    repo->nota_addere(repo->datum, e1, "#project::alpha");
    repo->nota_addere(repo->datum, e2, "#project::beta");
    repo->nota_addere(repo->datum, e3, "#task::other");

    /* Quaerere cum praefixo "#project::" */
    resultus = repo->quaerere_cum_praefixo_notae(repo->datum,
        "#project::");
    CREDO_NON_NIHIL(resultus);
    CREDO_AEQUALIS_I32(xar_numerus(resultus), II);

    /* Quaerere cum praefixo "#task::" */
    resultus = repo->quaerere_cum_praefixo_notae(repo->datum,
        "#task::");
    CREDO_NON_NIHIL(resultus);
    CREDO_AEQUALIS_I32(xar_numerus(resultus), I);

    /* Praefixum non existens */
    resultus = repo->quaerere_cum_praefixo_notae(repo->datum,
        "#nonexistent::");
    CREDO_AEQUALIS_I32(xar_numerus(resultus), ZEPHYRUM);
}

interior vacuum
probare_capere_relatio(EntitasRepositorium* repo)
{
    Entitas* a;
    Entitas* b;
    Relatio* rel;
    Relatio* found;
     chorda* fake_id;

    imprimere("  capere_relatio...\n");

    a = repo->entitas_scaffoldare(repo->datum, "Node", "rel-test-a");
    b = repo->entitas_scaffoldare(repo->datum, "Node", "rel-test-b");

    rel = repo->relatio_addere(repo->datum, a, "points_to", b->id);
    CREDO_NON_NIHIL(rel);
    CREDO_NON_NIHIL(rel->id);

    /* Capere per ID */
    found = repo->capere_relatio(repo->datum, rel->id);
    CREDO_NON_NIHIL(found);
    CREDO_AEQUALIS_PTR(found, rel);
    CREDO_AEQUALIS_PTR(found->origo_id, a->id);
    CREDO_AEQUALIS_PTR(found->destinatio_id, b->id);

    /* Capere non existentem */
    fake_id = chorda_internare_ex_literis(internamentum_globale(),
        "fake-rel-id");
    found = repo->capere_relatio(repo->datum, fake_id);
    CREDO_NIHIL(found);
}

interior vacuum
probare_capere_relationes_ad(EntitasRepositorium* repo)
{
    Entitas* target;
    Entitas* src1;
    Entitas* src2;
        Xar* relationes_ad;
        i32  numerus_ante;

    imprimere("  capere_relationes_ad...\n");

    target = repo->entitas_scaffoldare(repo->datum, "BackRefTarget",
        "unique-target");

    /* Capere numerum relationum ante addere */
    relationes_ad = repo->capere_relationes_ad(repo->datum, target->id);
    numerus_ante =
        relationes_ad ? xar_numerus(relationes_ad) : ZEPHYRUM;

    src1 = repo->entitas_scaffoldare(repo->datum, "BackRefSource",
        "unique-src1");
    src2 = repo->entitas_scaffoldare(repo->datum, "BackRefSource",
        "unique-src2");

    /* Duae relationes AD target */
    repo->relatio_addere(repo->datum, src1, "backref_test", target->id);
    repo->relatio_addere(repo->datum, src2, "backref_test", target->id);

    /* Capere relationes AD target (back-references) */
    relationes_ad = repo->capere_relationes_ad(repo->datum, target->id);
    CREDO_NON_NIHIL(relationes_ad);
    CREDO_AEQUALIS_I32(xar_numerus(relationes_ad), numerus_ante + II);
}

interior vacuum
probare_scaffoldare_uuidv5(EntitasRepositorium* repo)
{
    Entitas* ent;

    imprimere("  scaffoldare_uuidv5...\n");

    ent = repo->entitas_scaffoldare(repo->datum, "Test", "uuid-check");
    CREDO_NON_NIHIL(ent);

    /* Scaffoldata entitas debet habere UUIDv5 (version digit = 5) */
    CREDO_VERUM(uuid_est_v5(*ent->id));
    CREDO_FALSUM(uuid_est_v7(*ent->id));
}

interior vacuum
probare_genus_contains_relationes(EntitasRepositorium* repo)
{
    Entitas* genus_radix;
    Entitas* genus_unique;
    Entitas* genus_unique_deep;
     chorda* contains_genus;
        Xar* relationes;

    imprimere("  genus_contains_relationes...\n");

    /* Usare genus unicum pro evitare conflictus cum aliis tests */
    /* Scaffoldare entitatem cum genere profundo pro triggere hierarchiam */
    repo->entitas_scaffoldare(repo->datum,
        "UniqueGenusTest::Deep::Hierarchy", "trigger");

    /* Genus::Genus (radix) */
    genus_radix = repo->entitas_scaffoldare(repo->datum, "Genus",
        "Genus");
    CREDO_NON_NIHIL(genus_radix);

    contains_genus =
        chorda_internare_ex_literis(internamentum_globale(),
        "contains");

    /* Genus::Genus debet habere "contains" relationes */
    relationes = repo->capere_entitates_relatae(repo->datum,
        genus_radix, contains_genus);
    CREDO_NON_NIHIL(relationes);
    CREDO_VERUM(xar_numerus(relationes) >= I);

    /* Genus::UniqueGenusTest debet habere "contains" ad Genus::UniqueGenusTest::Deep */
    genus_unique = repo->entitas_scaffoldare(repo->datum, "Genus",
        "UniqueGenusTest");
    CREDO_NON_NIHIL(genus_unique);

    relationes = repo->capere_entitates_relatae(repo->datum,
        genus_unique, contains_genus);
    CREDO_NON_NIHIL(relationes);
    /* Saltem unam relationem (potest habere plus si test currit iterum) */
    CREDO_VERUM(xar_numerus(relationes) >= I);

    /* Genus::UniqueGenusTest::Deep debet habere "contains" ad Genus::UniqueGenusTest::Deep::Hierarchy */
    genus_unique_deep = repo->entitas_scaffoldare(repo->datum, "Genus",
        "UniqueGenusTest::Deep");
    CREDO_NON_NIHIL(genus_unique_deep);

    relationes = repo->capere_entitates_relatae(repo->datum,
        genus_unique_deep, contains_genus);
    CREDO_NON_NIHIL(relationes);
    CREDO_VERUM(xar_numerus(relationes) >= I);
}


/* ==================================================
 * Currere omnes probationes pro uno backend
 * ================================================== */

interior vacuum
currere_probationes_backend (
    EntitasRepositorium* repo)
{
    probare_entitas_creare(repo);
    probare_entitas_scaffoldare(repo);
    probare_proprietas_ponere(repo);
    probare_proprietas_delere(repo);
    probare_relatio_addere(repo);
    probare_relatio_delere(repo);
    probare_nota_addere(repo);
    probare_nota_delere(repo);
    probare_capere_radices(repo);
    probare_genus_hierarchia(repo);
    probare_entitas_delere(repo);
    probare_quaerere_textum(repo);
    probare_quaerere_cum_praefixo_notae(repo);
    probare_capere_relatio(repo);
    probare_capere_relationes_ad(repo);
    probare_scaffoldare_uuidv5(repo);
    probare_genus_contains_relationes(repo);
}


/* ==================================================
 * Probare Replay (solum pro nuntium backend)
 * ================================================== */

interior vacuum
probare_replay (
               Piscina* piscina,
    constans character* via)
{
    EntitasRepositorium* repo;
                 chorda* valor;
                    Xar* relatae;

    /* Delere file antiquum */
    (vacuum)filum_delere(via);

    /* PHASE 1: Creare et populare */
    imprimere("  Phase 1: Creare datum...\n");
    {
        Persistentia* pers;
             Entitas* root;
             Entitas* page;

        pers = persistentia_nuntium_creare(piscina, via);
        CREDO_NON_NIHIL(pers);

        repo = entitas_repositorium_creare(piscina, pers);
        CREDO_NON_NIHIL(repo);

        /* Creare entitates */
        root = repo->entitas_scaffoldare(repo->datum, "Root",
            "replay-root");
        repo->nota_addere(repo->datum, root, "#root");
        repo->proprietas_ponere(repo->datum, root, "name",
            "Replay Root");

        page = repo->entitas_scaffoldare(repo->datum, "Page",
            "replay-page");
        repo->proprietas_ponere(repo->datum, page, "title",
            "Test Page");

        repo->relatio_addere(repo->datum, root, "contains", page->id);

        /* Sync ad file */
        pers->sync(pers->datum);
        pers->claudere(pers->datum);
    }

    /* PHASE 2: Aperire et verificare replay */
    imprimere("  Phase 2: Aperire et verificare...\n");
    {
        Persistentia* pers;
             Entitas* root;
             Entitas* page;
              chorda* contains;

        /* Nova piscina pro simulare fresh start */
        /* (in realitate usamus eadem piscina sed repo est novum) */

        pers = persistentia_nuntium_aperire(piscina, via);
        CREDO_NON_NIHIL(pers);

        repo = entitas_repositorium_creare(piscina, pers);
        CREDO_NON_NIHIL(repo);

        /* Verificare root existit */
        root = repo->entitas_scaffoldare(repo->datum, "Root",
            "replay-root");
        CREDO_NON_NIHIL(root);

        valor = entitas_proprietas_capere(root,
            chorda_internare_ex_literis(
            internamentum_globale(), "name"));
        CREDO_NON_NIHIL(valor);
        CREDO_VERUM(chorda_aequalis_literis(*valor, "Replay Root"));

        /* Verificare page existit */
        page = repo->entitas_scaffoldare(repo->datum, "Page",
            "replay-page");
        CREDO_NON_NIHIL(page);

        valor = entitas_proprietas_capere(page,
            chorda_internare_ex_literis(
            internamentum_globale(), "title"));
        CREDO_NON_NIHIL(valor);
        CREDO_VERUM(chorda_aequalis_literis(*valor, "Test Page"));

        /* Verificare relatio existit */
        contains = chorda_internare_ex_literis(internamentum_globale(),
            "contains");
        relatae = repo->capere_entitates_relatae(repo->datum, root,
            contains);
        CREDO_NON_NIHIL(relatae);
        CREDO_AEQUALIS_I32(xar_numerus(relatae), I);

        imprimere("  Replay verificatum!\n");

        pers->claudere(pers->datum);
    }

    /* Cleanup */
    (vacuum)filum_delere(via);
}

interior vacuum
probare_continuare_post_replay (
               Piscina* piscina,
    constans character* via)
{
    /* Delere file antiquum */
    (vacuum)filum_delere(via);

    /* PHASE 1: Creare initiale datum */
    imprimere("  Phase 1: Creare initiale...\n");
    {
               Persistentia* pers;
        EntitasRepositorium* repo;

        pers = persistentia_nuntium_creare(piscina, via);
        CREDO_NON_NIHIL(pers);

        repo = entitas_repositorium_creare(piscina, pers);
        CREDO_NON_NIHIL(repo);

        repo->entitas_scaffoldare(repo->datum, "Entity", "first");
        repo->entitas_scaffoldare(repo->datum, "Entity", "second");

        pers->sync(pers->datum);
        pers->claudere(pers->datum);
    }

    /* PHASE 2: Aperire, addere plus, claudere */
    imprimere("  Phase 2: Aperire et addere...\n");
    {
               Persistentia* pers;
        EntitasRepositorium* repo;
                    Entitas* third;

        pers = persistentia_nuntium_aperire(piscina, via);
        CREDO_NON_NIHIL(pers);

        repo = entitas_repositorium_creare(piscina, pers);
        CREDO_NON_NIHIL(repo);

        /* Verificare duo existunt */
        CREDO_NON_NIHIL(repo->entitas_scaffoldare(repo->datum, "Entity",
            "first"));
        CREDO_NON_NIHIL(repo->entitas_scaffoldare(repo->datum, "Entity",
            "second"));

        /* Addere tertiam */
        third = repo->entitas_scaffoldare(repo->datum, "Entity",
            "third");
        CREDO_NON_NIHIL(third);
        repo->proprietas_ponere(repo->datum, third, "added",
            "in-phase-2");

        pers->sync(pers->datum);
        pers->claudere(pers->datum);
    }

    /* PHASE 3: Aperire et verificare omnia */
    imprimere("  Phase 3: Verificare omnia...\n");
    {
               Persistentia* pers;
        EntitasRepositorium* repo;
                    Entitas* first;
                    Entitas* second;
                    Entitas* third;
                     chorda* valor;

        pers = persistentia_nuntium_aperire(piscina, via);
        CREDO_NON_NIHIL(pers);

        repo = entitas_repositorium_creare(piscina, pers);
        CREDO_NON_NIHIL(repo);

        /* Verificare omnes tres existunt */
        first = repo->entitas_scaffoldare(repo->datum, "Entity",
            "first");
        second = repo->entitas_scaffoldare(repo->datum, "Entity",
            "second");
        third = repo->entitas_scaffoldare(repo->datum, "Entity",
            "third");

        CREDO_NON_NIHIL(first);
        CREDO_NON_NIHIL(second);
        CREDO_NON_NIHIL(third);

        /* Verificare proprietas addita in phase 2 */
        valor = entitas_proprietas_capere(third,
            chorda_internare_ex_literis(
            internamentum_globale(), "added"));
        CREDO_NON_NIHIL(valor);
        CREDO_VERUM(chorda_aequalis_literis(*valor, "in-phase-2"));

        imprimere("  Continuare verificatum!\n");

        pers->claudere(pers->datum);
    }

    /* Cleanup */
    (vacuum)filum_delere(via);
}


/* ==================================================
 * Probare Event Log Read Functions
 * ================================================== */

interior vacuum
probare_lectio_eventorum(Piscina* piscina)
{
           Persistentia* pers;
    EntitasRepositorium* repo;
                Entitas* ent_a;
                Entitas* ent_b;
                    Xar* eventus;
                Eventum* e;
                    i32  numerus;

    /* Creare repo */
    pers = persistentia_memoria_creare(piscina);
    CREDO_NON_NIHIL(pers);
    repo = entitas_repositorium_creare(piscina, pers);
    CREDO_NON_NIHIL(repo);

    /* Creare aliquot entitates */
    ent_a = repo->entitas_creare(repo->datum, "Page");
    CREDO_NON_NIHIL(ent_a);
    repo->proprietas_ponere(repo->datum, ent_a, "titulus", "Pagina A");

    ent_b = repo->entitas_creare(repo->datum, "Document");
    CREDO_NON_NIHIL(ent_b);
    repo->proprietas_ponere(repo->datum, ent_b, "titulus",
        "Documentum B");
    repo->nota_addere(repo->datum, ent_b, "#important");

    /* === Probare numerus_eventorum === */
    imprimere("  numerus_eventorum...\n");
    numerus = repo->numerus_eventorum(repo->datum);
    /* Minimum 5: 2 CREARE + 2 PROPRIETAS + 1 NOTA (plus Genus events) */
    CREDO_VERUM(numerus >= V);

    /* === Probare legere_omnes_eventus === */
    imprimere("  legere_omnes_eventus...\n");
    eventus = repo->legere_omnes_eventus(repo->datum);
    CREDO_NON_NIHIL(eventus);
    CREDO_VERUM(xar_numerus(eventus) >= V);

    /* Verificare primus eventus est CREARE */
    e = *(Eventum**)xar_obtinere(eventus, ZEPHYRUM);
    CREDO_NON_NIHIL(e);
    CREDO_AEQUALIS_I32((i32)e->genus, EVENTUS_CREARE_ENTITAS);

    /* === Probare legere_eventus_entitatis === */
    imprimere("  legere_eventus_entitatis...\n");
    eventus = repo->legere_eventus_entitatis(repo->datum, ent_a->id);
    CREDO_NON_NIHIL(eventus);
    /* ent_a: 1 CREARE + 1 EST_RELATIO + 1 PROPRIETAS >= 3 */
    CREDO_VERUM(xar_numerus(eventus) >= III);

    eventus = repo->legere_eventus_entitatis(repo->datum, ent_b->id);
    CREDO_NON_NIHIL(eventus);
    /* ent_b: 1 CREARE + 1 EST_RELATIO + 1 PROPRIETAS + 1 NOTA >= 4 */
    CREDO_VERUM(xar_numerus(eventus) >= IV);

    /* === Probare legere_eventus_post_indicem === */
    imprimere("  legere_eventus_post_indicem...\n");
    {
        i32 totalis = repo->numerus_eventorum(repo->datum);

        eventus = repo->legere_eventus_post_indicem(repo->datum, totalis
            - II);
        CREDO_NON_NIHIL(eventus);
        /* Ultimi 2 eventus */
        CREDO_AEQUALIS_I32(xar_numerus(eventus), II);

        eventus = repo->legere_eventus_post_indicem(repo->datum,
            ZEPHYRUM);
        CREDO_NON_NIHIL(eventus);
        CREDO_AEQUALIS_I32(xar_numerus(eventus), totalis);
    }

    /* === Probare legere_eventus_recentes === */
    imprimere("  legere_eventus_recentes...\n");
    eventus = repo->legere_eventus_recentes(repo->datum, II);
    CREDO_NON_NIHIL(eventus);
    CREDO_AEQUALIS_I32(xar_numerus(eventus), II);

    /* Verificare ultimus est NOTA */
    e = *(Eventum**)xar_obtinere(eventus, I);
    CREDO_NON_NIHIL(e);
    CREDO_AEQUALIS_I32((i32)e->genus, EVENTUS_ADDERE_NOTA);

    /* === Probare legere_eventus_generis_entitatis === */
    imprimere("  legere_eventus_generis_entitatis...\n");
    eventus = repo->legere_eventus_generis_entitatis(repo->datum,
        "Page");
    CREDO_NON_NIHIL(eventus);
    /* Page: 1 CREARE + 1 EST_RELATIO + 1 PROPRIETAS >= 3 */
    CREDO_VERUM(xar_numerus(eventus) >= III);

    eventus = repo->legere_eventus_generis_entitatis(repo->datum,
        "Document");
    CREDO_NON_NIHIL(eventus);
    /* Document: 1 CREARE + 1 EST_RELATIO + 1 PROPRIETAS + 1 NOTA >= 4 */
    CREDO_VERUM(xar_numerus(eventus) >= IV);

    eventus = repo->legere_eventus_generis_entitatis(repo->datum,
        "NonExistent");
    CREDO_NON_NIHIL(eventus);
    CREDO_AEQUALIS_I32(xar_numerus(eventus), ZEPHYRUM);

    /* === Probare legere_eventus_typi === */
    imprimere("  legere_eventus_typi...\n");
    eventus = repo->legere_eventus_typi(repo->datum,
        EVENTUS_CREARE_ENTITAS);
    CREDO_NON_NIHIL(eventus);
    /* Minimum 2: Page + Document (plus Genus entities) */
    CREDO_VERUM(xar_numerus(eventus) >= II);

    eventus = repo->legere_eventus_typi(repo->datum,
        EVENTUS_PONERE_PROPRIETAS);
    CREDO_NON_NIHIL(eventus);
    /* Minimum 2: titulus for Page + titulus for Document (plus Genus name props) */
    CREDO_VERUM(xar_numerus(eventus) >= II);

    eventus = repo->legere_eventus_typi(repo->datum,
        EVENTUS_ADDERE_NOTA);
    CREDO_NON_NIHIL(eventus);
    CREDO_AEQUALIS_I32(xar_numerus(eventus), I);

    eventus = repo->legere_eventus_typi(repo->datum,
        EVENTUS_DELERE_ENTITAS);
    CREDO_NON_NIHIL(eventus);
    CREDO_AEQUALIS_I32(xar_numerus(eventus), ZEPHYRUM);

    imprimere("  Lectio eventorum verificata!\n");
}


/* ==================================================
 * Probare Validation (Schema-Aware)
 * ================================================== */

interior vacuum
probare_validation(Piscina* piscina)
{
           Persistentia* pers;
    EntitasRepositorium* repo;
                Entitas* typus_sem;
                Entitas* prop_def;
                Entitas* item;
                Entitas* found_def;
             Proprietas* prop;
                 chorda* genus_item;
                 chorda* nomen_price;
                    s32  valor_s32;
                    b32  validum;

    /* Creare repo */
    pers = persistentia_memoria_creare(piscina);
    CREDO_NON_NIHIL(pers);
    repo = entitas_repositorium_creare(piscina, pers);
    CREDO_NON_NIHIL(repo);

    /* === Creare TypusSemanticus === */
    imprimere("  creare TypusSemanticus...\n");
    typus_sem = repo->entitas_scaffoldare(repo->datum,
        "TypusSemanticus", "Currency::USD");
    CREDO_NON_NIHIL(typus_sem);
    repo->proprietas_ponere(repo->datum, typus_sem, "name",
        "Currency::USD");
    repo->proprietas_ponere(repo->datum, typus_sem, "typus_literalis",
        "s32");

    /* === Creare ProprietasDefinitio cum relatio "est" === */
    imprimere("  creare ProprietasDefinitio...\n");
    prop_def = repo->entitas_creare(repo->datum, "ProprietasDefinitio");
    CREDO_NON_NIHIL(prop_def);

    /* Definire: Item.price --[est]--> TypusSemanticus::Currency::USD */
    repo->proprietas_ponere(repo->datum, prop_def, "entitas_genus",
        "Item");
    repo->proprietas_ponere(repo->datum, prop_def, "name", "price");
    repo->relatio_addere(repo->datum, prop_def, "est", typus_sem->id);

    /* === Probare invenire ProprietasDefinitio === */
    imprimere("  invenire ProprietasDefinitio...\n");
    genus_item = chorda_internare_ex_literis(internamentum_globale(),
        "Item");
    nomen_price = chorda_internare_ex_literis(internamentum_globale(),
        "price");

    found_def = entitas_repositorium_proprietas_definitio_invenire(
        repo, genus_item, nomen_price);
    CREDO_NON_NIHIL(found_def);
    CREDO_AEQUALIS_PTR(found_def, prop_def);

    /* === Creare Item cum proprietate valida === */
    imprimere("  validare proprietas valida...\n");
    item = repo->entitas_creare(repo->datum, "Item");
    CREDO_NON_NIHIL(item);
    repo->proprietas_ponere(repo->datum, item, "price", "9999");

    /* Validare - debet succedere */
    validum = entitas_repositorium_proprietas_validare(repo, item,
        nomen_price);
    CREDO_VERUM(validum);

    /* Verificare typus_semanticus set */
    prop = entitas_proprietas_capere_plena(item, nomen_price);
    CREDO_NON_NIHIL(prop);
    CREDO_NON_NIHIL(prop->typus_semanticus);
    CREDO_VERUM(chorda_aequalis_literis(*prop->typus_semanticus,
        "Currency::USD"));

    /* Verificare parsing cache */
    CREDO_VERUM(prop->parsitus_validus);
    CREDO_AEQUALIS_I32((i32)prop->typus_literalis, TYPUS_S32);
    CREDO_AEQUALIS_S32(prop->parsitus.ut_s32, 9999);

    /* Verificare typed accessor */
    CREDO_VERUM(entitas_proprietas_capere_s32(item, nomen_price,
        &valor_s32));
    CREDO_AEQUALIS_S32(valor_s32, 9999);

    /* === Creare Item cum proprietate invalida === */
    imprimere("  validare proprietas invalida...\n");
    item = repo->entitas_creare(repo->datum, "Item");
    CREDO_NON_NIHIL(item);
    repo->proprietas_ponere(repo->datum, item, "price", "not-a-number");

    /* Validare - debet fallere */
    validum = entitas_repositorium_proprietas_validare(repo, item,
        nomen_price);
    CREDO_FALSUM(validum);

    /* === Probare validare sine schema === */
    imprimere("  validare sine schema...\n");
    {
        chorda* nomen_desc;

        nomen_desc =
            chorda_internare_ex_literis(internamentum_globale(),
            "description");
        repo->proprietas_ponere(repo->datum, item, "description",
            "Some text");

        /* Nulla ProprietasDefinitio pro "description" - debet succedere (no schema = no validation) */
        validum = entitas_repositorium_proprietas_validare(repo, item,
            nomen_desc);
        CREDO_VERUM(validum);
    }

    /* === Probare entitas_repositorium_validare (omnes proprietates) === */
    imprimere("  validare omnes proprietates...\n");
    {
        Entitas* good_item;
        Entitas* bad_item;

        /* Item cum omnibus proprietatibus validis */
        good_item = repo->entitas_creare(repo->datum, "Item");
        repo->proprietas_ponere(repo->datum, good_item, "price", "100");
        repo->proprietas_ponere(repo->datum, good_item, "name",
            "Good Item");

        validum = entitas_repositorium_validare(repo, good_item);
        CREDO_VERUM(validum);

        /* Item cum proprietate invalida */
        bad_item = repo->entitas_creare(repo->datum, "Item");
        repo->proprietas_ponere(repo->datum, bad_item, "price",
            "invalid");

        validum = entitas_repositorium_validare(repo, bad_item);
        CREDO_FALSUM(validum);
    }

    imprimere("  Validation verificata!\n");
}


/* ==================================================
 * Probare Automatic Genus Creation
 * ================================================== */

interior vacuum
probare_genus_automaticum(Piscina* piscina)
{
           Persistentia* pers;
    EntitasRepositorium* repo;
                Entitas* article;
                Entitas* genus_article;
                Entitas* prop_def;
                Entitas* genus_prop_def;
                 chorda* genus_name;
                 chorda* name_prop;

    /* Creare repo */
    pers = persistentia_memoria_creare(piscina);
    CREDO_NON_NIHIL(pers);
    repo = entitas_repositorium_creare(piscina, pers);
    CREDO_NON_NIHIL(repo);

    /* === Probare: entitas_creare debet creare Genus automatice === */
    imprimere("  entitas_creare creat Genus...\n");
    article = repo->entitas_creare(repo->datum, "Article");
    CREDO_NON_NIHIL(article);

    /* Verificare Genus::Article existit */
    genus_article = repo->entitas_scaffoldare(repo->datum, "Genus",
        "Article");
    CREDO_NON_NIHIL(genus_article);

    /* Verificare habet "name" proprietas */
    genus_name = chorda_internare_ex_literis(internamentum_globale(),
        "name");
    name_prop = entitas_proprietas_capere(genus_article, genus_name);
    CREDO_NON_NIHIL(name_prop);
    CREDO_VERUM(chorda_aequalis_literis(*name_prop, "Article"));

    /* === Probare: entitas_scaffoldare debet creare Genus automatice === */
    imprimere("  entitas_scaffoldare creat Genus...\n");
    prop_def = repo->entitas_scaffoldare(repo->datum,
        "ProprietasDefinitio", "test-prop");
    CREDO_NON_NIHIL(prop_def);

    /* Verificare Genus::ProprietasDefinitio existit */
    genus_prop_def = repo->entitas_scaffoldare(repo->datum, "Genus",
        "ProprietasDefinitio");
    CREDO_NON_NIHIL(genus_prop_def);

    /* Verificare habet "name" proprietas */
    name_prop = entitas_proprietas_capere(genus_prop_def, genus_name);
    CREDO_NON_NIHIL(name_prop);
    CREDO_VERUM(chorda_aequalis_literis(*name_prop,
        "ProprietasDefinitio"));

    /* === Probare: Genus::Genus debet existere (meta-genus) === */
    imprimere("  Genus::Genus existit...\n");
    {
        Entitas* genus_genus;

        genus_genus = repo->entitas_scaffoldare(repo->datum, "Genus",
            "Genus");
        CREDO_NON_NIHIL(genus_genus);

        name_prop = entitas_proprietas_capere(genus_genus, genus_name);
        CREDO_NON_NIHIL(name_prop);
        CREDO_VERUM(chorda_aequalis_literis(*name_prop, "Genus"));
    }

    imprimere("  Genus automaticum verificatum!\n");
}


/* ==================================================
 * Principale
 * ================================================== */

interior vacuum
_sectio_prima (
    CredoContextus* c)
{
    EntitasRepositorium* repo;

    repo = _creare_repo_memoria(c->piscina);
    CREDO_NON_NIHIL(repo);
    currere_probationes_backend(repo);
}

interior vacuum
_sectio_secunda (
    CredoContextus* c)
{
           Persistentia* pers;
    EntitasRepositorium* repo;
     constans character* via = _in_area(c, "/repositorium.log");

    pers = _creare_pers_nuntium(c->piscina, via);
    CREDO_NON_NIHIL(pers);
    repo = entitas_repositorium_creare(c->piscina, pers);
    CREDO_NON_NIHIL(repo);
    currere_probationes_backend(repo);
    pers->claudere(pers->datum);

    /* scriptor clausus sit: Windows plagulam apertam non delet, et area
     * sectionis cum numero processus in effusione relicta nominatur */
    CREDO_VERUM(filum_delere(via));
}

interior vacuum
_sectio_tertia (
    CredoContextus* c)
{
    probare_replay(c->piscina,
        _in_area(c, "/repositorium.log"));
}

interior vacuum
_sectio_quarta (
    CredoContextus* c)
{
    probare_continuare_post_replay(c->piscina,
        _in_area(c, "/repositorium.log"));
}

interior vacuum
_sectio_quinta (
    CredoContextus* c)
{
    probare_lectio_eventorum(c->piscina);
}

interior vacuum
_sectio_sexta (
    CredoContextus* c)
{
    probare_validation(c->piscina);
}

interior vacuum
_sectio_septima (
    CredoContextus* c)
{
    probare_genus_automaticum(c->piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "Backend: Memoria", _sectio_prima, NIHIL, NIHIL, NIHIL, NIHIL },
    { "Backend: Nuntium", _sectio_secunda, NIHIL, NIHIL, NIHIL, NIHIL },
    { "Probare Replay (Nuntium)", _sectio_tertia, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "Probare Continuare Post Replay", _sectio_quarta, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "Probare Lectio Eventorum", _sectio_quinta, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "Probare Validation", _sectio_sexta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "Probare Genus Automaticum", _sectio_septima, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("entitas_repositorium", SECTIONES);
}
