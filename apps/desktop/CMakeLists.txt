find_package(Qt5 5.12 COMPONENTS Widgets REQUIRED)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

add_executable(invoice_desktop
    src/main.cpp
    src/MainWindow.cpp
    src/MainWindow.h
)

target_link_libraries(invoice_desktop
    PRIVATE
        invoice_core
        Qt5::Widgets
)

target_compile_features(invoice_desktop PRIVATE cxx_std_20)

