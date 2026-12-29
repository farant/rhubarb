#!/bin/bash

# officina/auspex_posix.sh - certificatio formarum systema_posix.h
# (exemplar auspex: clang consentit aut dissentit)
#
# Duae TU eandem TABULAM assertionum compilant:
#   TU verum:    capita VERA (<sys/stat.h>, <sys/time.h>)
#   TU nostrum:  systema_posix.h + praeludium (typi systema_c89.h)
# Ambae virides => formae nostrae ≡ formae hospitis (sizeof + offset
# omnium camporum + valores macrorum). Forma falsa = corruptio
# memoriae tacita interpretata - haec porta ante machinulam stat.
#
# TABULAE PRO HOSPITE (officina M6 I.4): macos tabulam Darwin arm64
# contra systema_posix.h ipsam certificat (exitus immutatus); linux
# tabulam Linux x86-64 contra textum COMPOSITUM (./officina/lexicon.sh:
# communis + silva/fontes/systema_linux.h), sub clang ET gcc. Tabula
# Linux per turmas crescit - sectio 'nondum' formas Darwin adhuc fert
# et NON certificatur.
#
# Usus: ./officina/auspex_posix.sh   # ex radice repositorii

set -u
OFF_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RADIX_DIR="$(cd "$OFF_DIR/.." && pwd)"
cd "$RADIX_DIR"

GEN_DIR="$OFF_DIR/build/auspex_posix"
mkdir -p "$GEN_DIR"

# HOSPES: macos | linux | windows (tools/hospes.sh, una sedes)
source "$RADIX_DIR/tools/hospes.sh"
case "$HOSPES" in
    macos|linux|windows) ;;
    *) echo "auspex_posix: hospiti $HOSPES tabula nulla" >&2; exit 2 ;;
esac

# ==================================================================
# WINDOWS x64 (bibliotheca C Microsoft; cl 19.52 mensum, officina M6
# II.6). Textus: communis + silva/fontes/systema_posix_windows.h, post
# caput C89 pro Windows compositum. In Windows lexicon strui nondum
# potest (instrumenta officinae opus VII): textus in Mac componitur
#   { ./officina/lexicon.sh -c89 -hospes windows;
#     ./officina/lexicon.sh -hospes windows; } > textus.h
# et hic per '-textus <via>' datur. Porta domus NON est (decretum D6).
#
# TRES TU:
#   verum   capita VERA Microsoft + tabula assertionum
#   nostrum textus noster solus + eadem tabula
#   ambo    capita vera + declarationes NOSTRAE functionum: cl
#           redeclarationem discordem recusat (C2371 / C2373)
# Parametrum discors (C4028-C4031) error est, non monitum; C4273
# ('inconsistent dll linkage': declaratio nostra sine dllimport)
# monitum manet et exspectatur.
# NON certificata: 'stat' in TU ambo (caput Microsoft eam ut functionem
# inline staticam definit - redeclaratio externa nexum mutaret; forma
# structurae et valores certificantur, signatura non).
# ==================================================================
if [ "$HOSPES" = windows ]; then
    TEXTUS=""
    if [ "${1:-}" = "-textus" ] && [ -n "${2:-}" ]; then
        TEXTUS="$2"
    fi
    [ -s "$TEXTUS" ] || {
        echo "auspex_posix: in Windows '-textus <via>' poscitur (textus in Mac compositus)" >&2
        exit 2
    }
    #   T|typus|magnitudo|signatus (1, 0, aut -)
    #   M|macrum|valor
    #   O|structura|campus|offset|magnitudo   ('struct <structura>')
    #   P|typus|campus|offset|magnitudo       (typus per typedef
    #                                          nominatus: formae Win32)
    #   E|titulus|expressio                   (expressio vera esse debet)
    # Lineae Win32 (M6 2b.2) ex programmate sub cl 19.52 currente
    # scriptae (sizeof / offsetof / valores impressi), non ex
    # documentis.
    TABULA_WINDOWS="\
T|intptr_t|8|1
T|int8_t|1|1
T|int16_t|2|1
T|int32_t|4|1
T|int64_t|8|1
T|uint8_t|1|0
T|uint16_t|2|0
T|uint32_t|4|0
T|uint64_t|8|0
T|dev_t|4|0
T|ino_t|2|0
T|off_t|4|1
T|struct stat|48|-
O|stat|st_dev|0|4
O|stat|st_ino|4|2
O|stat|st_mode|6|2
O|stat|st_nlink|8|2
O|stat|st_uid|10|2
O|stat|st_gid|12|2
O|stat|st_rdev|16|4
O|stat|st_size|20|4
O|stat|st_atime|24|8
O|stat|st_mtime|32|8
O|stat|st_ctime|40|8
M|S_IFMT|0170000
M|S_IFDIR|0040000
M|S_IFREG|0100000
M|O_RDONLY|0
M|O_WRONLY|1
M|O_RDWR|2
M|O_APPEND|8
M|O_CREAT|256
M|O_TRUNC|512
M|O_EXCL|1024
M|O_TEXT|16384
M|O_BINARY|32768
M|ENOENT|2
M|EINTR|4
M|EIO|5
M|EAGAIN|11
M|EEXIST|17
M|ENAMETOOLONG|38
M|ECONNABORTED|106
M|EINPROGRESS|112
M|EISCONN|113
M|ENOTSUP|129
M|EWOULDBLOCK|140
M|_WIN32|1
M|_WIN64|1
T|DWORD|4|0
T|LONG|4|1
T|ULONG|4|0
T|PUCHAR|8|-
T|NTSTATUS|4|1
T|BCRYPT_ALG_HANDLE|8|-
T|ULONGLONG|8|0
T|BOOL|4|1
T|WORD|2|0
T|BYTE|1|0
T|UINT|4|0
T|SIZE_T|8|0
T|ULONG_PTR|8|0
T|LONGLONG|8|1
T|HANDLE|8|-
T|LPVOID|8|-
T|FILETIME|8|-
T|ULARGE_INTEGER|8|-
T|LARGE_INTEGER|8|-
T|WIN32_FIND_DATAA|320|-
T|WIN32_FILE_ATTRIBUTE_DATA|36|-
T|STARTUPINFOA|104|-
T|PROCESS_INFORMATION|24|-
T|SECURITY_ATTRIBUTES|24|-
T|JOBOBJECT_BASIC_LIMIT_INFORMATION|64|-
T|IO_COUNTERS|48|-
T|JOBOBJECT_EXTENDED_LIMIT_INFORMATION|144|-
T|PROCESS_MEMORY_COUNTERS|72|-
T|GET_FILEEX_INFO_LEVELS|4|-
T|JOBOBJECTINFOCLASS|4|-
P|FILETIME|dwLowDateTime|0|4
P|FILETIME|dwHighDateTime|4|4
P|ULARGE_INTEGER|u.LowPart|0|4
P|ULARGE_INTEGER|u.HighPart|4|4
P|ULARGE_INTEGER|QuadPart|0|8
P|LARGE_INTEGER|u.LowPart|0|4
P|LARGE_INTEGER|u.HighPart|4|4
P|LARGE_INTEGER|QuadPart|0|8
P|WIN32_FIND_DATAA|dwFileAttributes|0|4
P|WIN32_FIND_DATAA|ftCreationTime|4|8
P|WIN32_FIND_DATAA|ftLastAccessTime|12|8
P|WIN32_FIND_DATAA|ftLastWriteTime|20|8
P|WIN32_FIND_DATAA|nFileSizeHigh|28|4
P|WIN32_FIND_DATAA|nFileSizeLow|32|4
P|WIN32_FIND_DATAA|dwReserved0|36|4
P|WIN32_FIND_DATAA|dwReserved1|40|4
P|WIN32_FIND_DATAA|cFileName|44|260
P|WIN32_FIND_DATAA|cAlternateFileName|304|14
P|WIN32_FILE_ATTRIBUTE_DATA|dwFileAttributes|0|4
P|WIN32_FILE_ATTRIBUTE_DATA|ftCreationTime|4|8
P|WIN32_FILE_ATTRIBUTE_DATA|ftLastAccessTime|12|8
P|WIN32_FILE_ATTRIBUTE_DATA|ftLastWriteTime|20|8
P|WIN32_FILE_ATTRIBUTE_DATA|nFileSizeHigh|28|4
P|WIN32_FILE_ATTRIBUTE_DATA|nFileSizeLow|32|4
P|STARTUPINFOA|cb|0|4
P|STARTUPINFOA|lpReserved|8|8
P|STARTUPINFOA|lpDesktop|16|8
P|STARTUPINFOA|lpTitle|24|8
P|STARTUPINFOA|dwX|32|4
P|STARTUPINFOA|dwY|36|4
P|STARTUPINFOA|dwXSize|40|4
P|STARTUPINFOA|dwYSize|44|4
P|STARTUPINFOA|dwXCountChars|48|4
P|STARTUPINFOA|dwYCountChars|52|4
P|STARTUPINFOA|dwFillAttribute|56|4
P|STARTUPINFOA|dwFlags|60|4
P|STARTUPINFOA|wShowWindow|64|2
P|STARTUPINFOA|cbReserved2|66|2
P|STARTUPINFOA|lpReserved2|72|8
P|STARTUPINFOA|hStdInput|80|8
P|STARTUPINFOA|hStdOutput|88|8
P|STARTUPINFOA|hStdError|96|8
T|STARTUPINFOEXA|112|-
P|STARTUPINFOEXA|StartupInfo|0|104
P|STARTUPINFOEXA|lpAttributeList|104|8
T|LPPROC_THREAD_ATTRIBUTE_LIST|8|-
T|DWORD_PTR|8|0
T|JOBOBJECT_BASIC_PROCESS_ID_LIST|16|-
P|JOBOBJECT_BASIC_PROCESS_ID_LIST|NumberOfAssignedProcesses|0|4
P|JOBOBJECT_BASIC_PROCESS_ID_LIST|NumberOfProcessIdsInList|4|4
P|JOBOBJECT_BASIC_PROCESS_ID_LIST|ProcessIdList|8|8
M|JobObjectBasicProcessIdList|3
M|CREATE_SUSPENDED|4
M|EXTENDED_STARTUPINFO_PRESENT|524288
M|STARTF_USESTDHANDLES|256
M|HANDLE_FLAG_INHERIT|1
M|GENERIC_READ|2147483648
M|FILE_SHARE_READ|1
M|FILE_SHARE_WRITE|2
M|OPEN_EXISTING|3
M|PROC_THREAD_ATTRIBUTE_HANDLE_LIST|131074
M|STILL_ACTIVE|259
M|BCRYPT_USE_SYSTEM_PREFERRED_RNG|2
M|ERROR_ACCESS_DENIED|5
M|ERROR_NOT_ENOUGH_MEMORY|8
M|ERROR_INVALID_NAME|123
M|ERROR_BAD_EXE_FORMAT|193
M|ERROR_MORE_DATA|234
M|ERROR_DIRECTORY|267
M|ENOEXEC|8
P|PROCESS_INFORMATION|hProcess|0|8
P|PROCESS_INFORMATION|hThread|8|8
P|PROCESS_INFORMATION|dwProcessId|16|4
P|PROCESS_INFORMATION|dwThreadId|20|4
P|SECURITY_ATTRIBUTES|nLength|0|4
P|SECURITY_ATTRIBUTES|lpSecurityDescriptor|8|8
P|SECURITY_ATTRIBUTES|bInheritHandle|16|4
P|JOBOBJECT_BASIC_LIMIT_INFORMATION|PerProcessUserTimeLimit|0|8
P|JOBOBJECT_BASIC_LIMIT_INFORMATION|PerJobUserTimeLimit|8|8
P|JOBOBJECT_BASIC_LIMIT_INFORMATION|LimitFlags|16|4
P|JOBOBJECT_BASIC_LIMIT_INFORMATION|MinimumWorkingSetSize|24|8
P|JOBOBJECT_BASIC_LIMIT_INFORMATION|MaximumWorkingSetSize|32|8
P|JOBOBJECT_BASIC_LIMIT_INFORMATION|ActiveProcessLimit|40|4
P|JOBOBJECT_BASIC_LIMIT_INFORMATION|Affinity|48|8
P|JOBOBJECT_BASIC_LIMIT_INFORMATION|PriorityClass|56|4
P|JOBOBJECT_BASIC_LIMIT_INFORMATION|SchedulingClass|60|4
P|IO_COUNTERS|ReadOperationCount|0|8
P|IO_COUNTERS|WriteOperationCount|8|8
P|IO_COUNTERS|OtherOperationCount|16|8
P|IO_COUNTERS|ReadTransferCount|24|8
P|IO_COUNTERS|WriteTransferCount|32|8
P|IO_COUNTERS|OtherTransferCount|40|8
P|JOBOBJECT_EXTENDED_LIMIT_INFORMATION|BasicLimitInformation|0|64
P|JOBOBJECT_EXTENDED_LIMIT_INFORMATION|IoInfo|64|48
P|JOBOBJECT_EXTENDED_LIMIT_INFORMATION|ProcessMemoryLimit|112|8
P|JOBOBJECT_EXTENDED_LIMIT_INFORMATION|JobMemoryLimit|120|8
P|JOBOBJECT_EXTENDED_LIMIT_INFORMATION|PeakProcessMemoryUsed|128|8
P|JOBOBJECT_EXTENDED_LIMIT_INFORMATION|PeakJobMemoryUsed|136|8
P|PROCESS_MEMORY_COUNTERS|cb|0|4
P|PROCESS_MEMORY_COUNTERS|PageFaultCount|4|4
P|PROCESS_MEMORY_COUNTERS|PeakWorkingSetSize|8|8
P|PROCESS_MEMORY_COUNTERS|WorkingSetSize|16|8
P|PROCESS_MEMORY_COUNTERS|QuotaPeakPagedPoolUsage|24|8
P|PROCESS_MEMORY_COUNTERS|QuotaPagedPoolUsage|32|8
P|PROCESS_MEMORY_COUNTERS|QuotaPeakNonPagedPoolUsage|40|8
P|PROCESS_MEMORY_COUNTERS|QuotaNonPagedPoolUsage|48|8
P|PROCESS_MEMORY_COUNTERS|PagefileUsage|56|8
P|PROCESS_MEMORY_COUNTERS|PeakPagefileUsage|64|8
M|TRUE|1
M|FALSE|0
M|MAX_PATH|260
M|INFINITE|4294967295
M|INVALID_FILE_ATTRIBUTES|4294967295
E|ansa_invalida|((long long)INVALID_HANDLE_VALUE) == -1
M|ERROR_FILE_NOT_FOUND|2
M|ERROR_PATH_NOT_FOUND|3
M|FILE_ATTRIBUTE_DIRECTORY|16
M|FILE_ATTRIBUTE_READONLY|1
M|FILE_ATTRIBUTE_REPARSE_POINT|1024
M|FILE_MAP_ALL_ACCESS|983071
M|JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE|8192
M|MOVEFILE_REPLACE_EXISTING|1
M|PAGE_READWRITE|4
M|PROCESS_QUERY_LIMITED_INFORMATION|4096
M|PROCESS_VM_READ|16
M|SEM_FAILCRITICALERRORS|1
M|SEM_NOGPFAULTERRORBOX|2
M|SEM_NOOPENFILEERRORBOX|32768
M|WAIT_TIMEOUT|258
M|WAIT_OBJECT_0|0
M|GetFileExInfoStandard|0
M|JobObjectExtendedLimitInformation|9
M|_LK_NBLCK|2
M|_LK_UNLCK|0
M|_LK_LOCK|1
M|_LK_NBRLCK|4
M|_LK_RLCK|3
M|_O_RDONLY|0
M|_O_WRONLY|1
M|_O_RDWR|2
M|_O_APPEND|8
M|_O_CREAT|256
M|_O_TRUNC|512
M|_O_EXCL|1024
M|_O_BINARY|32768
M|_O_TEXT|16384
M|EACCES|13
M|_WRITE_ABORT_MSG|1
M|_CALL_REPORTFAULT|2
M|_S_IFMT|0170000
M|_S_IFDIR|0040000
M|_S_IFREG|0100000
M|_S_IREAD|0000400
M|_S_IWRITE|0000200
M|_S_IEXEC|64
M|_O_NOINHERIT|128
M|EACCES|13
P|ULARGE_INTEGER|u|0|8"

    emittere_asserta_windows () {
        local n=0
        local genus a b c d
        while IFS='|' read -r genus a b c d; do
            [ -n "$genus" ] || continue
            n=$((n + 1))
            case "$genus" in
                T)
                    echo "typedef char assertum_${n}_magnitudo[(sizeof(${a}) == ${b}) ? 1 : -1];"
                    if [ "$c" != "-" ]; then
                        echo "typedef char assertum_${n}_signum[((((${a})-1) < ((${a})0)) == ${c}) ? 1 : -1];"
                    fi
                    ;;
                M)
                    echo "typedef char assertum_${n}_valor_${a}[((${a}) == (${b})) ? 1 : -1];"
                    ;;
                P)
                    echo "typedef char assertum_${n}_offset[(((char*)&(((${a}*)0)->${b})) - (char*)0 == ${c}) ? 1 : -1];"
                    echo "typedef char assertum_${n}_latitudo[(sizeof(((${a}*)0)->${b}) == ${d}) ? 1 : -1];"
                    ;;
                E)
                    echo "typedef char assertum_${n}_${a}[(${b}) ? 1 : -1];"
                    ;;
                O)
                    echo "typedef char assertum_${n}_offset_${b}[(((char*)&(((struct ${a}*)0)->${b})) - (char*)0 == ${c}) ? 1 : -1];"
                    echo "typedef char assertum_${n}_latitudo_${b}[(sizeof(((struct ${a}*)0)->${b}) == ${d}) ? 1 : -1];"
                    ;;
            esac
        done <<< "$TABULA_WINDOWS"
    }
    emittere_capita_windows () {
        local caput
        # winsock2 ANTE windows.h, ut lib/systema_windows.h
        for caput in winsock2.h windows.h bcrypt.h psapi.h stdint.h stddef.h \
                     stdio.h stdlib.h sys/types.h sys/stat.h fcntl.h \
                     errno.h io.h direct.h process.h sys/locking.h; do
            echo "#include <$caput>"
        done
    }
    # declarationes NOSTRAE functionum (ex textu composito, verbatim):
    # lineae 'typus nomen(...);' quarum nomen in tabula aedificatorum
    # Windows est. stat excipitur (vide supra).
    NOMINA_AMBO="open close read write dup2 chmod unlink mkdir rmdir getcwd getpid _exit snprintf"
    # M6 2b.2: nomina CRT cum linea subducta et functiones Win32 quas
    # corpora Windows bibliothecarum nuclei vocant
    NOMINA_AMBO="$NOMINA_AMBO _open _close _write _dup _dup2 _commit _lseek _locking _chmod _unlink _mkdir _rmdir _getcwd _getpid _putenv_s _set_abort_behavior"
    NOMINA_AMBO="$NOMINA_AMBO CloseHandle GetLastError Sleep GetTickCount GetSystemTimeAsFileTime QueryPerformanceCounter QueryPerformanceFrequency SetErrorMode InterlockedExchange GetCurrentProcessId GetCurrentProcess GetCommandLineA GetModuleFileNameA GetFileAttributesA GetFileAttributesExA SetFileAttributesA GetFullPathNameA DeleteFileA MoveFileExA CreateDirectoryA RemoveDirectoryA FindFirstFileA FindNextFileA FindClose CreateFileMappingA OpenFileMappingA MapViewOfFile CreateJobObjectA SetInformationJobObject AssignProcessToJobObject CreateProcessA OpenProcess TerminateProcess GetExitCodeProcess WaitForSingleObject GetProcessMemoryInfo"
    # M6 2b.6: lib/processus_windows.c
    NOMINA_AMBO="$NOMINA_AMBO _stricmp QueryUnbiasedInterruptTime GetSystemDirectoryA CreatePipe CreateFileA ReadFile PeekNamedPipe SetHandleInformation GetProcessTimes ResumeThread QueryInformationJobObject TerminateJobObject InitializeProcThreadAttributeList UpdateProcThreadAttribute DeleteProcThreadAttributeList"
    # M6 2b.6: lib/fortuita.c
    NOMINA_AMBO="$NOMINA_AMBO BCryptGenRandom"
    # forma formatoris domus: typus in linea sua, deinde 'nomen (',
    # parametra, ');' in fine
    emittere_declarationes () {
        local titulus_f
        for titulus_f in $NOMINA_AMBO; do
            tr -d '\r' < "$TEXTUS" | awk -v n="$titulus_f" '
                capiens { print; if ($0 ~ /\);[ \t]*$/) { capiens = 0; inventa = 1 } next }
                !inventa && index($0, n " (") == 1 {
                    print prior; print
                    if ($0 ~ /\);[ \t]*$/) { inventa = 1 } else { capiens = 1 }
                }
                { prior = $0 }'
        done
    }

    { emittere_capita_windows; emittere_asserta_windows; } \
        > "$GEN_DIR/verum.c"
    { cat "$TEXTUS"; echo; emittere_asserta_windows; } \
        > "$GEN_DIR/nostrum.c"
    { emittere_capita_windows; emittere_declarationes; } \
        > "$GEN_DIR/ambo.c"
    DECLARATAE=$(emittere_declarationes | grep -c -E "^[A-Za-z_0-9]+ \(")
    EXPECTATAE=$(echo $NOMINA_AMBO | wc -w | tr -d ' ')

    source "$RADIX_DIR/tools/windows/ambitus.sh"
    msvc_ambitum_capere "$GEN_DIR/ambitus.txt" || exit 2
    BENE=1
    for tu in verum nostrum ambo; do
        # lineae: vexilla cum '-' (Git Bash '/Zs' in viam mutat)
        # -we4028..4031: parametrum redeclarationis DISCORS (typus
        # alius, numerus alius) sub cl in C MONITUM solum est; hic
        # error fit (M6 2b.2: planta 'DWORD -> int' transibat)
        ( cd "$GEN_DIR" && cl -nologo -TC -Zs -W3 -wd4117 \
            -we4028 -we4029 -we4030 -we4031 \
            -D_CRT_SECURE_NO_WARNINGS -D_CRT_NONSTDC_NO_WARNINGS \
            "$tu.c" ) > "$GEN_DIR/$tu.error" 2>&1
        if grep -a -q -E "error C[0-9]+" "$GEN_DIR/$tu.error"; then
            echo "auspex_posix: TU $tu (cl) DISSENTIT:"
            grep -a -E "error" "$GEN_DIR/$tu.error" | head -12
            BENE=0
        else
            echo "auspex_posix: TU $tu (cl) CONSENTIT"
        fi
    done
    if [ "$DECLARATAE" != "$EXPECTATAE" ]; then
        echo "auspex_posix: declarationes in textu $DECLARATAE, expectatae $EXPECTATAE ($NOMINA_AMBO)"
        BENE=0
    fi
    NUMERUS=$(printf '%s\n' "$TABULA_WINDOWS" | grep -c '|')
    if [ $BENE -eq 1 ]; then
        echo "auspex_posix: FORMAE CERTIFICATAE (windows x64, cl; $NUMERUS lineae tabulae, $DECLARATAE declarationes contra capita vera)"
        exit 0
    fi
    echo "auspex_posix: DISSENSUS (windows)"
    exit 1
fi

# TABULA UNA - fons veritatis assertionum (campus offset mensura)
TABULA_STAT="\
st_dev 0 4
st_mode 4 2
st_nlink 6 2
st_ino 8 8
st_uid 16 4
st_gid 20 4
st_rdev 24 4
st_atimespec 32 16
st_mtimespec 48 16
st_ctimespec 64 16
st_birthtimespec 80 16
st_size 96 8
st_blocks 104 8
st_blksize 112 4
st_flags 116 4
st_gen 120 4"

TABULA_DIRENT="\
d_ino 0 8
d_seekoff 8 8
d_reclen 16 2
d_namlen 18 2
d_type 20 1
d_name 21 1024"

TABULA_TERMIOS="\
c_iflag 0 8
c_oflag 8 8
c_cflag 16 8
c_lflag 24 8
c_cc 32 20
c_ispeed 56 8
c_ospeed 64 8"

TABULA_ADDRINFO="\
ai_flags 0 4
ai_family 4 4
ai_socktype 8 4
ai_protocol 12 4
ai_addrlen 16 4
ai_canonname 24 8
ai_addr 32 8
ai_next 40 8"

emittere_asserta_macos() {
    echo "IUNGO_ASSERTA(sizeof(struct stat) == 144);"
    echo "IUNGO_ASSERTA(sizeof(struct timeval) == 16);"
    echo "IUNGO_ASSERTA(sizeof(struct timespec) == 16);"
    echo "IUNGO_ASSERTA(OFF(timeval, tv_sec) == 0);"
    echo "IUNGO_ASSERTA(sizeof(((struct timeval*)0)->tv_sec) == 8);"
    echo "IUNGO_ASSERTA(OFF(timeval, tv_usec) == 8);"
    echo "IUNGO_ASSERTA(sizeof(((struct timeval*)0)->tv_usec) == 4);"
    echo "IUNGO_ASSERTA(OFF(timespec, tv_nsec) == 8);"
    while read -r campus off mensura; do
        echo "IUNGO_ASSERTA(OFF(stat, $campus) == $off);"
        echo "IUNGO_ASSERTA(sizeof(((struct stat*)0)->$campus) == $mensura);"
    done <<< "$TABULA_STAT"
    echo "IUNGO_ASSERTA(S_IFMT  == 0170000);"
    echo "IUNGO_ASSERTA(S_IFDIR == 0040000);"
    echo "IUNGO_ASSERTA(S_IFREG == 0100000);"
    echo "IUNGO_ASSERTA(S_IFLNK == 0120000);"
    echo "IUNGO_ASSERTA(S_IRUSR == 0400);"
    echo "IUNGO_ASSERTA(S_IWUSR == 0200);"
    echo "IUNGO_ASSERTA(S_ISDIR(0040755) && !S_ISDIR(0100644));"
    echo "IUNGO_ASSERTA(S_ISREG(0100644) && !S_ISREG(0040755));"
    # Unda 2 (hospitium): typi + valores macrorum fossarum/signorum
    # stdint latitudinis exactae (tls-bearssl T1 R3): mensura + signum
    echo "IUNGO_ASSERTA(sizeof(int8_t) == 1 && sizeof(uint8_t) == 1);"
    echo "IUNGO_ASSERTA(sizeof(int16_t) == 2 && sizeof(uint16_t) == 2);"
    echo "IUNGO_ASSERTA(sizeof(int32_t) == 4 && sizeof(uint32_t) == 4);"
    echo "IUNGO_ASSERTA(sizeof(int64_t) == 8 && sizeof(uint64_t) == 8);"
    echo "IUNGO_ASSERTA((int8_t)-1 < 0 && (int16_t)-1 < 0 && (int32_t)-1 < 0 && (int64_t)-1 < 0);"
    echo "IUNGO_ASSERTA((uint8_t)-1 > 0 && (uint16_t)-1 > 0 && (uint32_t)-1 > 0 && (uint64_t)-1 > 0);"
    echo "IUNGO_ASSERTA(sizeof(pid_t) == 4);"
    echo "IUNGO_ASSERTA(sizeof(ssize_t) == 8);"
    echo "IUNGO_ASSERTA(sizeof(socklen_t) == 4);"
    echo "IUNGO_ASSERTA(sizeof(useconds_t) == 4);"
    echo "IUNGO_ASSERTA(SIGINT == 2 && SIGKILL == 9 && SIGTERM == 15);"
    echo "IUNGO_ASSERTA(SIGPIPE == 13);"
    echo "IUNGO_ASSERTA(SOL_SOCKET == 0xffff);"
    echo "IUNGO_ASSERTA(SO_REUSEADDR == 0x0004);"
    echo "IUNGO_ASSERTA(SO_KEEPALIVE == 0x0008);"
    echo "IUNGO_ASSERTA(SO_ERROR == 0x1007);"
    echo "IUNGO_ASSERTA(AF_INET6 == 30);"
    echo "IUNGO_ASSERTA(F_OK == 0 && X_OK == 1 && W_OK == 2 && R_OK == 4);"
    echo "IUNGO_ASSERTA(SO_NOSIGPIPE == 0x1022);"
    echo "IUNGO_ASSERTA(IPPROTO_TCP == 6);"
    echo "IUNGO_ASSERTA(TCP_NODELAY == 0x01);"
    # Unda 3 (re-pinnatio 2026-07-27): dirent + mman + termios +
    # ioctl + utime + sigaction + errno
    echo "IUNGO_ASSERTA(sizeof(struct dirent) == 1048);"
    while read -r campus off mensura; do
        echo "IUNGO_ASSERTA(OFF(dirent, $campus) == $off);"
        echo "IUNGO_ASSERTA(sizeof(((struct dirent*)0)->$campus) == $mensura);"
    done <<< "$TABULA_DIRENT"
    echo "IUNGO_ASSERTA(DT_DIR == 4);"
    echo "IUNGO_ASSERTA(DT_UNKNOWN == 0 && DT_LNK == 10);"
    echo "IUNGO_ASSERTA(PROT_NONE == 0x00);"
    echo "IUNGO_ASSERTA(PROT_READ == 0x01 && PROT_WRITE == 0x02);"
    # dlfcn (runae U3, 2026-09-28)
    echo "IUNGO_ASSERTA(RTLD_LAZY == 0x1 && RTLD_NOW == 0x2);"
    echo "IUNGO_ASSERTA(RTLD_LOCAL == 0x4 && RTLD_GLOBAL == 0x8);"
    echo "IUNGO_ASSERTA(MAP_PRIVATE == 0x0002 && MAP_ANON == 0x1000);"
    echo "IUNGO_ASSERTA(MAP_SHARED == 0x0001);"   # sonus S3a 2026-10-21
    # memoria_exsecutabilis (officina M5 T4, 2026-11-04)
    echo "IUNGO_ASSERTA(PROT_EXEC == 0x04 && MAP_JIT == 0x0800);"
    # effugium officinae (M5 T6, 2026-11-04): sigaction unio,
    # acervus alternus, contextus signi (pc/fp), sigjmp_buf
    echo "IUNGO_ASSERTA(OFF(sigaction, sa_sigaction) == 0);"
    # siginfo_t forma vera (M5 T9, 2026-11-13): si_addr legitur
    echo "IUNGO_ASSERTA(sizeof(siginfo_t) == 104);"
    echo "IUNGO_ASSERTA(OFF(__siginfo, si_status) == 20);"
    echo "IUNGO_ASSERTA(OFF(__siginfo, si_addr) == 24);"
    echo "IUNGO_ASSERTA(OFF(__siginfo, si_value) == 32);"
    echo "IUNGO_ASSERTA(OFF(__siginfo, si_band) == 40);"
    echo "IUNGO_ASSERTA(SA_ONSTACK == 0x0001 && SA_SIGINFO == 0x0040);"
    echo "IUNGO_ASSERTA(SS_DISABLE == 0x0004);"
    echo "IUNGO_ASSERTA(MINSIGSTKSZ == 32768 && SIGSTKSZ == 131072);"
    echo "IUNGO_ASSERTA(sizeof(stack_t) == 24);"
    echo "IUNGO_ASSERTA(OFF(__darwin_sigaltstack, ss_size) == 8);"
    echo "IUNGO_ASSERTA(OFF(__darwin_sigaltstack, ss_flags) == 16);"
    echo "IUNGO_ASSERTA(sizeof(ucontext_t) == 56);"
    echo "IUNGO_ASSERTA(OFF(__darwin_ucontext, uc_stack) == 8);"
    echo "IUNGO_ASSERTA(OFF(__darwin_ucontext, uc_mcsize) == 40);"
    echo "IUNGO_ASSERTA(OFF(__darwin_ucontext, uc_mcontext) == 48);"
    echo "IUNGO_ASSERTA(OFF(__darwin_mcontext64, __ss) == 16);"
    echo "IUNGO_ASSERTA(sizeof(struct __darwin_arm_exception_state64) == 16);"
    echo "IUNGO_ASSERTA(sizeof(struct __darwin_arm_thread_state64) == 272);"
    echo "IUNGO_ASSERTA(OFF(__darwin_arm_thread_state64, __fp) == 232);"
    echo "IUNGO_ASSERTA(OFF(__darwin_arm_thread_state64, __pc) == 256);"
    echo "IUNGO_ASSERTA(sizeof(sigjmp_buf) == 196);"
    echo "IUNGO_ASSERTA(sizeof(struct termios) == 72);"
    while read -r campus off mensura; do
        echo "IUNGO_ASSERTA(OFF(termios, $campus) == $off);"
        echo "IUNGO_ASSERTA(sizeof(((struct termios*)0)->$campus) == $mensura);"
    done <<< "$TABULA_TERMIOS"
    echo "IUNGO_ASSERTA(TCSAFLUSH == 2 && ISIG == 0x00000080);"
    echo "IUNGO_ASSERTA(ECHO == 0x00000008);"
    echo "IUNGO_ASSERTA(VMIN == 16 && VTIME == 17);"
    echo "IUNGO_ASSERTA(VINTR == 8 && VQUIT == 9);"
    echo "IUNGO_ASSERTA(_POSIX_VDISABLE == 0xff);"
    echo "IUNGO_ASSERTA(SIGBUS == 10 && SIGALRM == 14);"
    echo "IUNGO_ASSERTA(OFF(stat, st_mtime) == 48 && OFF(stat, st_atime) == 32);"
    echo "IUNGO_ASSERTA(O_WRONLY == 0x0001 && O_CREAT == 0x0200 && O_TRUNC == 0x0400);"
    echo "IUNGO_ASSERTA(O_APPEND == 0x0008);"
    # liber lectionum (lectiones.c, 2026-10-24): descriptor non hereditatur
    echo "IUNGO_ASSERTA(O_CLOEXEC == 0x01000000);"
    echo "IUNGO_ASSERTA(O_RDONLY == 0x0000 && O_RDWR == 0x0002);"
    # *at (oraculum effectuum, effectus T5, 2026-10-05)
    echo "IUNGO_ASSERTA(AT_FDCWD == -2);"
    # clonatio_posix (2026-12-14): utimensat nexum non sequens
    echo "IUNGO_ASSERTA(AT_SYMLINK_NOFOLLOW == 0x0020);"
    # flock (filum_seram_capere, 2026-09-29)
    echo "IUNGO_ASSERTA(LOCK_SH == 0x01 && LOCK_EX == 0x02);"
    echo "IUNGO_ASSERTA(LOCK_NB == 0x04 && LOCK_UN == 0x08);"
    # kqueue (specula, vicus quies T6c 2026-10-26)
    echo "IUNGO_ASSERTA(O_EVTONLY == 0x8000);"
    echo "IUNGO_ASSERTA(sizeof(struct kevent) == 32);"
    echo "IUNGO_ASSERTA(OFF(kevent, ident) == 0 && OFF(kevent, filter) == 8);"
    echo "IUNGO_ASSERTA(OFF(kevent, flags) == 10 && OFF(kevent, fflags) == 12);"
    echo "IUNGO_ASSERTA(OFF(kevent, data) == 16 && OFF(kevent, udata) == 24);"
    echo "IUNGO_ASSERTA(sizeof(((struct kevent*)0)->ident) == 8);"
    echo "IUNGO_ASSERTA(EVFILT_VNODE == -4 && EV_ADD == 0x1 && EV_DELETE == 0x2);"
    echo "IUNGO_ASSERTA(EV_CLEAR == 0x20);"
    echo "IUNGO_ASSERTA(NOTE_DELETE == 0x1 && NOTE_WRITE == 0x2 && NOTE_EXTEND == 0x4);"
    echo "IUNGO_ASSERTA(NOTE_RENAME == 0x20);"
    # ifaddrs (rete_posix.c, 2026-08-01): forma catenae +
    # vexilla. ifa_data ULTIMUM utroque in systemate; campos
    # post ifa_netmask non tangimus, sed offsets priores
    # certificandi sunt ne catena erret.
    echo "IUNGO_ASSERTA(OFF(ifaddrs, ifa_next) == 0);"
    echo "IUNGO_ASSERTA(OFF(ifaddrs, ifa_name) == 8);"
    echo "IUNGO_ASSERTA(OFF(ifaddrs, ifa_flags) == 16);"
    echo "IUNGO_ASSERTA(OFF(ifaddrs, ifa_addr) == 24);"
    echo "IUNGO_ASSERTA(OFF(ifaddrs, ifa_netmask) == 32);"
    # Unda 4 (2026-08-13): utsname + sysconf pro machina.h
    echo "IUNGO_ASSERTA(sizeof(struct utsname) == 1280);"
    echo "IUNGO_ASSERTA(OFF(utsname, release) == 512);"
    echo "IUNGO_ASSERTA(OFF(utsname, machine) == 1024);"
    echo "IUNGO_ASSERTA(_SC_NPROCESSORS_ONLN == 58);"
    echo "IUNGO_ASSERTA(sizeof(((struct ifaddrs*)0)->ifa_flags) == 4);"
    echo "IUNGO_ASSERTA(sizeof(struct ifaddrs) == 56);"
    echo "IUNGO_ASSERTA(IFF_UP == 0x1 && IFF_LOOPBACK == 0x8);"
    # Promotio blocorum tcp_posix/reactor (01KYB2Z7XA)
    echo "IUNGO_ASSERTA(sizeof(struct sockaddr) == 16);"
    echo "IUNGO_ASSERTA(OFF(sockaddr, sa_family) == 1 && OFF(sockaddr, sa_data) == 2);"
    echo "IUNGO_ASSERTA(sizeof(struct in_addr) == 4);"
    echo "IUNGO_ASSERTA(sizeof(struct sockaddr_in) == 16);"
    echo "IUNGO_ASSERTA(OFF(sockaddr_in, sin_port) == 2 && OFF(sockaddr_in, sin_addr) == 4 && OFF(sockaddr_in, sin_zero) == 8);"
    echo "IUNGO_ASSERTA(sizeof(struct addrinfo) == 48);"
    while read -r campus off mensura; do
        echo "IUNGO_ASSERTA(OFF(addrinfo, $campus) == $off);"
        echo "IUNGO_ASSERTA(sizeof(((struct addrinfo*)0)->$campus) == $mensura);"
    done <<< "$TABULA_ADDRINFO"
    echo "IUNGO_ASSERTA(AF_UNSPEC == 0 && AF_INET == 2 && SOCK_STREAM == 1);"
    echo "IUNGO_ASSERTA(AI_NUMERICHOST == 0x4 && AI_NUMERICSERV == 0x1000);"
    echo "IUNGO_ASSERTA(EAI_NONAME == 8);"
    echo "IUNGO_ASSERTA(SO_RCVTIMEO == 0x1006 && SO_SNDTIMEO == 0x1005);"
    echo "IUNGO_ASSERTA(INADDR_ANY == 0u);"
    echo "IUNGO_ASSERTA(sizeof(struct pollfd) == 8);"
    echo "IUNGO_ASSERTA(OFF(pollfd, events) == 4 && OFF(pollfd, revents) == 6);"
    echo "IUNGO_ASSERTA(sizeof(nfds_t) == 4);"
    echo "IUNGO_ASSERTA(POLLIN == 0x0001 && POLLOUT == 0x0004);"
    echo "IUNGO_ASSERTA(POLLERR == 0x0008 && POLLHUP == 0x0010);"
    echo "IUNGO_ASSERTA(sizeof(struct winsize) == 8);"
    echo "IUNGO_ASSERTA(OFF(winsize, ws_row) == 0 && OFF(winsize, ws_col) == 2);"
    echo "IUNGO_ASSERTA(TIOCGWINSZ == 0x40087468UL);"
    # pseudoterminale (B3, 2026-10-06)
    echo "IUNGO_ASSERTA(TIOCSWINSZ == 0x80087467UL);"
    echo "IUNGO_ASSERTA(TIOCSCTTY == 0x20007461UL);"
    echo "IUNGO_ASSERTA(SIGHUP == 1 && SIGQUIT == 3 && SIGCHLD == 20);"
    echo "IUNGO_ASSERTA(SIGTTIN == 21 && SIGTTOU == 22 && EIO == 5);"
    echo "IUNGO_ASSERTA(sizeof(struct utimbuf) == 16);"
    echo "IUNGO_ASSERTA(OFF(utimbuf, actime) == 0 && OFF(utimbuf, modtime) == 8);"
    echo "IUNGO_ASSERTA(sizeof(struct sigaction) == 16);"
    echo "IUNGO_ASSERTA(OFF(sigaction, sa_handler) == 0);"
    echo "IUNGO_ASSERTA(sizeof(((struct sigaction*)0)->sa_handler) == 8);"
    echo "IUNGO_ASSERTA(OFF(sigaction, sa_mask) == 8 && OFF(sigaction, sa_flags) == 12);"
    echo "IUNGO_ASSERTA(sizeof(sigset_t) == 4);"
    echo "IUNGO_ASSERTA(SIGCONT == 19 && SIGTSTP == 18 && SIGWINCH == 28);"
    echo "IUNGO_ASSERTA(EEXIST == 17);"
    # filum_arborem_delere (2026-09-14): lstat ENOENT = nihil delendum
    echo "IUNGO_ASSERTA(ENOENT == 2);"
    # clonatio_posix (2026-12-14)
    echo "IUNGO_ASSERTA(ENAMETOOLONG == 63 && ENOTSUP == 45);"
    echo "IUNGO_ASSERTA(EINPROGRESS == 36);"
    # canalis T1 (2026-10-21): AF_UNIX, sockaddr_un, S_ISSOCK, ECONNABORTED
    echo "IUNGO_ASSERTA(AF_UNIX == 1 && ECONNABORTED == 53);"
    echo "IUNGO_ASSERTA(SHUT_RD == 0 && SHUT_WR == 1 && SHUT_RDWR == 2);"
    echo "IUNGO_ASSERTA(MSG_NOSIGNAL == 0x80000);"
    echo "IUNGO_ASSERTA(S_IFSOCK == 0140000 && S_ISSOCK(0140600) && !S_ISSOCK(0100644));"
    echo "IUNGO_ASSERTA(sizeof(struct sockaddr_un) == 106);"
    echo "IUNGO_ASSERTA(OFF(sockaddr_un, sun_family) == 1 && OFF(sockaddr_un, sun_path) == 2);"
    echo "IUNGO_ASSERTA(sizeof(((struct sockaddr_un*)0)->sun_path) == 104);"
    echo "IUNGO_ASSERTA(EINTR == 4 && EAGAIN == 35 && EISCONN == 56);"
    # analytica T2 (2026-10-13): horologium monotonum + usus prolis
    echo "IUNGO_ASSERTA(CLOCK_REALTIME == 0 && CLOCK_MONOTONIC == 6);"
    # colloquia T8d0 (2026-10-16): horologium vigilans (somno non crescit)
    echo "IUNGO_ASSERTA(CLOCK_UPTIME_RAW == 8);"
    echo "IUNGO_ASSERTA(sizeof(clockid_t) == 4);"
    echo "IUNGO_ASSERTA(RUSAGE_SELF == 0 && RUSAGE_CHILDREN == -1);"
    echo "IUNGO_ASSERTA(sizeof(struct rusage) == 144);"
    echo "IUNGO_ASSERTA(OFF(rusage, ru_utime) == 0 && OFF(rusage, ru_stime) == 16);"
    echo "IUNGO_ASSERTA(OFF(rusage, ru_maxrss) == 32 && OFF(rusage, ru_nivcsw) == 136);"
    # aerarium (2026-12-09): rlimit (setrlimit RLIMIT_CORE)
    echo "IUNGO_ASSERTA(sizeof(struct rlimit) == 16 && RLIMIT_CORE == 4);"
    echo "IUNGO_ASSERTA(OFF(rlimit, rlim_cur) == 0 && OFF(rlimit, rlim_max) == 8);"
    # credo memoria T1 (2026-10-19): rusage_info_v4 (proc_pid_rusage)
    echo "IUNGO_ASSERTA(RUSAGE_INFO_V4 == 4);"
    echo "IUNGO_ASSERTA(sizeof(struct rusage_info_v4) == 296);"
    echo "IUNGO_ASSERTA(OFF(rusage_info_v4, ri_resident_size) == 64 && OFF(rusage_info_v4, ri_phys_footprint) == 72);"
    echo "IUNGO_ASSERTA(OFF(rusage_info_v4, ri_lifetime_max_phys_footprint) == 240);"
    # sonus S3 (2026-10-21): ordo memoriae __atomic (sectio
    # postulata_atomica.h); in TU nostro redefinitio nostra praedefinitum
    # clang AEQUALE esse debet (aliter -Werror 'macro redefined')
    echo "IUNGO_ASSERTA(__ATOMIC_ACQUIRE == 2 && __ATOMIC_RELEASE == 3);"
    # sigillum (2026-10-22): sectio postulata_neon.h __ARM_FEATURE_SHA2
    # definit ut silva ramum vectorum examinet - praedefinitum clang
    # AEQUALE esse debet
    echo "IUNGO_ASSERTA(__ARM_FEATURE_SHA2 == 1);"
}

# ==================================================
# LINUX x86-64 (glibc; Ubuntu 24.04 mensuratum, clang 18 et gcc 13
# consentiunt). Tabula per turmas plani M6 I.4 crescit.
# ==================================================

# TURMA I: typi fundamentales, timespec/timeval, stat
TABULA_STAT_LINUX="\
st_dev 0 8
st_ino 8 8
st_nlink 16 8
st_mode 24 4
st_uid 28 4
st_gid 32 4
st_rdev 40 8
st_size 48 8
st_blksize 56 8
st_blocks 64 8
st_atim 72 16
st_mtim 88 16
st_ctim 104 16"

# typus mensura signum (s = signatus, i = insignatus)
TABULA_TYPORUM_LINUX="\
intptr_t 8 s
int8_t 1 s
int16_t 2 s
int32_t 4 s
int64_t 8 s
uint8_t 1 i
uint16_t 2 i
uint32_t 4 i
uint64_t 8 i
dev_t 8 i
mode_t 4 i
nlink_t 8 i
ino_t 8 i
uid_t 4 i
gid_t 4 i
off_t 8 s
blkcnt_t 8 s
blksize_t 8 s
suseconds_t 8 s
pid_t 4 s
ssize_t 8 s
socklen_t 4 i
useconds_t 4 i
clockid_t 4 s"

# TURMA III: dirent glibc (campus offset mensura)
TABULA_DIRENT_LINUX="\
d_ino 0 8
d_off 8 8
d_reclen 16 2
d_type 18 1
d_name 19 256"

# TURMA IV: siginfo_t, sigaction, termios (campus offset mensura)
TABULA_SIGINFO_LINUX="\
si_signo 0 4
si_errno 4 4
si_code 8 4
si_pid 16 4
si_uid 20 4
si_status 24 4
si_addr 16 8
si_value 24 8
si_band 16 8"

TABULA_SIGACTION_LINUX="\
sa_handler 0 8
sa_sigaction 0 8
sa_mask 8 128
sa_flags 136 4
sa_restorer 144 8"

TABULA_TERMIOS_LINUX="\
c_iflag 0 4
c_oflag 4 4
c_cflag 8 4
c_lflag 12 4
c_line 16 1
c_cc 17 32
c_ispeed 52 4
c_ospeed 56 4"

# TURMA V: addrinfo (ordo Linux), ifaddrs (campus offset mensura)
TABULA_ADDRINFO_LINUX="\
ai_flags 0 4
ai_family 4 4
ai_socktype 8 4
ai_protocol 12 4
ai_addrlen 16 4
ai_addr 24 8
ai_canonname 32 8
ai_next 40 8"

TABULA_IFADDRS_LINUX="\
ifa_next 0 8
ifa_name 8 8
ifa_flags 16 4
ifa_addr 24 8
ifa_netmask 32 8
ifa_dstaddr 40 8
ifa_data 48 8"

emittere_asserta_linux() {
    # hospes ipse: bracchia domus '#ifdef __linux__' eligit
    echo "IUNGO_ASSERTA(__linux__ == 1);"
    while read -r typus mensura signum; do
        echo "IUNGO_ASSERTA(sizeof($typus) == $mensura);"
        if [ "$signum" = s ]; then
            echo "IUNGO_ASSERTA(($typus)-1 < 0);"
        else
            echo "IUNGO_ASSERTA(($typus)-1 > 0);"
        fi
    done <<< "$TABULA_TYPORUM_LINUX"
    echo "IUNGO_ASSERTA(sizeof(struct timespec) == 16);"
    echo "IUNGO_ASSERTA(OFF(timespec, tv_sec) == 0 && OFF(timespec, tv_nsec) == 8);"
    echo "IUNGO_ASSERTA(sizeof(struct timeval) == 16);"
    echo "IUNGO_ASSERTA(OFF(timeval, tv_sec) == 0 && OFF(timeval, tv_usec) == 8);"
    echo "IUNGO_ASSERTA(sizeof(((struct timeval*)0)->tv_sec) == 8);"
    echo "IUNGO_ASSERTA(sizeof(((struct timeval*)0)->tv_usec) == 8);"
    echo "IUNGO_ASSERTA(CLOCK_REALTIME == 0 && CLOCK_MONOTONIC == 1);"
    # horologium vigilans Darwin solius est: domus '#ifdef' probat
    echo "#ifdef CLOCK_UPTIME_RAW"
    echo "#error CLOCK_UPTIME_RAW in Linux definitum"
    echo "#endif"
    echo "IUNGO_ASSERTA(sizeof(struct stat) == 144);"
    while read -r campus off mensura; do
        echo "IUNGO_ASSERTA(OFF(stat, $campus) == $off);"
        echo "IUNGO_ASSERTA(sizeof(((struct stat*)0)->$campus) == $mensura);"
    done <<< "$TABULA_STAT_LINUX"
    echo "IUNGO_ASSERTA(OFF(stat, st_atime) == 72 && OFF(stat, st_mtime) == 88 && OFF(stat, st_ctime) == 104);"
    echo "IUNGO_ASSERTA(S_IFMT  == 0170000);"
    echo "IUNGO_ASSERTA(S_IFDIR == 0040000);"
    echo "IUNGO_ASSERTA(S_IFREG == 0100000);"
    echo "IUNGO_ASSERTA(S_IFLNK == 0120000);"
    echo "IUNGO_ASSERTA(S_IFSOCK == 0140000);"
    echo "IUNGO_ASSERTA(S_IRUSR == 0400 && S_IWUSR == 0200 && S_IXUSR == 0100);"
    echo "IUNGO_ASSERTA(S_ISDIR(0040755) && !S_ISDIR(0100644));"
    echo "IUNGO_ASSERTA(S_ISREG(0100644) && !S_ISREG(0040755));"
    echo "IUNGO_ASSERTA(S_ISLNK(0120777) && S_ISSOCK(0140600));"

    # TURMA II: fcntl, *at, errno, access, wait (valores Linux x86-64;
    # vexilla aperiendi et sex errores a Darwin differunt)
    echo "IUNGO_ASSERTA(F_OK == 0 && X_OK == 1 && W_OK == 2 && R_OK == 4);"
    echo "IUNGO_ASSERTA(STDIN_FILENO == 0 && STDOUT_FILENO == 1 && STDERR_FILENO == 2);"
    echo "IUNGO_ASSERTA(WNOHANG == 1 && WUNTRACED == 2);"
    echo "IUNGO_ASSERTA(O_RDONLY == 0 && O_WRONLY == 1 && O_RDWR == 2);"
    echo "IUNGO_ASSERTA(O_CREAT == 0x40 && O_EXCL == 0x80 && O_TRUNC == 0x200);"
    echo "IUNGO_ASSERTA(O_APPEND == 0x400 && O_NONBLOCK == 0x800);"
    echo "IUNGO_ASSERTA(O_NOFOLLOW == 0x20000 && O_CLOEXEC == 0x80000);"
    # O_EVTONLY Darwin solius (kqueue)
    echo "#ifdef O_EVTONLY"
    echo "#error O_EVTONLY in Linux definitum"
    echo "#endif"
    echo "IUNGO_ASSERTA(F_GETFD == 1 && F_SETFD == 2 && F_GETFL == 3 && F_SETFL == 4);"
    echo "IUNGO_ASSERTA(FD_CLOEXEC == 1);"
    echo "IUNGO_ASSERTA(AT_FDCWD == -100 && AT_SYMLINK_NOFOLLOW == 0x100);"
    echo "IUNGO_ASSERTA(LOCK_SH == 1 && LOCK_EX == 2 && LOCK_NB == 4 && LOCK_UN == 8);"
    echo "IUNGO_ASSERTA(ENOENT == 2 && EINTR == 4 && EIO == 5 && EEXIST == 17);"
    echo "IUNGO_ASSERTA(EAGAIN == 11 && EWOULDBLOCK == 11);"
    echo "IUNGO_ASSERTA(ENAMETOOLONG == 36 && ENOTSUP == 95);"
    echo "IUNGO_ASSERTA(ECONNABORTED == 103 && EISCONN == 106 && EINPROGRESS == 115);"

    # TURMA III: dirent, poll, select (dirent glibc 280 octeti sine
    # d_namlen/d_seekoff; nfds_t VIII octeti; fd_set alineatio VIII)
    echo "IUNGO_ASSERTA(sizeof(struct dirent) == 280);"
    echo "IUNGO_ASSERTA(__alignof__(struct dirent) == 8);"
    while read -r campus off mensura; do
        echo "IUNGO_ASSERTA(OFF(dirent, $campus) == $off);"
        echo "IUNGO_ASSERTA(sizeof(((struct dirent*)0)->$campus) == $mensura);"
    done <<< "$TABULA_DIRENT_LINUX"
    echo "IUNGO_ASSERTA(DT_UNKNOWN == 0 && DT_DIR == 4 && DT_LNK == 10);"
    echo "IUNGO_ASSERTA(sizeof(struct pollfd) == 8);"
    echo "IUNGO_ASSERTA(OFF(pollfd, fd) == 0 && OFF(pollfd, events) == 4 && OFF(pollfd, revents) == 6);"
    echo "IUNGO_ASSERTA(sizeof(nfds_t) == 8 && (nfds_t)-1 > 0);"
    echo "IUNGO_ASSERTA(POLLIN == 0x0001 && POLLOUT == 0x0004);"
    echo "IUNGO_ASSERTA(POLLERR == 0x0008 && POLLHUP == 0x0010);"
    echo "IUNGO_ASSERTA(sizeof(fd_set) == 128);"
    echo "IUNGO_ASSERTA(__alignof__(fd_set) == 8);"

    # TURMA IV: signa, sigaction, siginfo_t, stack_t, ucontext_t,
    # termios, ioctl (numeri signorum et formae a Darwin differunt)
    echo "IUNGO_ASSERTA(SIGHUP == 1 && SIGINT == 2 && SIGQUIT == 3 && SIGKILL == 9);"
    echo "IUNGO_ASSERTA(SIGPIPE == 13 && SIGALRM == 14 && SIGTERM == 15);"
    echo "IUNGO_ASSERTA(SIGBUS == 7 && SIGUSR1 == 10 && SIGUSR2 == 12);"
    echo "IUNGO_ASSERTA(SIGCHLD == 17 && SIGCONT == 18 && SIGTSTP == 20);"
    echo "IUNGO_ASSERTA(SIGTTIN == 21 && SIGTTOU == 22 && SIGWINCH == 28);"
    echo "IUNGO_ASSERTA(SA_RESTART == 0x10000000 && SA_ONSTACK == 0x08000000);"
    echo "IUNGO_ASSERTA(SA_SIGINFO == 0x0004 && SS_DISABLE == 0x0002);"
    echo "IUNGO_ASSERTA(MINSIGSTKSZ == 2048 && SIGSTKSZ == 8192);"
    echo "IUNGO_ASSERTA(sizeof(sigset_t) == 128 && __alignof__(sigset_t) == 8);"
    echo "IUNGO_ASSERTA(sizeof(union sigval) == 8);"
    echo "IUNGO_ASSERTA(sizeof(siginfo_t) == 128);"
    while read -r campus off mensura; do
        echo "IUNGO_ASSERTA(__builtin_offsetof(siginfo_t, $campus) == $off);"
        echo "IUNGO_ASSERTA(sizeof(((siginfo_t*)0)->$campus) == $mensura);"
    done <<< "$TABULA_SIGINFO_LINUX"
    echo "IUNGO_ASSERTA(sizeof(struct sigaction) == 152);"
    while read -r campus off mensura; do
        echo "IUNGO_ASSERTA(OFF(sigaction, $campus) == $off);"
        echo "IUNGO_ASSERTA(sizeof(((struct sigaction*)0)->$campus) == $mensura);"
    done <<< "$TABULA_SIGACTION_LINUX"
    echo "IUNGO_ASSERTA(sizeof(stack_t) == 24);"
    echo "IUNGO_ASSERTA(__builtin_offsetof(stack_t, ss_sp) == 0);"
    echo "IUNGO_ASSERTA(__builtin_offsetof(stack_t, ss_flags) == 8);"
    echo "IUNGO_ASSERTA(__builtin_offsetof(stack_t, ss_size) == 16);"
    echo "IUNGO_ASSERTA(sizeof(ucontext_t) == 968);"
    echo "IUNGO_ASSERTA(__builtin_offsetof(ucontext_t, uc_link) == 8);"
    echo "IUNGO_ASSERTA(__builtin_offsetof(ucontext_t, uc_stack) == 16);"
    echo "IUNGO_ASSERTA(__builtin_offsetof(ucontext_t, uc_mcontext) == 40);"
    echo "IUNGO_ASSERTA(__builtin_offsetof(ucontext_t, uc_sigmask) == 296);"
    echo "IUNGO_ASSERTA(sizeof(mcontext_t) == 256);"
    echo "IUNGO_ASSERTA(__builtin_offsetof(mcontext_t, gregs) == 0);"
    echo "IUNGO_ASSERTA(sizeof(((mcontext_t*)0)->gregs) == 184);"
    echo "IUNGO_ASSERTA(__builtin_offsetof(mcontext_t, fpregs) == 184);"
    echo "IUNGO_ASSERTA(sizeof(struct termios) == 60);"
    while read -r campus off mensura; do
        echo "IUNGO_ASSERTA(OFF(termios, $campus) == $off);"
        echo "IUNGO_ASSERTA(sizeof(((struct termios*)0)->$campus) == $mensura);"
    done <<< "$TABULA_TERMIOS_LINUX"
    echo "IUNGO_ASSERTA(TCSAFLUSH == 2 && ISIG == 0x00000001 && ECHO == 0x00000008);"
    echo "IUNGO_ASSERTA(VINTR == 0 && VQUIT == 1 && VMIN == 6 && VTIME == 5);"
    echo "IUNGO_ASSERTA(_POSIX_VDISABLE == 0);"
    echo "IUNGO_ASSERTA(sizeof(struct winsize) == 8);"
    echo "IUNGO_ASSERTA(OFF(winsize, ws_row) == 0 && OFF(winsize, ws_col) == 2);"
    echo "IUNGO_ASSERTA(OFF(winsize, ws_xpixel) == 4 && OFF(winsize, ws_ypixel) == 6);"
    echo "IUNGO_ASSERTA(TIOCGWINSZ == 0x5413 && TIOCSWINSZ == 0x5414 && TIOCSCTTY == 0x540E);"

    # TURMA V: socketa et nomina (valores optionum Linux alii;
    # inscriptiones sine campo longitudinis; addrinfo ai_addr ANTE
    # ai_canonname; SO_NOSIGPIPE Darwin solius)
    echo "IUNGO_ASSERTA(SOL_SOCKET == 1 && SO_REUSEADDR == 2 && SO_KEEPALIVE == 9);"
    echo "IUNGO_ASSERTA(SO_ERROR == 4 && SO_RCVTIMEO == 20 && SO_SNDTIMEO == 21);"
    echo "#ifdef SO_NOSIGPIPE"
    echo "#error SO_NOSIGPIPE in Linux definitum"
    echo "#endif"
    echo "IUNGO_ASSERTA(MSG_NOSIGNAL == 0x4000);"
    echo "IUNGO_ASSERTA(IPPROTO_TCP == 6 && TCP_NODELAY == 1);"
    echo "IUNGO_ASSERTA(AF_UNSPEC == 0 && AF_UNIX == 1 && AF_INET == 2 && AF_INET6 == 10);"
    echo "IUNGO_ASSERTA(SOCK_STREAM == 1);"
    echo "IUNGO_ASSERTA(INADDR_ANY == 0u && INADDR_LOOPBACK == 0x7f000001u);"
    echo "IUNGO_ASSERTA(SHUT_RD == 0 && SHUT_WR == 1 && SHUT_RDWR == 2);"
    echo "IUNGO_ASSERTA(sizeof(struct sockaddr) == 16 && __alignof__(struct sockaddr) == 2);"
    echo "IUNGO_ASSERTA(OFF(sockaddr, sa_family) == 0 && OFF(sockaddr, sa_data) == 2);"
    echo "IUNGO_ASSERTA(sizeof(((struct sockaddr*)0)->sa_family) == 2);"
    echo "IUNGO_ASSERTA(sizeof(struct in_addr) == 4);"
    echo "IUNGO_ASSERTA(sizeof(struct sockaddr_in) == 16);"
    echo "IUNGO_ASSERTA(OFF(sockaddr_in, sin_family) == 0 && sizeof(((struct sockaddr_in*)0)->sin_family) == 2);"
    echo "IUNGO_ASSERTA(OFF(sockaddr_in, sin_port) == 2 && OFF(sockaddr_in, sin_addr) == 4 && OFF(sockaddr_in, sin_zero) == 8);"
    echo "IUNGO_ASSERTA(sizeof(struct sockaddr_un) == 110);"
    echo "IUNGO_ASSERTA(OFF(sockaddr_un, sun_family) == 0 && OFF(sockaddr_un, sun_path) == 2);"
    echo "IUNGO_ASSERTA(sizeof(((struct sockaddr_un*)0)->sun_path) == 108);"
    echo "IUNGO_ASSERTA(sizeof(struct addrinfo) == 48);"
    while read -r campus off mensura; do
        echo "IUNGO_ASSERTA(OFF(addrinfo, $campus) == $off);"
        echo "IUNGO_ASSERTA(sizeof(((struct addrinfo*)0)->$campus) == $mensura);"
    done <<< "$TABULA_ADDRINFO_LINUX"
    echo "IUNGO_ASSERTA(AI_NUMERICHOST == 0x4 && AI_NUMERICSERV == 0x400);"
    echo "IUNGO_ASSERTA(EAI_NONAME == -2);"
    echo "IUNGO_ASSERTA(IFF_UP == 0x1 && IFF_LOOPBACK == 0x8);"
    echo "IUNGO_ASSERTA(sizeof(struct ifaddrs) == 56);"
    while read -r campus off mensura; do
        echo "IUNGO_ASSERTA(OFF(ifaddrs, $campus) == $off);"
        echo "IUNGO_ASSERTA(sizeof(((struct ifaddrs*)0)->$campus) == $mensura);"
    done <<< "$TABULA_IFADDRS_LINUX"

    # TURMA VI: mmap (MAP_ANON in Linux 0x20; MAP_JIT Darwin solius)
    echo "IUNGO_ASSERTA(PROT_NONE == 0x00 && PROT_READ == 0x01);"
    echo "IUNGO_ASSERTA(PROT_WRITE == 0x02 && PROT_EXEC == 0x04);"
    echo "IUNGO_ASSERTA(MAP_SHARED == 0x0001 && MAP_PRIVATE == 0x0002);"
    echo "IUNGO_ASSERTA(MAP_ANON == 0x20);"
    echo "#ifdef MAP_JIT"
    echo "#error MAP_JIT in Linux definitum"
    echo "#endif"

    # TURMA VII: reliqua (utime, sigjmp_buf, utsname, sysconf, dlfcn,
    # rusage/rlimit); sectiones Darwin/ARM/Android solius ABSUNT
    echo "IUNGO_ASSERTA(sizeof(struct utimbuf) == 16);"
    echo "IUNGO_ASSERTA(OFF(utimbuf, actime) == 0 && OFF(utimbuf, modtime) == 8);"
    echo "IUNGO_ASSERTA(sizeof(sigjmp_buf) == 200 && __alignof__(sigjmp_buf) == 8);"
    echo "IUNGO_ASSERTA(sizeof(struct utsname) == 390);"
    echo "IUNGO_ASSERTA(OFF(utsname, sysname) == 0 && OFF(utsname, nodename) == 65);"
    echo "IUNGO_ASSERTA(OFF(utsname, release) == 130 && OFF(utsname, version) == 195);"
    echo "IUNGO_ASSERTA(OFF(utsname, machine) == 260);"
    echo "IUNGO_ASSERTA(sizeof(((struct utsname*)0)->sysname) == 65);"
    echo "IUNGO_ASSERTA(_SC_NPROCESSORS_ONLN == 84);"
    echo "IUNGO_ASSERTA(RTLD_LAZY == 0x1 && RTLD_NOW == 0x2);"
    echo "IUNGO_ASSERTA(RTLD_LOCAL == 0 && RTLD_GLOBAL == 0x100);"
    echo "IUNGO_ASSERTA(sizeof(struct rusage) == 144);"
    echo "IUNGO_ASSERTA(OFF(rusage, ru_utime) == 0 && OFF(rusage, ru_stime) == 16);"
    echo "IUNGO_ASSERTA(OFF(rusage, ru_maxrss) == 32 && OFF(rusage, ru_nivcsw) == 136);"
    echo "IUNGO_ASSERTA(RUSAGE_SELF == 0 && RUSAGE_CHILDREN == -1);"
    echo "IUNGO_ASSERTA(sizeof(struct rlimit) == 16 && RLIMIT_CORE == 4);"
    echo "IUNGO_ASSERTA(OFF(rlimit, rlim_cur) == 0 && OFF(rlimit, rlim_max) == 8);"
    echo "IUNGO_ASSERTA(sizeof(((struct rlimit*)0)->rlim_cur) == 8);"
    echo "#ifdef RUSAGE_INFO_V4"
    echo "#error RUSAGE_INFO_V4 in Linux definitum"
    echo "#endif"
    echo "#ifdef EVFILT_VNODE"
    echo "#error EVFILT_VNODE in Linux definitum"
    echo "#endif"
    echo "#ifdef __ARM_FEATURE_SHA2"
    echo "#error __ARM_FEATURE_SHA2 in x86-64 definitum"
    echo "#endif"
}

emittere_capita_linux() {
    # sub -std=c99 glibc nomina POSIX celat nisi petantur (st_atim).
    # _DEFAULT_SOURCE, ut domus aedificat (postulata_posix.h): sub
    # _GNU_SOURCE SIGSTKSZ constans non est (sysconf)
    echo "#define _DEFAULT_SOURCE 1"
    echo "#include <stdint.h>"
    echo "#include <sys/types.h>"
    echo "#include <sys/time.h>"
    echo "#include <time.h>"
    echo "#include <sys/stat.h>"
    echo "#include <sys/socket.h>"
    echo "#include <unistd.h>"
    echo "#include <stdlib.h>"
    echo "#include <sys/wait.h>"
    echo "#include <fcntl.h>"
    echo "#include <sys/file.h>"
    echo "#include <errno.h>"
    echo "#include <sys/select.h>"
    echo "#include <poll.h>"
    echo "#include <dirent.h>"
    echo "#include <signal.h>"
    echo "#include <sys/ucontext.h>"
    echo "#include <termios.h>"
    echo "#include <sys/ioctl.h>"
    echo "#include <netinet/in.h>"
    echo "#include <netinet/tcp.h>"
    echo "#include <sys/un.h>"
    echo "#include <arpa/inet.h>"
    echo "#include <netdb.h>"
    echo "#include <net/if.h>"
    echo "#include <ifaddrs.h>"
    echo "#include <sys/mman.h>"
    echo "#include <stdio.h>"
    echo "#include <pthread.h>"
    echo "#include <utime.h>"
    echo "#include <setjmp.h>"
    echo "#include <sys/utsname.h>"
    echo "#include <dlfcn.h>"
    echo "#include <sys/resource.h>"
}

# OFF per __builtin_offsetof (2026-10-26): forma vetus
# ((unsigned long)&((struct S*)0)->C) sub clang 21 -Wgnu-folding-constant
# rubra erat (tabula longitudinis variabilis) - porta in HEAD fracta
PRAEAMBULUM='#define IUNGO2(a,b) a##b
#define IUNGO(a,b) IUNGO2(a,b)
#define IUNGO_ASSERTA(cond) \
    typedef char IUNGO(assertum_, __LINE__)[(cond) ? 1 : -1]
#define OFF(S, C) __builtin_offsetof(struct S, C)'

emittere_capita_macos() {
    echo "#include <stdint.h>"
    echo "#include <sys/stat.h>"
    echo "#include <sys/time.h>"
    echo "#include <sys/socket.h>"
    echo "#include <sys/un.h>"
    echo "#include <sys/wait.h>"
    echo "#include <netinet/in.h>"
    echo "#include <netinet/tcp.h>"
    echo "#include <signal.h>"
    echo "#include <setjmp.h>"
    echo "#include <unistd.h>"
    echo "#include <dirent.h>"
    echo "#include <sys/mman.h>"
    echo "#include <termios.h>"
    echo "#include <sys/ioctl.h>"
    echo "#include <utime.h>"
    echo "#include <errno.h>"
    echo "#include <stdio.h>"
    echo "#include <fcntl.h>"
    echo "#include <poll.h>"
    echo "#include <arpa/inet.h>"
    echo "#include <netdb.h>"
    echo "#include <ifaddrs.h>"
    echo "#include <sys/utsname.h>"
    echo "#include <net/if.h>"
    echo "#include <dlfcn.h>"
    echo "#include <util.h>"
    echo "#include <time.h>"
    echo "#include <sys/resource.h>"
    echo "#include <libproc.h>"
    echo "#include <sys/event.h>"
}

# TU verum
{
    emittere_capita_$HOSPES
    echo "$PRAEAMBULUM"
    emittere_asserta_$HOSPES
} > "$GEN_DIR/verum.c"

# TU nostrum (praeludium = typi quos systema_c89.h praebet)
{
    echo "typedef unsigned long size_t;"
    echo "typedef long time_t;"
    echo "typedef struct __sFILE FILE;"
    if [ "$HOSPES" = macos ]; then
        echo "#include \"silva/fontes/systema_posix.h\""
    else
        echo "#include \"officina/build/auspex_posix/lexicon_compositum.h\""
    fi
    echo "$PRAEAMBULUM"
    emittere_asserta_$HOSPES
} > "$GEN_DIR/nostrum.c"

# linux: textus compositus (communis + supplementum hospitis)
declare -a COMPILATORES=(clang)
if [ "$HOSPES" = linux ]; then
    COMPILATORES=(clang gcc)
    if ! "$OFF_DIR/lexicon.sh" > "$GEN_DIR/lexicon_compositum.h"; then
        echo "auspex_posix: lexicon compositum strui nequit"
        exit 1
    fi
fi

BENE=1
for compilator in "${COMPILATORES[@]}"; do
    nota=""
    if [ "$HOSPES" = linux ]; then
        nota=" ($compilator)"
    fi
    for tu in verum nostrum; do
        # compilator ORACULUM est hic: vexilla EXPERIMENTI sunt, non
        # aedificationis domus - tabulam domus fontare oraculum cum
        # domo fluere faceret et comparationem ipsam perderet
        if "$compilator" -std=c99 -Wall -Wextra -Werror -Wno-long-long -c \
            -I"$RADIX_DIR" "$GEN_DIR/$tu.c" -o /dev/null 2>"$GEN_DIR/$tu.error"; then
            echo "auspex_posix: TU $tu$nota CONSENTIT"
        else
            echo "auspex_posix: TU $tu$nota DISSENTIT:"
            head -20 "$GEN_DIR/$tu.error"
            BENE=0
        fi
    done
done

if [ $BENE -eq 1 ]; then
    if [ "$HOSPES" = linux ]; then
        echo "auspex_posix: FORMAE CERTIFICATAE (linux x86-64, clang + gcc; turmae I-VII: typi + timeval/timespec 16 + stat 144 + fcntl/errno/wait + dirent 280 + pollfd/fd_set + sigaction 152/siginfo 128/ucontext 968 + termios 60 + sockaddr 16/sockaddr_un 110/addrinfo 48/ifaddrs 56 + mmap + utimbuf 16/sigjmp_buf 200/utsname 390/rusage 144; nondum 0)"
        exit 0
    fi
    echo "auspex_posix: FORMAE CERTIFICATAE (stat 144 + timeval/timespec 16 + dirent 1048 + termios 72 + winsize/utimbuf/sigaction/rusage + kevent 32 + macra)"
    exit 0
fi
exit 1
