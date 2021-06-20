add_library(invoice_core STATIC
    src/repository.cpp
)

target_include_directories(invoice_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(invoice_core PUBLIC cxx_std_20)

if (MSVC)
    target_compile_options(invoice_core PRIVATE /permissive- /Zc:preprocessor /utf-8)
else()
    target_compile_options(invoice_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

