# TOra - External libraries CMakeLists.txt
# Configures bundled external dependencies

MESSAGE(STATUS "Configuring external libraries")

# Loki library (if using internal copy)
IF(WANT_INTERNAL_LOKI)
    MESSAGE(STATUS "Building internal Loki library")
    # ADD_SUBDIRECTORY(loki)
ENDIF()

# QScintilla2 (if using internal copy)
IF(WANT_INTERNAL_QSCINTILLA)
    MESSAGE(STATUS "Building internal QScintilla2")
    # ADD_SUBDIRECTORY(qscintilla2)
ENDIF()

# TROTL - Oracle OCI wrapper
IF(ORACLE_FOUND)
    MESSAGE(STATUS "Building TROTL (Oracle OCI wrapper)")
    # ADD_SUBDIRECTORY(trotl)
ENDIF()

# SQL Parser
MESSAGE(STATUS "Building SQL parser")
# ADD_SUBDIRECTORY(parsing)
