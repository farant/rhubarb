/* credo_windows.h - lexicon POSIX minimum pro credo.c sub Windows
 *
 * PRIVATUM credo.c (in lib/, non in include/): credo nullam
 * bibliothecam praeter chordam et piscinam trahit, ergo sutura
 * platformae domus (filum, iter_directoria) ei non patet. Hic nomina
 * POSIX quae corpus credo.c vocat super Win32 implentur, ut corpus
 * ipsum intactum maneat:
 *
 *   opendir / readdir / closedir    FindFirstFileA / FindNextFileA
 *   lstat + S_ISDIR                 GetFileAttributesA
 *   unlink / rmdir / mkdir          DeleteFileA / RemoveDirectoryA /
 *                                   CreateDirectoryA
 *   getpid                          GetCurrentProcessId
 *   setenv / unsetenv               _putenv_s
 *
 * NON hic: furca (fork/waitpid) - Windows eam non habet; vide ramum
 * _WIN32 circa credo_processus_incipere in credo.c.
 *
 * ORDO: <windows.h> ANTE latina.h includendum est (numeri Romani et
 * verba latina macra sunt; capita Windows ea ut nomina adhibent) -
 * credo.c id in capite suo facit. Haec plagula POST latina.h et
 * capita normae venit.
 *
 * lstat: punctum reparationis (nexus, iunctura) NUMQUAM ut
 * directorium nuntiatur - _credo_arborem_delere ergo nexum ipsum
 * removet, numquam destinationem intrat (idem pactum ac lstat POSIX).
 */

#ifndef CREDO_WINDOWS_H
#define CREDO_WINDOWS_H

nomen integer pid_t;

structura dirent
{
    character d_name[MAX_PATH];
};

nomen structura
{
              HANDLE  ansa;
    WIN32_FIND_DATAA  inventum;
                 b32  primum_pendet;
    structura dirent  introitus;
} DIR;

interior DIR*
_credo_vicarius_opendir (
    constans character* via)
{
              DIR* d;
        character  exemplar[MAX_PATH];
    memoriae_index  ln;

    ln = strlen(via);
    si (ln + III > magnitudo(exemplar))
    {
        redde NIHIL;
    }
    memcpy(exemplar, via, ln);
    memcpy(exemplar + ln, "\\*", III);

    d = (DIR*)malloc(magnitudo(DIR));
    si (d == NIHIL)
    {
        redde NIHIL;
    }
    d->ansa = FindFirstFileA(exemplar, &d->inventum);
    si (d->ansa == INVALID_HANDLE_VALUE)
    {
        free(d);
        redde NIHIL;
    }
    d->primum_pendet = VERUM;
    redde d;
}

interior structura dirent*
_credo_vicarius_readdir (
    DIR* d)
{
    si (d->primum_pendet)
    {
        d->primum_pendet = FALSUM;
    }
    alioquin si (!FindNextFileA(d->ansa, &d->inventum))
    {
        redde NIHIL;
    }
    strcpy(d->introitus.d_name, d->inventum.cFileName);
    redde &d->introitus;
}

interior integer
_credo_vicarius_closedir (
    DIR* d)
{
    (vacuum)FindClose(d->ansa);
    free(d);
    redde ZEPHYRUM;
}

interior integer
_credo_vicarius_lstat (
    constans character* via,
        structura stat* st)
{
    DWORD attributa;
    DWORD error;

    memset(st, ZEPHYRUM, magnitudo(*st));
    attributa = GetFileAttributesA(via);
    si (attributa == INVALID_FILE_ATTRIBUTES)
    {
        error = GetLastError();
        errno = (error == ERROR_FILE_NOT_FOUND
                 || error == ERROR_PATH_NOT_FOUND) ? ENOENT : EACCES;
        redde -I;
    }
    si (   (attributa & FILE_ATTRIBUTE_DIRECTORY) != ZEPHYRUM
        && (attributa & FILE_ATTRIBUTE_REPARSE_POINT) == ZEPHYRUM)
    {
        st->st_mode = (insignatus brevis)_S_IFDIR;
    }
    alioquin
    {
        st->st_mode = (insignatus brevis)_S_IFREG;
    }
    redde ZEPHYRUM;
}

/* nexus ad directorium per RemoveDirectoryA solum tollitur */
interior integer
_credo_vicarius_unlink (
    constans character* via)
{
    si (DeleteFileA(via) || RemoveDirectoryA(via))
    {
        redde ZEPHYRUM;
    }
    redde -I;
}

#define opendir(v)   _credo_vicarius_opendir(v)
#define readdir(d)   _credo_vicarius_readdir(d)
#define closedir(d)  _credo_vicarius_closedir(d)
#define lstat(v, s)  _credo_vicarius_lstat((v), (s))
#define S_ISDIR(m)   (((m) & _S_IFMT) == _S_IFDIR)
#define unlink(v)    _credo_vicarius_unlink(v)
#define rmdir(v)     (RemoveDirectoryA(v) ? ZEPHYRUM : -I)
#define mkdir(v, m)  (CreateDirectoryA((v), NIHIL) ? ZEPHYRUM : -I)
#define getpid()     ((integer)GetCurrentProcessId())
/* _putenv_s valorem semper superscribit (credo 'superscribe' I solum
 * vocat); valor vacuus = variabilis sublata */
#define setenv(n, v, superscribe)  _putenv_s((n), (v))
#define unsetenv(n)                _putenv_s((n), "")

#endif /* CREDO_WINDOWS_H */
