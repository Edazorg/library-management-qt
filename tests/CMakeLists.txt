enable_testing()

add_executable(protocol_test
    protocol_test.cpp
    ${CMAKE_SOURCE_DIR}/common/protocol.cpp
    ${CMAKE_SOURCE_DIR}/common/protocol.hpp
)
target_include_directories(protocol_test PRIVATE ${CMAKE_SOURCE_DIR}/common)
target_link_libraries(protocol_test PRIVATE Qt6::Core Qt6::Test)

add_executable(database_test
    database_test.cpp
    ${CMAKE_SOURCE_DIR}/server/src/db/book_repository.cpp
    ${CMAKE_SOURCE_DIR}/server/src/db/book_repository.hpp
    ${CMAKE_SOURCE_DIR}/server/src/db/reader_repository.cpp
    ${CMAKE_SOURCE_DIR}/server/src/db/reader_repository.hpp
    ${CMAKE_SOURCE_DIR}/server/src/db/loan_repository.cpp
    ${CMAKE_SOURCE_DIR}/server/src/db/loan_repository.hpp
)
target_include_directories(database_test PRIVATE
    ${CMAKE_SOURCE_DIR}/server/src
)
target_link_libraries(database_test PRIVATE Qt6::Core Qt6::Sql Qt6::Test)

add_test(NAME protocol_test COMMAND protocol_test)
add_test(NAME database_test COMMAND database_test)
