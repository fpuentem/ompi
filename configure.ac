dnl
dnl  OMPi OpenMP Compiler
dnl  == Copyright since 2001 the OMPi Team
dnl  == Dept. of Computer Science & Engineering, University of Ioannina
dnl
dnl This file is part of OMPi.
dnl
dnl OMPi is free software; you can redistribute it and/or modify
dnl it under the terms of the GNU General Public License as published by
dnl the Free Software Foundation; either version 2 of the License, or
dnl (at your option) any later version.
dnl
dnl OMPi is distributed in the hope that it will be useful,
dnl but WITHOUT ANY WARRANTY; without even the implied warranty of
dnl MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
dnl GNU General Public License for more details.
dnl
dnl You should have received a copy of the GNU General Public License
dnl along with OMPi; if not, write to the Free Software
dnl Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
dnl
dnl This file must be processed by autoconf

dnl -----
dnl Configure.in file for OMPi
dnl -----

AC_INIT([OMPi compiler with torc extensions],[obsolete],[],[ompi])
AC_CONFIG_HEADERS([common/config.h])
# Make it shut up for subdir-objects till we solve it
AM_INIT_AUTOMAKE([-Wportability -Wno-unsupported tar-ustar])

# -----
# Give the user the option of including MPI support; needed by hompi, remote offloading etc. 
# This may change the system compiler stuff, so we must do it early.
# -----
AC_ARG_ENABLE(mpi,
   AS_HELP_STRING([--enable-mpi],[enable MPI support]),
   AC_MSG_NOTICE([>> enabling some MPI extensions])
   AC_DEFINE(MPI_ENABLED, , Define to enable some MPI extensions)
   mpisupport=yes,
   mpisupport=no)

AC_ARG_ENABLE(remote-offloading,
   AS_HELP_STRING([--enable-remote-offloading],[enable Remote OpenMP offloading support]),
   AC_MSG_NOTICE([>> enabling remote OpenMP offloading])
   AC_DEFINE(OMPI_REMOTE_OFFLOADING, , Define to enable remote OpenMP offloading)
   [ 
	remotedevsupport=yes
   ],
   remotedevsupport=no)

AC_ARG_ENABLE(cuda-jit,
   AS_HELP_STRING([--enable-cuda-jit],[enable CUDA JIT kernel compilation]),
   cudajit=yes,
   cudajit=no)
# -----
# Remote offloading, configuring workers
# -----
AC_ARG_WITH(worker,
   AS_HELP_STRING([--with-worker=hostname],[configure a remote offloading worker]),
   AC_MSG_NOTICE([>> building worker])
   [ workername=$withval ]
   [ isworker=yes ],
   [ isworker=no ])

AC_ARG_ENABLE(defaultcommlib,
   AS_HELP_STRING([--disable-defaultcommlib],[do not make this the default library]),
   ,
   defaultcommlib=yes)

# ----------------------------------------------------------------
# The user chooses the remotedev communication library.
# A choice of xxx implies files in runtime/host/remotedev/comm_xxx/ which will
# be compiled and used as the default library.
# ----------------------------------------------------------------
commlib=""
AC_ARG_WITH(commlib,
    AS_HELP_STRING([--with-commlib=libname],[the remotedev communication libraries to build (see runtime/host/remotedev/comm_*; default: mpi). If you want to build multiple libraries surround them with ""]),
    [ commlib=${withval} ],
    [ 
		commlib=mpi
	])

# Check if the communication libraries exist
commlibpath=""

if test "x${remotedevsupport}" = "xyes"
then
	for lib in ${commlib}
	do
		if test "x${lib}" = "xmpi"
		then 
			mpisupport=yes
		fi

		if test -f "${srcdir}/runtime/host/remotedev/comm_${lib}/comm.h" && test -f "${srcdir}/runtime/host/remotedev/comm_${lib}/commconf.${lib}"; then :;
		else
			AC_MSG_ERROR([>> cannot find comm.h or commconf.${lib} in remotedev/comm_${lib} (check --with-commlib)])
		fi
		commlibpath="${commlibpath} comm_${lib}"
	done
fi

   
# -----
# Before using AC_PROG_CC, check to see if the user has no CFLAGS
# so as to bypass configure's default autoconf flags (-g -O2).
# We don't want -g to be the default.
# Also check for CPPFLAGS and CC.
# -----
AC_MSG_CHECKING([for user-specified CFLAGS])
if test "x${CFLAGS}set" = xset; then
  userCFLAGS=no
else
  userCFLAGS=yes
fi
AC_MSG_RESULT(${userCFLAGS})

# Default CPPFLAG
AC_MSG_CHECKING([for user-specified CPPFLAGS])
if test "x${CPPFLAGS}set" = xset; then
  CPPFLAGS='-D_REENTRANT'
  AC_MSG_RESULT(no)
else
  AC_MSG_RESULT(yes)
fi

# Make CC=mpicc if user asked for MPI suppport
AC_MSG_CHECKING([for user-specified CC])
if test "x${CC}set" = xset; then
  userCC=no
  if test "x${mpisupport}" = xyes; then
    CC="mpicc"
    AC_MSG_RESULT(no; using mpicc by default)
  else
    AC_MSG_RESULT(no)
  fi
else
  userCC=yes
  AC_MSG_RESULT(yes)
fi


# ----------------------------------------------------------------
# Standard stuff
# ----------------------------------------------------------------
AC_PROG_CC
AC_PROG_CC_C99
AC_PROG_CPP
AM_PROG_CC_C_O
AC_LANG([C])
AC_SEARCH_LIBS([strerror],[cposix])
AC_SEARCH_LIBS([dlopen], [dl dld],
               [AC_DEFINE([HAVE_DLOPEN], [1], [Define if dlopen exists.])], [])
opencl_support=0
cuda_support=0
# CHECK instead of SEARCH to avoid OpenCL being added to the LDFLAGS
AC_CHECK_LIB([OpenCL],[clGetPlatformIDs],
               opencl_support=1; [AC_DEFINE([HAVE_OPENCL], [1], [Define if OpenCL exists.])], [])
AC_CHECK_LIB([cuda],[cuInit],
               cuda_support=1; [AC_DEFINE([HAVE_CUDA], [1], [Define if CUDA exists.])], [])

if test "x${cudajit}" = "xyes"; then
  AC_DEFINE_UNQUOTED([CUDA_JIT_COMPILATION],, [Enable CUDA JIT compilation.])
  AC_DEFINE([CUDA_KERNEL_EXTENSION], "ptx", [CUDA kernel extension.])
else
  AC_DEFINE([CUDA_KERNEL_EXTENSION], "fatbin", [CUDA kernel extension.])
fi

AC_PROG_MAKE_SET
AC_PROG_YACC
AM_PROG_LEX
AC_HEADER_STDC
AC_HEADER_STDBOOL
AC_TYPE_SIZE_T
AC_TYPE_UINTPTR_T
LT_INIT

AC_OPENMP   # Only required for enabling pragma macro replacement

# ----------------------------------------------------------------
# Figure out the system compiler
# ----------------------------------------------------------------

syscomp=""
# Intel
AC_CHECK_DECL(__INTEL_COMPILER, [ syscomp="intel" ])
if eval "test x${syscomp} = x"; then
# Sun Studio
  AC_CHECK_DECL(__SUNPRO_C, [ syscomp="sun" ])
  if eval "test x${syscomp} = x"; then
# MIPSpro
    AC_CHECK_DECL(_SGI_COMPILER_VERSION, [ syscomp="mipspro" ])
    if eval "test x${syscomp} = x"; then
# GCC Cygwin
      AC_CHECK_DECL(__CYGWIN__, [ syscomp="cygwin" ])
      if eval "test x${syscomp} = x"; then
# CLANG
        AC_CHECK_DECL(__clang__, [ syscomp="clang" ])
        if eval "test x${syscomp} = x"; then
# GCC
          AC_CHECK_DECL(__GNUC__, [ syscomp="gcc" ])
        fi
      fi
    fi
  fi
# Assume it is gcc after all
  if eval "test x${syscomp} = x"; then
    echo "*** Cannot determine what the system compiler is!"
    echo "*** I am assuming it is a GNU compatible compiler."
    syscomp="gcc"
  fi
fi

# Ditch everything if MPI support wanted (let's hope mpicc exists)
if test "x${mpisupport}" = xyes && test "x${userCC}" = xno; then
  syscomp="mpicc"
fi

echo ">> the system compiler is ${syscomp}"
AH_TEMPLATE(__SYSCOMPILER_intel, )
AH_TEMPLATE(__SYSCOMPILER_sun, )
AH_TEMPLATE(__SYSCOMPILER_mipspro, )
AH_TEMPLATE(__SYSCOMPILER_cygwin, )
AH_TEMPLATE(__SYSCOMPILER_gcc, )
AH_TEMPLATE(__SYSCOMPILER_mpicc, )
AH_TEMPLATE(__SYSCOMPILER_clang, )
AC_DEFINE_UNQUOTED( [__SYSCOMPILER_${syscomp} ], [ 1 ],[ System compiler ])


# ----------------------------------------------------------------
# Figure out the OS
# ----------------------------------------------------------------
sysos=""
AC_CANONICAL_HOST
case "${host}" in
  *-sgi-irix6* ) sysos="irix"       ;;
  *-linux*     ) sysos="linux"      ;;
  *-solaris2*  ) sysos="solaris"    ;;
  *-cygwin*    ) sysos="cygwin"     ;;
  *            ) sysos="linux"
                 echo "*** Cannot determine what the operating system is!"
                 echo "*** I am assuming it is GNU/Linux compatible."
                 ;;
esac
echo ">> the operating system is ${sysos}"
AH_TEMPLATE(__SYSOS_irix, )
AH_TEMPLATE(__SYSOS_linux, )
AH_TEMPLATE(__SYSOS_solaris, )
AH_TEMPLATE(__SYSOS_cygwin, )
AC_DEFINE_UNQUOTED( [ __SYSOS_${sysos} ], [ 1 ], [ Host operating system ])

# -----
# We won't use ${host_cpu} to figure out the CPU type.
# Since the compilers predefine it, and the user may force a partiular cpu type
# with his args, we let it be discovered at sysdeps.h
# -----

# ----------------------------------------------------------------
# Now, we know the OS and the system compiler.
# If there are no user CFLAGS, we set some default ones.
# ----------------------------------------------------------------
AM_CFLAGS=
AM_CPPFLAGS=
if test "x${userCFLAGS}" = xno; then
  case "${syscomp}" in
    gcc     ) AM_CFLAGS='-O2'
              if test "x${sysos}" = xirix; then
                AM_CPPFLAGS="${CPPFLAGS} -D__SGI_LIBC_NAMESPACE_QUALIFIER=  "
                AM_CFLAGS='-O2'
              fi
              ;;
    cygwin  ) AM_CFLAGS='-O2' ;;
    intel   ) AM_CFLAGS='-O2 -U__STRICT_ANSI__ -diag-disable 3180 -no-offload' ;;
    mipspro ) AM_CFLAGS='-O2' ;;
    sun     ) AM_CPPFLAGS="${CPPFLAGS} -Dasm=__asm"
              AM_CFLAGS='-xO4' ;;
    mpicc   ) AM_CFLAGS='-O2 -rdynamic' ;;
    clang   ) AM_CFLAGS='-O2 -Wno-builtin-requires-header' ;;
  esac
fi

AC_SUBST([AM_CFLAGS])
AC_SUBST([AM_CPPFLAGS])

echo ">> CPPFLAGS = ${CPPFLAGS}"
echo ">> CFLAGS = ${CFLAGS}"

# ----------------------------------------------------------------
# More stuff we need
# ----------------------------------------------------------------
AC_C_INLINE
AC_TYPE_LONG_LONG_INT
AC_CHECK_SIZEOF(int)
AC_CHECK_SIZEOF(long)
AC_CHECK_SIZEOF(char *)
LIBS="${LIBS} -lpthread"
AC_CHECK_FUNCS(pthread_setconcurrency)
AC_CHECK_FUNCS(realpath)
AC_CHECK_FUNCS(posix_memalign)
AC_CHECK_FUNCS(strncasecmp)
# Check if -lrt is needed: we use sched_yield() and clock_gettime()
needRT=no
AC_CHECK_FUNCS(sched_yield, [ break ],
               [ AC_CHECK_LIB(rt, sched_yield, [ needRT=yes ],
                           [ AC_DEFINE_UNQUOTED(NO_SCHED_YIELD, , not found) ])
               ])
AC_CHECK_FUNCS(clock_gettime, [ break ],
               [ AC_CHECK_LIB(rt, clock_gettime, [ needRT=yes ],
                         [ AC_DEFINE_UNQUOTED(NO_CLOCK_GETTIME, , not found) ])
               ])
AC_MSG_CHECKING([for struct timespec])
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[ #include <time.h> ]],
                                   [[ int x = sizeof(struct timespec); ]])],
   AC_DEFINE_UNQUOTED(HAVE_TIMESPEC, 1, Define to 1 if wave struct timespec)
   AC_MSG_RESULT([yes]),
   AC_MSG_RESULT([no])
)
if test "x${needRT}" = xyes; then
  LIBS="${LIBS} -lrt"
fi

# -----
# Check if we have thread local storage
# -----
# Avoid __declspec(thread) as some compiler versions pass it with
# a plain warning...
#AC_MSG_CHECKING([for thread local storage])
#checks="__thread __declspec(thread) bummer"
#for word in $checks; do
#  case $word in
#    bummer ) AC_MSG_RESULT([no])
#             ;;
#    * )      AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[ #include <stdlib.h> ]],
#                               [[ static ] $word [ int i; i++; ]])],
#                AC_DEFINE_UNQUOTED(TLS_KEYWORD, $word, For thread local storage)
#                AC_MSG_RESULT($word)
#                break,
#             )
#  esac
#done
AC_MSG_CHECKING([for thread local storage])
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[ #include <stdlib.h> ]],
                                   [[ static __thread int i; i++; ]])],
   AC_DEFINE_UNQUOTED(TLS_KEYWORD, __thread, For thread local storage)
   AC_MSG_RESULT([yes]),
   AC_MSG_RESULT([no])
)

# -----
# Check if we have atomic operations
# Make sure that we have it on the rhs
# -----
AC_MSG_CHECKING([for atomic fetch&add])
AC_LINK_IFELSE([AC_LANG_PROGRAM([[]], [[int i; i=__sync_fetch_and_add(&i,1); ]])],
  [AC_DEFINE_UNQUOTED(HAVE_ATOMIC_FAA,, Atomic fetch & add)
   AC_MSG_RESULT(yes)],
  [AC_MSG_RESULT(no)]
)
AC_MSG_CHECKING([for atomic fetch&and])
AC_LINK_IFELSE([AC_LANG_PROGRAM([[]], [[int i; i=__sync_fetch_and_and(&i,1); ]])],
  [AC_DEFINE_UNQUOTED(HAVE_ATOMIC_FABAND,, Atomic fetch & bitwise and)
   AC_DEFINE_UNQUOTED(_faband, __sync_fetch_and_and, FABAND function)
   AC_MSG_RESULT(yes)],
  [AC_MSG_RESULT(no)]
)
AC_MSG_CHECKING([for atomic fetch&or])
AC_LINK_IFELSE([AC_LANG_PROGRAM([[]], [[int i; i=__sync_fetch_and_or(&i,1); ]])],
  [AC_DEFINE_UNQUOTED(HAVE_ATOMIC_FABOR,, Atomic fetch & bitwise or)
   AC_DEFINE_UNQUOTED(_fabor, __sync_fetch_and_or, FABOR function)
   AC_MSG_RESULT(yes)],
  [AC_MSG_RESULT(no)]
)
AC_MSG_CHECKING([for atomic fetch&xor])
AC_LINK_IFELSE([AC_LANG_PROGRAM([[]], [[int i; i=__sync_fetch_and_xor(&i,1); ]])],
  [AC_DEFINE_UNQUOTED(HAVE_ATOMIC_FAXOR,, Atomic fetch & bitwise xor)
   AC_DEFINE_UNQUOTED(_faxor, __sync_fetch_and_xor, FAXOR function)
   AC_MSG_RESULT(yes)],
  [AC_MSG_RESULT(no)]
)
AC_MSG_CHECKING([for atomic compare&swap])
AC_LINK_IFELSE([AC_LANG_PROGRAM([[]], [[int i,j; j=__sync_bool_compare_and_swap(&i,0,1); ]])],
  [AC_DEFINE_UNQUOTED(HAVE_ATOMIC_CAS,, Atomic boolean compare & swap)
   AC_MSG_RESULT(yes)],
  [AC_MSG_RESULT(no)]
)
AC_MSG_CHECKING([for memory barrier])
AC_LINK_IFELSE([AC_LANG_PROGRAM([[]], [[__sync_synchronize(); ]])],
  [AC_DEFINE_UNQUOTED(HAVE_MEMBAR,, Memory barrier)
   AC_DEFINE_UNQUOTED(_mb, __sync_synchronize, Membar function)
   AC_MSG_RESULT(yes)],
  [AC_MSG_RESULT(no)]
)

AC_MSG_CHECKING([for X86 built-in pause function])
AC_LINK_IFELSE([AC_LANG_PROGRAM([[]], [[__builtin_ia32_pause(); ]])],
  [AC_DEFINE_UNQUOTED(HAVE_IA32_PAUSE,, X86 Built-in pause function)
   AC_MSG_RESULT(yes)],
  [AC_MSG_RESULT(no)]
)

# -----
# Check if we have all we need for explicit thread binding
# -----
AC_MSG_CHECKING([for pthread affinity])
# AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[ #include <pthread.h> #include <sched.h>]],
AC_LINK_IFELSE([AC_LANG_PROGRAM(
[[
   #define _GNU_SOURCE
   #include <pthread.h>
   #include <sched.h>
   #include <stdlib.h>]],
[[ cpu_set_t fullset, cpuset;
   pthread_attr_t attr;
   int cpu, i, x = 0;

   if (pthread_getaffinity_np(pthread_self(), sizeof(cpu_set_t), &fullset) != 0)
      return EXIT_FAILURE;

   for (i = 0; i < CPU_SETSIZE; i++)
      if (CPU_ISSET(i, &fullset))
      {
         cpu = i;
         break;
      }

   CPU_ZERO(&cpuset);
   CPU_SET(cpu, &cpuset);

   x += pthread_attr_init(&attr);
   x += pthread_attr_setaffinity_np(&attr, sizeof(cpu_set_t), (const cpu_set_t *)&fullset);
   x += pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), (const cpu_set_t *)&cpuset);

   if (x != 0) return EXIT_FAILURE; ]])],
   AC_DEFINE_UNQUOTED(HAVE_PTHREAD_AFFINITY, 1, For pthread affinity)
   AC_MSG_RESULT([yes]),
   AC_MSG_RESULT([no])
)

# -----
# Check if we have all we need for topology detection using HWLOC
# -----
AC_MSG_CHECKING([for hwloc])
AC_SUBST([LIBS],["${LIBS} -lhwloc"])
AC_LINK_IFELSE([AC_LANG_PROGRAM([[
   #include <hwloc.h>
   #include <stdlib.h>]],
[[
   hwloc_topology_t topology;
   int x = 0;
   x += hwloc_topology_init(&topology);
   x += hwloc_topology_load(topology);
   if (x < 0) exit(EXIT_FAILURE); ]])],
   AC_DEFINE_UNQUOTED(HAVE_HWLOC, 1, Define if hwloc topology loaded successfully)
   AC_MSG_RESULT([yes]),
   AC_MSG_RESULT([no])
   AC_SUBST([LIBS],["${LIBS%-lhwloc}"])
)


# -----
# Check if we have gettid() wrapper
# -----
AC_MSG_CHECKING([for gettid (wrapper)])
AC_LINK_IFELSE([AC_LANG_PROGRAM([[
   #include <sys/types.h>]],
[[
   pid_t tid = gettid(); ]])],
   AC_DEFINE_UNQUOTED(HAVE_GETTID, 1, Define if gettid wrapper call succedded)
   AC_MSG_RESULT([yes]),
   AC_MSG_RESULT([no])
)


# -----
# Check if we have
# -----
AC_MSG_CHECKING([for gettid (syscall)])
AC_LINK_IFELSE([AC_LANG_PROGRAM([[
   #define _GNU_SOURCE
   #include <unistd.h>
   #include <sys/syscall.h>]],
[[
   pid_t tid = syscall(SYS_gettid); ]])],
   AC_DEFINE_UNQUOTED(HAVE_GETTID_SYSCALL, 1, Define if syscall(SYS_gettid) call succedded)
   AC_MSG_RESULT([yes]),
   AC_MSG_RESULT([no])
)


# ----------------------------------------------------------------
# Give a debugging option; when developing, enable it by default.
# ----------------------------------------------------------------
AC_ARG_ENABLE(debug,
   AS_HELP_STRING([--enable-debug],[enable debugging (default: disabled)]),
   if test "x${enable_debug}" = xyes; then
     DEBUGFLAG="-g"
   else
     DEBUGFLAG=""
   fi,
   if test -d .git; then
     DEBUGFLAG="-g"
     AC_MSG_NOTICE([>> .git/ detected; debugging enabled by default])
   else
     DEBUGFLAG=""
   fi)


# ----------------------------------------------------------------
# Give the option of enabling some (possibly non-compliant) OpenMP extensions
# ----------------------------------------------------------------
AC_ARG_ENABLE(ext,
   AS_HELP_STRING([--enable-ext],[enable OpenMP extensions (default: disabled)]),
   AC_MSG_NOTICE([>> enabling some OpenMP extensions])
   AC_DEFINE(OMPI_OMP_EXT, , Define to enable some OpenMP extensions),
  )


# ----------------------------------------------------------------
# Give the option of a portable build
# ----------------------------------------------------------------
AC_ARG_ENABLE(portable,
   AS_HELP_STRING([--enable-portable],[produce a portable build (default: disabled)]),
   AC_MSG_NOTICE([>> building portably])
   AC_DEFINE(PORTABLE_BUILD, , Define if on a portable build),
  )


# ----------------------------------------------------------------
# The user chooses the execution entity library.
# A choice of xxx implies files in runtime/host/ee_xxx/ which will
# be compiled and used as the default library.
# ----------------------------------------------------------------
ortlib=""
AC_ARG_WITH(ortlib,
    AS_HELP_STRING([--with-ortlib=libname],[the host runtime libraries to build (see runtime/host/ee_*; default: pthreads). If you want to build multiple libraries surround them with ""]),
    [ ortlib=${withval} ],
    [ ortlib=pthreads ])
# Check if the thread libraries exist
ortlibpath=""
for lib in ${ortlib}
do
  if test -f "${srcdir}/runtime/host/ee_${lib}/ee.h" && test -f "${srcdir}/runtime/host/ee_${lib}/ortconf.${lib}"; then :;
  else
    AC_MSG_ERROR([>> cannot find ee.h or ortconf.${lib} in runtime/ee_${lib} (check --with-ortlib)])
  fi
  ortlibpath="${ortlibpath} ee_${lib}"
done
AC_MSG_NOTICE([building with "${ortlib}" host libraries])
AC_DEFINE_UNQUOTED([ORTLIBS_CONFIG], ["${ortlib}"], [The installed host runtime libraries.])

# -----
# Give the user the option of not making this the default library
# -----
AC_ARG_ENABLE(defaultlib,
   AS_HELP_STRING([--disable-defaultlib],[do not make this the default library]),
   ,
   defaultlib=yes)


# ----------------------------------------------------------------
# Bits and pieces
# ----------------------------------------------------------------
# -----
# Check for spin locks
# -----
# Usually they are available with the _XOPEN_SOURCE macro
#AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[ #define _XOPEN_SOURCE 600
#                                      #include <pthread.h>
#                                      pthread_spinlock_t lock; ]],
#                                   [[ pthread_spin_init(&lock,0); ]])],
#                  AC_DEFINE([HAVE_SPINLOCKS],[],[Through _XOPEN_SOURCE]), )

# -----
# Discover the available libraries
# -----
libpaths=""
for lib in ${srcdir}/runtime/host/ee_*/ # Find all library directories
do
  if test -f "${lib}Makefile.am"; then  # Make sure there is a Makefile.am
    tmp="${lib#$srcdir/runtime/host/}"  # Remove "${srcdir}/runtime/host/" from the path
    libpaths="${libpaths} ${tmp%/}"     # Add it to "libpaths"
  fi
done

# -----
# Discover the available remotedev comm libraries
# -----
if test "x${remotedevsupport}" = "xyes"; then
	AC_MSG_NOTICE([building with "${commlib}" remote offloading communication libraries])
	AC_DEFINE_UNQUOTED([COMMLIBS_CONFIG], ["${commlib}"], [The installed remotedev communication libraries.])
fi

# ----------------------------------------------------------------
# Modules
# ----------------------------------------------------------------
# -----
# Discover the available modules
# -----
modpaths=""
allmods=""
for mod in ${srcdir}/runtime/devices/*/ # Find all module directories
do
  # Skip the "DeviceTemplate" directory
  if test "x${mod}" = "x${srcdir}/runtime/devices/DeviceTemplate/"
  then
    continue
  fi
  # Make sure there is a Makefile.am and a checkit.sh
  if test -f "${mod}Makefile.am" && (test -f "${mod}/checkit.sh" ||
        test "x${mod}" = "x${srcdir}/runtime/devices/opencl/" || 
        test "x${mod}" = "x${srcdir}/runtime/devices/cuda/"); then
    tmp="${mod#$srcdir/runtime/devices/}"   # Remove "${srcdir}/runtime/devices/" from the path
    tmp="${tmp%/}"                          # Remove '/' from the end
    modpaths="${modpaths} ${tmp}"           # Add it to "modpaths"
    allmods="${allmods} ${tmp}"             # Add it to "allmods"
  fi
done

# -----
# Remote offloading options
# 
# Currently available: 
#   use-static-mpi-procs -- Use fixed number of MPI processes instead of MPI_Comm_spawn
#   bundle-kernels[=sources|=binaries] -- Enable kernel bundling and runtime kernel compilation
#   ignore-snapshot -- Do not use the configuration snapshot to initialize remote offloading in runtime; 
#                      use the homedir configuration file, instead
# -----
AC_ARG_WITH(rdev-options,
   AS_HELP_STRING([--with-rdev-options="option1,option2"],[compile with specific, comma-separated remote offloading options. 
                   Available options: 
				   use-static-mpi-procs 
				   bundle-kernels[=binaries]
				   ignore-snapshot]),
   AC_MSG_NOTICE([building remote offloading with "${withval}" options])
   [ rdevopts=$withval ],
   [ rdevopts="noopts" ])
   
AC_DEFINE([BUNDLE_SOURCES], [0], [Bundling mode: sources])
AC_DEFINE([BUNDLE_BINARIES], [1], [Bundling mode: binaries])

if test "x${remotedevsupport}" = "xyes"; then
	if test "x${rdevopts}" != "xnoopts"; then
		IFS=',' read -ra rdevopts_ <<< "$rdevopts"
		for opt in "${rdevopts_@<:@@@:>@}"
		do
			# Use fixed number of MPI processes
			if test "x${opt}" = "xuse-static-mpi-procs"; then
				AC_DEFINE([USE_STATIC_MPI_PROCS], , [Avoid MPI dynamic process creation in remote offloading])
			elif (test "x${opt}" = "xbundle-kernels") || (test "x${opt}" = "xbundle-kernels=sources"); then
				AC_DEFINE([ENABLE_KERNEL_BUNDLING], , [Enable kernel bundling (experimental feature)])
				AC_DEFINE([KERNEL_BUNDLING_MODE], [BUNDLE_SOURCES], [Bundle kernel sources only (not executables)])
			elif test "x${opt}" = "xbundle-kernels=binaries"; then
				AC_DEFINE([ENABLE_KERNEL_BUNDLING], , [Enable kernel bundling (experimental feature)])
				AC_DEFINE([KERNEL_BUNDLING_MODE], [BUNDLE_BINARIES], [Remote compile kernel files and bundle their executables])
			elif test "x${opt}" = "xignore-snapshot"; then
				AC_DEFINE([IGNORE_REMOTE_DEVICES_SNAPSHOT], , [Do not use the configuration snapshot to initialize remote offloading in runtime; use the homedir configuration file, instead])
			fi
		done
	fi
fi

# -----
# The user chooses which modules to install. If no modules are selected all
# the available modules are compiled and installed.
# -----
modules=""
AC_ARG_WITH(modules,
    AS_HELP_STRING([--with-modules="module1 module2"],[the device libraries to build (see runtime/devices/; default: all available).]),
    [ modules=${withval} ],
    [ modules=${allmods} ])
# Check if the modules exist, and we can compile them
availmods=""
availmodpaths=""
for mod in ${modules}
do
  if (test "x${mod}" = "xopencl"  && test "${opencl_support}" -eq "1") ||
     (test "x${mod}" = "xcuda"  && test "${cuda_support}" -eq "1") ||
     (test -f "${srcdir}/runtime/devices/${mod}/checkit.sh" && "${srcdir}/runtime/devices/${mod}/checkit.sh"); then
    availmods="${availmods} ${mod}"
    availmodpaths="${availmodpaths} ${mod}"

  else
    AC_MSG_WARN([>> cannot build "${mod}" module (check --with-modules)])
  fi
done
availmods="${availmods:1}" # Get rid of the space infront of the first module
AC_MSG_NOTICE([building with "${availmods}" device libraries])
AC_DEFINE_UNQUOTED([MODULES_CONFIG], ["${availmods}"], [The installed device modules.])

if test "x${isworker}" = "xyes"; then
	echo "${availmods}" > .ompi_configured_modules_${workername}
fi

if test "x${remotedevsupport}" = "xyes"; then
	if ("${srcdir}/utilities/remote_offload_create_config.sh"); then
		AC_MSG_NOTICE([creating default remote offloading configuration])
	fi
fi


# ----------------------------------------------------------------
# The following variables should be substituted in Makefile.in
# ----------------------------------------------------------------
AC_SUBST(DEBUGFLAG)
AC_SUBST(ortlib)
AC_SUBST(ortlibpath)
AC_SUBST(defaultlib)
AC_SUBST(libpaths)
AC_SUBST(commlib)
AC_SUBST(commlibpath)
AC_SUBST(defaultcommlib)
AC_SUBST(remotedevsupport)
AC_SUBST(modpaths)
AC_SUBST(availmodpaths)

# -----
# Finally, output the makefiles
# If you created a new library you should add it here
# -----
AC_CONFIG_FILES([Makefile
          common/Makefile
          ompicc/Makefile
          compiler/Makefile
          runtime/Makefile
          runtime/host/Makefile
          runtime/host/ee_pthreads/Makefile
          runtime/host/ee_psthr/Makefile
          runtime/host/ee_process/Makefile
          runtime/host/remotedev/Makefile
          runtime/host/remotedev/comm_mpi/Makefile
          runtime/devices/Makefile
          runtime/devices/cuda/Makefile
          runtime/devices/cuda/devpart/Makefile
          runtime/devices/cuda/devpart-noomp/Makefile
          runtime/devices/cuda/hostpart/Makefile
          runtime/devices/epiphany3/Makefile
          runtime/devices/epiphany3/devpart/Makefile
          runtime/devices/epiphany3/devpart-blockingws-only-task-single/Makefile
          runtime/devices/epiphany3/devpart-blockingws/Makefile
          runtime/devices/epiphany3/devpart-noexpltasks-blockingws/Makefile
          runtime/devices/epiphany3/devpart-noexpltasks/Makefile
          runtime/devices/epiphany3/devpart-noopenmp/Makefile
          runtime/devices/epiphany3/devpart-only-atomic/Makefile
          runtime/devices/epiphany3/devpart-only-critical/Makefile
          runtime/devices/epiphany3/devpart-only-parallel-locks/Makefile
          runtime/devices/epiphany3/devpart-only-parallel-reduction/Makefile
          runtime/devices/epiphany3/devpart-only-parallel/Makefile
          runtime/devices/epiphany3/devpart-only-single/Makefile
          runtime/devices/epiphany3/devpart-only-static-for/Makefile
          runtime/devices/epiphany3/devpart-only-static-guided-dynamic-for/Makefile
          runtime/devices/epiphany3/devpart-only-static-ordered-for/Makefile
          runtime/devices/epiphany3/devpart-only-tasks-1icv/Makefile
          runtime/devices/epiphany3/devpart-only-tasks/Makefile
          runtime/devices/epiphany3/hostpart/Makefile
          utilities/Makefile])
AC_OUTPUT
