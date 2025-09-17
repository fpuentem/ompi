#
# OMPi OpenMP Compiler
# == Copyright since 2001 the OMPi Team
# == Dept. of Computer Science & Engineering, University of Ioannina
#
# This file is part of OMPi.
#
# OMPi is free software; you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation; either version 2 of the License, or
# (at your option) any later version.
#
# OMPi is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with OMPi; if not, write to the Free Software
# Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
#
##   This file must be processed by automake

# -----
# Put the name of the library on the next line.
# -----
COMM_LIBRARY_NAME = mpi

# -----
# Don't change this
# -----
CC = mpicc
noinst_LIBRARIES = libcomm.a
commlibdir = $(libdir)/@PACKAGE_TARNAME@/$(COMM_LIBRARY_NAME)
AM_CFLAGS = -DOmpiCcName='"@PACKAGE_TARNAME@cc"' @DEBUGFLAG@ @AM_CFLAGS@ @AM_CPPFLAGS@ -I. -I.. -I../.. -I$(top_srcdir)/common -DLibDir='"'$(pkglibdir)'"'

# -----
# Just list your files in the libcomm_a_SOURCES and EXTRA_DIST rules.
# -----

libcomm_a_SOURCES = comm.c

EXTRA_DIST = comm.h commconf.$(COMM_LIBRARY_NAME)

# -----
# The files to install in the lib directory
# -----
commlib_DATA = libcomm.a commconf.$(COMM_LIBRARY_NAME)
