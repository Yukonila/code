add_executable(modbus_rtu_demo
    main.cpp
    modbus_rtu.h
    modbus_rtu.cpp  
)
target_link_libraries(modbus_rtu_demo PRIVATE Qt6::Widgets Qt6::SerialPort)