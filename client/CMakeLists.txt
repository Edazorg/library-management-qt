add_executable(library_client
    src/main.cpp
    src/tcp_client.cpp
    src/tcp_client.hpp
    ../common/protocol.cpp
    ../common/protocol.hpp
)
target_include_directories(library_client PRIVATE src ../common)
target_link_libraries(library_client PRIVATE Qt6::Core Qt6::Widgets Qt6::Network)
