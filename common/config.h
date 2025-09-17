/* common/config.h.  Generated from config.h.in by configure.  */
/* common/config.h.in.  Generated from configure.ac by autoheader.  */

/* Bundling mode: binaries */
#define BUNDLE_BINARIES 1

/* Bundling mode: sources */
#define BUNDLE_SOURCES 0

/* The installed remotedev communication libraries. */
/* #undef COMMLIBS_CONFIG */

/* Enable CUDA JIT compilation. */
/* #undef CUDA_JIT_COMPILATION */

/* CUDA kernel extension. */
#define CUDA_KERNEL_EXTENSION "fatbin"

/* Enable kernel bundling (experimental feature) */
/* #undef ENABLE_KERNEL_BUNDLING */

/* Atomic boolean compare & swap */
#define HAVE_ATOMIC_CAS /**/

/* Atomic fetch & add */
#define HAVE_ATOMIC_FAA /**/

/* Atomic fetch & bitwise and */
#define HAVE_ATOMIC_FABAND /**/

/* Atomic fetch & bitwise or */
#define HAVE_ATOMIC_FABOR /**/

/* Atomic fetch & bitwise xor */
#define HAVE_ATOMIC_FAXOR /**/

/* Define to 1 if you have the `clock_gettime' function. */
#define HAVE_CLOCK_GETTIME 1

/* Define if CUDA exists. */
#define HAVE_CUDA 1

/* Define to 1 if you have the <dlfcn.h> header file. */
#define HAVE_DLFCN_H 1

/* Define if dlopen exists. */
#define HAVE_DLOPEN 1

/* Define if gettid wrapper call succedded */
/* #undef HAVE_GETTID */

/* Define if syscall(SYS_gettid) call succedded */
#define HAVE_GETTID_SYSCALL 1

/* Define if hwloc topology loaded successfully */
/* #undef HAVE_HWLOC */

/* X86 Built-in pause function */
/* #undef HAVE_IA32_PAUSE */

/* Define to 1 if you have the <inttypes.h> header file. */
#define HAVE_INTTYPES_H 1

/* Define to 1 if the system has the type 'long long int'. */
#define HAVE_LONG_LONG_INT 1

/* Memory barrier */
#define HAVE_MEMBAR /**/

/* Define to 1 if you have the <memory.h> header file. */
#define HAVE_MEMORY_H 1

/* Define if OpenCL exists. */
/* #undef HAVE_OPENCL */

/* Define to 1 if you have the `posix_memalign' function. */
#define HAVE_POSIX_MEMALIGN 1

/* For pthread affinity */
#define HAVE_PTHREAD_AFFINITY 1

/* Define to 1 if you have the `pthread_setconcurrency' function. */
#define HAVE_PTHREAD_SETCONCURRENCY 1

/* Define to 1 if you have the `realpath' function. */
#define HAVE_REALPATH 1

/* Define to 1 if you have the `sched_yield' function. */
#define HAVE_SCHED_YIELD 1

/* Define to 1 if stdbool.h conforms to C99. */
#define HAVE_STDBOOL_H 1

/* Define to 1 if you have the <stdint.h> header file. */
#define HAVE_STDINT_H 1

/* Define to 1 if you have the <stdlib.h> header file. */
#define HAVE_STDLIB_H 1

/* Define to 1 if you have the <strings.h> header file. */
#define HAVE_STRINGS_H 1

/* Define to 1 if you have the <string.h> header file. */
#define HAVE_STRING_H 1

/* Define to 1 if you have the `strncasecmp' function. */
#define HAVE_STRNCASECMP 1

/* Define to 1 if you have the <sys/stat.h> header file. */
#define HAVE_SYS_STAT_H 1

/* Define to 1 if you have the <sys/types.h> header file. */
#define HAVE_SYS_TYPES_H 1

/* Define to 1 if wave struct timespec */
#define HAVE_TIMESPEC 1

/* Define to 1 if the system has the type `uintptr_t'. */
#define HAVE_UINTPTR_T 1

/* Define to 1 if you have the <unistd.h> header file. */
#define HAVE_UNISTD_H 1

/* Define to 1 if the system has the type 'unsigned long long int'. */
#define HAVE_UNSIGNED_LONG_LONG_INT 1

/* Define to 1 if the system has the type `_Bool'. */
#define HAVE__BOOL 1

/* Do not use the configuration snapshot to initialize remote offloading in
   runtime; use the homedir configuration file, instead */
/* #undef IGNORE_REMOTE_DEVICES_SNAPSHOT */

/* Remote compile kernel files and bundle their executables */
/* #undef KERNEL_BUNDLING_MODE */

/* Define to the sub-directory where libtool stores uninstalled libraries. */
#define LT_OBJDIR ".libs/"

/* The installed device modules. */
#define MODULES_CONFIG "cuda"

/* Define to enable some MPI extensions */
/* #undef MPI_ENABLED */

/* not found */
/* #undef NO_CLOCK_GETTIME */

/* not found */
/* #undef NO_SCHED_YIELD */

/* Define to enable some OpenMP extensions */
/* #undef OMPI_OMP_EXT */

/* Define to enable remote OpenMP offloading */
/* #undef OMPI_REMOTE_OFFLOADING */

/* The installed host runtime libraries. */
#define ORTLIBS_CONFIG "pthreads"

/* Name of package */
#define PACKAGE "ompi"

/* Define to the address where bug reports for this package should be sent. */
#define PACKAGE_BUGREPORT ""

/* Define to the full name of this package. */
#define PACKAGE_NAME "OMPi compiler with torc extensions"

/* Define to the full name and version of this package. */
#define PACKAGE_STRING "OMPi compiler with torc extensions obsolete"

/* Define to the one symbol short name of this package. */
#define PACKAGE_TARNAME "ompi"

/* Define to the home page for this package. */
#define PACKAGE_URL ""

/* Define to the version of this package. */
#define PACKAGE_VERSION "obsolete"

/* Define if on a portable build */
/* #undef PORTABLE_BUILD */

/* The size of `char *', as computed by sizeof. */
#define SIZEOF_CHAR_P 8

/* The size of `int', as computed by sizeof. */
#define SIZEOF_INT 4

/* The size of `long', as computed by sizeof. */
#define SIZEOF_LONG 8

/* Define to 1 if you have the ANSI C header files. */
#define STDC_HEADERS 1

/* For thread local storage */
#define TLS_KEYWORD __thread

/* Avoid MPI dynamic process creation in remote offloading */
/* #undef USE_STATIC_MPI_PROCS */

/* Version number of package */
#define VERSION "obsolete"

/* Define to 1 if `lex' declares `yytext' as a `char *' by default, not a
   `char[]'. */
#define YYTEXT_POINTER 1

/* */
/* #undef __SYSCOMPILER_clang */

/* */
/* #undef __SYSCOMPILER_cygwin */

/* */
#define __SYSCOMPILER_gcc 1

/* */
/* #undef __SYSCOMPILER_intel */

/* */
/* #undef __SYSCOMPILER_mipspro */

/* */
/* #undef __SYSCOMPILER_mpicc */

/* */
/* #undef __SYSCOMPILER_sun */

/* */
/* #undef __SYSOS_cygwin */

/* */
/* #undef __SYSOS_irix */

/* */
#define __SYSOS_linux 1

/* */
/* #undef __SYSOS_solaris */

/* FABAND function */
#define _faband __sync_fetch_and_and

/* FABOR function */
#define _fabor __sync_fetch_and_or

/* FAXOR function */
#define _faxor __sync_fetch_and_xor

/* Membar function */
#define _mb __sync_synchronize

/* Define to `__inline__' or `__inline' if that's what the C compiler
   calls it, or to nothing if 'inline' is not supported under any name.  */
#ifndef __cplusplus
/* #undef inline */
#endif

/* Define to `unsigned int' if <sys/types.h> does not define. */
/* #undef size_t */

/* Define to the type of an unsigned integer type wide enough to hold a
   pointer, if such a type exists, and if the system does not define it. */
/* #undef uintptr_t */
