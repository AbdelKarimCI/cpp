add_executable(invoice_console
    src/main.cpp
)

target_link_libraries(invoice_console
    PRIVATE
        invoice_core
)

if (MSVC)
    target_compile_options(invoice_console PRIVATE /permissive- /Zc:preprocessor /utf-8)
else()
    target_compile_options(invoice_console PRIVATE -Wall -Wextra -Wpedantic)
endif()

