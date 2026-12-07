add_executable(qthread_demo
    main.cpp
    worker.cpp
    worker.h
)

# 链接 Qt 模块
target_link_libraries(qthread_demo PRIVATE Qt6::Widgets)