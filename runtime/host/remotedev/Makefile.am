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
# All directories known to us
# -----
DIST_SUBDIRS = comm_mpi

# Which ones we should be making
SUBDIRS = @commlibpath@ 

REMOTEDEV_HDR = rdev_prive.h rdev.h node_manager.h memory.h workers.h workercmds.h 

# More files (needed for making the distribution)
EXTRA_DIST = $(REMOTEDEV_HDR)

# Create the default directories if needed
install-data-hook:
	@set -- @commlib@;if [ "@remotedevsupport@" = "yes" ]; then \
	if [ "@defaultcommlib@" = "yes" ]; then \
          if [ ! -d $(DESTDIR)$(libdir)/@PACKAGE_TARNAME@/default_comm ]; then \
             mkdir -p $(DESTDIR)$(libdir)/@PACKAGE_TARNAME@/default_comm ; \
           fi ; \
           cp -f $(DESTDIR)$(libdir)/@PACKAGE_TARNAME@/$$1/* $(DESTDIR)$(libdir)/@PACKAGE_TARNAME@/default_comm/ ; \
		   mv -f $(DESTDIR)$(libdir)/@PACKAGE_TARNAME@/default_comm/commconf.$$1 \
                 $(DESTDIR)$(libdir)/@PACKAGE_TARNAME@/default_comm/commconf.default_comm ; \
        fi \
	fi;

# Uninstall default directories

uninstall-hook:
	cd $(DESTDIR)$(libdir)/@PACKAGE_TARNAME@/; \
	if [ "@remotedevsupport@" = "yes" ]; then \
		rm -rf @commlib@;  \
		if [ "@defaultcommlib@" = "yes" ]; then rm -rf default_comm; fi; \
	fi;
