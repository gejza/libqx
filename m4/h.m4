m4_divert(-1)

m4_define(`QX_PROPERTY',
`m4_pushdiv(4)m4_dnl
    Pid`'$2`' = $1,
m4_popdiv')

m4_divert
`#ifndef' __QXM4_`'FILE_BASE`'_H__
`#define' __QXM4_`'FILE_BASE`'_H__
`#pragma' once

namespace qx { namespace meta { struct PropertyData; }}
#include <qx/meta/data.h>

m4_divert(4)
enum {
m4_divert(5)
};

const qx::meta::PropertyData* find_pd(int pid);
m4_divert(10)
`#endif' // __QXM4_`'FILE_BASE`'_H__
m4_divert
