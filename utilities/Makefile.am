#
# OMPi OpenMP Compiler
# == Copyright since 2001, the OMPi Team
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

EXTRA_DIST = remote_offload_local_setup.sh remote_offload_create_config.sh

# We could just use bin_PROGRAMS, without any hooks. However, we want
# to be able to make it under a different name.
noinst_PROGRAMS = ompiconf
AM_YFLAGS = -d -v

COMMON_SRC = $(top_srcdir)/common/str.c $(top_srcdir)/common/keyval.c $(top_srcdir)/common/rdev_config.c \
             $(top_srcdir)/common/assorted.c

## CFLAGS to make ompiconf. Could be CPPFLAGS. No -I. needed since it is
# added by default (except if nostdinc was specified).
ompiconf_CFLAGS = @DEBUGFLAG@ @AM_CFLAGS@ @AM_CPPFLAGS@ -DLibDir='"@libdir@/@PACKAGE_TARNAME@"' -I$(top_srcdir)/common/
ompiconf_SOURCES = $(COMMON_SRC) ompiconf.c modules.c bundle.c
noinst_HEADERS = $(MAL_HDR) modules.h bundle.h

install-exec-hook:
	@if [ ! -d $(DESTDIR)$(bindir) ]; then \
		mkdir -p $(DESTDIR)$(bindir) ; \
	fi ; \
	cp -f ompiconf $(DESTDIR)$(bindir)/@PACKAGE_TARNAME@conf; \
	if [ -f "${HOME}/.ompi_remote_devices" ]; then \
		cp -f "${HOME}/.ompi_remote_devices" "$(DESTDIR)$(libdir)/@PACKAGE_TARNAME@/.ompi_remote_devices" ; \
	fi ; 

uninstall-hook:
	rm -f $(DESTDIR)$(bindir)/@PACKAGE_TARNAME@conf
