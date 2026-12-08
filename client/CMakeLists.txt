add_executable(library_client
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.hpp
    src/tcp_client.cpp
    src/tcp_client.hpp
    src/books_tab.cpp
    src/books_tab.hpp
    src/readers_tab.cpp
    src/readers_tab.hpp
    src/loans_tab.cpp
    src/loans_tab.hpp
    src/book_dialog.cpp
    src/book_dialog.hpp
    src/reader_dialog.cpp
    src/reader_dialog.hpp
    src/issue_dialog.cpp
    src/issue_dialog.hpp
    ../common/protocol.cpp
    ../common/protocol.hpp
)
target_include_directories(library_client PRIVATE src ../common)
target_link_libraries(library_client PRIVATE Qt6::Core Qt6::Widgets Qt6::Network)
