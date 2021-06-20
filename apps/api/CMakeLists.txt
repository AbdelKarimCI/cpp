find_package(Boost 1.74 REQUIRED COMPONENTS system)

add_executable(invoice_api
    src/main.cpp
)

target_link_libraries(invoice_api
    PRIVATE
        invoice_core
        Boost::system
)

if (WIN32)
    target_link_libraries(invoice_api PRIVATE ws2_32 bcrypt)
endif()

if (MSVC)
    target_compile_options(invoice_api PRIVATE /permissive- /Zc:preprocessor /utf-8)
else()
    target_compile_options(invoice_api PRIVATE -Wall -Wextra -Wpedantic)
endif()

