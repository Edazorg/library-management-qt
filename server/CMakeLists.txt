add_executable(library_server
    src/main.cpp
    src/server.cpp
    src/server.hpp
    src/db/database.cpp
    src/db/database.hpp
    src/db/book_repository.cpp
    src/db/book_repository.hpp
    src/db/reader_repository.cpp
    src/db/reader_repository.hpp
    src/db/loan_repository.cpp
    src/db/loan_repository.hpp
    ../common/protocol.cpp
    ../common/protocol.hpp
)
target_include_directories(library_server PRIVATE src ../common)
target_link_libraries(library_server PRIVATE Qt6::Core Qt6::Network Qt6::Sql)
