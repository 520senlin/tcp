add_executable(tcp_client
    main.cc
)

target_include_directories(tcp_client
    PUBLIC
    ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(tcp_client
    PRIVATE
    tcp_socket
)

# 将 config.txt 复制到可执行文件目录
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/config.txt
    ${CMAKE_CURRENT_BINARY_DIR}/config.txt
    COPYONLY
)

