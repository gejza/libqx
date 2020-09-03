m4_divert(-1)

# diverts
define(`DEF', 2)
m4_define(`BODY', 5)
m4_define(`D_END', 10)



define(`d_write',`pushdiv($1)$2popdiv')

divert(DEF)
static const char* qt_meta_stringdata2[] = {
divert(-1)

define(`FINISHSTR', `pushdef(`DIV546',divnum)divert(3)dnl
};
divert(DIV546)popdef(`DIV546')')
m4wrap(`FINISHSTR')

define(`QX_ADDSTR', `d_write(3, "`$1'")')

m4_define(`QX_PROPERTY',
`qx_check_pid($1)m4_pushdiv(4)
static const qx::meta::PropertyData __pd_`'$2`' = {
"$2", $3 };
m4_popdiv
m4_divert_text(8,`case '$1`:' return &__pd_`'$2`';)')

define(`HDRBEGIN', `divert(-1)')
define(`HDREND', `divert')

m4_divert(2)
#include <qx/meta/object.h>
#include <qx/meta/data.h>
#include <QVariant>
m4_divert(8)
const qx::meta::PropertyData* find_pd(int pid)
{
    switch (pid) {
m4_divert(9)
    };
	return nullptr;
}
m4_divert(D_END)
// uplne na konci

m4_divert(BODY)
