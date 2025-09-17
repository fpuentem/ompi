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

# MODULE: cuda
#   PART: main makefile

# -----
# The name of the module should be on the following line.
# -----
export MODULE_NAME = cuda

# ----- 
# The following two subdirectories should be make'd.
# -----
SUBDIRS=devpart devpart-noomp hostpart

noinst_PROGRAMS = cuda-smversion
cuda_smversion_SOURCES = cuda-smversion.c
cuda_smversion_CFLAGS = -I/usr/local/cuda/include
cuda_smversion_LDFLAGS = -L/usr/local/cuda/lib64 -lcuda

EXTRA_DIST = cuda-compile.sh rules.mal

moduledir = $(pkglibdir)/devices/$(MODULE_NAME)
module_DATA = cuda-compile.sh cuda-smversion rules.mal

install-data-hook:
	@chmod +x $(moduledir)/cuda-smversion
	@touch $(moduledir)/cuda-smversion.txt
	$(moduledir)/cuda-smversion > $(moduledir)/cuda-smversion.txt
	@chmod +x $(moduledir)/cuda-compile.sh
