#                                               -*- Autoconf -*-
# Process this file with autoconf to produce a configure script.

AC_PREREQ([2.69])
AC_INIT(libha, 0.1)
AM_INIT_AUTOMAKE([subdir-objects])
LT_INIT()
AC_LANG(C)
AC_CONFIG_SRCDIR([ha.c])

# Checks for programs.
AC_PROG_CXX
AC_PROG_CC
AC_PROG_CPP

# Checks for libraries.
AC_CHECK_LIB([rest], [RestRequest_init],, [AC_MSG_ERROR([Please install librest before configuring.])])
AC_CHECK_LIB([json-c], [json_tokener_parse],, [AC_MSG_ERROR([Please install json-c before configuring.])])
AC_CHECK_LIB([zlog], [zlog_init],, [AC_MSG_ERROR([Please install zlog before configuring.])])

AC_ARG_ENABLE([ha-cli],
[  --enable-ha-cli    Build homeassistant command line client],
[case "${enableval}" in
  yes) hacli=true ;;
  no)  hacli=false ;;
  *) AC_MSG_ERROR([bad value ${enableval} for --enable-ha-cli]) ;;
esac],[ha-cli=false])
AM_CONDITIONAL([HA_CLI], [test x$hacli = xtrue])

AC_ARG_ENABLE([ha-tests],
[  --enable-ha-tests    Build test suite],
[case "${enableval}" in
  yes) hatests=true ;;
  no)  hatests=false ;;
  *) AC_MSG_ERROR([bad value ${enableval} for --enable-ha-tests]) ;;
esac],[ha-tests=false])
AM_CONDITIONAL([HA_TEST], [test x$hatests = xtrue])

AS_IF([test x$hacli = xtrue || test x$hatests = xtrue], [
  AC_CHECK_LIB([confuse], [cfg_getstr],, [AC_MSG_ERROR([Please install libconfuse before configuring.])])
  AC_CHECK_LIB([curl], [curl_global_init],, [AC_MSG_ERROR([Please install curl before configuring.])])
])

# Checks for header files.
AC_CHECK_HEADERS([unistd.h])

# Checks for typedefs, structures, and compiler characteristics.
AC_TYPE_SIZE_T

# Checks for library functions.
AC_FUNC_MALLOC
AC_FUNC_REALLOC
AC_CHECK_FUNCS([strchr strdup])

AC_CONFIG_FILES([Makefile])
AC_CONFIG_LINKS([ha_client.conf:test/ha_client.conf])
AC_CONFIG_LINKS([zlog_ha.conf:test/zlog_ha.conf])
AC_OUTPUT
