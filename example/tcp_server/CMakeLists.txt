add_executable(tcp_server
    main.cc
)

target_link_libraries(tcp_server
    PRIVATE
    tcp_socket
)
