
isEmpty(M4_DIR): M4_DIR = .

M4_OPT = -P

qxm4_output_base = $${M4_DIR}/$${QMAKE_CPP_MOD_MOC}${QMAKE_FILE_BASE}

qxm4_files = $$PWD/base.m4

qxm4_decl_files = $$qxm4_files $$PWD/h.m4

qxm4_decl.name = QxM4 header
qxm4_decl.input = M4SOURCES
qxm4_decl.variable_out = GENERATED_FILES
#qxm4_decl.commands = ${QMAKE_FUNC_qxm4Commands}
qxm4_decl.commands = m4 $${M4_OPT} -DFILE_BASE=${QMAKE_FILE_BASE} $${qxm4_decl_files} ${QMAKE_FILE_NAME} > ${QMAKE_FILE_OUT}
qxm4_decl.depends += $${qxm4_decl_files}
qxm4_decl.output = $${qxm4_output_base}$$first(QMAKE_EXT_H)
QMAKE_EXTRA_COMPILERS += qxm4_decl

#new_moc.depend_command = g++ -E -M ${QMAKE_FILE_NAME} | sed "s,^.*: ,,"
#new_moc.depends = cpp.m4
#new_moc.dependency_type = TYPE_C
#new_moc.CONFIG += no_link

qxm4_impl_files = $$qxm4_files $$PWD/cpp.m4

qxm4_impl.name = source for ${QMAKE_FILE_IN}
qxm4_impl.input = M4SOURCES
qxm4_impl.variable_out = GENERATED_SOURCES
qxm4_impl.dependency_type = TYPE_C
#qxm4_impl.commands = $$escape_expand(\\n)        # We don't want any commands where, but if command is empty no rules are created
qxm4_impl.commands = m4 $${M4_OPT} -DFILE_BASE=${QMAKE_FILE_BASE}  $${qxm4_impl_files} ${QMAKE_FILE_NAME} > ${QMAKE_FILE_OUT}
qxm4_impl.depends += $${qxm4_impl_files} $${qxm4_output_base}$$first(QMAKE_EXT_H)    # Make sure we depend on the step above
qxm4_impl.output = $${qxm4_output_base}$$first(QMAKE_EXT_CPP)    # Faked output from this step, output really created in step above
QMAKE_EXTRA_COMPILERS += qxm4_impl

DISTFILES += \
    $$PWD/base.m4 \
    $$PWD/cpp.m4 \
    $$PWD/h.m4
