#!/bin/bash

# officina/cursor_porta.sh - PORTA 'cursor' (M5b I.8): suitae indicis
# officina/probationes/fixa/cursor_transitus.txt in machinula
# currunt, quaeque PRAETERIIT cum effusione = NATIVA ex arbore
# praesenti capta. Suita indicis quae non iam transit = REGRESSA,
# exitus 1 (crepido spec A2: quod semel transit, transire pergit).
#
# REGRESSA ex mutatione extra officinam (suita nunc functionem
# hospitis vocat quam machinula nondum habet): linea ex indice
# tollitur cum commentario '#' causam nominante - numquam tacite.
#
# Praesupponit: ./compile_tests.sh cucurrit (archivum
# build/probationes/libradix.a recens - captare.sh vetus recusat).
# <porta titulus="cursor" gradus="fusio" tegit="officina/captare.sh officina/cursor.sh officina/cursor_porta.sh officina/fontes/* officina/instrumenta/* officina/probationes/fixa/cursor_transitus.txt silva/fontes/* include/* lib/*.c probationes/probatio_*.c" translatio="numquam"/>

set -u
OFF_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$OFF_DIR/.."
exec ./officina/cursor.sh -porta
