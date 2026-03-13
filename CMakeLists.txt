cmake_minimum_required(VERSION 3.16)

project(BusTicketSystem
    VERSION 1.0.0
    DESCRIPTION "Professional Bus Ticket Management System"
    LANGUAGES CXX
)

# ─── C++ Standard ────────────────────────────────────────────
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# ─── IDE Support (clangd / IntelliSense) ─────────────────────
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ─── Qt Packages ─────────────────────────────────────────────
find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    Sql
    PrintSupport
)

# ─── Source Files ─────────────────────────────────────────────
set(CORE_SOURCES
    src/core/Enums.h
    src/core/Models.h
)

set(DATABASE_SOURCES
    src/database/DatabaseManager.h    src/database/DatabaseManager.cpp
    src/database/RouteRepository.h    src/database/RouteRepository.cpp
    src/database/BusRepository.h      src/database/BusRepository.cpp
    src/database/PassengerRepository.h src/database/PassengerRepository.cpp
    src/database/BookingRepository.h  src/database/BookingRepository.cpp
)

set(SERVICE_SOURCES
    src/services/RouteService.h       src/services/RouteService.cpp
    src/services/BookingService.h     src/services/BookingService.cpp
    src/services/PassengerService.h   src/services/PassengerService.cpp
)

set(UI_SOURCES
    src/ui/MainWindow.h              src/ui/MainWindow.cpp
    src/ui/ThemeManager.h            src/ui/ThemeManager.cpp
    src/ui/DashboardPage.h           src/ui/DashboardPage.cpp
    src/ui/RoutesPage.h              src/ui/RoutesPage.cpp
    src/ui/BookingWizard.h           src/ui/BookingWizard.cpp
    src/ui/SeatMapWidget.h           src/ui/SeatMapWidget.cpp
    src/ui/PassengersPage.h          src/ui/PassengersPage.cpp
    src/ui/AdminPage.h               src/ui/AdminPage.cpp
    src/ui/LoginDialog.h             src/ui/LoginDialog.cpp
)

set(UTIL_SOURCES
    src/utils/Validators.h
    src/utils/PdfExporter.h           src/utils/PdfExporter.cpp
)

set(RESOURCES
    resources/resources.qrc
)

# ─── Main Executable ─────────────────────────────────────────
qt_add_executable(${PROJECT_NAME}
    src/main.cpp
    ${CORE_SOURCES}
    ${DATABASE_SOURCES}
    ${SERVICE_SOURCES}
    ${UI_SOURCES}
    ${UTIL_SOURCES}
    ${RESOURCES}
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Sql
    Qt6::PrintSupport
)

# ─── Platform Settings ───────────────────────────────────────
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()

# ─── Tests ────────────────────────────────────────────────────
option(BUILD_TESTS "Build unit tests" ON)
if(BUILD_TESTS)
    enable_testing()
    find_package(Qt6 REQUIRED COMPONENTS Test)
    add_subdirectory(tests)
endif()
