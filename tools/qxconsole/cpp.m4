divert(-1)

# diverts
define(`DEF', 2)
define(`BODY', 5)
define(`D_END', 10)

define(`pushdiv',`pushdef(`DIV546',divnum)divert($1)')
define(`popdiv',`divert(DIV546)popdef(`DIV546')')

define(`d_write',`pushdiv($1)$2popdiv')

divert(DEF)
static const char* qt_meta_stringdata2[] = {
divert(-1)

define(`FINISHSTR', `pushdef(`DIV546',divnum)divert(3)dnl
};
divert(DIV546)popdef(`DIV546')')
m4wrap(`FINISHSTR')

define(`QX_ADDSTR', `d_write(3, "`$1'")')

define(`QX_PROPERTY',`pushdiv(4)const qx::meta::PropertyData __pd_`'$1`' = {
"$1" };
popdiv')

define(`HDRBEGIN', `divert(-1)')
define(`HDREND', `divert')
divert(D_END)
// uplne na konci

divert


