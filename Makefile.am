lib_LTLIBRARIES = libha.la
libha_la_SOURCES = ha.c ha.h
libha_la_LDFLAGS = -version-info 1:0:0

include_HEADERS = ha.h

if HA_CLI
bin_PROGRAMS = ha_cli
ha_cli_SOURCES = cmdline.c cmdline.h ha_cli.c
ha_cli_LDADD = libha.la 
endif
