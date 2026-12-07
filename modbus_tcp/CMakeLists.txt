add_executable(modbus_tcp_demo
    main.cpp
    modbus_tcp.h
    modbus_tcp.cpp  
    qcustomplot.h      
    qcustomplot.cpp    
)
target_link_libraries(modbus_tcp_demo PRIVATE Qt6::Widgets Qt6::Network Qt6::PrintSupport)