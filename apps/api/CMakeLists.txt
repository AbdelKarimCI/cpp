find_package(Boost 1.88 REQUIRED COMPONENTS system beast)

if (NOT TARGET Boost::asio)
    add_library(Boost::asio INTERFACE IMPORTED)
    target_include_directories(Boost::asio INTERFACE ${Boost_INCLUDE_DIRS})
endif()

if (NOT TARGET Boost::beast)
    add_library(Boost::beast INTERFACE IMPORTED)
    target_include_directories(Boost::beast INTERFACE ${Boost_INCLUDE_DIRS})
endif()

add_executable(invoice_api
    src/main.cpp
)

target_link_libraries(invoice_api
    PRIVATE
        invoice_core
        Boost::asio
        Boost::beast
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
