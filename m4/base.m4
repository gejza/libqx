m4_divert(-1)

m4_define(`__file__',`m4___file__')
m4_define(`__line__',`m4___line__')
m4_define(`__FILE__',`m4___file__')
m4_define(`__LINE__',`m4___line__')
m4_define(`m4_location', `__file__:__line__')

# m4_errprintn(MSG)
# -----------------
# Same as `errprint', but with the missing end of line.
m4_define(`m4_errprintn',
`m4_errprint(`$1
')')

# m4_warning(MSG)
# ---------------
# Warn the user.
m4_define(`m4_warning',
`m4_errprintn(m4_location`: warning: $1')')


# m4_fatal(MSG, `EXIT-STATUS')
# ----------------------------
# Fatal the user.                                                      :)
m4_define(`m4_fatal',
`m4_errprintn(m4_location`: error: $1')m4_m4exit(1)')

# m4_assert(EXPRESSION, [EXIT-STATUS = 1])
# ----------------------------------------
# This macro ensures that EXPRESSION evaluates to true, and exits if
# EXPRESSION evaluates to false.
m4_define(`m4_assert',
`m4_if(m4_eval(`$1'), 0,
    m4_fatal(`assert failed: $1', `$2')')')

dnl The m4_die macro (based on perl's die command) prints an error
dnl message and then terminates.
m4_define(`m4_die',`m4_errprint(`ERR:'__FILE__:__LINE__:$@`'m4nl)m4_m4exit(1)')

m4_define(`m4_pushdiv',`m4_pushdef(`DIV546',m4_divnum)m4_divert($1)')
m4_define(`m4_popdiv',`m4_divert(DIV546)m4_popdef(`DIV546')')

m4_define(`m4_divert_text',
`m4_pushdiv(`$1')$2
m4_popdiv')

m4_define(`m4nl', `
')


m4_define(`obycejna_chyba',
          `m4_errprint(`Chyba:'__file__:__line__:$@`'m4nl)')

m4_define(`fatalni_chyba',
       `m4_errprint(m4___file__:__line__:` error: '$@`'m4nl)m4_m4exit(1)')

m4_define(`qx_check_pid',`m4_ifdef(`__qx_check_'$1, `m4_fatal(`id=''$1`` already defined on line '__qx_check_'$1`)',
    `m4_define(`__qx_check_'$1, __line__)')')
