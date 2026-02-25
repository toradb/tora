# TOra - Source directory CMakeLists.txt
# This file configures the build for the main TOra application

# Collect all source files
# Core
FILE(GLOB CORE_SOURCES "core/*.cpp")
FILE(GLOB CORE_HEADERS "core/*.h")

# Editor
FILE(GLOB EDITOR_SOURCES "editor/*.cpp")
FILE(GLOB EDITOR_HEADERS "editor/*.h")

# Tools
FILE(GLOB TOOLS_SOURCES "tools/*.cpp")
FILE(GLOB TOOLS_HEADERS "tools/*.h")

# Connection providers
FILE(GLOB CONNECTION_SOURCES "connection/*.cpp" "connection/**/*.cpp")
FILE(GLOB CONNECTION_HEADERS "connection/*.h" "connection/**/*.h")

# Result display
FILE(GLOB RESULT_SOURCES "result/*.cpp")
FILE(GLOB RESULT_HEADERS "result/*.h")

# Docklets
FILE(GLOB DOCKLET_SOURCES "docklets/*.cpp")
FILE(GLOB DOCKLET_HEADERS "docklets/*.h")

# UI files
FILE(GLOB UI_FILES "*.ui")

# Resource files
FILE(GLOB QRC_FILES "*.qrc")

SET(TORA_SOURCES
    ${CORE_SOURCES}
    ${EDITOR_SOURCES}
    ${TOOLS_SOURCES}
    ${CONNECTION_SOURCES}
    ${RESULT_SOURCES}
    ${DOCKLET_SOURCES}
)

SET(TORA_HEADERS
    ${CORE_HEADERS}
    ${EDITOR_HEADERS}
    ${TOOLS_HEADERS}
    ${CONNECTION_HEADERS}
    ${RESULT_HEADERS}
    ${DOCKLET_HEADERS}
)

# Include directories
INCLUDE_DIRECTORIES(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/core
    ${CMAKE_CURRENT_SOURCE_DIR}/editor
    ${CMAKE_CURRENT_SOURCE_DIR}/tools
    ${CMAKE_CURRENT_SOURCE_DIR}/connection
    ${CMAKE_CURRENT_SOURCE_DIR}/result
    ${CMAKE_CURRENT_SOURCE_DIR}/docklets
    ${CMAKE_CURRENT_BINARY_DIR}
)

# Process MOC headers (Qt Meta Object Compiler)
# QT5_WRAP_CPP(TORA_MOC_SOURCES ${TORA_HEADERS})
# QT5_WRAP_UI(TORA_UI_HEADERS ${UI_FILES})
# QT5_ADD_RESOURCES(TORA_QRC_SOURCES ${QRC_FILES})

MESSAGE(STATUS "TOra sources: ${TORA_SOURCES}")
MESSAGE(STATUS "TOra headers: ${TORA_HEADERS}")

# Note: The actual executable target will be added once source files
# are fully implemented. For now, this CMakeLists.txt defines the
# project structure for IDE integration and future builds.

# Placeholder: Uncomment when source implementation is ready
# ADD_EXECUTABLE(${EXE_NAME}
#     ${TORA_SOURCES}
#     ${TORA_MOC_SOURCES}
#     ${TORA_UI_HEADERS}
#     ${TORA_QRC_SOURCES}
# )
#
# TARGET_LINK_LIBRARIES(${EXE_NAME}
#     Qt5::Core
#     Qt5::Gui
#     Qt5::Widgets
#     Qt5::Network
#     Qt5::Sql
#     Qt5::Xml
#     Qt5::PrintSupport
#     ${Boost_LIBRARIES}
#     ${QSCINTILLA_LIBRARIES}
# )
