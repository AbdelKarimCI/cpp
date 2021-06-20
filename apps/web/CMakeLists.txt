find_package(Boost 1.74 REQUIRED COMPONENTS system)

add_executable(invoice_web
    src/main.cpp
)

target_link_libraries(invoice_web
    PRIVATE
        invoice_core
        Boost::system
)

if (WIN32)
    target_link_libraries(invoice_web PRIVATE ws2_32 bcrypt)
endif()

if (MSVC)
    target_compile_options(invoice_web PRIVATE /permissive- /Zc:preprocessor /utf-8)
else()
    target_compile_options(invoice_web PRIVATE -Wall -Wextra -Wpedantic)
endif()

