lib_LTLIBRARIES = libha.la
libha_la_SOURCES = ha.c ha.h
libha_la_LDFLAGS = -version-info 1:0:0

include_HEADERS = ha.h

bin_PROGRAMS =

if HA_CLI
bin_PROGRAMS += ha_cli
ha_cli_SOURCES = cmdline.c cmdline.h ha_cli.c
ha_cli_LDADD = libha.la 
endif

if HA_TEST
bin_PROGRAMS += ha_test
ha_test_SOURCES = test/ha_test.c test/munit/munit.c
ha_test_LDADD = libha.la
endif
