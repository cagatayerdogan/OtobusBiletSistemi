# ─── Unit Tests ───────────────────────────────────────────────
# Tests use in-memory SQLite to avoid file system side effects.

set(TEST_COMMON_SOURCES
    ${CMAKE_SOURCE_DIR}/src/core/Enums.h
    ${CMAKE_SOURCE_DIR}/src/core/Models.h
    ${CMAKE_SOURCE_DIR}/src/database/DatabaseManager.h
    ${CMAKE_SOURCE_DIR}/src/database/DatabaseManager.cpp
    ${CMAKE_SOURCE_DIR}/src/database/RouteRepository.h
    ${CMAKE_SOURCE_DIR}/src/database/RouteRepository.cpp
    ${CMAKE_SOURCE_DIR}/src/database/BusRepository.h
    ${CMAKE_SOURCE_DIR}/src/database/BusRepository.cpp
    ${CMAKE_SOURCE_DIR}/src/database/PassengerRepository.h
    ${CMAKE_SOURCE_DIR}/src/database/PassengerRepository.cpp
    ${CMAKE_SOURCE_DIR}/src/database/BookingRepository.h
    ${CMAKE_SOURCE_DIR}/src/database/BookingRepository.cpp
    ${CMAKE_SOURCE_DIR}/src/services/RouteService.h
    ${CMAKE_SOURCE_DIR}/src/services/RouteService.cpp
    ${CMAKE_SOURCE_DIR}/src/services/BookingService.h
    ${CMAKE_SOURCE_DIR}/src/services/BookingService.cpp
    ${CMAKE_SOURCE_DIR}/src/services/PassengerService.h
    ${CMAKE_SOURCE_DIR}/src/services/PassengerService.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/Validators.h
    ${CMAKE_SOURCE_DIR}/resources/resources.qrc
)

# ─── Validator Tests ────────────────
qt_add_executable(tst_Validators tst_Validators.cpp ${TEST_COMMON_SOURCES})
target_include_directories(tst_Validators PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(tst_Validators PRIVATE Qt6::Core Qt6::Test Qt6::Sql Qt6::Widgets Qt6::Gui)
add_test(NAME ValidatorTests COMMAND tst_Validators)

# ─── Route Repository Tests ────────
qt_add_executable(tst_RouteRepository tst_RouteRepository.cpp ${TEST_COMMON_SOURCES})
target_include_directories(tst_RouteRepository PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(tst_RouteRepository PRIVATE Qt6::Core Qt6::Test Qt6::Sql Qt6::Widgets Qt6::Gui)
add_test(NAME RouteRepositoryTests COMMAND tst_RouteRepository)

# ─── Booking Service Tests ─────────
qt_add_executable(tst_BookingService tst_BookingService.cpp ${TEST_COMMON_SOURCES})
target_include_directories(tst_BookingService PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(tst_BookingService PRIVATE Qt6::Core Qt6::Test Qt6::Sql Qt6::Widgets Qt6::Gui)
add_test(NAME BookingServiceTests COMMAND tst_BookingService)
