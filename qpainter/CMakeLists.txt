add_executable(qpainter_demo
    main.cpp
    custom_gauge.h
    custom_gauge.cpp
)
target_link_libraries(qpainter_demo PRIVATE Qt6::Widgets)