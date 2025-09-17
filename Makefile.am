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

AUTOMAKE_OPTIONS = gnu
SUBDIRS = common ompicc compiler runtime utilities
EXTRA_DIST = BUGS doc TODO gen-version $(VERSION_FILE) $(AUTOCOMPLETE_FILE) \
	     remote_offload_setup.sh

VERSION_FILE = $(srcdir)/VERSION
AUTOCOMPLETE_FILE = $(srcdir)/autocomplete.sh

#Run "generate-version" rule whenever we 
BUILT_SOURCES = $(VERSION_FILE) $(AUTOCOMPLETE_FILE)

#Override the "VERSION" variable used in the name of the distibutable .tar.gz
VERSION = `cat $(VERSION_FILE)`

.PHONY: $(VERSION_FILE) $(AUTOCOMPLETE_FILE)

$(VERSION_FILE):
	@$(srcdir)/gen-version $@

$(AUTOCOMPLETE_FILE):
	@mkdir -p $(HOME)/.local/share/bash-completion/completions/
	@cat autocomplete.sh >> $(HOME)/.local/share/bash-completion/completions/ompicc

# Uninstall default directories
uninstall-hook:
	rm -rf $(DESTDIR)$(libdir)/@PACKAGE_TARNAME@
	rm -rf $(DESTDIR)$(includedir)/@PACKAGE_TARNAME@
	rm -rf $(DESTDIR)$(prefix)/.install_info
