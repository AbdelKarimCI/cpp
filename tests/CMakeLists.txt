add_executable(invoice_tests
    invoice_tests.cpp
)

target_link_libraries(invoice_tests
    PRIVATE
        invoice_core
)

if (MSVC)
    target_compile_options(invoice_tests PRIVATE /permissive- /Zc:preprocessor /utf-8)
else()
    target_compile_options(invoice_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_test(NAME invoice_tests COMMAND invoice_tests)

