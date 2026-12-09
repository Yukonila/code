add_executable(mqtt_demo
    main.cpp
    mqtt_client.h
    mqtt_client.cpp
)
target_link_libraries(mqtt_demo PRIVATE Qt6::Widgets Qt6::Mqtt)